# Historical Benchmark Records

This archive preserves captured benchmark and profiling output from multiple builds and
experiments. Settings and metrics differ between entries, so compare runs only when their
recorded conditions match. Current project scope, measurement rules, and workflow are in
[AGENTS.md](AGENTS.md).

### Base, Compiler Options: Debug, 160MHz

```
ESP32 benchmark harness starting...

===== Benchmark results =====
CPU clock          : 160 MHz
Frame              : 320 samples (20 ms @ 16000 Hz)
Iterations         : 200 (after 10 warm-up)
Cycles/frame       : min 538583  avg 539016  max 539884
Time/frame (avg)   : 3368.9 us  (budget 20000 us)
Cycles per sample  : 1684.4
CPU load (1 core)  : 16.8 %
Real-time capable  : YES
```

### Base, Compiler Options: Debug, 240MHz

```
ESP32 benchmark harness starting...

===== Benchmark results =====
CPU clock          : 240 MHz
Frame              : 320 samples (20 ms @ 16000 Hz)
Iterations         : 200 (after 10 warm-up)
Cycles/frame       : min 538583  avg 538875  max 539890
Time/frame (avg)   : 2245.3 us  (budget 20000 us)
Cycles per sample  : 1684.0
CPU load (1 core)  : 11.2 %
Real-time capable  : YES
```

### Base, Compiler Options: Performance 240MHz

```
ESP32 benchmark harness starting...

===== Benchmark results =====
CPU clock          : 240 MHz
Frame              : 320 samples (20 ms @ 16000 Hz)
Iterations         : 200 (after 10 warm-up)
Cycles/frame       : min 359144  avg 359331  max 360406
Time/frame (avg)   : 1497.2 us  (budget 20000 us)
Cycles per sample  : 1122.9
CPU load (1 core)  : 7.5 %
Real-time capable  : YES
```

### Micro-Opus, Compiler Options: Performance 240MHz

```
Opus benchmark starting (libopus libopus 1.4-fixed)...
Generating test signal...
Encoding: pass -1 is an untimed warm-up, then 5 timed passes of 50 frames...

===== Opus encode benchmark =====
CPU clock           : 240 MHz
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, complexity 0, VBR on, VOIP/voice
Frames timed        : 250 (5 passes x 50 frames)
Cycles/frame        : min 1460186  avg 1851940  max 2087297 (worst = frame 20)
Time/frame          : avg 7716.4 us  max 8697.1 us  (budget 20000 us)
CPU load (1 core)   : avg 38.6 %  worst-case 43.5 %
Real-time (average) : YES
Real-time (worst)   : YES
Opus modes used     : SILK 250, hybrid 0, CELT 0 frames
Output              : 45.8 bytes/frame avg, effective 18304 bps
Output hash (FNV-1a): 0x317FC6D7   (must not change after optimizing)
Deterministic       : YES (all passes identical)
Encoder state size  : 15228 bytes (opus_encoder_get_size)
Heap used by create : 15364 bytes
Heap free / min     : 181272 / 181212 bytes
Task stack          : 16384 bytes allocated, 12940 bytes never used

Done. Press EN to run again.
```

### Micro-Opus v2, Compiler Options: Performance 240MHz

```
Opus benchmark v2 starting (libopus libopus unknown-fixed)...
Generating test signal...
Sweeping complexity levels; each runs 1 warm-up pass + 5 timed passes of 50 frames.
  complexity 0 ...

--- Per-frame detail, complexity 0 (cycles averaged over 5 passes) ---
frame, avg_cycles, avg_us, bytes, toc_config
0, 1781131, 7421.4, 38, 9
1, 2234314, 9309.6, 47, 9
2, 2321705, 9673.8, 43, 9
3, 2342407, 9760.0, 48, 9
4, 2317151, 9654.8, 41, 9
5, 2292630, 9552.6, 40, 9
6, 2323896, 9682.9, 43, 9
7, 2292591, 9552.5, 45, 9
8, 2308649, 9619.4, 49, 9
9, 2310160, 9625.7, 49, 9
10, 2324619, 9685.9, 52, 9
11, 1940626, 8085.9, 55, 9
12, 1869458, 7789.4, 52, 9
13, 1822447, 7593.5, 51, 9
14, 1848175, 7700.7, 56, 9
15, 1844536, 7685.6, 45, 9
16, 2255599, 9398.3, 56, 9
17, 2278850, 9495.2, 46, 9
18, 2318479, 9660.3, 51, 9
19, 2326743, 9694.8, 50, 9
20, 2362564, 9844.0, 51, 9
21, 2305451, 9606.0, 46, 9
22, 2346959, 9779.0, 57, 9
23, 2311149, 9629.8, 42, 9
24, 2319603, 9665.0, 49, 9
25, 1964721, 8186.3, 36, 9
26, 1715138, 7146.4, 32, 9
27, 1660290, 6917.9, 27, 9
28, 1838496, 7660.4, 40, 9
29, 1667387, 6947.4, 50, 9
30, 1668200, 6950.8, 47, 9
31, 1826658, 7611.1, 56, 9
32, 1865032, 7771.0, 53, 9
33, 2252073, 9383.6, 49, 9
34, 2315065, 9646.1, 53, 9
35, 2295454, 9564.4, 47, 9
36, 2328474, 9702.0, 50, 9
37, 2326866, 9695.3, 44, 9
38, 2314573, 9644.1, 48, 9
39, 2291598, 9548.3, 46, 9
40, 2333336, 9722.2, 43, 9
41, 2319075, 9662.8, 32, 9
42, 2321170, 9671.5, 43, 9
43, 1747446, 7281.0, 32, 9
44, 1666506, 6943.8, 43, 9
45, 1647488, 6864.5, 38, 9
46, 1626476, 6777.0, 44, 9
47, 1643188, 6846.6, 49, 9
48, 1852543, 7718.9, 42, 9
49, 1860660, 7752.8, 42, 9
  complexity 2 ...
  complexity 5 ...
  complexity 10 ...

===== Opus encode benchmark: complexity sweep =====
CPU clock           : 240 MHz
Compiler opt level  : -O2 (performance)
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, VBR on, VOIP/voice
Frames per level    : 250 timed (5 passes x 50 frames)
Real-time budget    : 20000 us per frame

cplx | min cycles |  avg cycles | max cycles | avg us | max us | load avg/worst % | RT | B/frame |  bps  | modes S/H/C | hash       | det
   0 |    1626475 |     2086956 |    2364289 |   8696 |   9851 |   43.5 / 49.3   | OK |    45.8 | 18304 | 250/0/0 | 0x317FC6D7 | yes
   2 |    2182330 |     2661713 |    2962903 |  11090 |  12345 |   55.5 / 61.7   | OK |    44.6 | 17856 | 250/0/0 | 0xE56B6272 | yes
   5 |    2976527 |     3548216 |    3843391 |  14784 |  16014 |   73.9 / 80.1   | OK |    39.8 | 15936 | 250/0/0 | 0x2550DE12 | yes
  10 |    5939168 |     6620667 |    6898777 |  27586 |  28745 |  137.9 / 143.7  | NO |    42.4 | 16960 | 250/0/0 | 0x8949A3CB | yes
(RT: OK = even the slowest frame fits the budget; avg = only the average fits; NO = too slow)

Baseline check (complexity 0): hash 0x317FC6D7 vs v1 baseline 0x317FC6D7 -> MATCH

Encoder state size  : 29236 bytes (opus_encoder_get_size)
Heap used by create : 29700 bytes
Heap free / min     : 187900 / 158092 bytes
Task stack          : 24576 bytes allocated, 20860 bytes never used
```

### Opus, Baseline

