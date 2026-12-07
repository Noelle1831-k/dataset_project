import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
TAGS = ("smoke", "functional", "boundary", "control_flow", "error_handling", "stress")
randomizer = random.Random(2026)
CASES = []


def add_case(case_id, tag, description, lines):
    if tag not in TAGS:
        raise ValueError("unknown tag " + tag)
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    filename = case_id + ".in"
    (CASES_DIR / filename).write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + filename,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def add(file_id, lang, loc, indent, depth, docs, unused):
    return f"ADD {file_id} {lang} {loc} {indent} {depth} {docs} {unused}"


def update(file_id, loc, indent, depth, docs, unused):
    return f"UPDATE {file_id} {loc} {indent} {depth} {docs} {unused}"


CASES_DIR.mkdir(parents=True, exist_ok=True)

add_case("01_smoke_basic", "smoke", "Add and inspect one well-formed source record.", [
    add("alpha", "py", 120, 4, 3, 25, 0),
    "CHECK alpha",
    "STATS py",
    "RANK * 3 0",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "Mixed-language CRUD through undo and ranking.", [
    add("svc", "cpp", 640, 2, 4, 12, 1),
    add("ui", "js", 300, 4, 7, 8, 2),
    add("core", "py", 220, 4, 2, 30, 0),
    "CHECK svc",
    "CHECK ui",
    "UPDATE ui 320 4 3 40 0",
    "CHECK ui",
    "RANK * 3 0",
    "UNDO",
    "CHECK ui",
    "STATS *",
])

add_case("03_func_add_check", "functional", "Duplicate and missing checks around valid adds.", [
    add("a1", "py", 100, 4, 2, 20, 0),
    add("a2", "py", 100, 4, 2, 20, 0),
    "CHECK a1",
    "CHECK a1",
    add("a1", "js", 10, 2, 1, 5, 1),
    "CHECK missing",
    "STATS py",
])

add_case("04_func_update_undo", "functional", "Update snapshots and inverse replay.", [
    add("u1", "c", 200, 4, 3, 28, 0),
    "UPDATE u1 200 3 9 4 8",
    "CHECK u1",
    "UNDO",
    "CHECK u1",
    "UPDATE u1 900 4 2 50 0",
    "CHECK u1",
    "UNDO",
    "STATS c",
])

add_case("05_func_delete_restore", "functional", "Delete, missing lookup, undo restore and repeat delete.", [
    add("d1", "js", 80, 4, 1, 25, 0),
    add("d2", "js", 90, 4, 1, 25, 0),
    "CHECK d1",
    "DEL d1",
    "CHECK d1",
    "RANK js 4 0",
    "UNDO",
    "CHECK d1",
    "RANK js 4 0",
    "DEL d1",
    "DEL d1",
    "UNDO",
])

add_case("06_func_rank_ties", "functional", "Ranking ties resolve by ascending id, with limits.", [
    add("zeta", "py", 100, 4, 2, 40, 0),
    add("alpha", "py", 100, 4, 2, 40, 0),
    add("mid", "py", 100, 4, 2, 40, 0),
    add("low", "cpp", 100, 3, 2, 5, 3),
    "CHECK low",
    "RANK * 10 0",
    "RANK py 2 100",
    "RANK * 0 0",
    "RANK * 8 96",
])

add_case("07_func_filter_language", "functional", "Language and minimum-score filters.", [
    add("p1", "py", 120, 4, 2, 20, 1),
    add("p2", "py", 50, 3, 2, 20, 0),
    add("j1", "js", 220, 4, 5, 10, 2),
    add("c1", "c", 20, 4, 1, 5, 0),
    add("x1", "cpp", 20, 2, 1, 50, 0),
    "RANK py 5 0",
    "RANK js 5 0",
    "STATS py",
    "STATS cpp",
    "STATS *",
])

add_case("08_func_stats", "functional", "Median, floor mean, extrema and flagged counts.", [
    add("s1", "py", 10, 4, 1, 50, 0),
    add("s2", "py", 20, 2, 1, 50, 0),
    add("s3", "py", 30, 4, 5, 9, 0),
    add("s4", "py", 40, 3, 2, 5, 2),
    add("s5", "py", 50, 4, 1, 20, 1),
    "STATS py",
    "STATS js",
    "STATS *",
])

add_case("09_func_cross_state", "functional", "Ranking and statistics across successive mutations.", [
    add("x1", "js", 300, 4, 2, 30, 0),
    add("x2", "js", 310, 4, 6, 30, 1),
    add("x3", "js", 320, 3, 2, 30, 0),
    "RANK js 3 0",
    "UPDATE x2 310 4 2 30 0",
    "RANK js 3 0",
    "STATS js",
    "DEL x1",
    "RANK js 2 0",
    "UNDO",
    "STATS js",
])

add_case("10_func_issue_categories", "functional", "Each category and all deductions together.", [
    add("clean", "py", 100, 4, 4, 10, 0),
    add("indent", "py", 100, 3, 1, 50, 0),
    add("docs", "py", 100, 4, 1, 9, 0),
    add("nest", "py", 100, 4, 7, 50, 0),
    add("unused", "py", 100, 4, 1, 50, 7),
    add("all", "py", 100, 0, 9, 0, 9),
    "CHECK clean",
    "CHECK indent",
    "CHECK docs",
    "CHECK nest",
    "CHECK unused",
    "CHECK all",
])

add_case("11_edge_empty", "boundary", "Empty and whitespace-only input produce no output.", ["", "   ", "\t", ""])

add_case("12_edge_thresholds", "boundary", "Exact metric and score-grade threshold sweeps.", [
    add("t1", "py", 1, 4, 4, 10, 0),
    add("t2", "py", 1, 2, 0, 10, 0),
    add("t3", "py", 1, 4, 4, 9, 0),
    add("t4", "py", 1, 4, 5, 10, 0),
    add("t5", "py", 1, 4, 6, 10, 0),
    add("t6", "py", 1, 4, 8, 10, 0),
    add("t7", "py", 1, 4, 9, 10, 0),
    add("t8", "py", 1, 4, 4, 10, 1),
    add("t9", "py", 1, 4, 4, 10, 6),
    add("t10", "py", 1, 3, 5, 0, 6),
    "CHECK t1",
    "CHECK t2",
    "CHECK t3",
    "CHECK t4",
    "CHECK t5",
    "CHECK t6",
    "CHECK t7",
    "CHECK t8",
    "CHECK t9",
    "CHECK t10",
    "RANK * 12 76",
    "RANK * 12 75",
    "RANK * 12 60",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero values, negative tokens and extreme bounds.", [
    add("z0", "c", 1, 0, 0, 0, 0),
    "CHECK z0",
    add("z1", "py", 0, 4, 1, 10, 0),
    add("z2", "py", -1, 4, 1, 10, 0),
    add("z3", "py", 100001, 4, 1, 10, 0),
    "ADD z4 py 10 17 1 10 0",
    "ADD z5 py 10 4 51 10 0",
    "ADD z6 py 10 4 1 101 0",
    "ADD z7 py 10 4 1 10 100",
    add("z8", "py", 100000, 16, 50, 100, 99),
    "CHECK z8",
    "RANK * 20 0",
    "STATS *",
])

add_case("14_edge_single_and_ties", "boundary", "Singleton statistics then a four-way tie.", [
    add("solo", "js", 1, 4, 1, 20, 0),
    "CHECK solo",
    "STATS js",
    "RANK js 1 0",
    add("tie4", "js", 2, 4, 1, 20, 0),
    add("tie3", "js", 3, 4, 1, 20, 0),
    add("tie2", "js", 4, 4, 1, 20, 0),
    add("tie1", "js", 5, 4, 1, 20, 0),
    "RANK js 10 100",
    "STATS js",
])

add_case("15_cf_early_exits", "control_flow", "Guard failures and QUIT terminating the stream early.", [
    "ADD",
    "ADD short",
    "UPDATE ghost 10 4 1 10 0",
    "DEL ghost",
    "CHECK ghost",
    add("ok1", "py", 12, 4, 2, 20, 0),
    "CHECK ok1 extra",
    "UNDO",
    "STATS py extra",
    "QUIT",
    "ADD after_quit py 1 4 1 10 0",
    "CHECK after_quit",
])

def threshold_case():
    lines = [add("c0", "py", 1, 3, 1, 10, 0), "CHECK c0"]
    for depth in range(0, 10):
        lines.append(add("n" + str(depth), "py", 10, 4, depth, 10, 0))
        lines.append("CHECK n" + str(depth))
    for docs in (0, 9, 10, 29, 30, 100):
        lines.append(add("d" + str(docs), "py", 10, 4, 1, docs, 0))
        lines.append("CHECK d" + str(docs))
    lines.append("STATS py")
    return lines

add_case("16_cf_loop_continue_break", "control_flow", "Dense blank/invalid rows skipped while loops continue.", threshold_case() + [
    "", "   ", "BOGUS x", "CHECK nope", add("after", "c", 5, 4, 1, 50, 0),
    "CHECK after", "RANK * 30 50", "STATS *",
])

add_case("17_cf_alternating_branches", "control_flow", "Repeated score transitions through A/B/C/D branches.", [
    add("branch", "cpp", 10, 4, 1, 50, 0),
    "CHECK branch",
    "UPDATE branch 10 4 5 50 0",
    "CHECK branch",
    "UPDATE branch 10 4 6 50 0",
    "CHECK branch",
    "UPDATE branch 10 3 9 0 9",
    "CHECK branch",
    "UNDO",
    "CHECK branch",
    "UPDATE branch 10 4 1 9 0",
    "CHECK branch",
    "UPDATE branch 10 4 1 10 0",
    "CHECK branch",
])

add_case("18_err_syntax_args", "error_handling", "Unknown words, arity, types and extra fields, then recovery.", [
    "NOPE",
    "ADD only",
    "ADD k py 10 4 1 10",
    "ADD k py 10 4 1 10 0 extra",
    "CHECK",
    "CHECK a b",
    "UPDATE k 10 4 1 10",
    "DEL",
    "DEL k extra",
    "UNDO 1",
    "RANK * 3",
    "RANK * x 0",
    "STATS",
    "STATS * extra",
    add("recover", "py", 20, 4, 1, 20, 0),
    "CHECK recover",
    "UNDO",
    "STATS *",
])

add_case("19_err_domain_recovery", "error_handling", "Bad ids, languages, ranges and duplicate recovery.", [
    "ADD bad/id py 10 4 1 10 0",
    "ADD ok py 10 4 1 10 0",
    "ADD ok2 rust 10 4 1 10 0",
    "ADD ok2 py 0 4 1 10 0",
    "ADD ok2 py 10 4 1 101 0",
    "ADD ok2 py 10 4 1 10 -1",
    "ADD ok2 py 10 4 1 10 0",
    "ADD ok2 py 10 4 1 10 0",
    "UPDATE absent 10 4 1 10 0",
    "UNDO",
    "CHECK ok2",
    "DEL ok",
    "UNDO",
    "CHECK ok",
    "RANK rust 3 0",
    "STATS rust",
    "RANK * 2 0",
])

def stress_scale():
    rng = random.Random(2026)
    lines = []
    langs = ["py", "js", "cpp", "c"]
    identifiers = []
    for i in range(40):
        file_id = "s" + str(i)
        identifiers.append(file_id)
        lines.append(add(file_id, langs[i % 4], 10 + i, rng.choice([2, 4, 3]), i % 10,
                         rng.randint(0, 60), rng.randint(0, 5)))
    active = list(identifiers)
    serial = 40
    for step in range(600):
        choice = rng.randint(0, 12)
        if choice <= 2 and active:
            lines.append("CHECK " + rng.choice(active))
        elif choice <= 4:
            lines.append("RANK " + rng.choice(["*"] + langs) + " " + str(rng.randint(0, 15)) + " " + str(rng.randint(0, 90)))
        elif choice <= 5:
            lines.append("STATS " + rng.choice(["*"] + langs))
        elif choice <= 7 and active:
            target = rng.choice(active)
            lines.append(update(target, rng.randint(1, 5000), rng.choice([0, 2, 3, 4]),
                                rng.randint(0, 20), rng.randint(0, 100), rng.randint(0, 20)))
        elif choice <= 8 and active:
            target = rng.choice(active)
            lines.append("DEL " + target)
            active.remove(target)
        elif choice <= 9:
            lines.append("UNDO")
        elif choice <= 10:
            file_id = "s" + str(serial)
            serial += 1
            lines.append(add(file_id, rng.choice(langs), rng.randint(1, 9000), rng.choice([2, 4, 6]),
                            rng.randint(0, 12), rng.randint(0, 100), rng.randint(0, 9)))
            active.append(file_id)
        elif choice <= 11:
            lines.append("")
        else:
            if active:
                target = rng.choice(active)
                lines.append("CHECK " + target)
    return lines

add_case("20_stress_scale", "stress", "Deterministic 640-command mixed scale workload.", stress_scale())

def stress_churn():
    rng = random.Random(2027)
    lines = []
    active = []
    serial = 0
    for step in range(560):
        mode = step % 14
        if mode == 0:
            lines.append("")
        elif mode == 1 and active:
            target = rng.choice(active)
            lines.append("CHECK " + target)
        elif mode == 2:
            lines.append("RANK " + rng.choice(["*", "py", "js", "cpp", "c"]) + " " +
                         str(rng.randint(0, 12)) + " " + str(rng.randint(0, 100)))
        elif mode == 3:
            lines.append("STATS " + rng.choice(["*", "py", "js", "cpp", "c"]))
        elif mode == 4 and active:
            target = rng.choice(active)
            lines.append("DEL " + target)
            active.remove(target)
        elif mode == 5:
            lines.append("UNDO")
        elif mode == 6 and active:
            target = rng.choice(active)
            lines.append(update(target, rng.randint(1, 10000), rng.choice([2, 4, 8]),
                                rng.randint(0, 15), rng.randint(0, 100), rng.randint(0, 12)))
        elif mode == 7:
            file_id = "q" + str(serial)
            serial += 1
            lines.append(add(file_id, rng.choice(["py", "js", "cpp", "c"]), rng.randint(1, 20000),
                             rng.choice([2, 4, 1]), rng.randint(0, 10), rng.randint(0, 100),
                             rng.randint(0, 10)))
            active.append(file_id)
        elif mode == 8:
            lines.append("UNDO")
        elif mode == 9 and active:
            target = rng.choice(active)
            lines.append("UPDATE " + target + " -1 4 1 10 0")
        elif mode == 10:
            lines.append("ADD bad/id py 10 4 1 10 0")
        elif mode == 11:
            lines.append("CHECK ghost")
        elif mode == 12:
            lines.append("CHECK " + rng.choice(active) if active else "CHECK ghost")
        else:
            lines.append("DEL ghost")
    return lines

add_case("21_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn.", stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p304_code_style_checker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
