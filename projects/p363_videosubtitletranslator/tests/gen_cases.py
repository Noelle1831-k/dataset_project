import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)
CASES = []


def add(cid, tag, body, desc):
    lines = body.strip("\n").splitlines()
    CASES.append((cid, tag, lines, desc))


add("01_smoke_basic", "smoke", """
NEW p1 en es 5000
CUE p1 0 1000 hello world
TR p1 1 es hola mundo
STATS p1
VIEW p1 es 0 2000 5
UNDO p1
STATS p1
QUIT
""", "Create, translate, inspect, and undo one cue.")

add("02_smoke_workflow", "smoke", """
NEW demo en fr 9000
CUE demo 0 1200 opening line
CUE demo 2000 3500 middle part
TR demo 2 fr partie moyenne
VIEW demo fr 0 4000 4
STATS demo
DEL demo 1
UNDO demo
QUIT
""", "Two-cue workflow across view, stats, delete, and undo.")

add("03_func_crud_timeline", "functional", """
NEW a en es 10000
NEW b fr de 8000
CUE a 0 900 first item
CUE a 1000 2200 second item
CUE a 3000 4100 third item
TR a 1 es primer
TR a 2 es segundo articulo
TR b 1 de neu
STATS a
STATS b
VIEW a es 900 3100 3
UNDO b
STATS b
""", "Project and cue CRUD across two timelines.")

add("04_func_view_filter", "functional", """
NEW v en es 12000
CUE v 0 500 alpha
CUE v 500 1500 beta gamma
CUE v 1500 2500 delta
CUE v 2500 5000 epsilon
TR v 2 es beta gamma
TR v 4 es epsilon
VIEW v es 500 2501 10
VIEW v es 1501 2600 2
VIEW v es 0 100 1
VIEW v es 2400 6000 1
""", "Strict overlap windows and top-K filtering.")

add("05_func_rank_ties", "functional", """
NEW r en es 6000
CUE r 0 500 aa bb
CUE r 500 1000 cc dd
CUE r 1000 1500 ee ff
CUE r 1500 2000 gg hh
TR r 1 es aa bb
TR r 2 es cc dd
TR r 3 es ee ff
TR r 4 es gg hh
VIEW r es 0 4000 4
VIEW r es 0 4000 2
""", "Equal scores resolve by start then cue index.")

add("06_func_delete_undo", "functional", """
NEW d en es 5000
CUE d 0 700 one
CUE d 800 1600 two
CUE d 1700 2600 three
TR d 2 es dos
DEL d 2
VIEW d es 0 5000 5
STATS d
UNDO d
VIEW d es 0 5000 5
STATS d
""", "Delete changes queries and is reversed by undo.")

add("07_func_undo_chain", "functional", """
NEW u en es 8000
CUE u 0 100 a
CUE u 100 200 b
CUE u 200 300 c
CUE u 300 400 d
CUE u 400 500 e
CUE u 500 600 f
CUE u 600 700 g
UNDO u
UNDO u
UNDO u
UNDO u
UNDO u
UNDO u
UNDO u
STATS u
""", "Bounded six-step undo stack drops the oldest snapshot.")

add("08_func_stats", "functional", """
NEW s en es 20000
CUE s 0 100 a b
CUE s 100 500 c
CUE s 500 1300 d e f
CUE s 1300 2500 g
TR s 1 es uno
TR s 3 es tres cuatro cinco
VIEW s es 0 3000 2
STATS s
""", "Lower median, floored mean, coverage, words, and best score.")

add("09_func_lang_switch", "functional", """
NEW l en es 7000
CUE l 0 1000 source text
CUE l 1000 2500 more source
TR l 1 es texto fuente
TR l 1 fr texte source
TR l 2 es mas fuente
TR l 2 de mehr quelle
VIEW l es 0 4000 3
VIEW l fr 0 4000 3
VIEW l de 0 4000 3
STATS l
""", "Multiple translation languages and destination-language stats.")

add("10_func_cross_state", "functional", """
NEW x en es 4000
NEW y en de 6000
CUE x 0 800 x one
CUE y 0 900 y one
TR x 1 es x uno
TR y 1 de y eins
DEL x 1
VIEW x es 0 1000 2
VIEW y de 0 1000 2
UNDO y
UNDO x
STATS x
STATS y
""", "Undo stacks remain isolated between projects.")

add("11_edge_empty", "boundary", """
   
QUIT
""", "Whitespace and empty input produce no output.")

add("12_edge_thresholds", "boundary", """
NEW t en es 10
CUE t 0 10 ten
CUE t 10 10 same
CUE t 10 20 beyond
CUE t 0 9 nine
VIEW t es 0 10 20
VIEW t es 0 10 2
VIEW t es 0 0 1
TR t 1 es ok
UNDO t
DEL t 2
""", "Exact duration, overlap, and equality thresholds.")

add("13_edge_zero_neg_extremes", "boundary", """
NEW z en es 0
NEW z en es 1000000000
CUE z 00 01 zero padded
CUE z -1 20 negative
CUE z 999999999 1000000000 last frame
CUE z 1000000000 1000000000 empty
VIEW z es 999999999 1000000000 1
TR z 2 es padded
UNDO z
""", "Zero, negative, leading-zero, and extreme integer values.")