```
Opus benchmark v2 starting (libopus libopus 1.4-fixed)...
Generating test signal...
Sweeping complexity levels; each runs 1 warm-up pass + 5 timed passes of 50 frames.
  complexity 0 ...

--- Per-frame detail, complexity 0 (cycles averaged over 5 passes) ---
frame, avg_cycles, avg_us, bytes, toc_config
0, 1539204, 6413.4, 38, 9
1, 2010289, 8376.2, 47, 9
2, 2062246, 8592.7, 43, 9
3, 2062450, 8593.5, 48, 9
4, 2054272, 8559.5, 41, 9
5, 2022687, 8427.9, 40, 9
6, 2060301, 8584.6, 43, 9
7, 2027739, 8448.9, 45, 9
8, 2054076, 8558.7, 49, 9
9, 2040758, 8503.2, 49, 9
10, 2064954, 8604.0, 52, 9
11, 1712624, 7135.9, 55, 9
12, 1669647, 6956.9, 52, 9
13, 1625898, 6774.6, 51, 9
14, 1654871, 6895.3, 56, 9
15, 1640936, 6837.2, 45, 9
16, 2006885, 8362.0, 56, 9
17, 2025508, 8439.6, 46, 9
18, 2049378, 8539.1, 51, 9
19, 2055421, 8564.3, 50, 9
20, 2077613, 8656.7, 51, 9
21, 2039362, 8497.3, 46, 9
22, 2069843, 8624.3, 57, 9
23, 2040902, 8503.8, 42, 9
24, 2052740, 8553.1, 49, 9
25, 1731111, 7213.0, 36, 9
26, 1490145, 6208.9, 32, 9
27, 1465770, 6107.4, 27, 9
28, 1651197, 6880.0, 40, 9
29, 1470954, 6129.0, 50, 9
30, 1470737, 6128.1, 47, 9
31, 1646539, 6860.6, 56, 9
32, 1660351, 6918.1, 53, 9
33, 2004243, 8351.0, 49, 9
34, 2060147, 8583.9, 53, 9
35, 2026725, 8444.7, 47, 9
36, 2059895, 8582.9, 50, 9
37, 2044529, 8518.9, 44, 9
38, 2052672, 8552.8, 48, 9
39, 2024093, 8433.7, 46, 9
40, 2059673, 8582.0, 43, 9
41, 2036906, 8487.1, 32, 9
42, 2057747, 8573.9, 43, 9
43, 1500677, 6252.8, 32, 9
44, 1468689, 6119.5, 43, 9
45, 1466147, 6108.9, 38, 9
46, 1459479, 6081.2, 44, 9
47, 1461952, 6091.5, 49, 9
48, 1670781, 6961.6, 42, 9
49, 1657238, 6905.2, 42, 9
  complexity 2 ...
  complexity 5 ...
  complexity 10 ...

===== Opus encode benchmark: complexity sweep =====
CPU clock           : 240 MHz
Compiler opt level  : -O2 (performance)
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, VBR on, VOIP/voice
Frames per level    : 250 timed (5 passes x 50 frames)
Real-time budget    : 20000 us per frame

cplx | min cycles |  avg cycles | max cycles | avg us | max us | load avg/worst % | RT | B/frame |  bps  | modes S/H/C | hash       | det
   0 |    1459262 |     1848380 |    2079356 |   7702 |   8664 |   38.5 / 43.3   | OK |    45.8 | 18304 | 250/0/0 | 0x317FC6D7 | yes
   2 |    1881965 |     2332174 |    2597552 |   9717 |  10823 |   48.6 / 54.1   | OK |    44.6 | 17856 | 250/0/0 | 0xE56B6272 | yes
   5 |    2606922 |     3149866 |    3417314 |  13124 |  14239 |   65.6 / 71.2   | OK |    39.8 | 15936 | 250/0/0 | 0x2550DE12 | yes
  10 |    3609375 |     4163580 |    4421975 |  17348 |  18425 |   86.7 / 92.1   | OK |    42.4 | 16960 | 250/0/0 | 0x8949A3CB | yes
(RT: OK = even the slowest frame fits the budget; avg = only the average fits; NO = too slow)

Baseline check (complexity 0): hash 0x317FC6D7 vs v1 baseline 0x317FC6D7 -> MATCH

Encoder state size  : 15228 bytes (opus_encoder_get_size)
Heap used by create : 15364 bytes
Heap free / min     : 187852 / 172428 bytes
Task stack          : 24576 bytes allocated, 20940 bytes never used
```

### Opus, Baseline + Xtensa LX7

```
Opus benchmark v2 starting (libopus libopus unknown-fixed)...
Generating test signal...
Sweeping complexity levels; each runs 1 warm-up pass + 5 timed passes of 50 frames.
  complexity 0 ...

--- Per-frame detail, complexity 0 (cycles averaged over 5 passes) ---
frame, avg_cycles, avg_us, bytes, toc_config
0, 1596058, 6650.2, 38, 9
1, 2028655, 8452.7, 47, 9
2, 2091088, 8712.9, 43, 9
3, 2113398, 8805.8, 48, 9
4, 2076205, 8650.9, 41, 9
5, 2066082, 8608.7, 40, 9
6, 2089788, 8707.5, 43, 9
7, 2064756, 8603.2, 45, 9
8, 2071021, 8629.3, 49, 9
9, 2089664, 8706.9, 49, 9
10, 2093133, 8721.4, 52, 9
11, 1746081, 7275.3, 55, 9
12, 1687285, 7030.4, 52, 9
13, 1654174, 6892.4, 51, 9
14, 1671054, 6962.7, 56, 9
15, 1677380, 6989.1, 45, 9
16, 2042760, 8511.5, 56, 9
17, 2056412, 8568.4, 46, 9
18, 2083398, 8680.8, 51, 9
19, 2093658, 8723.6, 50, 9
20, 2118226, 8825.9, 51, 9
21, 2067970, 8616.5, 46, 9
22, 2106312, 8776.3, 57, 9
23, 2079646, 8665.2, 42, 9
24, 2083338, 8680.6, 49, 9
25, 1751843, 7299.3, 36, 9
26, 1519270, 6330.3, 32, 9
27, 1502841, 6261.8, 27, 9
28, 1691532, 7048.0, 40, 9
29, 1486943, 6195.6, 50, 9
30, 1496658, 6236.1, 47, 9
31, 1672173, 6967.4, 56, 9
32, 1681428, 7006.0, 53, 9
33, 2047342, 8530.6, 49, 9
34, 2081532, 8673.0, 53, 9
35, 2070172, 8625.7, 47, 9
36, 2086247, 8692.7, 50, 9
37, 2090324, 8709.7, 44, 9
38, 2069387, 8622.4, 48, 9
39, 2067918, 8616.3, 46, 9
40, 2096247, 8734.4, 43, 9
41, 2086596, 8694.2, 32, 9
42, 2078289, 8659.5, 43, 9
43, 1544335, 6434.7, 32, 9
44, 1495690, 6232.0, 43, 9
45, 1492786, 6219.9, 38, 9
46, 1481092, 6171.2, 44, 9
47, 1488112, 6200.5, 49, 9
48, 1695106, 7062.9, 42, 9
49, 1681644, 7006.9, 42, 9
  complexity 2 ...
  complexity 5 ...
  complexity 10 ...

===== Opus encode benchmark: complexity sweep =====
CPU clock           : 240 MHz
Compiler opt level  : -O2 (performance)
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, VBR on, VOIP/voice
Frames per level    : 250 timed (5 passes x 50 frames)
Real-time budget    : 20000 us per frame

cplx | min cycles |  avg cycles | max cycles | avg us | max us | load avg/worst % | RT | B/frame |  bps  | modes S/H/C | hash       | det
   0 |    1480515 |     1880061 |    2118621 |   7834 |   8828 |   39.2 / 44.1   | OK |    45.8 | 18304 | 250/0/0 | 0x317FC6D7 | yes
   2 |    1849143 |     2264442 |    2525775 |   9435 |  10524 |   47.2 / 52.6   | OK |    44.6 | 17856 | 250/0/0 | 0xE56B6272 | yes
   5 |    2610025 |     3081739 |    3347961 |  12841 |  13950 |   64.2 / 69.7   | OK |    39.8 | 15936 | 250/0/0 | 0x2550DE12 | yes
  10 |    5306782 |     5906535 |    6143496 |  24611 |  25598 |  123.1 / 128.0  | NO |    42.4 | 16960 | 250/0/0 | 0x8949A3CB | yes
(RT: OK = even the slowest frame fits the budget; avg = only the average fits; NO = too slow)

Baseline check (complexity 0): hash 0x317FC6D7 vs v1 baseline 0x317FC6D7 -> MATCH

Encoder state size  : 29236 bytes (opus_encoder_get_size)
Heap used by create : 29700 bytes
Heap free / min     : 187900 / 158092 bytes
Task stack          : 24576 bytes allocated, 20892 bytes never used

Done. Press EN to run again.
```

