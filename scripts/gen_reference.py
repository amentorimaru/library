"""cpp/include のヘッダから API リファレンス（reference/ 以下、分野ごとに 1 ファイル）を生成する。

各ヘッダについて include 先・名前空間・宣言（引数つき）と説明を並べる。説明は宣言の直前の行に
「/// 何をする。計算量」と書く。説明のある宣言だけを載せる（内部用の関数やメンバは書かなければ載らない）。
detail を含む名前空間、private / protected、名前が _ で始まるものは対象外。

  python3 scripts/gen_reference.py                  # reference/ を書き出す
  python3 scripts/gen_reference.py --check          # 生成結果と違えば失敗（check.sh 用）
  python3 scripts/gen_reference.py --missing        # 説明の無い公開宣言
  python3 scripts/gen_reference.py --dump math/fraction.hpp
"""
import argparse
import re
import sys
from pathlib import Path

root = Path(__file__).resolve().parents[1]
inc = root / "cpp" / "include"
out_dir = root / "reference"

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


LIT_CHARS = "{};()<>,\n"
LIT_HIDE = {ord(ch): 0xE000 + k for k, ch in enumerate(LIT_CHARS)}
LIT_SHOW = {0xE000 + k: ch for k, ch in enumerate(LIT_CHARS)}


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
                    res.append("\n")
                    if not cont:
                        break
                continue
        line_start = False
        if src.startswith("//", i):
            k = src.find("\n", i)
            i = n if k == -1 else k
            continue
        if src.startswith("/*", i):
            k = src.find("*/", i + 2)
            k = n if k == -1 else k + 2
            res.append(" " + "\n" * src.count("\n", i, k))  # 行番号を保つ
            i = k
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
            # 中身は残し、区切りに使う記号だけを私用領域の文字に置き換える（norm で戻す）
            res.append(c + src[i + 1 : j].translate(LIT_HIDE) + c)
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
    def __init__(self, kind, sig, name, line=0):
        self.kind, self.sig, self.name, self.line = kind, sig, name, line
        self.members = []
        self.doc = ""


def name_of_function(sig: str) -> str:
    _, rest = split_template(sig)
    head = rest[: rest.index("(")]
    m = re.search(r"(operator\S*|~?[A-Za-z_]\w*)\s*$", head)
    return m.group(1) if m else head


def doc_above(orig, line):
    """宣言の直前の行に続く「/// 説明」を集める。"""
    docs = []
    k = line - 2
    while 0 <= k < len(orig) and orig[k].strip().startswith("///"):
        docs.append(orig[k].strip()[3:].strip())
        k -= 1
    return " ".join(reversed(docs))


def parse(path: Path):
    raw = path.read_text()
    orig = raw.splitlines()
    src = strip_code(raw)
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
        entry.line = cur_line[0]
        entry.doc = doc_above(orig, entry.line)
        cls = current_class()
        if cls is not None:
            cls.members.append(entry)
        else:
            entries.append((ns_path(), entry))

    pos = []  # buf の各文字の位置
    cur_line = [0]

    def line_of(text_full, text_rest, positions):
        off = len(text_full) - len(text_rest)
        while off < len(text_full) and text_full[off].isspace():
            off += 1
        if off >= len(positions):
            return 0
        return src.count("\n", 0, positions[off]) + 1

    paren = 0  # buf 内の丸括弧の深さ（引数の既定値 Cmp{} などの波括弧を区切りにしない）
    for at, ch in enumerate(src):
        if ch == "(":
            paren += 1
        elif ch == ")":
            paren = max(0, paren - 1)
        if ch not in "{};" or (paren > 0 and not (stack and stack[-1][0] in ("body", "other", "enum"))):
            buf.append(ch)
            pos.append(at)
            continue
        paren = 0
        text = "".join(buf)
        full = text
        buf = []
        saved_pos = pos
        pos = []
        if stack and stack[-1][0] == "enum":  # 列挙子を集める
            if ch == "}":
                e = stack.pop()[2]
                vals = ", ".join(v.split("=")[0].strip() for v in text.split(",") if v.strip())
                if e is not None:
                    e.sig += " { " + vals + " }"
            else:
                buf.append(text + ch)
                pos = saved_pos + [at]
            continue
        if stack and stack[-1][0] in ("body", "other"):
            if ch == "{":
                stack.append(("other", "", None, "public"))
            elif ch == "}":
                stack.pop()
            continue
        text = take_access(text)
        cur_line[0] = line_of(full, text, saved_pos)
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
        elif current_class() is None and re.match(r"^((inline\s+)?(constexpr|const)\b|inline\s+[A-Za-z_])", head):
            add(Entry("const", clean_sig(head), ""))
    # 説明付きのマクロ（/// の直後の #define）
    for k, line in enumerate(orig):
        m = re.match(r"\s*#\s*define\s+([A-Za-z_]\w*(\([^)]*\))?)", line)
        if m and k > 0 and orig[k - 1].strip().startswith("///"):
            e = Entry("macro", m.group(1), m.group(1).split("(")[0], k + 1)
            e.doc = doc_above(orig, k + 1)
            entries.append(("amentorimaru", e))
    return entries


def doc_title(path: Path) -> str:
    """ヘッダ冒頭のコメントの 1 行目（ID と名前の一覧）。"""
    for line in path.read_text().splitlines()[2:12]:
        line = line.strip()
        if line.startswith("//") and line[2:].strip():
            return line[2:].strip()
    return ""


