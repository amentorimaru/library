"""cpp/include のヘッダから API リファレンス（REFERENCE.md）を生成する。

各ヘッダについて include 先・名前空間・公開されている型と関数の宣言（引数つき）を並べる。
内部用（名前空間名に detail を含むもの、private / protected、名前が _ で始まるもの）は載せない。

  python3 scripts/gen_reference.py          # REFERENCE.md を書き出す
  python3 scripts/gen_reference.py --check  # 生成結果と REFERENCE.md が違えば失敗（check.sh 用）
"""
import argparse
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
inc = root / "cpp" / "include"
out_path = root / "REFERENCE.md"

GENRE = [
    ("base", "基盤"),
    ("io", "入出力"),
    ("array", "配列"),
    ("bit", "ビット演算"),
    ("data_structure", "データ構造"),
    ("math", "数学"),
    ("graph", "グラフ"),
    ("tree", "木"),
    ("grid", "グリッド"),
    ("dp", "DP"),
    ("search", "探索"),
    ("string", "文字列"),
    ("geometry", "幾何"),
    ("heuristic", "ヒューリスティック"),
    ("random", "乱数"),
    ("other", "その他"),
    ("testing", "テスト補助"),
]


def strip_code(src: str) -> str:
    """コメント・文字列リテラルの中身・プリプロセッサ行を除く（波括弧の対応を取るため）。"""
    res = []
    i, n = 0, len(src)
    line_start = True
    while i < n:
        c = src[i]
        if line_start:
            j = i
            while j < n and src[j] in " \t":
                j += 1
            if j < n and src[j] == "#":  # プリプロセッサ行（行継続も）
                while i < n:
                    k = src.find("\n", i)
                    if k == -1:
                        i = n
                        break
                    cont = src[i:k].rstrip().endswith("\\")
                    i = k + 1
                    if not cont:
                        break
                res.append("\n")
                continue
        line_start = False
        if src.startswith("//", i):
            k = src.find("\n", i)
            i = n if k == -1 else k
            continue
        if src.startswith("/*", i):
            k = src.find("*/", i + 2)
            i = n if k == -1 else k + 2
            res.append(" ")
            continue
        if c == "R" and src.startswith('R"', i):
            m = re.match(r'R"([^(]*)\(', src[i:])
            if m:
                end = src.find(")" + m.group(1) + '"', i)
                i = n if end == -1 else end + len(m.group(1)) + 2
                res.append('""')
                continue
        if c in "\"'":
            # 数字区切りの ' （1'000）は文字リテラルではない
            if c == "'" and i > 0 and (src[i - 1].isalnum()):
                res.append(c)
                i += 1
                continue
            j = i + 1
            while j < n and src[j] != c:
                j += 2 if src[j] == "\\" else 1
            res.append(c + c)
            i = j + 1
            continue
        res.append(c)
        if c == "\n":
            line_start = True
        i += 1
    return "".join(res)


def norm(s: str) -> str:
    s = re.sub(r"\s+", " ", s).strip()
    s = re.sub(r"\s*([(),<>])\s*", lambda m: m.group(1), s)
    s = s.replace(",", ", ")
    s = re.sub(r"\(\s+", "(", s)
    # 読みやすさのため < > の前後を整える
    s = re.sub(r"template<", "template <", s)
    s = re.sub(r">(?=[A-Za-z_])", "> ", s)
    s = re.sub(r"\boperator\s*(?=[^\w\s])", "operator", s)
    s = re.sub(r"\)(const|&|&&|volatile)\b", r") \1", s)
    s = re.sub(r"\)(const)$", r") \1", s)
    s = re.sub(r"\)=", ") =", s)
    return s


DROP_WORDS = re.compile(r"\b(inline|constexpr|consteval|\[\[nodiscard\]\]|\[\[maybe_unused\]\]|noexcept|override|final)\b\s*")