### Opus, Baseline + Xtensa LX7, -03 Compiler

Notes: Ended up worse with the -03, so removing.

```
Opus benchmark v2 starting (libopus libopus unknown-fixed)...
Generating test signal...
Sweeping complexity levels; each runs 1 warm-up pass + 5 timed passes of 50 frames.
  complexity 0 ...

--- Per-frame detail, complexity 0 (cycles averaged over 5 passes) ---
frame, avg_cycles, avg_us, bytes, toc_config
0, 1817732, 7573.9, 38, 9
1, 2246727, 9361.4, 47, 9
2, 2296469, 9568.6, 43, 9
3, 2294347, 9559.8, 48, 9
4, 2260571, 9419.0, 41, 9
5, 2223941, 9266.4, 40, 9
6, 2290167, 9542.4, 43, 9
7, 2229841, 9291.0, 45, 9
8, 2253748, 9390.6, 49, 9
9, 2269247, 9455.2, 49, 9
10, 2296663, 9569.4, 52, 9
11, 1922542, 8010.6, 55, 9
12, 1891141, 7879.8, 52, 9
13, 1846464, 7693.6, 51, 9
14, 1882464, 7843.6, 56, 9
15, 1895513, 7898.0, 45, 9
16, 2268928, 9453.9, 56, 9
17, 2231660, 9298.6, 46, 9
18, 2281658, 9506.9, 51, 9
19, 2286197, 9525.8, 50, 9
20, 2319790, 9665.8, 51, 9
21, 2241350, 9339.0, 46, 9
22, 2309254, 9621.9, 57, 9
23, 2269726, 9457.2, 42, 9
24, 2290472, 9543.6, 49, 9
25, 1953064, 8137.8, 36, 9
26, 1728955, 7204.0, 32, 9
27, 1710282, 7126.2, 27, 9
28, 1909692, 7957.0, 40, 9
29, 1678958, 6995.7, 50, 9
30, 1676720, 6986.3, 47, 9
31, 1873420, 7805.9, 56, 9
32, 1908988, 7954.1, 53, 9
33, 2263618, 9431.7, 49, 9
34, 2291040, 9546.0, 53, 9
35, 2238361, 9326.5, 47, 9
36, 2295219, 9563.4, 50, 9
37, 2276860, 9486.9, 44, 9
38, 2260150, 9417.3, 48, 9
39, 2227676, 9282.0, 46, 9
40, 2294186, 9559.1, 43, 9
41, 2267885, 9449.5, 32, 9
42, 2292017, 9550.1, 43, 9
43, 1715620, 7148.4, 32, 9
44, 1680828, 7003.5, 43, 9
45, 1691194, 7046.6, 38, 9
46, 1676396, 6985.0, 44, 9
47, 1692133, 7050.6, 49, 9
48, 1919092, 7996.2, 42, 9
49, 1918394, 7993.3, 42, 9
  complexity 2 ...
  complexity 5 ...
  complexity 10 ...

===== Opus encode benchmark: complexity sweep =====
CPU clock           : 240 MHz
Compiler opt level  : -O2 (performance)
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, VBR on, VOIP/voice
Frames per level    : 250 timed (5 passes x 50 frames)
Real-time budget    : 20000 us per frame

cplx | min cycles |  avg cycles | max cycles | avg us | max us | load avg/worst % | RT | B/frame |  bps  | modes S/H/C | hash       | det
   0 |    1675795 |     2077147 |    2320180 |   8655 |   9667 |   43.3 / 48.3   | OK |    45.8 | 18304 | 250/0/0 | 0x317FC6D7 | yes
   2 |    2158900 |     2570000 |    2823934 |  10708 |  11766 |   53.5 / 58.8   | OK |    44.6 | 17856 | 250/0/0 | 0xE56B6272 | yes
   5 |    2902676 |     3363666 |    3606814 |  14015 |  15028 |   70.1 / 75.1   | OK |    39.8 | 15936 | 250/0/0 | 0x2550DE12 | yes
  10 |    5841875 |     6495293 |    6739441 |  27064 |  28081 |  135.3 / 140.4  | NO |    42.4 | 16960 | 250/0/0 | 0x8949A3CB | yes
(RT: OK = even the slowest frame fits the budget; avg = only the average fits; NO = too slow)

Baseline check (complexity 0): hash 0x317FC6D7 vs v1 baseline 0x317FC6D7 -> MATCH

Encoder state size  : 29236 bytes (opus_encoder_get_size)
Heap used by create : 29700 bytes
Heap free / min     : 187900 / 158092 bytes
Task stack          : 24576 bytes allocated, 20892 bytes never used

Done. Press EN to run again.
```

### Opus, Baseline + Xtensa LX7 (SILK measurements)

```
Opus benchmark v2 starting (libopus libopus unknown-fixed)...
Generating test signal...
Sweeping complexity levels; each runs 1 warm-up pass + 5 timed passes of 50 frames.
  complexity 0 ...

--- Per-frame detail, complexity 0 (cycles averaged over 5 passes) ---
frame, avg_cycles, avg_us, bytes, toc_config
0, 1613757, 6724.0, 38, 9
1, 2029732, 8457.2, 47, 9
2, 2077193, 8655.0, 43, 9
3, 2098822, 8745.1, 48, 9
4, 2063469, 8597.8, 41, 9
5, 2049653, 8540.2, 40, 9
6, 2080267, 8667.8, 43, 9
7, 2052700, 8552.9, 45, 9
8, 2068310, 8618.0, 49, 9
9, 2070195, 8625.8, 49, 9
10, 2089378, 8705.7, 52, 9
11, 1763395, 7347.5, 55, 9
12, 1708305, 7117.9, 52, 9
13, 1663434, 6931.0, 51, 9
14, 1685430, 7022.6, 56, 9
15, 1687692, 7032.0, 45, 9
16, 2041394, 8505.8, 56, 9
17, 2034883, 8478.7, 46, 9
18, 2073638, 8640.2, 51, 9
19, 2081147, 8671.4, 50, 9
20, 2111153, 8796.5, 51, 9
21, 2060098, 8583.7, 46, 9
22, 2093386, 8722.4, 57, 9
23, 2059304, 8580.4, 42, 9
24, 2077171, 8654.9, 49, 9
25, 1774298, 7392.9, 36, 9
26, 1540852, 6420.2, 32, 9
27, 1519683, 6332.0, 27, 9
28, 1706974, 7112.4, 40, 9
29, 1510474, 6293.6, 50, 9
30, 1500737, 6253.1, 47, 9
31, 1680796, 7003.3, 56, 9
32, 1699429, 7081.0, 53, 9
33, 2042325, 8509.7, 49, 9
34, 2076368, 8651.5, 53, 9
35, 2050732, 8544.7, 47, 9
36, 2083652, 8681.9, 50, 9
37, 2079412, 8664.2, 44, 9
38, 2064233, 8601.0, 48, 9
39, 2053065, 8554.4, 46, 9
40, 2097429, 8739.3, 43, 9
41, 2079865, 8666.1, 32, 9
42, 2071788, 8632.5, 43, 9
43, 1562149, 6509.0, 32, 9
44, 1518280, 6326.2, 43, 9
45, 1495324, 6230.5, 38, 9
46, 1493348, 6222.3, 44, 9
47, 1487158, 6196.5, 49, 9
48, 1712580, 7135.8, 42, 9
49, 1711875, 7132.8, 42, 9
  complexity 2 ...
  complexity 5 ...
  complexity 10 ...

--- SILK stage profile, complexity 10 (250 timed frames) ---
stage, total_cycles, avg_cycles/call, calls
pitch analysis, 113130384, 452521, 250
noise-shape analysis, 199420198, 797680, 250
predictor search, 259269307, 1037077, 250
gain processing, 9676107, 38704, 250
NSQ retries, 339247606, 1356990, 250
entropy encoding, 32577888, 130311, 250
LBRR total, 585930, 2343, 250
(LBRR total includes its own quantization and entropy work; it overlaps those counters.)

===== Opus encode benchmark: complexity sweep =====
CPU clock           : 240 MHz
Compiler opt level  : -O2 (performance)
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, VBR on, VOIP/voice
Frames per level    : 250 timed (5 passes x 50 frames)
Real-time budget    : 20000 us per frame

cplx | min cycles |  avg cycles | max cycles | avg us | max us | load avg/worst % | RT | B/frame |  bps  | modes S/H/C | hash       | det
   0 |    1487149 |     1880935 |    2112286 |   7837 |   8801 |   39.2 / 44.0   | OK |    45.8 | 18304 | 250/0/0 | 0x317FC6D7 | yes
   2 |    1886221 |     2313626 |    2580217 |   9640 |  10751 |   48.2 / 53.8   | OK |    44.6 | 17856 | 250/0/0 | 0xE56B6272 | yes
   5 |    2632436 |     3124665 |    3384058 |  13019 |  14100 |   65.1 / 70.5   | OK |    39.8 | 15936 | 250/0/0 | 0x2550DE12 | yes
  10 |    5347697 |     5943069 |    6179410 |  24763 |  25748 |  123.8 / 128.7  | NO |    42.4 | 16960 | 250/0/0 | 0x8949A3CB | yes
(RT: OK = even the slowest frame fits the budget; avg = only the average fits; NO = too slow)

Baseline check (complexity 0): hash 0x317FC6D7 vs v1 baseline 0x317FC6D7 -> MATCH

Encoder state size  : 29236 bytes (opus_encoder_get_size)
Heap used by create : 29700 bytes
Heap free / min     : 187716 / 157908 bytes
Task stack          : 24576 bytes allocated, 20884 bytes never used

Done. Press EN to run again.
```

