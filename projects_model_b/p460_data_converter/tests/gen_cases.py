"""Deterministic case generator for the Model-B data converter."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES = []


def add(case_id, tag, lines, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "DEFINE sample csv id:int,name:str,ok:bool",
    "APPEND sample 1|alpha|true",
    "APPEND sample 2|beta|false",
    "REPORT sample id",
    "RANK sample id 2",
    "EXIT",
], "Minimal define-append-report-rank session.")

add("02_smoke_workflow", "smoke", [
    "DEFINE raw json qty:int,label:str",
    "APPEND raw 4|north",
    "APPEND raw 9|south",
    "CONVERT raw clean csv label:str,qty:int",
    "APPEND clean 12|east",
    "FILTER clean label ne north",
    "REPORT clean qty",
    "ROLLBACK 2",
    "REPORT raw qty",
    "EXIT",
], "Cross-command workflow with a two-step rollback.")

add("03_func_define_append", "functional", [
    "DEFINE inventory xml sku:str,units:int,active:bool",
    "APPEND inventory A-1|3|yes",
    "APPEND inventory B-2|0|no",
    "APPEND inventory C-3|7|1",
    "FILTER inventory active eq true",
    "REPORT inventory units",
    "DEFINE audit csv note:str,value:int",
    "APPEND audit stock-take|-12",
    "REPORT audit value",
], "Typed creation and appends across xml and csv datasets.")

add("04_func_convert_projection", "functional", [
    "DEFINE source csv id:int,tag:str,score:int,flag:bool",
    "APPEND source 1|red|5|true",
    "APPEND source 2|blue|8|false",
    "APPEND source 3|green|2|true",
    "CONVERT source ordered json flag:bool,tag:str,score:int",
    "CONVERT ordered text xml score:str,flag:str,tag:str",
    "FILTER text flag eq true",
    "REPORT ordered score",
], "Projection with column reordering and repeated format changes.")

add("05_func_filter_ops", "functional", [
    "DEFINE m csv value:int,label:str,flag:bool",
    "APPEND m 7|red|true",
    "APPEND m 3|blue|false",
    "APPEND m 7|green|true",
    "APPEND m 10|red|false",
    "FILTER m value gt 5",
    "FILTER m value le 3",
    "FILTER m value eq 7",
    "FILTER m value ne 7",
    "FILTER m label eq red",
    "FILTER m flag eq false",
], "Every predicate family including string and boolean equality.")

add("06_func_rank_ties", "functional", [
    "DEFINE ranker csv id:int,score:int",
    "APPEND ranker 0|5",
    "APPEND ranker 1|9",
    "APPEND ranker 2|5",
    "APPEND ranker 3|-1",
    "APPEND ranker 4|9",
    "RANK ranker score 3",
    "RANK ranker score 10",
], "Stable ranking with duplicate scores, negatives, and oversized k.")

add("07_func_report_stats", "functional", [
    "DEFINE stats csv v:int",
    "APPEND stats -7",
    "APPEND stats 2",
    "APPEND stats 2",
    "APPEND stats 9",
    "APPEND stats 15",
    "APPEND stats 40",
    "REPORT stats v",
    "DEFINE neg csv v:int",
    "APPEND neg -5",
    "APPEND neg -4",
    "APPEND neg -3",
    "APPEND neg -2",
    "REPORT neg v",
], "Even-count median, nearest-rank p90, and negative truncation.")

add("08_func_rollback_chain", "functional", [
    "DEFINE j csv x:int",
    "APPEND j 1",
    "APPEND j 2",
    "CONVERT j jj csv x:str",
    "APPEND jj 3",
    "ROLLBACK 2",
    "REPORT j x",
    "ROLLBACK 3",
    "RANK j x 1",
], "Partial rollback preserves an earlier dataset, full rollback removes it.")

add("09_func_cross_command", "functional", [
    "DEFINE feed json id:int,amount:int,enabled:bool",
    "APPEND feed 10|6|true",
    "APPEND feed 11|4|false",
    "APPEND feed 12|9|true",
    "CONVERT feed view csv enabled:bool,amount:int,id:str",
    "FILTER view enabled eq true",
    "REPORT view amount",
    "RANK view amount 2",
    "ROLLBACK 3",
    "REPORT feed amount",
], "Conversion plus filtering, aggregation, ranking, and chained undo.")

add("10_func_conversion_types", "functional", [
    "DEFINE raw csv txt:str,num:int,flag:bool",
    "APPEND raw yes|0|true",
    "APPEND raw no|1|false",
    "CONVERT raw cast csv txt:bool,num:str,flag:int",
    "CONVERT cast cast2 json txt:int,num:bool",
    "FILTER cast2 txt eq 1",
    "REPORT cast flag",
], "String/boolean/integer coercions through two derived datasets.")

add("11_edge_empty", "boundary", [
    "DEFINE hollow json k:int",
    "FILTER hollow k eq 1",
    "REPORT hollow k",
    "RANK hollow k 3",
    "ROLLBACK 1",
    "REPORT hollow k",
    "ROLLBACK 1",
], "Empty scans, empty aggregates, and rollback of the only definition.")

add("12_edge_thresholds", "boundary", [
    "DEFINE edge csv v:int",
    "APPEND edge -1000000000",
    "APPEND edge 0",
    "APPEND edge 1000000000",
    "APPEND edge 1000000001",
    "FILTER edge v lt 0",
    "FILTER edge v le 0",
    "FILTER edge v eq 0",
    "FILTER edge v ge 0",
    "REPORT edge v",
], "Inclusive/exclusive comparisons at integer limits and overflow recovery.")

add("13_edge_zero_neg_extremes", "boundary", [
    "DEFINE z csv v:int,name:str",
    "APPEND z -0|zero",
    "APPEND z 0007|seven",
    "APPEND z -0003|neg",
    "REPORT z v",
    "FILTER z v lt 0",
    "ROLLBACK 0",
    "APPEND z -9|late",
    "REPORT z v",
], "Signed zero, leading zeroes, negative totals, and invalid rollback count.")

add("14_edge_single_and_ties", "boundary", [
    "DEFINE one csv v:int",
    "APPEND one 42",
    "REPORT one v",
    "RANK one v 5",
    "DEFINE ties csv v:int,id:int",
    "APPEND ties 8|0",
    "APPEND ties 8|1",
    "APPEND ties 8|2",
    "RANK ties v 3",
    "FILTER ties v ge 8",
], "Single-row statistics and complete three-way tie ordering.")

add("15_cf_early_exits", "control_flow", [
    "DEFINE q csv v:int",
    "APPEND q 5",
    "RANK q v 1",
    "RANK q v 0",
    "QUIT",
    "APPEND q 6",
    "REPORT q v",
], "Invalid rank guard followed by QUIT that discards trailing input.")

add("16_cf_loop_continue_break", "control_flow", [
    "DEFINE scan csv v:int,ok:bool",
    "APPEND scan 1|true",
    "APPEND scan 2|false",
    "APPEND scan 3|true",
    "FILTER scan v gt 99",
    "FILTER scan v lt 99",
    "FILTER scan ok eq false",
    "FILTER scan v ge 2",
    "RANK scan v 2",
    "EXIT",
], "No-match first scan then broad scans, filters, and bounded ranking.")

add("17_err_syntax_args", "error_handling", [
    "NOPE",
    "DEFINE",
    "DEFINE bad csv x:float",
    "DEFINE bad csv x:int,x:str",
    "APPEND",
    "FILTER no k eq 1",
    "DEFINE good csv x:int",
    "APPEND good 1",
    "REPORT good x",
], "Unknown and malformed commands followed by successful recovery.")

add("18_err_domain_recovery", "error_handling", [
    "DEFINE d csv x:int,y:str",
    "APPEND d 1|alpha",
    "CONVERT d d csv x:int",
    "APPEND d abc|beta",
    "DEFINE d json x:int",
    "APPEND d 2|beta",
    "CONVERT d bad csv y:int",
    "CONVERT d dd csv y:str,x:int",
    "APPEND dd 3|gamma",
    "FILTER missing x eq 1",
    "REPORT d x",
], "Duplicate, type, conversion-failure, and missing-id recovery paths.")

stress = []
for d in range(12):
    stress.append("DEFINE ds%d csv id:int,val:int,tag:str,flag:bool" % d)
    for r in range(20):
        value = (d * 20 + r) % 41 - 20
        stress.append("APPEND ds%d %d|%d|tag%d|%s" % (
            d, r, value, r % 5, "true" if (r + d) % 2 == 0 else "false"))
for d in range(12):
    stress.append("FILTER ds%d val ge 0" % d)
    stress.append("RANK ds%d val 5" % d)
    stress.append("REPORT ds%d val" % d)
    stress.append("FILTER ds%d tag eq tag3" % d)
for d in range(12):
    stress.append("CONVERT ds%d out%d json id:int,val:int" % (d, d))
for d in range(12):
    for r in range(20):
        stress.append("APPEND out%d %d|%d" % (d, 200 + r, (r * 7 + d) % 61 - 30))
for d in range(12):
    stress.append("REPORT out%d val" % d)
    stress.append("RANK out%d val 3" % d)
add("19_stress_scale", "stress", stress,
    "Deterministic 576-command mixed load with 504 journaled mutations.")

rng = random.Random(7777)
churn = []
for b in range(8):
    churn.append("DEFINE base%d csv x:int,y:str" % b)
    for r in range(10):
        churn.append("APPEND base%d %d|k%d" % (b, r, (r + b) % 7))
for cycle in range(10):
    temp = "tmp%d" % cycle
    churn.append("DEFINE %s csv x:int,y:str" % temp)
    for r in range(4):
        churn.append("APPEND %s %d|v%d" % (temp, rng.randint(-20, 20), r))
    churn.append("CONVERT %s %s_view json y:str,x:int" % (temp, temp))
    for r in range(3):
        churn.append("APPEND %s_view %d|w%d" % (temp, rng.randint(0, 30), r))
    churn.append("FILTER base%d x ge 0" % (cycle % 8))
    churn.append("RANK base%d x 3" % (cycle % 8))
    churn.append("REPORT base%d x" % (cycle % 8))
    churn.append("ROLLBACK 9")
for b in range(4):
    churn.append("APPEND base%d 99|last" % b)
churn.append("REPORT base0 x")
add("20_stress_adversarial_churn", "stress", churn,
    "Ten create/append/convert/query/rollback churn cycles with seeded values.")

add("21_func_format_variants", "functional", [
    "DEFINE f1 csv a:int,b:str",
    "APPEND f1 1|1",
    "APPEND f1 2|0",
    "CONVERT f1 f2 json b:str,a:int",
    "CONVERT f2 f3 xml a:str,b:str",
    "CONVERT f3 f4 csv a:int,b:bool",
    "FILTER f4 b eq true",
    "REPORT f4 a",
], "All supported formats connected by projection conversions.")

add("22_func_complex_convert", "functional", [
    "DEFINE chain csv n:int,s:str,on:bool",
    "APPEND chain 1|yes|true",
    "APPEND chain 2|no|false",
    "APPEND chain -3|1|true",
    "CONVERT chain c1 json s:bool,n:int",
    "CONVERT c1 c2 xml s:int,n:bool",
    "CONVERT c2 c3 csv s:str,n:bool",
    "REPORT c1 n",
    "FILTER c3 n eq true",
    "ROLLBACK 2",
    "REPORT chain n",
], "Three-hop coercion graph with final rollback over the derived chain.")

manifest_cases = []
CASES_DIR.mkdir(parents=True, exist_ok=True)
for case in CASES:
    in_path = CASES_DIR / (case["id"] + ".in")
    in_path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
    manifest_cases.append({
        "id": case["id"],
        "tag": case["tag"],
        "in_file": "cases/" + case["id"] + ".in",
        "out_file": "cases/" + case["id"] + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": case["description"],
    })

manifest = {
    "schema_version": "2.0",
    "task_id": "p460_data_converter",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(manifest_cases), "cases")