def collect():
    """{分野: [(相対パス, 見出し, [(名前空間, Entry)])]}"""
    by_dir = {}
    for h in sorted(inc.rglob("*.hpp")):
        rel = h.relative_to(inc).as_posix()
        by_dir.setdefault(h.relative_to(inc).parts[0], []).append((rel, doc_title(h), parse(h)))
    order = [d for d, _ in GENRE if d in by_dir] + sorted(d for d in by_dir if d not in dict(GENRE))
    return order, by_dir


def shown(e) -> bool:
    """説明（///）のある宣言と、説明のある要素を含む型だけを載せる。"""
    if e.sig.count("(") != e.sig.count(")") or e.sig.startswith((",", ")")):
        return False  # 初期化子の波括弧などで切れた断片
    return bool(e.doc) or (e.kind == "class" and any(shown(m) for m in e.members))


def item(sig: str, doc: str, ind: str, label: str = "") -> str:
    sig = sig.translate(LIT_SHOW)
    s = f"{ind}- {label}`{sig}`"
    return s + (f"<br>{doc}" if doc else "")


def render_entries(es, ind=""):
    lines = []
    for e in es:
        if not shown(e):
            continue
        if e.kind == "class":
            lines.append(item(e.sig, e.doc, ind, f"**{e.name}**　"))
            lines.extend(render_entries(e.members, ind + "  "))
        else:
            label = {"alias": "別名　", "enum": "列挙　", "const": "変数　", "field": "メンバ　", "macro": "マクロ　"}.get(e.kind, "")
            sig = e.sig
            if sig.startswith("friend "):
                sig, label = sig[len("friend "):], "非メンバ　"
            lines.append(item(sig, e.doc, ind, label))
    return lines


HEAD_NOTE = [
    "- include は `cpp/include` をインクルードパスに入れた形（`-I cpp/include`）で書く。",
    "- 名前空間はすべて `amentorimaru`。その中の名前空間に入っているものは見出しの下に示す。",
    "- 宣言は `inline`・`constexpr`・`noexcept` を省いて載せる。n は要素数などの大きさ。",
]


def render_genre(d, items):
    out = [f"# {dict(GENRE).get(d, d)}（`{d}/`）\n", "[目次に戻る](README.md)\n"]
    out.extend(HEAD_NOTE)
    out.append("")
    for rel, title, entries in items:
        out.append(f"## {rel}\n")
        if title:
            out.append(f"{title}\n")
        out.append(f'```cpp\n#include "{rel}"\n```\n')
        groups = {}
        for ns, e in entries:
            groups.setdefault(ns, []).append(e)
        any_line = False
        for ns, es in groups.items():
            lines = render_entries(es)
            if not lines:
                continue
            if ns != "amentorimaru":
                out.append(f"名前空間 `{ns}`\n")
            out.extend(lines)
            out.append("")
            any_line = True
        if not any_line:
            out.append("（直接使う宣言なし。ほかのヘッダが内部で使う）\n")
    return "\n".join(out).rstrip() + "\n"


def render_index(order, by_dir):
    out = ["# API リファレンス\n"]
    out.append("`scripts/gen_reference.py` がヘッダから生成する（手で編集しない）。各宣言の説明は、ヘッダ内で宣言の直前にある `/// 説明。計算量` の行。\n")
    out.append("| 分野 | ヘッダ |")
    out.append("|---|---|")
    for d in order:
        hs = "、".join(f"[{Path(rel).stem}]({d}.md#{anchor(rel)})" for rel, _, _ in by_dir[d])
        out.append(f"| [{dict(GENRE).get(d, d)}]({d}.md) | {hs} |")
    return "\n".join(out) + "\n"


def anchor(rel: str) -> str:
    """GitHub の見出しアンカー（## data_structure/segtree.hpp → data_structuresegtreehpp）。"""
    return re.sub(r"[^\w\- ]", "", rel.lower()).replace(" ", "-")


def outputs():
    order, by_dir = collect()
    files = {"README.md": render_index(order, by_dir)}
    for d in order:
        files[f"{d}.md"] = render_genre(d, by_dir[d])
    return files, order, by_dir


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true", help="reference/ が生成結果と一致するか調べる")
    ap.add_argument("--missing", action="store_true", help="説明（///）の無い公開宣言を一覧する")
    ap.add_argument("--dump", metavar="HEADER", help="ヘッダの全公開宣言を「行番号 説明有無 宣言」で出す")
    a = ap.parse_args()
    if a.dump:
        def walk(e, ind):
            print(f"{e.line:5d} {'*' if e.doc else ' '} {ind}{e.sig}")
            for m in e.members:
                walk(m, ind + "  ")
        for _, e in parse(inc / a.dump):
            walk(e, "")
        return
    files, order, by_dir = outputs()
    if a.missing:
        def walk2(rel, e):
            if not e.doc and e.kind != "class":
                print(f"{rel}:{e.line}: {e.sig}")
            for m in e.members:
                walk2(rel, m)
        for d in order:
            for rel, _, entries in by_dir[d]:
                for _, e in entries:
                    walk2(rel, e)
        return
    if a.check:
        ok = out_dir.is_dir() and {p.name for p in out_dir.glob("*.md")} == set(files)
        ok = ok and all((out_dir / n).read_text() == t for n, t in files.items())
        if not ok:
            print("reference/ が古い。python3 scripts/gen_reference.py で再生成する", file=sys.stderr)
            sys.exit(1)
        return
    out_dir.mkdir(exist_ok=True)
    for p in out_dir.glob("*.md"):
        if p.name not in files:
            p.unlink()
    for n, t in files.items():
        (out_dir / n).write_text(t)
    print(f"wrote {len(files)} files to {out_dir.relative_to(root)}/")


if __name__ == "__main__":
    main()