def clean_sig(head: str) -> str:
    s = head.strip()
    s = re.sub(r"__attribute__\s*\(\(.*?\)\)", "", s)
    s = DROP_WORDS.sub("", s)
    # コンストラクタの初期化子リスト「) : a(x), b(y)」を落とす
    depth = 0
    for k, ch in enumerate(s):
        if ch in "(<[":
            depth += 1
        elif ch in ")>]":
            depth -= 1
        elif ch == ":" and depth == 0 and k > 0 and s[k - 1] != ":" and (k + 1 >= len(s) or s[k + 1] != ":") and ")" in s[:k]:
            s = s[:k]
            break
    s = re.sub(r"\s*=\s*(default|delete)\s*$", r" = \1", s.strip())
    return norm(s)


TEMPLATE_RE = re.compile(r"^template\s*<")


def split_template(s: str):
    """先頭の template <...> を外して (template 部, 残り) を返す。"""
    if not TEMPLATE_RE.match(s):
        return "", s
    k = s.index("<")
    depth = 0
    for j in range(k, len(s)):
        if s[j] == "<":
            depth += 1
        elif s[j] == ">":
            depth -= 1
            if depth == 0:
                return s[: j + 1].strip(), s[j + 1 :].strip()
    return "", s


def is_function(s: str) -> bool:
    _, rest = split_template(s)
    if "(" not in rest:
        return False
    before = rest[: rest.index("(")]
    if "=" in before and "operator" not in before:
        return False
    if re.match(r"^(return|if|for|while|switch|static_assert|using|typedef)\b", rest):
        return False
    if "->" in rest and re.match(r"^[A-Za-z_][\w:]*\s*\(", rest) and rest.split("(")[0].strip()[0].isupper():
        # 推論ガイド Name(Args) -> Name<...>
        if re.search(r"\)\s*->\s*\w", rest):
            return "guide"
    return True


class Entry:
    def __init__(self, kind, sig, name):
        self.kind, self.sig, self.name = kind, sig, name
        self.members = []


def name_of_function(sig: str) -> str:
    _, rest = split_template(sig)
    head = rest[: rest.index("(")]
    m = re.search(r"(operator\S*|~?[A-Za-z_]\w*)\s*$", head)
    return m.group(1) if m else head


