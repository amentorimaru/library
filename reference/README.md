# API リファレンス

`scripts/gen_reference.py` がヘッダから生成する（手で編集しない）。各宣言の説明は、ヘッダ内で宣言の直前にある `/// 説明。計算量` の行。

| 分野 | ヘッダ |
|---|---|
| [基盤](base.md) | [base](base.md#basebasehpp)、[debug](base.md#basedebughpp)、[types](base.md#basetypeshpp) |
| [入出力](io.md) | [fast_io](io.md#iofast_iohpp)、[io](io.md#ioiohpp) |
| [配列](array.md) | [array](array.md#arrayarrayhpp)、[prefix_sum](array.md#arrayprefix_sumhpp) |
| [ビット演算](bit.md) | [bitops](bit.md#bitbitopshpp)、[enumerate](bit.md#bitenumeratehpp) |
| [データ構造](data_structure.md) | [collections](data_structure.md#data_structurecollectionshpp)、[fenwick](data_structure.md#data_structurefenwickhpp)、[hash_table](data_structure.md#data_structurehash_tablehpp)、[multi](data_structure.md#data_structuremultihpp)、[queue](data_structure.md#data_structurequeuehpp)、[segtree](data_structure.md#data_structuresegtreehpp)、[segtree_extra](data_structure.md#data_structuresegtree_extrahpp)、[sequence](data_structure.md#data_structuresequencehpp)、[wavelet](data_structure.md#data_structurewavelethpp) |
| [数学](math.md) | [bigint](math.md#mathbiginthpp)、[combinatorics](math.md#mathcombinatoricshpp)、[convolution](math.md#mathconvolutionhpp)、[euclid](math.md#matheuclidhpp)、[euclid_bigint](math.md#matheuclid_biginthpp)、[fps](math.md#mathfpshpp)、[fraction](math.md#mathfractionhpp)、[game](math.md#mathgamehpp)、[gf2](math.md#mathgf2hpp)、[integer](math.md#mathintegerhpp)、[matrix](math.md#mathmatrixhpp)、[modint](math.md#mathmodinthpp)、[ntt](math.md#mathntthpp)、[ntt_avx2](math.md#mathntt_avx2hpp)、[ntt_primes](math.md#mathntt_primeshpp)、[numeric](math.md#mathnumerichpp)、[prime](math.md#mathprimehpp)、[set_function](math.md#mathset_functionhpp) |
| [グラフ](graph.md) | [connectivity](graph.md#graphconnectivityhpp)、[dsu](graph.md#graphdsuhpp)、[dsu_extra](graph.md#graphdsu_extrahpp)、[flow](graph.md#graphflowhpp)、[graph](graph.md#graphgraphhpp)、[graph_extra](graph.md#graphgraph_extrahpp)、[graph_search](graph.md#graphgraph_searchhpp)、[matching](graph.md#graphmatchinghpp)、[mst](graph.md#graphmsthpp)、[mst_extra](graph.md#graphmst_extrahpp)、[rollback_dsu](graph.md#graphrollback_dsuhpp)、[shortest_path](graph.md#graphshortest_pathhpp)、[shortest_path_extra](graph.md#graphshortest_path_extrahpp)、[weighted_dsu](graph.md#graphweighted_dsuhpp) |
| [木](tree.md) | [euler_tour_tree](tree.md#treeeuler_tour_treehpp)、[hld](tree.md#treehldhpp)、[link_cut_tree](tree.md#treelink_cut_treehpp)、[static_top_tree](tree.md#treestatic_top_treehpp)、[tree](tree.md#treetreehpp)、[tree_advanced](tree.md#treetree_advancedhpp)、[tree_extra](tree.md#treetree_extrahpp) |
| [グリッド](grid.md) | [grid](grid.md#gridgridhpp) |
| [DP](dp.md) | [dp](dp.md#dpdphpp)、[dp_extra](dp.md#dpdp_extrahpp)、[optimization](dp.md#dpoptimizationhpp) |
| [探索](search.md) | [binary_search](search.md#searchbinary_searchhpp)、[search](search.md#searchsearchhpp) |
| [文字列](string.md) | [aho_corasick](string.md#stringaho_corasickhpp)、[rolling_hash](string.md#stringrolling_hashhpp)、[string](string.md#stringstringhpp)、[string_algo](string.md#stringstring_algohpp)、[string_index](string.md#stringstring_indexhpp)、[suffix_array](string.md#stringsuffix_arrayhpp)、[trie](string.md#stringtriehpp) |
| [幾何](geometry.md) | [circle](geometry.md#geometrycirclehpp)、[geometry](geometry.md#geometrygeometryhpp) |
| [ヒューリスティック](heuristic.md) | [ahc](heuristic.md#heuristicahchpp)、[annealing](heuristic.md#heuristicannealinghpp)、[beam_tools](heuristic.md#heuristicbeam_toolshpp)、[beamsearch](heuristic.md#heuristicbeamsearchhpp)、[local_search](heuristic.md#heuristiclocal_searchhpp) |
| [乱数](random.md) | [random](random.md#randomrandomhpp)、[seed](random.md#randomseedhpp) |
| [その他](other.md) | [offline](other.md#otherofflinehpp)、[timer](other.md#othertimerhpp) |
| [テスト補助](testing.md) | [testing](testing.md#testingtestinghpp) |