add("14_edge_single_and_ties", "boundary", """
NEW q en es 3000
CUE q 500 800 only
TR q 1 es solo
VIEW q es 0 3000 20
VIEW q es 0 3000 1
TR q 1 es solo
STATS q
UNDO q
STATS q
""", "Single cue, repeated translation, and k beyond matched count.")

add("15_cf_early_exits", "control_flow", """
WIBBLE
NEW e en es 1000
CUE e
VIEW e es 0 10 1
UNDO e
UNDO e
STATS e
NEW e en es 1000
CUE e 0 10 valid
QUIT
STATS e
""", "Unknown commands and guard clauses exit before side effects.")

add("16_cf_loop_continue_break", "control_flow", """
NEW c en es 10000
CUE c 0 100 p1
CUE c 100 200 p2
CUE c 200 300 p3
CUE c 300 400 p4
CUE c 400 500 p5
CUE c 400 500 bad
VIEW c es 0 600 20
DEL c 2
DEL c 9
CUE c 500 600 p6
VIEW c es 0 600 3
UNDO c
UNDO c
VIEW c es 0 600 20
""", "Alternating valid and invalid loop bodies with continue-like recovery.")

add("17_err_syntax_args", "error_handling", """
NEW
NEW too en es 10 extra
NEW bad$id en es 10
NEW a en es x
NEW a en es -5
CUE
CUE a x 10 hello
CUE a 10 9 backward
TR a 1 E hello
TR a 1 en
DEL a
VIEW a es 0 10
VIEW a es 0 10 0
STATS
UNDO a
""", "Malformed arity, identifiers, numbers, and language codes.")

add("18_err_domain_recovery", "error_handling", """
NEW a en es 5000
NEW a en es 5000
CUE ghost 0 10 text
CUE a 0 10 good
TR a 7 es lost
TR missing 1 es lost
DEL a 7
DEL a 1
UNDO a
CUE a 10 20 recovered
TR a 2 es recuperado
VIEW a es 0 30 2
STATS a
UNDO a
""", "Missing entities and duplicates followed by valid recovery.")

add("19_stress_scale", "stress", """
NEW scale en es 300000
CUE scale 0 1000 seed text
CUE scale 1000 2500 more text
CUE scale 2500 4800 third text
STATS scale
""", "Scale case is expanded programmatically below.")

add("20_stress_adversarial_churn", "stress", """
NEW churn en es 300000
CUE churn 0 1000 seed text
STATS churn
""", "Adversarial churn is expanded programmatically below.")

parts = ["NEW s1 en es 200000"]
for i in range(70):
    start = i * 2000
    parts.append("CUE s1 %d %d line %d words" % (start, start + 1500, i))
for i in range(1, 71):
    parts.append("TR s1 %d es translated line %d" % (i, i))
for cycle in range(179):
    mode = cycle % 3
    if mode == 0:
        idx = (cycle % 70) + 1
        parts.append("TR s1 %d es revision %d text" % (idx, cycle))
        parts.append("VIEW s1 es %d %d 4" % (cycle * 700, cycle * 700 + 6000))
    elif mode == 1:
        idx = (cycle % 70) + 1
        parts.append("DEL s1 %d" % idx)
        parts.append("UNDO s1")
        parts.append("STATS s1")
    else:
        start = 150000 + (cycle % 20) * 1000
        parts.append("CUE s1 %d %d temp cue" % (start, start + 600))
        parts.append("UNDO s1")
        parts.append("VIEW s1 es 0 200000 3")
    parts.append("STATS s1")
CASES[18] = (CASES[18][0], CASES[18][1], parts, "797 deterministic commands over a seventy-cue project.")

churn = ["NEW c1 en es 200000", "NEW c2 fr de 150000"]
for i in range(40):
    churn.append("CUE c1 %d %d alpha %d" % (i * 2000, i * 2000 + 1200, i))
    churn.append("TR c1 %d es target %d" % (i + 1, i))
for i in range(40):
    churn.append("CUE c2 %d %d beta %d" % (i * 1500, i * 1500 + 1000, i))
    churn.append("TR c2 %d de ziel %d" % (i + 1, i))
for cycle in range(103):
    idx = (cycle % 40) + 1
    churn.append("TR c1 %d es churn %d value" % (idx, RNG.randrange(100)))
    churn.append("DEL c1 %d" % idx)
    churn.append("UNDO c1")
    start = (cycle * 1700) % 190000
    churn.append("CUE c1 %d %d rolling cue" % (start, start + 1400))
    churn.append("UNDO c1")
    churn.append("VIEW c1 es %d %d %d" % (start, start + 5000, (cycle % 5) + 1))
CASES[19] = (CASES[19][0], CASES[19][1], churn, "780 interleaved add, translate, delete, undo, and view commands.")

os.makedirs(CASE_DIR, exist_ok=True)
manifest_cases = []
for cid, tag, lines, desc in CASES:
    with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    timeout = 3000 if tag == "stress" else 2000
    manifest_cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": desc,
    })
manifest = {
    "schema_version": "2.0",
    "task_id": "p363_videosubtitletranslator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(manifest_cases), "cases")