def parse(path: Path):
    src = strip_code(path.read_text())
    entries = []  # トップレベル（名前空間直下）
    stack = []  # 各要素 (kind, name, entry, access)
    buf = []

    def ns_path():
        return "::".join(name for kind, name, _, _ in stack if kind == "ns" and name)

    def visible():
        for kind, name, _, access in stack:
            if kind == "ns" and ("detail" in name or name.startswith("_")):
                return False
            if kind in ("body", "other", "enum"):
                return False
            if kind == "class" and access != "public":
                return False
        return bool(stack) and any(kind == "ns" and name.startswith("amentorimaru") for kind, name, _, _ in stack)

    def current_class():
        for kind, _, entry, _ in reversed(stack):
            if kind == "class":
                return entry
            if kind == "ns":
                return None
        return None

    def take_access(text):
        while True:
            m = re.match(r"\s*(public|private|protected)\s*:(?!:)", text)
            if not m:
                return text
            for idx in range(len(stack) - 1, -1, -1):
                if stack[idx][0] == "class":
                    k, nm, e, _ = stack[idx]
                    stack[idx] = (k, nm, e, m.group(1))
                    break
            text = text[m.end():]

    def add(entry):
        cls = current_class()
        if cls is not None:
            cls.members.append(entry)
        else:
            entries.append((ns_path(), entry))

    for ch in src:
        if ch not in "{};":
            buf.append(ch)
            continue
        text = "".join(buf)
        buf = []
        if stack and stack[-1][0] == "enum":  # 列挙子を集める
            if ch == "}":
                e = stack.pop()[2]
                vals = ", ".join(v.split("=")[0].strip() for v in text.split(",") if v.strip())
                if e is not None:
                    e.sig += " { " + vals + " }"
            else:
                buf.append(text + ch)
            continue
        if stack and stack[-1][0] in ("body", "other"):
            if ch == "{":
                stack.append(("other", "", None, "public"))
            elif ch == "}":
                stack.pop()
            continue
        text = take_access(text)
        head = re.sub(r"\s+", " ", text).strip()
        if ch == "}":
            if stack:
                stack.pop()
            continue
        if ch == "{":
            m_ns = re.match(r"^(?:inline )?namespace\s*([\w:]*)\s*$", head)
            m_cls = re.match(r"^(template\s*<.*>\s*)?(struct|class|union)\s+(?:alignas\([^)]*\)\s*)?([A-Za-z_]\w*)\b(.*)$", head)
            m_enum = re.match(r"^enum\s+(?:class\s+|struct\s+)?([A-Za-z_]\w*)", head)
            if m_ns:
                stack.append(("ns", m_ns.group(1), None, "public"))
            elif m_cls and "(" not in (m_cls.group(4) or "").split(":")[0]:
                tmpl = norm(m_cls.group(1) or "")
                name = m_cls.group(3)
                base = (m_cls.group(4) or "").strip()
                sig = (tmpl + " " if tmpl else "") + m_cls.group(2) + " " + name + ((" " + norm(base)) if base else "")
                e = Entry("class", sig.strip(), name)
                ok = visible() and not name.startswith("_")
                if ok:
                    add(e)
                stack.append(("class", name, e, "public" if m_cls.group(2) != "class" else "private"))
                if not ok:  # 非公開の型の中身は載せない
                    stack[-1] = ("class", name, e, "private")
            elif m_enum:
                e = Entry("enum", norm(head), m_enum.group(1))
                if visible():
                    add(e)
                stack.append(("enum", "", e if visible() else None, "public"))
            elif head and visible() and is_function(head) is True:
                sig = clean_sig(head)
                nm = name_of_function(sig)
                if not nm.startswith("_"):
                    add(Entry("func", sig, nm))
                stack.append(("body", "", None, "public"))
            else:
                stack.append(("other", "", None, "public"))
            continue
        # ch == ";"
        if not head or not visible():
            continue
        if re.match(r"^(template\s*<.*>\s*)?using\s+[A-Za-z_]\w*\s*=", head):
            m = re.match(r"^(?:template\s*<.*>\s*)?using\s+([A-Za-z_]\w*)", head)
            if not m.group(1).startswith("_"):
                add(Entry("alias", norm(head), m.group(1)))
            continue
        kind = is_function(head)
        if kind is True:
            sig = clean_sig(head)
            if re.match(r"^friend (struct|class)\b", sig):
                continue
            nm = name_of_function(sig)
            if not nm.startswith("_"):
                add(Entry("func", sig, nm))
        elif kind == "guide":
            continue
        elif current_class() is not None and not head.startswith(("static_assert", "friend", "using")):
            # 公開データメンバ・定数
            add(Entry("field", clean_sig(head), ""))
        elif current_class() is None and re.match(r"^(inline\s+)?(constexpr|const)\b", head):
            add(Entry("const", clean_sig(head), ""))
    return entries


def doc_title(path: Path) -> str:
    """ヘッダ冒頭のコメントの 1 行目（ID と名前の一覧）。"""
    for line in path.read_text().splitlines()[2:12]:
        line = line.strip()
        if line.startswith("//") and line[2:].strip():
            return line[2:].strip()
    return ""


