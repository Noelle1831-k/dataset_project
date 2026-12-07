"""Deterministic generator for the office document semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
TASK_ID = "p207_office_document_generator"

TYPES = ["LETTER", "MEMO", "REPORT", "SLIDES"]
KINDS = ["TEXT", "TABLE", "IMAGE"]
STYLES = ["COMPACT", "NORMAL", "WIDE"]


def make(cid, tag, lines, description):
    return {"id": cid, "tag": tag, "lines": lines, "description": description}


def smoke_cases():
    basic = [
        "DOC d1 LETTER Hello",
        "ADD d1 s1 TEXT 10 Intro",
        "STATS",
        "PAGE d1",
        "QUIT",
    ]
    workflow = [
        "",
        "DOC rep REPORT Quarter",
        "DOC mem MEMO Staff",
        "ADD rep s1 TEXT 30 Summary",
        "ADD rep s2 TABLE 5 Costs",
        "ADD mem s1 TEXT 12 Notes",
        "LAYOUT rep COMPACT",
        "PAGE rep",
        "RANK REPORT 5",
        "STATS",
        "UNDO",
        "STATS",
        "   ",
        "QUIT",
    ]
    return [
        make("01_smoke_basic", "smoke", basic, "create, add, aggregate and page one letter"),
        make("02_smoke_workflow", "smoke", workflow, "two documents, layout change, rank, undo"),
    ]


def functional_cases():
    lifecycle = [
        "DOC doc_a REPORT Alpha",
        "DOC doc_b MEMO Beta",
        "DOC doc_c SLIDES Gamma",
        "DOC doc_a LETTER Again",
        "PAGE doc_b",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    kinds = [
        "DOC deck SLIDES Launch",
        "ADD deck t1 TEXT 40 Opening",
        "ADD deck t2 TABLE 12 Metrics",
        "ADD deck t3 IMAGE 18 Chart",
        "ADD deck t4 TEXT 5 Closing",
        "PAGE deck",
        "STATS",
        "RANK SLIDES 2",
        "UNDO",
        "PAGE deck",
        "QUIT",
    ]
    editdel = [
        "DOC m1 MEMO Update",
        "ADD m1 a TEXT 25 Draft",
        "ADD m1 b TABLE 7 Data",
        "EDIT m1 a 60",
        "PAGE m1",
        "DEL m1 b",
        "PAGE m1",
        "EDIT m1 zz 5",
        "DEL m1 b",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    layout = [
        "DOC l1 REPORT Sizes",
        "ADD l1 x TEXT 30 Body",
        "ADD l1 y TEXT 30 More",
        "ADD l1 z IMAGE 12 Pic",
        "PAGE l1",
        "LAYOUT l1 COMPACT",
        "PAGE l1",
        "LAYOUT l1 WIDE",
        "PAGE l1",
        "LAYOUT l1 COMPACT",
        "PAGE l1",
        "UNDO",
        "PAGE l1",
        "QUIT",
    ]
    split = [
        "DOC sp REPORT Split",
        "ADD sp a TEXT 100 Long",
        "ADD sp b TABLE 40 Huge",
        "ADD sp c TEXT 7 Tail",
        "PAGE sp",
        "LAYOUT sp COMPACT",
        "PAGE sp",
        "STATS",
        "QUIT",
    ]
    ties = [
        "DOC zz REPORT Same",
        "DOC aa REPORT Same",
        "DOC mm REPORT Same",
        "ADD zz k1 TEXT 5 B",
        "ADD aa k1 TEXT 5 B",
        "ADD mm k1 TEXT 5 B",
        "RANK REPORT 3",
        "RANK REPORT 1",
        "RANK MEMO 1",
        "QUIT",
    ]
    stats = [
        "DOC s1 REPORT One",
        "DOC s2 MEMO Two",
        "ADD s1 a TEXT 10 X",
        "ADD s1 b TABLE 4 Y",
        "ADD s2 c IMAGE 3 Z",
        "ADD s2 d TEXT 2 W",
        "ADD s2 e TABLE 20 V",
        "STATS",
        "DEL s2 e",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    undo = [
        "DOC u1 REPORT Roll",
        "ADD u1 a TEXT 10 First",
        "ADD u1 b IMAGE 6 Second",
        "LAYOUT u1 WIDE",
        "EDIT u1 a 20",
        "DEL u1 b",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "PAGE u1",
        "STATS",
        "QUIT",
    ]
    repeat = [
        "DOC r1 MEMO Loop",
        "ADD r1 s1 TEXT 9 A",
        "LAYOUT r1 COMPACT",
        "LAYOUT r1 WIDE",
        "LAYOUT r1 NORMAL",
        "EDIT r1 s1 18",
        "EDIT r1 s1 27",
        "PAGE r1",
        "UNDO",
        "UNDO",
        "PAGE r1",
        "UNDO",
        "PAGE r1",
        "QUIT",
    ]
    chain = [
        "DOC c1 LETTER Chain",
        "DOC c2 REPORT Chain",
        "ADD c1 a TEXT 11 A",
        "ADD c2 b TABLE 9 B",
        "EDIT c1 a 22",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    return [
        make("03_func_doc_lifecycle", "functional", lifecycle, "duplicate document ids and undo"),
        make("04_func_add_blocks_all_kinds", "functional", kinds, "text, table and image costs"),
        make("05_func_edit_delete", "functional", editdel, "absolute edits and block deletion"),
        make("06_func_layout_styles", "functional", layout, "page capacity across all three styles"),
        make("07_func_pagination_split", "functional", split, "splittable text against unbreakable tables"),
        make("08_func_ranking_ties", "functional", ties, "score ties resolved by ascending id"),
        make("09_func_stats_aggregates", "functional", stats, "totals, mean, median and outlier sweep"),
        make("10_func_undo_rollback", "functional", undo, "rollback through every mutation class"),
        make("21_func_repeat_layout", "functional", repeat, "repeated layout edits followed by undo"),
        make("22_func_undo_chain", "functional", chain, "undo chains spanning documents"),
    ]


def boundary_cases():
    empty = ["", "   ", "\t", ""]
    thresholds = [
        "DOC t1 REPORT Edge",
        "ADD t1 a TEXT 1 One",
        "ADD t1 b IMAGE 24 Full",
        "ADD t1 c TEXT 1 After",
        "PAGE t1",
        "ADD t1 d TABLE 28 Big",
        "ADD t1 e TABLE 29 Over",
        "PAGE t1",
        "ADD t1 f TEXT 60 Exact",
        "PAGE t1",
        "RANK REPORT 64",
        "RANK REPORT 1",
        "QUIT",
    ]
    extremes = [
        "DOC x1 REPORT Tiny",
        "ADD x1 a TEXT 0 Zero",
        "ADD x1 b TEXT -1 Neg",
        "ADD x1 c TEXT 10000 Cap",
        "ADD x1 d TEXT 99999999 Huge",
        "ADD x1 e TABLE 1 Min",
        "EDIT x1 e 0",
        "EDIT x1 e -5",
        "EDIT x1 e 9999",
        "PAGE x1",
        "STATS",
        "RANK REPORT 0",
        "RANK REPORT 64",
        "QUIT",
    ]
    single = [
        "DOC only REPORT Solo",
        "ADD only a TEXT 3 One",
        "PAGE only",
        "RANK REPORT 1",
        "RANK MEMO 1",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "QUIT",
    ]
    return [
        make("11_edge_empty", "boundary", empty, "whitespace only stdin yields no output"),
        make("12_edge_thresholds", "boundary", thresholds, "exact capacity and range boundaries"),
        make("13_edge_zero_neg_extremes", "boundary", extremes, "zero, negative and oversized integers"),
        make("14_edge_single_and_ties", "boundary", single, "single document and empty ranking pool"),
    ]


def control_flow_cases():
    early = [
        "QUIT",
        "DOC dead LETTER Never",
        "DOC e1 REPORT Live",
        "ADD e1 s1 TEXT 4 Fast",
        "STATS extra",
        "PAGE",
        "RANK REPORT",
        "UNDO extra",
        "PAGE e1",
        "STATS",
        "QUIT",
        "DOC e2 MEMO Ignored",
    ]
    loops = [
        "DOC w1 REPORT Walk",
        "ADD w1 a TEXT 200 Long",
        "ADD w1 b IMAGE 60 Huge",
        "ADD w1 c IMAGE 30 Mid",
        "ADD w1 d TEXT 1 Tiny",
        "PAGE w1",
        "LAYOUT w1 COMPACT",
        "PAGE w1",
        "LAYOUT w1 WIDE",
        "PAGE w1",
        "STATS",
        "QUIT",
    ]
    return [
        make("15_cf_early_exits", "control_flow", early, "early QUIT and arity guard clauses"),
        make("16_cf_loop_continue_break", "control_flow", loops, "long split loops and oversized blocks"),
    ]


def error_cases():
    syntax = [
        "doc d1 REPORT Bad",
        "DOC d1 REPORT",
        "DOC d1 REPORT Title Extra",
        "ADD d1 s1 TEXT 5 Head",
        "ADD d1 s1 TEXT 5 Head Extra",
        "EDIT d1 s1",
        "DEL d1",
        "LAYOUT d1",
        "PAGE d1 extra",
        "RANK",
        "STATS now",
        "UNDO now",
        "UNKNOWN 1 2",
        "QUIT",
    ]
    recovery = [
        "DOC r1 REPORT Good",
        "DOC r1 REPORT Again",
        "ADD r1 s1 TEXT 10 Alpha",
        "ADD r1 s1 TABLE 3 Dup",
        "ADD missing s2 TEXT 4 NoDoc",
        "EDIT r1 zz 5",
        "DEL r1 zz",
        "LAYOUT r1 TIGHT",
        "LAYOUT r1 WIDE",
        "PAGE r1",
        "ADD r1 s2 IMAGE 4 Pic",
        "EDIT r1 s2 9",
        "DEL r1 s2",
        "STATS",
        "UNDO",
        "UNDO",
        "PAGE r1",
        "QUIT",
    ]
    return [
        make("17_err_syntax_args", "error_handling", syntax, "every command with wrong arity or verb"),
        make("18_err_domain_recovery", "error_handling", recovery, "domain errors followed by valid recovery"),
    ]


def stress_scale():
    rng = random.Random(2026)
    lines = []
    docs = []
    for i in range(24):
        did = "d%02d" % i
        docs.append(did)
        lines.append("DOC %s %s T%d" % (did, TYPES[i % 4], i))
        for j in range(3):
            kind = KINDS[(i + j) % 3]
            lines.append("ADD %s s%d %s %d H%d" % (did, j, kind, rng.randint(1, 300), j))
    verbs = ["PAGE", "EDIT", "ADD", "LAYOUT", "RANK", "STATS", "DEL", "UNDO", "RANK", "PAGE"]
    count = 0
    while count < 620:
        verb = verbs[count % len(verbs)]
        did = docs[rng.randrange(len(docs))]
        if verb == "PAGE":
            lines.append("PAGE %s" % did)
        elif verb == "EDIT":
            lines.append("EDIT %s s%d %d" % (did, rng.randrange(4), rng.randint(1, 500)))
        elif verb == "ADD":
            lines.append("ADD %s s%d %s %d HX" % (did, rng.randrange(10, 99),
                                                 KINDS[rng.randrange(3)], rng.randint(1, 500)))
        elif verb == "LAYOUT":
            lines.append("LAYOUT %s %s" % (did, STYLES[rng.randrange(3)]))
        elif verb == "RANK":
            lines.append("RANK %s %d" % (TYPES[rng.randrange(4)], rng.randint(1, 12)))
        elif verb == "STATS":
            lines.append("STATS")
        elif verb == "DEL":
            lines.append("DEL %s s%d" % (did, rng.randrange(10)))
        else:
            lines.append("UNDO")
        count += 1
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(2026)
    lines = ["DOC k1 REPORT Churn", "DOC k2 MEMO Churn", "DOC k3 SLIDES Churn"]
    for i in range(6):
        lines.append("ADD k1 q%d TEXT %d A" % (i, rng.randint(2, 90)))
    step = 0
    while step < 210:
        pick = step % 5
        doc = ["k1", "k2", "k3"][rng.randrange(3)]
        if pick == 0:
            lines.append("ADD %s q%d %s %d N%d" % (doc, rng.randrange(100, 200),
                                                   KINDS[rng.randrange(3)], rng.randint(1, 120), step))
        elif pick == 1:
            lines.append("EDIT %s q%d %d" % (doc, rng.randrange(8), rng.randint(1, 200)))
        elif pick == 2:
            lines.append("DEL %s q%d" % (doc, rng.randrange(8)))
        elif pick == 3:
            lines.append("UNDO")
        else:
            lines.append("RANK %s %d" % (TYPES[rng.randrange(4)], rng.randint(1, 6)))
            lines.append("STATS")
        step += 1
    lines.append("PAGE k1")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def stress_cases():
    return [
        make("19_stress_scale", "stress", stress_scale(), "24 documents and 620 mixed commands"),
        make("20_stress_adversarial_churn", "stress", stress_churn(), "interleaved churn with undo and queries"),
    ]


def build_cases():
    cases = smoke_cases()
    cases.extend(functional_cases())
    cases.extend(boundary_cases())
    cases.extend(control_flow_cases())
    cases.extend(error_cases())
    cases.extend(stress_cases())
    return cases


def write_all(cases):
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    manifest = {"schema_version": "2.0", "task_id": TASK_ID,
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in cases:
        in_name = "cases/%s.in" % case["id"]
        out_name = "cases/%s.out" % case["id"]
        text = "\n".join(case["lines"])
        if case["lines"]:
            text += "\n"
        with open(os.path.join(BASE, in_name), "w") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"], "in_file": in_name,
            "out_file": out_name, "expected_exit_code": 0,
            "timeout_ms": 2000, "description": case["description"]})
    with open(os.path.join(BASE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest["cases"])


def main():
    cases = build_cases()
    total = write_all(cases)
    print("generated %d cases" % total)


if __name__ == "__main__":
    main()
