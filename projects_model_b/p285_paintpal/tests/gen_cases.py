import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES_DIR = os.path.join(ROOT, "tests", "cases")
BRUSHES = ["PENCIL", "INK", "AIRBRUSH", "MARKER", "CHALK"]
BLENDS = ["NORMAL", "MULTIPLY", "SCREEN", "OVERLAY"]
SORTS = ["opacity_desc", "size_asc", "id_asc", "recent"]
RNG = random.Random(7777)
CASES = []


def put(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    })


def stroke_line(ident, brush, size, opacity, blend):
    return "ADD %s %s %d %d %s" % (ident, brush, size, opacity, blend)


def pick_opacity(rng):
    special = [0, 2499, 2500, 7499, 7500, 9999, 10000]
    return rng.choice(special) if rng.randrange(4) == 0 else rng.randrange(0, 10001)


put("01_smoke_basic", "smoke", "Two strokes, one recent filter, and a report.",
    ["ADD wash PENCIL 24 1800 NORMAL",
     "ADD sky AIRBRUSH 96 6400 SCREEN",
     "FILTER sort=recent",
     "REPORT", "EXIT"])
put("02_smoke_workflow", "smoke", "Mutation chain followed by a two-step rollback.",
    ["ADD base MARKER 48 9000 NORMAL",
     "ADD accent CHALK 12 4400 OVERLAY",
     "UPDATE accent opacity=7600 size=18",
     "REMOVE base", "ROLLBACK 2",
     "FILTER limit=5", "REPORT", "EXIT"])
put("03_func_add_update", "functional", "Every updatable field and ID ordering.",
    [stroke_line("a1", "PENCIL", 10, 1200, "NORMAL"),
     stroke_line("b2", "INK", 220, 8300, "MULTIPLY"),
     stroke_line("c3", "MARKER", 64, 5000, "OVERLAY"),
     "UPDATE a1 size=33 opacity=4000 blend=SCREEN",
     "UPDATE b2 blend=NORMAL",
     "UPDATE c3 opacity=7499",
     "FILTER sort=id_asc limit=10", "REPORT", "EXIT"])
put("04_func_remove_recent", "functional", "Remove and re-add changes recent ordering.",
    [stroke_line("old", "CHALK", 8, 3000, "NORMAL"),
     stroke_line("mid", "AIRBRUSH", 180, 6000, "SCREEN"),
     "REMOVE old",
     "ADD old INK 18 2400 OVERLAY",
     "FILTER sort=recent",
     "FILTER brush=INK",
     "REPORT", "EXIT"])
put("05_func_filter_modes", "functional", "All four sort modes plus limits and ranges.",
    [stroke_line("z9", "MARKER", 40, 6000, "MULTIPLY"),
     stroke_line("a1", "MARKER", 90, 6000, "SCREEN"),
     stroke_line("m5", "PENCIL", 40, 8000, "NORMAL"),
     stroke_line("q7", "INK", 12, 3000, "OVERLAY"),
     "FILTER sort=opacity_desc limit=3",
     "FILTER sort=size_asc limit=4",
     "FILTER sort=id_asc",
     "FILTER sort=recent limit=2",
     "FILTER min=3000 max=6000 sort=id_asc",
     "EXIT"])
put("06_func_rollback_chain", "functional", "Nested rollback lengths and history truncation.",
    [stroke_line("r1", "PENCIL", 5, 1000, "NORMAL"),
     stroke_line("r2", "INK", 45, 9000, "MULTIPLY"),
     "UPDATE r1 opacity=8000 blend=SCREEN",
     "REMOVE r2",
     "ROLLBACK 1", "FILTER sort=id_asc", "REPORT",
     "ROLLBACK 2", "FILTER", "REPORT",
     "ROLLBACK 0", "REPORT", "EXIT"])
put("07_func_threshold_policy", "functional", "Policy boundaries for opacity and size alerts.",
    [stroke_line("lo0", "PENCIL", 1, 0, "NORMAL"),
     stroke_line("lo1", "PENCIL", 256, 2499, "NORMAL"),
     stroke_line("eq1", "INK", 257, 2500, "MULTIPLY"),
     stroke_line("hi0", "INK", 300, 7499, "SCREEN"),
     stroke_line("hi1", "MARKER", 512, 7500, "OVERLAY"),
     stroke_line("max", "CHALK", 400, 10000, "NORMAL"),
     "FILTER min=2500 max=7500 sort=opacity_desc",
     "REPORT", "EXIT"])