def render() -> str:
    out = []
    out.append("# API リファレンス\n")
    out.append("`scripts/gen_reference.py` がヘッダの宣言から生成する（手で編集しない）。各ヘッダの include 先、名前空間、公開されている型・関数の宣言を並べる。")
    out.append("説明・計算量・制約は各ヘッダ冒頭のコメントにある。使い道から探すときは [問題から引くガイド](guide/README.md)。\n")
    out.append("- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。")
    out.append("- 名前空間はすべて `amentorimaru` の中にある。表の「名前空間」はその中の位置（例 `amentorimaru::stern_brocot`）。")
    out.append("- `inline`・`constexpr`・`noexcept` は省いて載せる。内部用（`*detail*` 名前空間、private）は載せない。\n")
    headers = sorted(inc.rglob("*.hpp"))
    by_dir = {}
    for h in headers:
        by_dir.setdefault(h.relative_to(inc).parts[0], []).append(h)
    order = [g for g, _ in GENRE if g in by_dir] + sorted(d for d in by_dir if d not in dict(GENRE))
    names = dict(GENRE)
    # 目次
    out.append("## 目次\n")
    for d in order:
        links = []
        for h in by_dir[d]:
            rel = h.relative_to(inc).as_posix()
            links.append(f"[{h.stem}](#{anchor(rel)})")
        out.append(f"- **{names.get(d, d)}**（`{d}/`）: " + "、".join(links))
    out.append("")
    for d in order:
        out.append(f"## {names.get(d, d)}\n")
        for h in by_dir[d]:
            rel = h.relative_to(inc).as_posix()
            out.append(f'<a id="{anchor(rel)}"></a>\n')
            out.append(f"### {rel}\n")
            title = doc_title(h)
            if title:
                out.append(f"{title}\n")
            out.append(f'```cpp\n#include "{rel}"\n```\n')
            entries = parse(h)
            if not entries:
                out.append("（公開宣言なし。ほかのヘッダから使う内部ヘッダ）\n")
                continue
            groups = {}
            for ns, e in entries:
                groups.setdefault(ns, []).append(e)
            for ns, es in groups.items():
                if len(groups) > 1 or ns != "amentorimaru":
                    out.append(f"名前空間 `{ns}`\n")
                lines = []
                for e in es:
                    if e.kind == "class":
                        lines.append(f"- **{e.name}**　`{e.sig}`")
                        lines.extend(render_members(e.members, "  "))
                    elif e.kind == "alias":
                        lines.append(f"- 別名　`{e.sig}`")
                    elif e.kind == "enum":
                        lines.append(f"- 列挙　`{e.sig}`")
                    elif e.kind == "const":
                        lines.append(f"- 定数　`{e.sig}`")
                    else:
                        lines.append(f"- `{e.sig}`")
                out.extend(lines)
                out.append("")
    return "\n".join(out).rstrip() + "\n"


def render_members(members, ind):
    """メンバを並べる。演算子は記号だけを 1 行にまとめ、friend は「非メンバ」として示す。"""
    lines, ops = [], []
    for m in members:
        if m.kind in ("field", "alias") and "detail::" in m.sig:
            continue  # 内部状態
        if m.kind == "func" and m.name.startswith("operator") and re.match(r"operator[^\w\s]", m.name):
            sym = m.name[len("operator"):]
            if sym == "()" or sym == "[]":
                lines.append(f"{ind}- `{m.sig.removeprefix('friend ')}`")
                continue
            if sym in ("++", "--") and "(int)" in m.sig:
                sym = "後置" + sym
            if sym not in ops:
                ops.append(sym)
            continue
        if m.kind == "class":
            lines.append(f"{ind}- **{m.name}**　`{m.sig}`")
            lines.extend(render_members(m.members, ind + "  "))
            continue
        sig = m.sig
        if sig.startswith("friend "):
            lines.append(f"{ind}- 非メンバ　`{sig[len('friend '):]}`")
        else:
            lines.append(f"{ind}- `{sig}`")
    if ops:
        lines.append(f"{ind}- 演算子　" + " ".join(f"`{o}`" for o in ops))
    return lines


def anchor(rel: str) -> str:
    return "ref-" + re.sub(r"[^a-z0-9]+", "-", rel.lower()).strip("-")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    text = render()
    if a.check:
        if not out_path.exists() or out_path.read_text() != text:
            print("REFERENCE.md が古い。python3 scripts/gen_reference.py で再生成する", file=sys.stderr)
            sys.exit(1)
        return
    out_path.write_text(text)
    print(f"wrote {out_path.relative_to(root)}")


if __name__ == "__main__":
    main()
