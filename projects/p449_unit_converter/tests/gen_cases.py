"""Deterministic generator for the p449 unit-converter case corpus."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)

DIMS = ["length", "mass", "volume", "temp", "time"]
GOOD_UNITS = ["metre", "centimetre", "inch", "foot", "gram", "pound", "litre", "hour"]

BODY = {}


def add(cid, tag, desc, text):
    if not text.endswith("\n"):
        text += "\n"
    BODY[cid] = (tag, desc, text)


def conv(value, src, dst):
    return "CONVERT %d %s %s" % (value, src, dst)


add("01_smoke_basic", "smoke", "baseline stats and two conversions",
    "STATS\n" + conv(10000, "metre", "centimetre") + "\n" + conv(1, "kilogram", "gram") + "\nQUIT\n")

add("02_smoke_workflow", "smoke", "define, convert, history, undo round trip",
    "DEFINE chain length 201168 0\n" + conv(3, "chain", "metre") + "\nHISTORY 2\nREMOVE chain\nUNDO 1\nLIST length\nSTATS\n")

add("03_func_core_conversions", "functional", "builtin conversion matrix",
    "\n".join([
        conv(10000, "metre", "kilometre"),
        conv(10000000, "kilometre", "centimetre"),
        conv(2540, "inch", "centimetre"),
        conv(3048, "foot", "inch"),
        conv(45360, "pound", "gram"),
        conv(36000000, "hour", "second"),
        conv(37850, "gallon", "litre"),
        conv(0, "celsius", "fahrenheit"),
    ]) + "\nSTATS\n")

add("04_func_define_remove", "functional", "definition lifecycle with duplicate guard",
    "\n".join([
        "DEFINE fathom length 182880 0",
        "DEFINE fathom length 182880 0",
        "DEFINE celsius temp 1 0",
        "CONVERT 5 fathom metre",
        "REMOVE metre",
        "REMOVE fathom",
        "LIST length",
        "STATS",
    ]) + "\n")

add("05_func_batch", "functional", "batch conversions across several inputs",
    "BATCH centimetre metre 100 250 999 2000\nBATCH hour minute 1 2 3\nBATCH metre inch\nHISTORY 5\nSTATS\n")

add("06_func_history_undo", "functional", "mutation undo replays inverse operations",
    "\n".join([
        "DEFINE alpha length 1200 7",
        "DEFINE beta mass 3300 -9",
        "DEFINE gamma time 4400 11",
        "REMOVE alpha",
        "UNDO 2",
        "LIST",
        "UNDO 5",
        "STATS",
        "HISTORY 1",
    ]) + "\n")

add("07_func_list_dim", "functional", "dimension filtered listings and tie ordering",
    "\n".join([
        "DEFINE zed mass 10000 0",
        "DEFINE aaa mass 10000 0",
        "DEFINE mmm mass 5000 0",
        "LIST mass",
        "LIST temp",
        "LIST time",
    ]) + "\n")

add("08_func_scan_range", "functional", "inclusive factor range scans",
    "\n".join([
        "SCAN length 100 3048",
        "SCAN length 3049 9999",
        "SCAN mass 45360 45360",
        "SCAN time 0 10000",
        "SCAN temp 5556 20000",
    ]) + "\n")

add("09_func_stats_dims", "functional", "stats variants and dimension aggregate",
    "STATS\nSTATS dims\nDEFINE px length 3 0\nDEFINE dy time 7 0\nSTATS\nSTATS dims\nSTATS extra\n")

add("10_func_cross_state", "functional", "interleaved define/convert/remove/undo state",
    "\n".join([
        "DEFINE knot length 51444 0",
        conv(2, "knot", "metre"),
        "DEFINE knot length 51444 0",
        conv(-7, "knot", "inch"),
        "REMOVE knot",
        conv(1, "knot", "metre"),
        "UNDO 1",
        conv(1, "knot", "metre"),
        "HISTORY 4",
        "STATS",
    ]) + "\n")

add("11_edge_empty", "boundary", "blank and whitespace-only input",
    "   \n\n\t\n   \n")

add("12_edge_thresholds", "boundary", "exact bounds of factor, offset and value",
    "\n".join([
        "DEFINE tiny length 1 0",
        "DEFINE huge length 1000000 0",
        "DEFINE edge length 1000000 -1000000",
        "DEFINE edge2 length 1 1000000",
        "DEFINE over length 1000001 0",
        "DEFINE under length 0 0",
        conv(100000000, "tiny", "huge"),
        conv(-100000000, "huge", "tiny"),
        conv(100000001, "metre", "centimetre"),
        "SCAN length 1000000 1000000",
        "SCAN length 1 1",
    ]) + "\n")

add("13_edge_zero_neg_extremes", "boundary", "zeros, negatives and sign symmetry",
    "\n".join([
        conv(0, "metre", "inch"),
        conv(-1, "metre", "inch"),
        conv(-2540, "inch", "metre"),
        conv(-10000, "metre", "centimetre"),
        "DEFINE audit length 999983 -999999",
        conv(-12345, "audit", "metre"),
        conv(0, "audit", "audit"),
        "SCAN length -5 5",
    ]) + "\n")

add("14_edge_single_and_ties", "boundary", "single unit dimension plus equal factor ties",
    "\n".join([
        "DEFINE aaa volume 777 3",
        "DEFINE bbb volume 777 3",
        "DEFINE ccc volume 777 4",
        "DEFINE ddd temp 7 0",
        "LIST volume",
        "LIST temp",
        "SCAN volume 777 777",
        "STATS dims",
    ]) + "\n")

add("15_cf_early_exits", "control_flow", "QUIT short circuit and guard clauses",
    "\n".join([
        "CONVERT 10 metre inch",
        "CONVERT 10 metre",
        "CONVERT 10 metre inch extra",
        "BOGUS 1 2",
        "list",
        "QUIT",
        "CONVERT 5 foot inch",
    ]) + "\n")

add("16_cf_loop_continue_break", "control_flow", "loop skips and alternating branches",
    "\n".join([
        "DEFINE p1 length 111 1",
        "DEFINE p2 length 222 2",
        "DEFINE p3 length 333 3",
        "DEFINE p4 length 444 4",
        "DEFINE p5 length 555 5",
        "SCAN length 0 100",
        "SCAN length 222 444",
        "SCAN length 0 999",
        "BATCH length length 0 1 2 3 4 5 6 7 8 9 10 11 12 13",
        "BATCH p1 p3 5 10 15 20",
        "LIST",
    ]) + "\n")

add("17_err_syntax_args", "error_handling", "malformed tokens of every arity",
    "\n".join([
        "",
        "DEFINE",
        "DEFINE x length 10",
        "DEFINE x length 10 0 extra",
        "DEFINE 9bad length 10 0",
        "DEFINE good length ten 0",
        "DEFINE good length 10 zero",
        "REMOVE",
        "REMOVE 9bad",
        "CONVERT",
        "CONVERT 1 2 3",
        "HISTORY",
        "HISTORY x",
        "UNDO -1",
        "LIST bogus",
        "SCAN length 5",
        "SCAN bogus 1 2",
        "SCAN length 10 5",
        "STATS a b",
        "LIST",
    ]) + "\n")

add("18_err_domain_recovery", "error_handling", "unknown units and dimension mismatch then recovery",
    "\n".join([
        conv(5, "metre", "pound"),
        conv(5, "nope", "metre"),
        conv(5, "metre", "nope"),
        "REMOVE nope",
        "REMOVE metre",
        "DEFINE rescue length 2500 0",
        conv(4, "rescue", "metre"),
        conv(4, "rescue", "gram"),
        "UNDO 0",
        "UNDO 3",
        conv(4, "rescue", "metre"),
        "STATS",
    ]) + "\n")

# stress case 19: 600 deterministic commands over the builtin registry
stress_lines = ["STATS"]
counter = 0
while counter < 600:
    pick = RNG.randint(0, 9)
    value = RNG.randint(-90000, 90000)
    src = GOOD_UNITS[RNG.randint(0, len(GOOD_UNITS) - 1)]
    dst = GOOD_UNITS[RNG.randint(0, len(GOOD_UNITS) - 1)]
    if pick < 5:
        stress_lines.append(conv(value, src, dst))
    elif pick < 7:
        stress_lines.append("LIST " + DIMS[RNG.randint(0, 4)])
    elif pick < 9:
        stress_lines.append("STATS")
    else:
        stress_lines.append("SCAN length %d %d" % (RNG.randint(0, 5000), RNG.randint(5000, 40000000)))
    counter += 1
stress_lines.append("HISTORY 4")
add("19_stress_scale", "stress", "600 mixed commands over the builtin registry",
    "\n".join(stress_lines) + "\n")

# stress case 20: adversarial churn with interleaved undo and removal
churn = ["STATS"]
live = []
step = 0
while step < 500:
    pick = step % 7
    name = "u%03d" % (step % 97)
    if pick == 0:
        churn.append("DEFINE %s length %d %d" % (name, RNG.randint(1, 999999), RNG.randint(-5000, 5000)))
        live.append(name)
    elif pick == 1:
        churn.append(conv(RNG.randint(-5000, 5000), name, "metre"))
    elif pick == 2:
        churn.append("REMOVE " + name)
    elif pick == 3:
        churn.append("UNDO %d" % RNG.randint(0, 3))
    elif pick == 4:
        churn.append("LIST length")
    elif pick == 5:
        churn.append(conv(RNG.randint(-99999, 99999), "metre", "inch"))
    else:
        churn.append("HISTORY %d" % RNG.randint(0, 6))
    step += 1
churn.append("STATS")
add("20_stress_adversarial_churn", "stress", "500 interleaved churn commands with undo",
    "\n".join(churn) + "\n")


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    order = sorted(BODY.keys())
    cases = []
    for cid in order:
        tag, desc, text = BODY[cid]
        path = os.path.join(CASES, cid + ".in")
        handle = open(path, "w", encoding="utf-8")
        handle.write(text)
        handle.close()
        cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p449_unit_converter",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    out = open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8")
    out.write(json.dumps(manifest, indent=2) + "\n")
    out.close()
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
