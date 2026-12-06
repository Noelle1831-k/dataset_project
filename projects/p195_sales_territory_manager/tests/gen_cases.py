"""Deterministic generator for the sales territory semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
REGIONS = ["north", "south", "east", "west"]
CASES = []


def emit(cid, tag, desc, lines):
    """Register one case and stash its stdin text."""
    body = "\n".join(lines)
    if body:
        body += "\n"
    CASES.append({"id": cid, "tag": tag, "desc": desc, "body": body})


def build_smoke():
    emit("01_smoke_basic", "smoke", "Register two reps and two territories then query.", [
        "ADD_REP r1 Alice Smith",
        "ADD_REP r2 Bob Jones",
        "ADD_TERR t1 1000 north North Zone",
        "ADD_TERR t2 5000 south South Zone",
        "QUERY t1",
        "QUERY ALL",
    ])
    emit("02_smoke_workflow", "smoke", "Full assign-record-rank-stats workflow.", [
        "ADD_REP r1 Alice",
        "ADD_REP r2 Bob",
        "ADD_TERR t1 2000 north North",
        "ADD_TERR t2 8000 south South",
        "ASSIGN t1 r1",
        "ASSIGN t2 r2",
        "RECORD t1 1500",
        "RECORD t2 6000",
        "QUERY ALL",
        "RANK 2",
        "STATS",
        "QUERY REP r2",
    ])


def build_functional():
    emit("03_func_rep_lifecycle", "functional", "Rep add, duplicate, toggle, delete and lookup.", [
        "ADD_REP a Ann Lee",
        "ADD_REP b Ben Ortiz",
        "ADD_REP a Ann Again",
        "QUERY REP a",
        "SET_ACTIVE b 0",
        "QUERY REP b",
        "SET_ACTIVE b 1",
        "SET_ACTIVE b 2",
        "DEL_REP b",
        "QUERY REP b",
        "DEL_REP a",
        "DEL_REP a",
    ])
    emit("04_func_terr_crud", "functional", "Territory create, duplicate guard and listings.", [
        "ADD_TERR t1 5000 north North A",
        "ADD_TERR t2 0 south South B",
        "ADD_TERR t1 10 west Dup",
        "QUERY t1",
        "QUERY ALL",
        "ADD_TERR t3 -1 east Neg",
        "ADD_TERR t4 abc west Bad",
        "QUERY t9",
    ])
    emit("05_func_assign_conflict", "functional", "Assignment conflicts, inactive reps and unassign.", [
        "ADD_REP r1 Rita",
        "ADD_REP r2 Rob",
        "ADD_TERR t1 1000 n North",
        "ADD_TERR t2 2000 s South",
        "ASSIGN t1 r1",
        "ASSIGN t1 r2",
        "ASSIGN t9 r1",
        "ASSIGN t2 r9",
        "UNASSIGN t1",
        "ASSIGN t1 r2",
        "UNASSIGN t2",
        "SET_ACTIVE r2 0",
        "UNASSIGN t1",
        "SET_ACTIVE r2 0",
        "ASSIGN t2 r2",
        "QUERY REP r1",
    ])
    emit("06_func_record_adjust", "functional", "Sales records including negative corrections.", [
        "ADD_TERR t1 1000 n North",
        "ADD_TERR t2 2500 s South",
        "RECORD t1 400",
        "RECORD t1 600",
        "RECORD t1 -250",
        "RECORD t1 -800",
        "RECORD t2 0",
        "RECORD t9 5",
        "RECORD t1 abc",
        "RECORD t1 1000000000",
        "QUERY t1",
        "QUERY t2",
    ])
    emit("07_func_rank_ties", "functional", "Ranking ties, zero quota ordering and truncation.", [
        "ADD_TERR ta 1000 n A",
        "ADD_TERR tb 2000 n B",
        "ADD_TERR tc 0 n C",
        "ADD_TERR td 0 n D",
        "ADD_TERR te 4000 s E",
        "ADD_TERR tf 8000 s F",
        "RECORD ta 500",
        "RECORD tb 1000",
        "RECORD td 100",
        "RECORD te 3000",
        "RECORD tf 8000",
        "RANK 6",
        "RANK 2",
        "RANK 9",
    ])
    emit("08_func_stats_region", "functional", "Aggregate stats globally and per region.", [
        "ADD_TERR t1 1000 north N1",
        "ADD_TERR t2 3000 north N2",
        "ADD_TERR t3 2000 south S1",
        "ADD_TERR t4 4000 east E1",
        "ADD_REP r1 Alice",
        "ASSIGN t1 r1",
        "RECORD t1 800",
        "RECORD t2 1500",
        "RECORD t3 2000",
        "STATS",
        "STATS north",
        "STATS south",
        "STATS zzz",
    ])
    emit("09_func_undo_chain", "functional", "Chained undo, short history and replay after undo.", [
        "ADD_REP r1 A",
        "ADD_TERR t1 1000 n N",
        "ASSIGN t1 r1",
        "RECORD t1 100",
        "UNDO",
        "UNDO",
        "QUERY t1",
        "UNDO 5",
        "RECORD t9 1",
        "UNDO 0",
        "ADD_TERR t2 50 s S",
        "UNDO 2",
        "STATS",
    ])
    emit("10_func_cross_state", "functional", "Undo restores assignments and sales together.", [
        "ADD_REP r1 A",
        "ADD_REP r2 B",
        "ADD_TERR t1 1000 n N",
        "ADD_TERR t2 2000 s S",
        "ASSIGN t1 r1",
        "RECORD t1 900",
        "ASSIGN t2 r2",
        "RECORD t2 400",
        "QUERY ALL",
        "UNDO 2",
        "QUERY ALL",
        "UNDO 2",
        "QUERY t2",
        "QUERY REP r1",
        "RANK 2",
    ])
    emit("21_func_query_region", "functional", "Region scan filters, merges and reports.", [
        "ADD_TERR t1 1000 north N1",
        "ADD_TERR t2 2000 north N2",
        "ADD_TERR t3 3000 west W1",
        "ADD_REP r1 Alice",
        "ASSIGN t2 r1",
        "RECORD t2 500",
        "RECORD t1 250",
        "RECORD t3 1000",
        "QUERY REGION north",
        "QUERY REGION west",
        "QUERY REGION zzz",
        "STATS west",
    ])


def build_boundary():
    emit("11_edge_empty", "boundary", "Empty and whitespace-only stdin produces no output.", [
        "   ",
        "\t",
        "",
        "    ",
    ])
    emit("12_edge_thresholds", "boundary", "Exact quota, amount and rank thresholds.", [
        "ADD_TERR t0 0 n Zero",
        "ADD_TERR t1 1 n One",
        "ADD_TERR t2 2 n Two",
        "ADD_TERR t3 1000000 n Cap",
        "RECORD t0 0",
        "RECORD t1 1",
        "RECORD t2 1",
        "RECORD t3 1000000",
        "RANK 1",
        "RANK 4",
        "RANK 8",
        "RECORD t3 1",
        "QUERY t1",
        "QUERY t0",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Signed tokens, leading zeros and exact zero floors.", [
        "ADD_REP r0 Zed",
        "ADD_TERR t1 10 n N",
        "RECORD t1 0005",
        "RECORD t1 -5",
        "RECORD t1 -1",
        "RECORD t1 +7",
        "RECORD t1 -0",
        "RECORD t1 999999",
        "RECORD t1 -999999",
        "RECORD t1 1000000",
        "QUERY t1",
        "SET_ACTIVE r0 -0",
        "SET_ACTIVE r0 01",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single entity plus lexicographic tie ordering.", [
        "ADD_TERR t2 100 n B",
        "ADD_TERR t10 100 n C",
        "ADD_TERR t1 100 n A",
        "RECORD t2 50",
        "RECORD t10 50",
        "RECORD t1 50",
        "RANK 3",
        "RANK 1",
        "STATS",
        "QUERY ALL",
    ])


def build_control():
    emit("15_cf_early_exits", "control_flow", "Lowercase commands, blank lines and QUIT short-circuit.", [
        "   ",
        "add_rep r1 Alice",
        "ADD_TERR t1 100 n N",
        "",
        "query t1",
        "rank 1",
        "QUIT",
        "ADD_REP r9 Never",
        "QUERY ALL",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Filter loops skip non-matching rows and stop at limits.", [
        "ADD_TERR t1 1000 north N1",
        "ADD_TERR t2 2000 south S1",
        "ADD_TERR t3 3000 north N2",
        "ADD_TERR t4 4000 west W1",
        "ADD_TERR t5 5000 north N3",
        "ADD_TERR t6 6000 east E1",
        "RECORD t1 100",
        "RECORD t2 2000",
        "RECORD t3 500",
        "RECORD t4 1000",
        "RECORD t5 4500",
        "QUERY REGION north",
        "QUERY REGION south",
        "RANK 3",
        "RANK 2",
        "STATS north",
        "QUERY ALL",
    ])
    emit("22_cf_short_circuit", "control_flow", "Compound guards evaluated in a fixed order.", [
        "ADD_REP r1 Rita",
        "ADD_REP r2 Rob",
        "ADD_TERR t1 1000 n N",
        "ADD_TERR t2 2000 s S",
        "ASSIGN t1 r1",
        "DEL_REP r1",
        "SET_ACTIVE r1 0",
        "ASSIGN t2 r1",
        "ASSIGN t1 r2",
        "ASSIGN t2 r2",
        "SET_ACTIVE r2 0",
        "DEL_REP r2",
        "UNASSIGN t2",
        "ASSIGN t2 r2",
        "QUERY ALL",
    ])


def build_errors():
    emit("17_err_syntax_args", "error_handling", "Malformed commands, arg counts and identifier limits.", [
        "FROBULATE x",
        "ADD_REP",
        "ADD_REP only",
        "ADD_REP bad!id Name",
        "ADD_REP " + "z" * 40 + " TooLong",
        "ADD_TERR t1 100 n",
        "ADD_TERR t2 100 n N extra",
        "ASSIGN t1",
        "ASSIGN t1 r1 extra",
        "RECORD t1 1 2",
        "STATS north extra",
        "UNDO 1 2",
        "QUERY",
        "query rep",
    ])
    emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", [
        "ADD_TERR t1 10 n N",
        "RECORD t1 -1",
        "RECORD t1 1000001",
        "SET_ACTIVE missing 3",
        "RANK 0",
        "UNDO -1",
        "ADD_REP r1 Alice",
        "ASSIGN t1 r1",
        "RECORD t1 5",
        "QUERY t1",
        "UNDO 1",
        "RECORD t1 7",
        "STATS",
    ])


def build_stress():
    rng = random.Random(2026)
    out = []
    for i in range(40):
        out.append("ADD_REP rep%03d Agent %d" % (i, i))
    for i in range(120):
        tid = "t%03d" % i
        quota = rng.choice([0, 1000, 5000, 25000, 100000])
        out.append("ADD_TERR %s %d %s Zone %d" % (tid, quota, REGIONS[i % 4], i))
    for i in range(120):
        if i % 3 == 1:
            out.append("ASSIGN t%03d rep%03d" % (i, (i * 7) % 40))
    for i in range(180):
        tid = "t%03d" % rng.randint(0, 119)
        out.append("RECORD %s %d" % (tid, rng.randint(0, 20000)))
    for i in range(60):
        tid = "t%03d" % rng.randint(0, 119)
        out.append("QUERY %s" % tid)
    for i in range(20):
        out.append("QUERY REP rep%03d" % rng.randint(0, 39))
    for i in range(15):
        out.append("RANK %d" % rng.randint(1, 20))
    for i in range(10):
        out.append("STATS %s" % REGIONS[rng.randint(0, 3)])
    for i in range(20):
        out.append("UNASSIGN t%03d" % rng.randint(0, 119))
    for i in range(20):
        out.append("UNDO %d" % rng.randint(1, 3))
    for i in range(6):
        out.append("DEL_REP rep%03d" % rng.randint(0, 39))
    out.append("STATS")
    emit("19_stress_scale", "stress", "Six hundred deterministic mixed commands at scale.", out)

    rng = random.Random(2026)
    churn = []
    for step in range(240):
        rid = "c%02d" % (step % 12)
        tid = "k%02d" % (step % 18)
        pick = step % 10
        if pick == 0:
            churn.append("ADD_REP %s Worker %d" % (rid, step))
        elif pick == 1:
            churn.append("ADD_TERR %s %d %s Cell %d" % (tid, rng.randint(0, 5000), REGIONS[step % 4], step))
        elif pick == 2:
            churn.append("ASSIGN %s %s" % (tid, rid))
        elif pick == 3:
            churn.append("RECORD %s %d" % (tid, rng.randint(0, 9000)))
        elif pick == 4:
            churn.append("RECORD %s -%d" % (tid, rng.randint(0, 4000)))
        elif pick == 5:
            churn.append("UNDO %d" % rng.randint(1, 2))
        elif pick == 6:
            churn.append("QUERY %s" % tid)
        elif pick == 7:
            churn.append("UNASSIGN %s" % tid)
        elif pick == 8:
            churn.append("SET_ACTIVE %s %d" % (rid, rng.randint(0, 1)))
        else:
            churn.append("RANK %d" % rng.randint(1, 6))
    for step in range(60):
        churn.append("QUERY REP c%02d" % rng.randint(0, 11))
    for step in range(40):
        churn.append("STATS %s" % REGIONS[rng.randint(0, 3)])
    for step in range(40):
        churn.append("UNDO 1")
    churn.append("QUERY ALL")
    emit("20_stress_adversarial_churn", "stress", "Interleaved churn with undo storms.", churn)


def main():
    """Write every case input plus the manifest."""
    os.makedirs(CASE_DIR, exist_ok=True)
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    seen = set()
    manifest_cases = []
    for item in CASES:
        cid = item["id"]
        if cid in seen:
            raise SystemExit("duplicate case id: " + cid)
        seen.add(cid)
        name = cid + ".in"
        with open(os.path.join(CASE_DIR, name), "w", encoding="utf-8", newline="\n") as handle:
            handle.write(item["body"])
        manifest_cases.append({
            "id": cid,
            "tag": item["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
    tags = {}
    for item in CASES:
        tags[item["tag"]] = tags.get(item["tag"], 0) + 1
    required = ["smoke", "functional", "boundary", "control_flow", "error_handling", "stress"]
    for tag in required:
        if tags.get(tag, 0) < 1:
            raise SystemExit("missing tag coverage: " + tag)
    if len(CASES) < 20 or len(CASES) > 24:
        raise SystemExit("case count out of range: %d" % len(CASES))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p195_sales_territory_manager",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8", newline="\n") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d tags=%s" % (len(CASES), json.dumps(tags, sort_keys=True)))


if __name__ == "__main__":
    main()
