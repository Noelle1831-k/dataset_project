"""Generate the deterministic semantic-preservation corpus and manifest."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
TASK_ID = "p225_sales_performance_analyzer"
CASES = []


def add_case(case_id, tag, text, description):
    if not text.endswith("\n"):
        text += "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_text": text,
    })


def baseline():
    return "\n".join([
        "ADD 1 ann east 120000 4",
        "ADD 2 ben east 90000 3",
        "ADD 3 cara west 250000 10",
        "ADD 4 dan north 90000 5",
        "ADD 5 ann west 60000 2",
    ])


def stress_scale(rng):
    reps = ["ann", "ben", "cara", "dan", "eve", "finn"]
    regions = ["east", "west", "north", "south"]
    lines = []
    live = set()
    next_id = 1
    while len(lines) < 700:
        roll = rng.randint(1, 100)
        if roll <= 38 and len(live) < 110 and next_id <= 160:
            rid = next_id
            next_id += 1
            live.add(rid)
            lines.append("ADD %d %s %s %d %d" % (
                rid, rng.choice(reps), rng.choice(regions),
                rng.randint(100, 500000), rng.randint(1, 60)))
        elif roll <= 62 and live:
            rid = rng.choice(sorted(live))
            lines.append("UPDATE %d %d %d" % (rid, rng.randint(100, 400000), rng.randint(1, 50)))
        elif roll <= 76 and live:
            rid = rng.choice(sorted(live))
            live.discard(rid)
            lines.append("DEL %d" % rid)
        elif roll <= 88:
            lines.append("UNDO")
        elif roll <= 92:
            lines.append("LIST %s" % rng.choice(regions))
        elif roll <= 96:
            lines.append("RANK %d %s" % (rng.randint(1, 8), rng.choice(regions)))
        elif roll <= 98:
            lines.append("STATS %s" % rng.choice(regions))
        else:
            lines.append("GET %d" % rng.randint(1, 160))
    return "\n".join(lines)


def stress_churn(rng):
    reps = ["ann", "ben", "cara", "dan"]
    regions = ["east", "west", "north"]
    lines = ["ADD 1 ann east 100000 5", "ADD 2 ben west 200000 7"]
    live = {1, 2}
    next_id = 3
    while len(lines) < 620:
        roll = rng.randint(1, 100)
        if roll <= 26 and len(live) < 45:
            rid = next_id
            next_id += 1
            live.add(rid)
            lines.append("ADD %d %s %s %d %d" % (
                rid, rng.choice(reps), rng.choice(regions),
                rng.randint(100, 99999), rng.randint(1, 30)))
        elif roll <= 48 and live:
            rid = rng.choice(sorted(live))
            lines.append("UPDATE %d %d %d" % (rid, rng.randint(100, 150000), rng.randint(1, 25)))
        elif roll <= 62 and live:
            rid = rng.choice(sorted(live))
            live.discard(rid)
            lines.append("DEL %d" % rid)
        elif roll <= 78:
            lines.append("UNDO")
        elif roll <= 84:
            lines.append("LIST %s %d %d" % (rng.choice(regions), 5000, 120000))
        elif roll <= 90:
            lines.append("RANK %d" % rng.randint(1, 6))
        elif roll <= 94:
            lines.append("STATS")
        elif roll <= 97:
            lines.append("GET %d" % rng.randint(1, 50))
        else:
            lines.append(rng.choice(["UPDATE", "DEL 999", "ADD 1 ann east 1 1", "BOGUS"]))
    return "\n".join(lines)


add_case("01_smoke_basic", "smoke",
         "\n".join(["ADD 1 ann east 120000 4", "GET 1", "LIST", "STATS", "QUIT"]),
         "Add one record, read it back, list the ledger and print statistics.")
add_case("02_smoke_workflow", "smoke",
         baseline() + "\nUPDATE 2 95000 4\nDEL 4\nUNDO\nRANK 3\nSTATS west\n",
         "Short CRUD workflow with one delete, one undo and a regional ranking.")

add_case("03_func_add_get", "functional",
         baseline() + "\nGET 3\nGET 5\nGET 2\nLIST south\n",
         "Direct lookups across regions including an unknown region listing.")
add_case("04_func_update_del", "functional",
         baseline() + "\nUPDATE 1 180000 6\nGET 1\nUPDATE 1 180000 6\nDEL 1\nDEL 1\nLIST\n",
         "Idempotent update, delete of an existing record and repeated delete error.")
add_case("05_func_list_filters", "functional",
         baseline() + "\nLIST east\nLIST west\nLIST east 90000 120000\nLIST east 120000 120000\nLIST north 0 100000\n",
         "Region filters and inclusive amount range scans.")
add_case("06_func_rank_ties", "functional",
         "\n".join([
             "ADD 1 ann east 100000 4", "ADD 2 ben east 100000 4",
             "ADD 3 cara east 100000 5", "ADD 4 dan east 100000 5",
             "ADD 5 eve east 50000 9", "RANK 4", "RANK 2", "RANK 9",
         ]),
         "Ranking honours total desc, units desc and representative name asc.")
add_case("07_func_stats_median", "functional",
         "\n".join([
             "ADD 1 ann east 100000 1", "ADD 2 ben east 200000 2",
             "ADD 3 cara east 300000 3", "ADD 4 dan east 400000 4",
             "STATS", "STATS east", "DEL 1", "STATS",
         ]),
         "Integer mean and lower median for even and odd populations.")
add_case("08_func_undo_chain", "functional",
         "\n".join([
             "ADD 1 ann east 100000 2", "UPDATE 1 130000 3", "DEL 1",
             "UNDO", "UNDO", "UNDO", "UNDO", "GET 1",
         ]),
         "Nested undo chain replays ADD, UPDATE and DEL inverses in order.")
add_case("09_func_cross_state", "functional",
         baseline() + "\nUPDATE 3 300000 12\nDEL 1\nRANK 2\nUNDO\nUNDO\nSTATS\nLIST\n",
         "Cross-command state: mutations, ranking and statistics share one ledger.")
add_case("10_func_region_rank", "functional",
         "\n".join([
             "ADD 1 ann east 100000 2", "ADD 2 ben east 300000 6",
             "ADD 3 cara west 300000 6", "ADD 4 dan west 50000 1",
             "ADD 5 eve north 400000 8", "RANK 2 east", "RANK 2 west", "STATS north",
         ]),
         "Regional rankings exclude other regions and rescan on every query.")

add_case("11_edge_empty", "boundary", "\n   \n\t\n\n",
         "Whitespace-only stdin produces no output and a zero exit code.")
add_case("12_edge_thresholds", "boundary",
         "\n".join([
             "ADD 1 ann east 100 1", "ADD 2 ben east 100000000 1000000",
             "ADD 3 cara west 100000000 1", "LIST east 100 100",
             "LIST east 99 100", "LIST east 100000000 100000000",
             "RANK 1", "RANK 1000", "STATS", "UPDATE 1 100 1",
         ]),
         "Exact amount and unit boundaries, inclusive range edges and k limits.")
add_case("13_edge_zero_neg_extremes", "boundary",
         "\n".join([
             "ADD 0 ann east 1000 1", "ADD 1 ann east 0 1",
             "ADD 2 ann east -500 3", "ADD 3 ann east 1000 -2",
             "ADD 4 ann east 1000 0", "ADD 5 ann east 100 1",
             "UPDATE 5 -1 2", "GET -5", "LIST east -1 50",
             "RANK -1", "STATS", "GET 5",
         ]),
         "Zero, negative and signed tokens never mutate state and yield ERR codes.")
add_case("14_edge_single_and_ties", "boundary",
         "\n".join([
             "ADD 7 solo north 777 3", "STATS", "STATS north", "RANK 3",
             "ADD 8 apple north 777 3", "ADD 9 zebra north 777 3",
             "RANK 3 north", "LIST north", "GET 7",
         ]),
         "Single-record statistics plus full three-way ranking ties.")
add_case("21_edge_id_extremes", "boundary",
         "\n".join([
             "ADD 1 lowest east 100 1", "ADD 999999 highest west 99999999 999999",
             "LIST", "RANK 2", "STATS",
             "DEL 999999", "UNDO", "GET 999999", "UPDATE 1 100000000 1000000",
             "LIST west 99999999 99999999",
         ]),
         "Identity extremes at both identifier bounds with range scans.")

add_case("15_cf_early_exits", "control_flow",
         "\n".join([
             "", "LIST", "BOGUS 1 2", "QUIT", "ADD 1 ann east 1000 2", "STATS",
         ]),
         "Blank lines are skipped, unknown commands error out, QUIT ends input early.")
add_case("16_cf_loop_continue_break", "control_flow",
         "\n".join([
             "ADD 1 ann east 100 1", "ADD 2 ben east 99999 2",
             "ADD 3 cara west 50000 5", "ADD 4 dan east 100000 7",
             "ADD 5 eve north 200 3", "LIST east 100 50000",
             "LIST east 100001 200000", "RANK 2", "STATS west", "LIST west 0 0",
         ]),
         "Filter loops skip non-matching records and ranges that match nothing.")

add_case("17_err_syntax_args", "error_handling",
         "\n".join([
             "ADD", "ADD 1 ann east 100", "ADD 1 ann east 100 2 extra",
             "GET", "GET one", "LIST east 5", "LIST east 1 2 3",
             "RANK 0", "RANK 1001", "STATS east west", "UNDO 4", "",
             "ADD 1 ann east 1000 2", "GET 1",
         ]),
         "Malformed arity, non-integer ids and bad command arguments each yield ERR.")
add_case("18_err_domain_recovery", "error_handling",
         "\n".join([
             "ADD 1 ann east 1000 2", "ADD 1 ben west 2000 3", "UPDATE 9 1000 1",
             "DEL 9", "UNDO", "UNDO", "GET 1", "UPDATE 1 1200 3",
             "DEL 1", "UNDO", "STATS", "LIST", "GET 1",
         ]),
         "Duplicate, missing and empty-history errors are followed by valid recovery.")
add_case("22_err_mixed_guards", "error_handling",
         "\n".join([
             "ADD 1 ann east 1000 2", "UPDATE 1 bad 3", "UPDATE 1 1000 bad",
             "ADD bad ann east 1000 2", "ADD 2 bad!name east 1000 2",
             "ADD 3 ann east! 1000 2", "GET 2", "DEL 2", "RANK 1",
             "UNDO", "UNDO", "LIST", "STATS",
         ]),
         "Compound guards reject bad fields while the ledger stays consistent.")

add_case("19_stress_scale", "stress", stress_scale(random.Random(2026)),
         "700 deterministic mixed mutations and queries over a growing ledger.")
add_case("20_stress_adversarial_churn", "stress", stress_churn(random.Random(2026)),
         "620 interleaved add/update/delete/undo queries with malformed noise.")


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["_text"])
        manifest_cases.append({k: v for k, v in case.items() if not k.startswith("_")})
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    path = os.path.join(BASE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    tags = {}
    for case in CASES:
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
    print("wrote %d cases: %s" % (len(CASES), json.dumps(tags, sort_keys=True)))


if __name__ == "__main__":
    main()