# Opus Latest

```
Opus benchmark v2 starting (libopus libopus unknown-fixed)...
Generating test signal...
Sweeping complexity levels; each runs 1 warm-up pass + 5 timed passes of 50 frames.
  complexity 0 ...

--- Per-frame detail, complexity 0 (cycles averaged over 5 passes) ---
frame, avg_cycles, avg_us, bytes, toc_config
0, 1625125, 6771.4, 38, 9
1, 2081455, 8672.7, 47, 9
2, 2142165, 8925.7, 43, 9
3, 2164641, 9019.3, 48, 9
4, 2123073, 8846.1, 41, 9
5, 2106175, 8775.7, 40, 9
6, 2133140, 8888.1, 43, 9
7, 2115264, 8813.6, 45, 9
8, 2115303, 8813.8, 49, 9
9, 2123735, 8848.9, 49, 9
10, 2156846, 8986.9, 52, 9
11, 1797980, 7491.6, 55, 9
12, 1726709, 7194.6, 52, 9
13, 1696081, 7067.0, 51, 9
14, 1707631, 7115.1, 56, 9
15, 1712583, 7135.8, 45, 9
16, 2079657, 8665.2, 56, 9
17, 2108622, 8785.9, 46, 9
18, 2118369, 8826.5, 51, 9
19, 2153201, 8971.7, 50, 9
20, 2173923, 9058.0, 51, 9
21, 2130323, 8876.3, 46, 9
22, 2142109, 8925.5, 57, 9
23, 2130622, 8877.6, 42, 9
24, 2130723, 8878.0, 49, 9
25, 1813575, 7556.6, 36, 9
26, 1528467, 6368.6, 32, 9
27, 1504124, 6267.2, 27, 9
28, 1716041, 7150.2, 40, 9
29, 1500032, 6250.1, 50, 9
30, 1526879, 6362.0, 47, 9
31, 1712944, 7137.3, 56, 9
32, 1715733, 7148.9, 53, 9
33, 2088803, 8703.3, 49, 9
34, 2136888, 8903.7, 53, 9
35, 2111239, 8796.8, 47, 9
36, 2128881, 8870.3, 50, 9
37, 2141298, 8922.1, 44, 9
38, 2122901, 8845.4, 48, 9
39, 2103094, 8762.9, 46, 9
40, 2149618, 8956.7, 43, 9
41, 2135345, 8897.3, 32, 9
42, 2130080, 8875.3, 43, 9
43, 1568060, 6533.6, 32, 9
44, 1510025, 6291.8, 43, 9
45, 1505346, 6272.3, 38, 9
46, 1498388, 6243.3, 44, 9
47, 1500627, 6252.6, 49, 9
48, 1730721, 7211.3, 42, 9
49, 1716144, 7150.6, 42, 9
  complexity 2 ...
  complexity 5 ...
  complexity 10 ...

--- SILK stage profile, complexity 10 (250 timed frames) ---
stage, total_cycles, avg_cycles/call, calls
pitch analysis, 113203731, 452814, 250
noise-shape analysis, 201054467, 804217, 250
predictor search, 258645568, 1034582, 250
gain processing, 9756654, 39026, 250
NSQ quantizer, 336981386, 1347925, 250
entropy encoding, 32525646, 130102, 250
LBRR total, 726000, 2904, 250
predictor: LTP, 27288402, 188195, 145
predictor: LPC, 127600284, 510401, 250
predictor: NLSF quantization, 82081847, 328327, 250
predictor: residual energy, 14926705, 59706, 250
SILK frame total, 965300392, 3861201, 250
SILK API call total, 1022132620, 4088530, 250
Opus tonality analysis, 324536496, 1298145, 250
Opus frame processing, 1062567716, 4250270, 250
tonality: feature analysis, 315581101, 1262324, 250
tonality: result aggregation, 6841564, 27366, 250
tonality: FFT, 89360391, 357441, 250
tonality: phase/atan2 loop, 54690476, 218761, 250
tonality: neural model, 66564842, 266259, 250
tonality: input preparation, 34296233, 137184, 250
tonality: post-phase features, 67179317, 268717, 250
tonality: band statistics, 32476178, 129904, 250
tonality: leakage, 4902675, 19610, 250
tonality: spectral variability, 6240250, 24961, 250
tonality: bandwidth, 7177232, 28708, 250
tonality: DCT/features, 16036282, 64145, 250
(Parent and child totals overlap: predictor, SILK frame, SILK API, and Opus frame totals are inclusive. LBRR overlaps its own quantization and entropy work.)

===== Opus encode benchmark: complexity sweep =====
CPU clock           : 240 MHz
Compiler opt level  : -O2 (performance)
Format              : 16000 Hz mono, 20 ms frames (320 samples)
Settings            : target 20000 bps, VBR on, VOIP/voice
Frames per level    : 250 timed (5 passes x 50 frames)
Real-time budget    : 20000 us per frame

cplx | min cycles |  avg cycles | max cycles | avg us | max us | load avg/worst % | RT | B/frame |  bps  | modes S/H/C | hash       | det
   0 |    1498388 |     1919814 |    2174510 |   7999 |   9060 |   40.0 / 45.3   | OK |    45.8 | 18304 | 250/0/0 | 0x317FC6D7 | yes
   2 |    1906188 |     2328465 |    2583855 |   9702 |  10766 |   48.5 / 53.8   | OK |    44.6 | 17856 | 250/0/0 | 0xE56B6272 | yes
   5 |    2665873 |     3146941 |    3394563 |  13112 |  14144 |   65.6 / 70.7   | OK |    39.8 | 15936 | 250/0/0 | 0x2550DE12 | yes
  10 |    5174155 |     5672104 |    5900994 |  23634 |  24587 |  118.2 / 122.9  | NO |    42.4 | 16960 | 250/0/0 | 0x8949A3CB | yes
(RT: OK = even the slowest frame fits the budget; avg = only the average fits; NO = too slow)

Baseline check (complexity 0): hash 0x317FC6D7 vs v1 baseline 0x317FC6D7 -> MATCH

Encoder state size  : 29236 bytes (opus_encoder_get_size)
Heap used by create : 29700 bytes
Heap free / min     : 187236 / 157428 bytes
Task stack          : 24576 bytes allocated, 20852 bytes never used

Done. Press EN to run again.
```
Running Dual-Core Producer-Consumer Handoff (Complexity 0)...
Handoff C0 (PRO) staging avg: 434 cycles (1.8 us)
Handoff C1 (APP) encode avg : 2057966 cycles (8574.9 us), max: 2318839 cycles (9661.8 us)
Handoff hash check          : 0x317FC6D7 -> MATCH, deterministic
(Core 0 only stages PCM; core 1 runs the whole encode. This measures handoff overhead, not a split of Opus stages.)