put("08_func_median_even", "functional", "Even-sample median and nearest-rank percentile.",
    [stroke_line("p1", "PENCIL", 10, 1000, "NORMAL"),
     stroke_line("p2", "PENCIL", 20, 3000, "NORMAL"),
     stroke_line("p3", "PENCIL", 30, 6000, "NORMAL"),
     stroke_line("p4", "PENCIL", 40, 9000, "NORMAL"),
     "REPORT", "REMOVE p2", "REPORT",
     "ADD p5 CHALK 50 5000 OVERLAY",
     "REPORT", "EXIT"])
put("09_func_filter_bounds", "functional", "Empty and inclusive filter bounds; zero limit.",
    [stroke_line("f1", "AIRBRUSH", 100, 2500, "NORMAL"),
     stroke_line("f2", "AIRBRUSH", 200, 5000, "SCREEN"),
     stroke_line("f3", "CHALK", 300, 7500, "MULTIPLY"),
     "FILTER brush=AIRBRUSH min=2500 max=2500",
     "FILTER min=2501 max=7499 sort=size_asc",
     "FILTER min=7501 max=10000",
     "FILTER limit=0 sort=id_asc",
     "FILTER blend=MULTIPLY",
     "EXIT"])
put("10_func_cross_state", "functional", "Cross-command state, removal, rollback, and report.",
    [stroke_line("x1", "INK", 75, 4200, "OVERLAY"),
     stroke_line("x2", "MARKER", 150, 7800, "MULTIPLY"),
     "UPDATE x1 size=80 opacity=2600",
     "ADD x3 PENCIL 20 9000 SCREEN",
     "REMOVE x2",
     "FILTER sort=recent",
     "ROLLBACK 1",
     "UPDATE x3 opacity=1000",
     "REMOVE x1",
     "ROLLBACK 3",
     "FILTER sort=id_asc",
     "REPORT", "EXIT"])
put("11_edge_empty", "boundary", "Empty registry reports and filters with no rows.",
    ["", "   ", "REPORT", "FILTER", "FILTER limit=0",
     "ROLLBACK 0", "REPORT", "FILTER brush=INK", "EXIT"])
put("12_edge_thresholds", "boundary", "Exact <, <=, and == threshold sweeps.",
    [stroke_line("t2499", "PENCIL", 256, 2499, "NORMAL"),
     stroke_line("t2500", "PENCIL", 257, 2500, "NORMAL"),
     stroke_line("t7499", "INK", 256, 7499, "MULTIPLY"),
     stroke_line("t7500", "INK", 257, 7500, "MULTIPLY"),
     "FILTER min=2499 max=2500 sort=opacity_desc",
     "FILTER min=2500 max=7500 sort=opacity_desc",
     "FILTER min=7500 max=10000 sort=opacity_desc",
     "REPORT", "EXIT"])
put("13_edge_zero_neg_extremes", "boundary", "Zero minima, negative inputs, and oversized values.",
    ["ADD zero INK 1 0 NORMAL",
     "ADD tiny PENCIL 2 1 OVERLAY",
     "ADD bad1 INK -1 5000 NORMAL",
     "ADD bad2 INK 20 -1 NORMAL",
     "ADD bad3 INK 0 10000 NORMAL",
     "ADD bad4 CHALK 513 10000 NORMAL",
     "ADD bad5 MARKER 10 10001 NORMAL",
     "ROLLBACK 99999",
     "FILTER min=0 max=1 sort=opacity_desc",
     "REPORT", "EXIT"])
put("14_edge_single_and_ties", "boundary", "Single-record stats and total-order tie breaks.",
    ["ADD solo CHALK 256 2500 MULTIPLY",
     "REPORT",
     "ADD tieb INK 256 2500 MULTIPLY",
     "ADD tiea PENCIL 256 2500 MULTIPLY",
     "FILTER sort=opacity_desc limit=2",
     "FILTER sort=size_asc limit=1",
     "FILTER sort=recent",
     "REMOVE solo", "REPORT", "EXIT"])
put("15_cf_early_exits", "control_flow", "EXIT argument guard short-circuits the loop.",
    ["ADD keep INK 30 6200 NORMAL",
     "FILTER sort=id_asc",
     "EXIT trailing-argument",
     "ADD ignored PENCIL 4 1000 NORMAL",
     "REPORT"])
put("16_cf_loop_continue_break", "control_flow", "Blank lines continue, errors recover, QUIT breaks.",
    ["", "BOGUS", "", "REPORT",
     "ADD guard PENCIL 40 7000 SCREEN",
     "UPDATE guard blend=",
     "FILTER",
     "QUIT",
     "ADD after_quit CHALK 7 2000 NORMAL"])
put("17_err_syntax_args", "error_handling", "Malformed arity and tokens followed by recovery.",
    ["NOPE",
     "ADD only_id",
     "ADD too many PENCIL 1 2 NORMAL",
     "UPDATE",
     "FILTER stray",
     "REPORT extra",
     "ADD recover INK 22 3300 OVERLAY",
     "UPDATE recover",
     "FILTER sort=id_asc", "REPORT", "EXIT"])