## 2026-11-11: file-input groundwork and parallel-memory check

Captured with ESP-IDF 6.1, `-O2`, 240 MHz, 16 kHz mono, 20 ms frames, 20 kbps VBR, and
complexities 0, 2, 5, and 10. The complexity-0 output remained deterministic and matched
the `0x317FC6D7` baseline hash.

| Complexity | Core 1 average | Core 1 maximum | Real-time result |
|---:|---:|---:|:---|
| 0 | 2,012,984 cycles (8.39 ms) | 2,291,481 cycles (9.55 ms) | Pass |
| 2 | 2,494,091 cycles (10.39 ms) | 2,771,802 cycles (11.55 ms) | Pass |
| 5 | 3,276,007 cycles (13.65 ms) | 3,539,619 cycles (14.75 ms) | Pass |
| 10 | 5,831,501 cycles (24.30 ms) | 6,073,188 cycles (25.31 ms) | Fail |

The simultaneous two-encoder sweep failed before encoding. Both workers reported Opus
allocation failure (`-7`) at complexities 0, 5, and 10; at complexity 2, a worker task also
failed to allocate. The ordinary single-core run retained one 61,444-byte pseudostack after
encoder destruction. Running the Core 0 baseline allocated a second per-core pseudostack,
leaving too little headroom for two encoder states and two 24 KiB worker stacks. The test
was removed from the active run path; do not interpret its output as dual-core throughput.

The producer-consumer handoff completed successfully on the synthetic input. Core 0 staging
averaged 434 cycles (1.8 us); Core 1 encoding averaged 2,009,924 cycles (8.37 ms), with a
2,254,199-cycle (9.39 ms) maximum. Measured end-to-end handoff time was 8,499 us per frame.
The packet hash was `0x317FC6D7` and remained deterministic. This handoff still uses the
in-memory synthetic PCM; it is not the planned PC-to-device file stream.

## 2026-11-11: repeated baseline protocol and IRAM placement of the SILK encode path

Conditions for both runs below: ESP-IDF 6.1, ESP32-D0WD-V3 rev 3.1, 240 MHz, `-O2`,
fixed-point Opus, 16 kHz mono, 20 ms frames, VOIP/voice, 20 kbps VBR, deterministic synthetic
input, Opus stage-profile hooks compiled in. One complexity-0 run is a fresh encoder, one
untimed warm-up pass, and 5 timed passes of 50 frames. The baseline repeats that run 10 times
per boot (`run_baseline_repeats()` in `main/opus_benchmark_main.c`).

The only intentional difference between the two runs is code placement. For the second run,
`components/opus/linker.lf` maps the SILK fixed-point encode-path objects to IRAM with the
`noflash_text` scheme (`LDFRAGMENTS "linker.lf"` in `components/opus/CMakeLists.txt`). Objects
mapped: find_pitch_lags_FIX, pitch_analysis_core_FIX, noise_shape_analysis_FIX,
find_pred_coefs_FIX, find_LPC_FIX, burg_modified_FIX, find_LTP_FIX, LTP_analysis_filter_FIX,
LTP_scale_ctrl_FIX, corrMatrix_FIX, residual_energy_FIX, residual_energy16_FIX,
regularize_correlations_FIX, vector_ops_FIX, autocorr_FIX, schur_FIX, schur64_FIX, k2a_FIX,
k2a_Q16_FIX, apply_sine_window_FIX, process_gains_FIX, NSQ, NLSF_encode, NLSF_VQ,
NLSF_VQ_weights_laroia, NLSF2A, A2NLSF, NLSF_stabilize, VQ_WMat_EC, LPC_analysis_filter,
LPC_inv_pred_gain, bwexpander, bwexpander_32, encode_indices, encode_pulses, code_signs.

### Complexity-0 baseline, 10 repeated runs

| | Flash-resident (before) | SILK encode path in IRAM (after) |
|---|---:|---:|
| Median of run averages | 2,032,014 cycles (8,466.7 us) | 1,046,666 cycles (4,361.1 us) |
| Run-average range | 2,032,006 to 2,032,312 (0.02 %) | 1,046,656 to 1,046,677 (0.00 %) |
| Standard deviation | 95 cycles | 11 cycles |
| Fastest / slowest frame | 1,577,095 / 2,302,846 cycles | 822,897 / 1,208,071 cycles |
| Slowest frame time | 9,595 us | 5,034 us |
| Output hash | 0x317FC6D7, all runs match | 0x317FC6D7, all runs match |
| Free IRAM heap at boot | 87 KiB | 59 KiB |
| Flash-mapped code segment | 211,400 bytes | 182,156 bytes |
| Free DRAM after encoder destroy | 184,780 bytes | 184,780 bytes |

Change in the median: -48.5 % (1.94x faster). About 29 KB of code moved (IRAM heap region shrank by
29,024 bytes; the flash code segment shrank by 29,244 bytes). Within a boot the runs alternate
between two nearly identical values, so the within-boot spread is effectively zero.

### SILK stage profile, complexity 0 (cycles per frame, 250 timed frames)

| Stage | Before | After | Change |
|---|---:|---:|---:|
| Pitch analysis | 360,322 | 181,643 | -49.6 % |
| Noise-shape analysis | 207,003 | 82,609 | -60.1 % |
| Predictor search (total) | 615,162 | 321,274 | -47.8 % |
| NSQ quantizer | 264,656 | 194,002 | -26.7 % |
| Entropy encoding | 108,810 | 50,582 | -53.5 % |
| Gain processing | 24,569 | 8,352 | -66.0 % |
| predictor: LPC (per call) | 203,362 | 112,888 | -44.5 % |
| predictor: NLSF quantization (per call) | 225,861 | 91,473 | -59.5 % |
| predictor: LTP (per call, 145 of 250 frames) | 171,288 | 110,202 | -35.7 % |
| predictor: residual energy (per call) | 69,204 | 50,154 | -27.5 % |
| SILK frame total | 1,625,415 | 880,498 | -45.8 % |
| SILK API call total | 1,778,955 | 944,955 | -46.9 % |
| Opus frame processing | 1,933,829 | 1,020,345 | -47.2 % |

Share of the 1,044,908-cycle average encode after the change: predictor search 30.7 %, NSQ
18.6 %, pitch analysis 17.4 %, noise-shape analysis 7.9 %, entropy encoding 4.8 %. Time outside
the listed stages also fell: SILK API total minus SILK frame total went from 153,540 to 64,457
cycles per frame, and the encode average minus Opus frame processing went from 96,833 to
24,563. The contents of those remainders are not identified in the log.

### Complexity sweep, average cycles per frame

| Complexity | Before | After | Change | Hash |
|---:|---:|---:|---:|:---|
| 0 | 2,030,662 | 1,044,908 | -48.5 % | 0x317FC6D7 (unchanged) |
| 2 | 2,498,992 | 1,626,827 | -34.9 % | 0xE56B6272 (unchanged) |
| 5 | 3,260,991 | 2,411,650 | -26.0 % | 0x2550DE12 (unchanged) |
| 10 | 5,821,873 | 4,981,622 | -14.4 % | 0x8949A3CB (unchanged) |

Complexity 10 still misses real time on average (103.8 % average, 107.0 % worst-case load).

### Producer-consumer handoff, complexity 0

| | Before | After |
|---|---:|---:|
| Core 1 encode average | 2,028,915 cycles (8,453.8 us) | 1,056,171 cycles (4,400.7 us) |
| Core 1 encode maximum | 2,292,422 cycles (9,551.8 us) | 1,187,924 cycles (4,949.7 us) |
| Pipeline wall time per frame | 8,587 us | 4,596 us |
| Core 0 staging average | 434 cycles | 434 cycles |
| Hash | 0x317FC6D7, deterministic | 0x317FC6D7, deterministic |

### Interpretation and caveats

- The bitstream is unchanged at all four complexities, so the placement change did not alter
  codec output.
- The most likely explanation is that roughly half of the flash-resident cycles were
  instruction-fetch stalls in the flash cache. This is indirect evidence: no cache-miss counters
  were measured. The gain shrinking as complexity rises (code not moved, such as the tonality
  analysis, still runs from flash) is consistent with that explanation.
- NSQ improved least (-26.7 %). Its loops probably already stayed cache-resident, so its remaining
  cycles are likely closer to real compute. This is an inference, not a measurement.
- Entries earlier in this file were measured with the encode path running from flash and were
  taken from different builds, with other source and instrumentation differences. Do not compare
  them against the post-placement baseline. In particular, the `-O3` and `OPUS_XTENSA_LX7`
  comparisons were made while cache behavior was part of the result and should be repeated on the
  IRAM build before being relied on.
- Cost of the change: about 29 KB of IRAM (free IRAM heap went from 87 KiB to 59 KiB).

## 2026-11-19: USB streaming mode on real audio, link reliability, and real-input cycle statistics

Conditions for all runs below: ESP-IDF 6.1, ESP32-D0WD-V3 rev 3.1, 240 MHz, `-O2`, fixed-point
Opus, 16 kHz mono, 20 ms frames, VOIP/voice, 20 kbps VBR, complexity 0, Opus stage-profile hooks
compiled in, SILK encode path in IRAM (`components/opus/linker.lf` as in the 2026-11-11 entry; it
was not edited, but `idf.py size` and free IRAM were not recorded for the stream builds). Firmware
built with `idf.py -DAPP_MODE=stream`. Input is an MP3 decoded and resampled to 16 kHz mono by
`miniaudio` on the PC (`tools/stream_mp3.py`), sent over the CP2102 UART bridge with a credit
window of 8 frames. Encode cycles are counted on core 1 around `opus_encode()` only, so the link
speed does not enter them. The PC checks frame count, byte count, and an FNV-1a hash of all
packets against the board's own values; every run recorded as a pass matched on all three.

### Firmware builds

| Build | Changes relative to the previous build |
|---|---|
| A (original) | First working stream firmware and script. RX ring 4,096 bytes; script times out after 5 s. |
| B (diagnostics) | UART RX ring 8,192 bytes. A CRC failure reports the expected PCM sequence number. A frame cut short for over 100 ms during a session now sends an error instead of staying silent. Script timeout 12 s; errors and timeouts print frames sent, packets received, and whether END was sent. |
| C (END resend) | B plus: the PC resends END after 1 s of silence once all packets are in (at most 4 times); the board stays at the high baud rate for 6 s after DONE and answers a repeated END with DONE; the PC sends a BYE frame (type 0x04) after DONE so the board returns to 115200 at once. |

### Inputs and first streamed runs (921600 baud, Build A)

| Input | Frames / audio | Wall time | Speed | Output bytes | Average bitrate | Output hash |
|---|---|---:|---:|---:|---:|:---|
| `5-sec.mp3` | 257 / 5.1 s | 2.74 s | 1.88x | 10,091 | 15,706 bps | 0x6926A3A0 |
| `steve-lacy-oh-yeah.mp3` (song) | 8,487 / 169.7 s | 88.76 s | 1.91x | 404,990 | 19,088 bps | 0x747CE95C |
| `english-together-3-min.mp3` (conversation) | 9,264 / 185.3 s | see below | see below | 384,499 | 16,602 bps | 0xD18954DF |

| Input | Min cycles | Average cycles | Max cycles | Average time | Max time (share of 20 ms) |
|---|---:|---:|---:|---:|---:|
| `5-sec.mp3` | 835,560 | 1,016,967 | 1,249,578 | 4,237 us | 5,207 us (26.0 %) |
| `steve-lacy-oh-yeah.mp3` | 836,460 | 1,099,033 | 1,345,941 | 4,579 us | 5,608 us (28.0 %) |
| Synthetic baseline (2026-11-11) | 822,897 | 1,046,666 | 1,208,071 | 4,361 us | 5,034 us (25.2 %) |

### Conversation file: all recorded passes

Same input, same hash (0xD18954DF) and byte count (384,499) in every pass, across both baud rates
and all three builds.

| # | Build | Baud | Wall time | Speed | Min cycles | Avg cycles | Max cycles |
|---:|:---:|---:|---:|---:|---:|---:|---:|
| 1 | A | 460800 | 144.80 s | 1.28x | 834,456 | 1,082,973 | 1,361,988 |
| 2 | A | 460800 | 144.51 s | 1.28x | 834,504 | 1,082,988 | 1,360,854 |
| 3 | A | 460800 | 143.92 s | 1.29x | 826,887 | 1,082,965 | 1,362,819 |
| 4 | B | 921600 | 96.54 s | 1.92x | 832,567 | 1,080,058 | 1,360,224 |
| 5 | B | 921600 | 97.01 s | 1.91x | 827,870 | 1,079,191 | 1,356,436 |
| 6 | C | 921600 | 96.77 s | 1.91x | 820,180 | 1,067,875 | 1,353,173 |
| 7 | C | 921600 | 97.11 s | 1.91x | 820,210 | 1,068,863 | 1,343,776 |
| 8 | C | 921600 | 97.01 s | 1.91x | 822,994 | 1,068,048 | 1,343,788 |
| 9 | C | 460800 | 144.70 s | 1.28x | 822,976 | 1,066,973 | 1,342,766 |
| 10 | C | 460800 | 144.24 s | 1.28x | 822,976 | 1,068,013 | 1,343,761 |

Across the ten passes: average 1,066,973 to 1,082,988 cycles (about 4,446 to 4,512 us), fastest
frame 820,180 to 834,504, slowest frame 1,342,766 to 1,362,819 cycles (5,595 to 5,678 us, up to
28.4 % of the 20 ms budget). Only passes are listed; the five failed runs below produced no
statistics that were recorded.

### Conversation file: failed runs (all at 921600 baud)

| # | Build | Result |
|---:|:---:|:---|
| F1 | A | `Board error: bad frame (CRC) (code 1, detail 0)`; last progress line printed 7,100 of 9,264 |
| F2 | A | Timed out waiting for the board, 9,263 of 9,264 packets received |
| F3 | A | Timed out waiting for the board, 9,264 of 9,264 packets received (DONE missing) |
| F4 | B | Timed out after 12 s: 9,264 of 9,264 packets received, 9,264 PCM sent, END sent, no error from the board |
| F5 | C | `Out-of-order packet: got seq 7148, expected 7147`; last progress line printed 7,100 |

Tally for the conversation file: 921600 baud, Build A 0 of 3 passed, Build B 2 of 3, Build C 3 of
4; 460800 baud, 5 of 5 passed (Build A 3, Build C 2). The song and the 5-second clip passed their
single recorded runs at 921600 on Build A. No run in the table above printed an `END resends`
line, so the END-resend path was not exercised by any recorded pass. Only the runs shown to me are
recorded here; the default baud rate in `tools/stream_mp3.py` was then changed to 460800.

### Interpretation and caveats

- The encoder output is bit-identical across link speeds and firmware builds, and every pass
  verified end to end. The failures were all caught by the protocol (CRC, sequence check, or
  timeout); none produced a silently wrong file.
- The cause of the 921600 failures is not identified. The first failure was reported by the
  board (PC to board direction). F5 is consistent with a lost or corrupted PACKET on the way
  back, because the board reported no error; this is an inference, since the PC parser drops a
  bad-CRC frame without saying so. F3 and F4 both lost only DONE. No UART error counters were
  measured, so the CP2102, the cable, the host USB stack, and UART interrupt latency on the
  ESP32 are all still possible. The two mid-stream failures (F1, F5) both fell in frames 7,100 to
  7,199; whether that is chance or something in the audio was not checked.
- At 460800 baud 5 of 5 passes on the file that failed at 921600, so it is the default for now.
  Five passes is a small sample if the 921600 failure rate is about one in three.
- Throughput is set by the link, not the encoder, at 460800: a 649-byte PCM frame takes about
  14.1 ms on the wire and the measured time is about 15.6 ms per frame. At 921600 the wire time
  is 7.0 ms and the measured time is about 10.4 ms per frame, with about 4.5 ms of that being
  encode, so raw wire time does not explain the figure alone. The remainder was not isolated.
- Average cycles shifted between builds while the input, hash, and encoder code stayed the same:
  about 1,082,975 (Build A), 1,079,600 (B), 1,068,000 (C), a 1.4 % drop from A to C. Within
  Build C the two baud rates agree to 0.1 %, so the shift follows the build, not the link. Builds
  differ in core 0 code and buffer sizes, so code and data layout is the likely cause, but it was
  not isolated. Treat this as an accidental layout-sensitivity data point for the measurement
  rules: differences of about 1 to 2 % between builds are not evidence of an optimization.