put("18_err_domain_recovery", "error_handling", "Domain validation failures then valid recovery.",
    ["ADD bad!id PENCIL 10 5000 NORMAL",
     "ADD this_identifier_is_far_too_long INK 10 5000 NORMAL",
     "ADD wrongbrush ROUND 10 5000 NORMAL",
     "ADD wrongsize INK 999 5000 NORMAL",
     "ADD wrongopacity INK 10 12000 NORMAL",
     "ADD wrongblend INK 10 5000 GLOW",
     "ADD dup INK 10 5000 NORMAL",
     "ADD dup INK 10 5000 NORMAL",
     "UPDATE missing size=10",
     "UPDATE dup nope=7",
     "UPDATE dup size=8 size=9",
     "UPDATE dup blend=BAD",
     "REMOVE absent",
     "ROLLBACK -1",
     "ADD good MARKER 120 4500 SCREEN",
     "UPDATE good opacity=7499",
     "FILTER brush=MARKER", "REPORT", "EXIT"])

stress_lines = []
for index in range(150):
    ident = "s%03d" % index
    stress_lines.append(stroke_line(
        ident, RNG.choice(BRUSHES), RNG.randrange(1, 513),
        pick_opacity(RNG), RNG.choice(BLENDS)))
for index in range(150):
    ident = "s%03d" % RNG.randrange(150)
    fields = []
    for field in RNG.sample(["size", "opacity", "blend"], RNG.randrange(1, 4)):
        if field == "size":
            fields.append("size=%d" % RNG.randrange(1, 513))
        elif field == "opacity":
            fields.append("opacity=%d" % pick_opacity(RNG))
        else:
            fields.append("blend=%s" % RNG.choice(BLENDS))
    stress_lines.append("UPDATE %s %s" % (ident, " ".join(fields)))
for _ in range(150):
    opts = []
    if RNG.randrange(2):
        opts.append("brush=" + RNG.choice(BRUSHES))
    if RNG.randrange(2):
        opts.append("blend=" + RNG.choice(BLENDS))
    low, high = sorted([RNG.randrange(10001), RNG.randrange(10001)])
    if RNG.randrange(2):
        opts.append("min=%d" % low)
    if RNG.randrange(2):
        opts.append("max=%d" % high)
    opts.append("sort=" + RNG.choice(SORTS))
    if RNG.randrange(2):
        opts.append("limit=%d" % RNG.randrange(51))
    ordered = []
    if "min=" in " ".join(opts):
        ordered.append("min=%d" % low)
    if "max=" in " ".join(opts):
        ordered.append("max=%d" % high)
    for token in opts:
        if not token.startswith(("min=", "max=")):
            ordered.append(token)
    stress_lines.append("FILTER " + " ".join(ordered))
for _ in range(50):
    stress_lines.append("REPORT")
for index in range(30):
    stress_lines.append("REMOVE s%03d" % RNG.randrange(150))
for _ in range(20):
    stress_lines.append("ROLLBACK %d" % RNG.randrange(6))
stress_lines.extend(["REPORT", "FILTER sort=recent limit=20", "EXIT"])
put("19_stress_scale", "stress", "550 deterministic commands across scale and state.",
    stress_lines)

churn = []
for index in range(54):
    current = "c%02d" % (index % 24)
    churn.append(stroke_line(current, RNG.choice(BRUSHES),
                             RNG.randrange(1, 513), pick_opacity(RNG),
                             RNG.choice(BLENDS)))
    target = "c%02d" % RNG.randrange(24)
    churn.append("UPDATE %s opacity=%d" % (target, pick_opacity(RNG)))
    victim = "c%02d" % RNG.randrange(24)
    churn.append("REMOVE %s" % victim)
    churn.append("FILTER sort=%s limit=%d" %
                 (RNG.choice(SORTS), RNG.randrange(6)))
    if index % 4 == 0:
        churn.append("ROLLBACK %d" % RNG.randrange(4))
    if index % 9 == 0:
        churn.append("REPORT")
churn.extend(["REPORT", "FILTER sort=recent limit=10", "EXIT"])
put("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback churn.",
    churn)

os.makedirs(CASES_DIR, exist_ok=True)
manifest_cases = []
for case in CASES:
    in_name = case["id"] + ".in"
    with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
        handle.write("\n".join(case["lines"]) + "\n")
    manifest_cases.append({
        "id": case["id"],
        "tag": case["tag"],
        "in_file": "cases/" + in_name,
        "out_file": "cases/" + case["id"] + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": case["description"],
    })
manifest = {
    "schema_version": "2.0",
    "task_id": "p285_paintpal",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES), "cases")