- Against the synthetic baseline average of 1,046,666, the 5 s clip is 2.8 % lower, the
  conversation 1.9 to 3.5 % higher, and the song 5.0 % higher. On the two long inputs the slowest
  frame is 11 to 13 % above the synthetic worst case (1,208,071), so the synthetic signal
  understated peak cost (the 5 s clip's slowest frame is only 3.4 % above). The fastest real
  frames (820,180 to 836,460) are close to the synthetic fastest frame (822,897), which suggests a
  per-frame floor that does not depend much on the input. That last point is an inference from
  three inputs.
- The song is not speech and the encoder is forced to the voice signal type, so only the
  conversation is close to the intended use.
- Projection to verify, not a result: the conversation's slowest frame, 1,362,819 cycles, would
  take about 17.0 ms (85 % of the budget) at 80 MHz and about 8.5 ms (43 %) at 160 MHz if cycles
  per frame stay constant. This replaces the earlier 80 MHz projection of 15.1 ms, which used the
  synthetic worst case. Cycle counts may change with clock speed.
### Not yet recorded

- Heap free size and stack high-water marks for the three stream tasks.
- Sequence-number wraparound (65,536 frames, about 21.8 minutes); the longest run is 9,264
  frames.
- Whether a task watchdog message appeared during the long runs. Each session occupies the console
  UART, so a message would not be visible to the script; no abort occurred.
- Listening results: the user reported that the 5 s output plays; no quality notes were
  recorded for the conversation or song output.
- `idf.py size` output, free IRAM, and the per-frame CSV contents for the stream builds.

## 2026-12-06: Compiler-flags build with cache-compensated timing

Conditions shown in the run: ESP32, 240 MHz, `-O2`, fixed-point Opus, 16 kHz mono,
20 ms frames, VOIP/voice, 20 kbps VBR, synthetic speech-like regression input, SILK
encode path in IRAM, and Opus stage-profile hooks compiled in. The firmware reported
`libopus unknown-fixed`; the run capture did not include the boot/build timestamp or
`idf.py size` output. This is the compiler-flags build with Espressif's Cache Compensated
Timer instrumentation. The Opus component has `-freorder-blocks` and `-fsched-pressure`
as introduced in `8b47dd5`.

The timer completed all timed encodes with zero reported failures. Its cache-adjusted
elapsed time is an estimate that accounts for instruction and data cache-miss stall time;
it is not a count of cache hits or misses. For the repeated complexity-0 runs, the raw
average was 4,407.5 us/frame and the cache-adjusted average was 3,018.81 us/frame, a
reported compensation of about 1,388.7 us/frame (31.5% of raw time). This estimate
includes timer boundary overhead and should be treated as a cache-stall estimate, not an
exact cache counter.

### Complexity-0 repeated baseline

| Metric | Result |
|---|---:|
| Timed frames per run | 250 (5 passes x 50 frames) |
| Median of 10 run-average cycle counts | 1,057,803 cycles/frame |
| Run-average range | 1,057,803–1,057,812 cycles/frame |
| Mean ± standard deviation | 1,057,804 ± 3 cycles/frame |
| Fastest / slowest frame across runs | 847,607 / 1,204,837 cycles |
| Raw average / cache-adjusted average | 4,407.5 / 3,018.81 us/frame |
| Estimated cache-stall compensation | 1,388.7 us/frame; 31.5% of raw time |
| Cache timer failures | 0 |
| Output hash | `0x317FC6D7` on every run; matches reference |

The repeated-run median is about 1.1% above the recorded IRAM baseline median of
1,046,666 cycles/frame, within the documented 1–2% build-layout sensitivity. The worst
frame was 1,204,837 cycles, close to the recorded baseline worst frame of 1,208,071.
Because compiler flags, timer instrumentation, and build layout differ from the earlier
baseline, this result does not establish a compiler-flags speedup or slowdown. The
unchanged hash confirms bit-identical output for the synthetic regression input.

### Complexity sweep

| Complexity | Min cycles/frame | Average cycles/frame | Max cycles/frame | Hash | Deterministic | Cache-adjusted total / frames |
|---:|---:|---:|---:|:---|:---:|---:|
| 0 | 850,481 | 1,060,169 | 1,205,791 | `0x317FC6D7` | yes | 755,714 us / 250 |
| 2 | 1,357,247 | 1,564,764 | 1,729,717 | `0xE56B6272` | yes | 1,141,780 us / 250 |
| 5 | 2,042,110 | 2,299,701 | 2,453,596 | `0x2550DE12` | yes | 1,884,751 us / 250 |
| 10 | 4,469,363 | 4,792,614 | 4,938,247 | `0x8949A3CB` | yes | 3,309,423 us / 250 |

The complexity-10 maximum exceeded the 20 ms frame budget at 240 MHz (20,576 us); this
is comparison data, not an acceptance criterion. The run reported a complexity-0
stage-profile Opus frame-processing total of 1,019,353 cycles. Parent and child profile
totals overlap as described in the profiling sections above.

## Cross-version benchmark findings: standardized versions (2026-12-06)

This file summarizes the standardized measurements for Micro-Opus at `5f1bf33`, the initial Opus component at `674dd0a`, and the current IRAM/compiler-flags build. Captured run logs and detailed measurements are recorded in the sections above. Measurements from different builds are not automatically controlled comparisons: code placement, compiler options, instrumentation, and layout can shift cycle counts.

### Version comparison

| Opus version / build | Measurement | Complexity-0 result | Output hash | Main qualification |
|---|---|---:|:---|:---|
| Micro-Opus, commit `5f1bf33` | Standardized v2 harness, cache timer, 10 repeated runs | **1,912,769-cycle median**; 1,911,987-1,912,776 range | `0x317FC6D7` on every run | Locked Micro-Opus 0.4.1; non-thread-safe 60 KB pseudostack; Xtensa optimizations enabled |
| Initial Opus component, commit `674dd0a` | Standardized v2 harness, cache-compensated timer, 10 repeated runs | **2,077,413-cycle median**; 2,076,144-2,078,629 range | `0x317FC6D7` on every run | SILK path remains flash-resident; stage profiling unavailable; dual-core handoff omitted |
| Current IRAM/compiler-flags build, recorded 2026-12-06 | Repeated v2 harness with cache-compensated timer | **1,057,803-cycle median**; 1,057,803-1,057,812 range | `0x317FC6D7` on every run | IRAM placement and compiler flags differ from the historical component build; exact flashed ELF identity was not captured |

All three versions in this summary use the standardized benchmark harness. The full historical archive retains earlier exploratory runs.

### Micro-Opus standardized run: `5f1bf33`

The run used the standardized v2 harness on the initial Micro-Opus project commit `5f1bf33cc8cc7df635cf83b56fb6c5d5d3fe49ff`, with the dependency lock pinning `esphome/micro-opus` to 0.4.1. The library reported `libopus 1.4-fixed`. Conditions were 240 MHz, `-O2`, 4 MB flash, fixed-point Opus, 16 kHz mono, 20 ms frames, VOIP, forced voice signal, 20 kbps VBR, deterministic synthetic input, 5 passes of 50 frames per complexity, and 10 repeated complexity-0 runs.

The board has no PSRAM. Micro-Opus 0.4.1's thread-safe pseudostack allocator can place scratch memory in IRAM because it requests internal memory without requiring `MALLOC_CAP_8BIT`; the initial run panicked on its first encode. This successful run used the non-thread-safe pseudostack with a 60,000-byte scratch buffer. That is suitable for this single-encoder benchmark and avoids the affected thread-local allocation path.

| Metric | Complexity 0 result |
|---|---:|
| Median of 10 run averages | 1,912,769 cycles/frame (7,969.9 us) |
| Run-average range | 1,911,987-1,912,776 cycles/frame (0.04% spread) |
| Mean and standard deviation | 1,912,694 +/- 248 cycles/frame |
| Fastest / slowest observed frame | 1,523,814 / 2,136,792 cycles |
| Cache-adjusted elapsed time, repeated runs | about 2,898.90 us/frame |
| Raw minus cache-adjusted average | about 5,070.97 us/frame (63.7% of raw elapsed time) |
| Cache timer failures | 0 |
| Bitstream hash | `0x317FC6D7`, matching the reference on every run |

The cache-adjusted value is Espressif's cache-compensated elapsed-time estimate, not a cache hit or miss count. The difference from raw time is an estimate, not a direct hardware counter. Stage profiling is unavailable for this historical codec revision. The dual-core handoff test was omitted.

Complexity sweep from the same run:

| Complexity | Average cycles/frame | Maximum cycles/frame | Cache-adjusted total / timed frames | Hash | 20 ms deadline |
|---:|---:|---:|---:|:---|:---:|
| 0 | 1,909,187 | 2,132,856 | 725,074 us / 250 | `0x317FC6D7` | Pass |
| 2 | 2,365,329 | 2,621,394 | 1,115,107 us / 250 | `0xE56B6272` | Pass |
| 5 | 3,163,653 | 3,406,650 | 1,882,691 us / 250 | `0x2550DE12` | Pass |
| 10 | 4,172,285 | 4,409,550 | 2,926,820 us / 250 | `0x8949A3CB` | Pass |

The encoder state was 15,228 bytes; creation used 15,364 bytes of heap. At the end of the run, free heap was 186,972 bytes (minimum 171,524), and 20,868 bytes of the 24,576-byte benchmark task stack were unused.

### Initial Opus component run: `674dd0a`

The run used the committed benchmark harness on the exact historical Opus component revision `674dd0a6b869ac0caa438c917708a3b5e19f2996`. The harness integration added the cache timer and common synthetic-input measurements while retaining that revision's Opus sources and component build settings.

Conditions: ESP32 at 240 MHz, `-O2`, fixed-point Opus, 16 kHz mono, 20 ms frames, VOIP, forced voice signal, 20 kbps VBR, deterministic synthetic input, 5 passes of 50 frames per complexity, and 10 repeated complexity-0 runs. The run reported `libopus unknown-fixed`.

| Metric | Complexity 0 result |
|---|---:|
| Median of 10 run averages | 2,077,413 cycles/frame (8,655.9 us) |
| Run-average range | 2,076,144-2,078,629 cycles/frame (0.12% spread) |
| Mean and standard deviation | 2,077,408 +/- 1,287 cycles/frame |
| Fastest / slowest observed frame | 1,653,429 / 2,325,231 cycles |
| Cache-adjusted elapsed time, repeated runs | about 3,298.84 us/frame |
| Difference between raw and cache-adjusted averages | about 5,357 us/frame (61.9% of raw elapsed time) |
| Cache timer failures | 0 |
| Bitstream hash | `0x317FC6D7`, matching the reference on every run |

The cache-adjusted value is Espressif's cache-compensated elapsed-time estimate; it is not a cache hit or miss count. The difference from raw time is an estimate of time attributed to cache stalls and timer behavior, not a direct hardware counter. The encoder remained deterministic and the output hash did not change.

Complexity sweep from the same run:

| Complexity | Average cycles/frame | Maximum cycles/frame | Cache-adjusted total / timed frames | Hash | 20 ms deadline |
|---:|---:|---:|---:|:---|:---:|
| 0 | 2,072,715 | 2,321,379 | 823,801 us / 250 | `0x317FC6D7` | Pass |
| 2 | 2,619,234 | 2,899,053 | 1,303,966 us / 250 | `0xE56B6272` | Pass |
| 5 | 3,571,274 | 3,846,639 | 2,210,116 us / 250 | `0x2550DE12` | Pass |
| 10 | 7,257,568 | 7,560,753 | 4,025,483 us / 250 | `0x8949A3CB` | Fail |

Complexity 10 is comparison data, not an optimization acceptance target. The baseline encoder state was 29,236 bytes; encoder creation used 29,700 bytes of heap. The task used 24,576 bytes of stack, with 20,724 bytes reported unused after the run. Stage profiling was unavailable because that historical codec revision predates the profiling hooks.

### Current IRAM/compiler-flags run: 2026-12-06

This run used the current Opus component with the SILK fixed-point encode path placed in IRAM and the compiler flags introduced in commit `8b47dd5` (`-freorder-blocks` and `-fsched-pressure`). Conditions were 240 MHz, `-O2`, fixed-point Opus, 16 kHz mono, 20 ms frames, VOIP, forced voice signal, 20 kbps VBR, deterministic synthetic input, 5 passes of 50 frames per complexity, and 10 repeated complexity-0 runs. Stage-profile hooks were compiled in. The firmware reported `libopus unknown-fixed`; the exact flashed ELF identity, build timestamp, and `idf.py size` output were not captured.

| Metric | Complexity 0 result |
|---|---:|
| Median of 10 run averages | 1,057,803 cycles/frame (4,407.5 us raw) |
| Run-average range | 1,057,803-1,057,812 cycles/frame |
| Mean and standard deviation | 1,057,804 +/- 3 cycles/frame |
| Fastest / slowest observed frame | 847,607 / 1,204,837 cycles |
| Cache-adjusted elapsed time, repeated runs | about 3,018.81 us/frame |
| Estimated cache-stall compensation | about 1,388.7 us/frame (31.5% of raw elapsed time) |
| Cache timer failures | 0 |
| Bitstream hash | `0x317FC6D7`, matching the reference on every run |

The cache-adjusted value is Espressif's cache-compensated elapsed-time estimate, not a cache hit or miss count. The compensation is an estimate rather than a direct hardware counter.

Complexity sweep from the same run:

| Complexity | Minimum cycles/frame | Average cycles/frame | Maximum cycles/frame | Cache-adjusted total / 250 frames | Hash | 20 ms deadline |
|---:|---:|---:|---:|---:|:---|:---:|
| 0 | 850,481 | 1,060,169 | 1,205,791 | 755,714 us | `0x317FC6D7` | Pass |
| 2 | 1,357,247 | 1,564,764 | 1,729,717 | 1,141,780 us | `0xE56B6272` | Pass |
| 5 | 2,042,110 | 2,299,701 | 2,453,596 | 1,884,751 us | `0x2550DE12` | Pass |
| 10 | 4,469,363 | 4,792,614 | 4,938,247 | 3,309,423 us | `0x8949A3CB` | Fail |

Complexity 10 is comparison data, not an optimization target; its maximum frame took 20,576 us and exceeded the 20 ms deadline. The complexity-0 SILK/Opus frame-processing stage-profile total was 1,019,353 cycles.

### Findings across versions

- The complexity-0 bitstream hash is `0x317FC6D7` for the standardized Micro-Opus, `674dd0a`, and current IRAM/compiler-flags runs. This confirms identical encoded bytes for the deterministic regression input in those runs.
- In the standardized runs, Micro-Opus averaged 1,912,769 cycles/frame versus 2,077,413 for the initial Opus component, about 7.9% fewer cycles. This is not a source-only comparison: Micro-Opus enables Xtensa optimizations, and its pseudostack allocation mode differs. The hash confirms output identity, but timing cannot be attributed to source revision alone.
- The `674dd0a` component run averaged about 2.08 million cycles/frame. The current IRAM/compiler-flags run averaged about 1.06 million cycles/frame. The component revision used its historical flash-resident placement, while the current build places the SILK encode path in IRAM. Treat this as a combined build and placement difference, not a source-revision-only effect.
- Cache-adjusted elapsed time was about 3.30 ms/frame on the flash-resident component run and 3.02 ms/frame on the current IRAM/compiler-flags run. This suggests a smaller difference in compensated compute time than the raw cycle counts imply. The timer estimate has limitations, and compiler flags and build layouts were not held fully constant, so this is observational evidence rather than an isolated attribution.
- The component run's 0.12% within-boot spread is small. It is well below the recorded 1-2% build-to-build layout sensitivity, so small differences between revisions should not be treated as optimization wins without a controlled build comparison.

### Remaining comparison limits

The three target revisions have standardized harness results. Their build settings still differ in codec component configuration, code placement, and compiler flags. These measurements preserve the behavior of each version; they do not isolate source changes under an identical compiler and memory configuration. For the current IRAM/compiler-flags run, the exact firmware ELF identity, build timestamp, and `idf.py size` output were not captured. Small build-to-build differences should also be interpreted in light of the recorded 1-2% layout sensitivity.
