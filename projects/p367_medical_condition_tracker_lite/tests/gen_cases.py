"""Deterministic case generator for the medical condition tracker."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)
SYMPTOMS = ["cough", "fever", "rash", "nausea", "wheeze", "itch", "pain", "chills"]
NAMES = ["Migraine", "Asthma", "Eczema", "Anxiety", "Insomnia", "Arthritis", "Rhinitis",
         "Gastritis", "Psoriasis", "Tinnitus", "Vertigo", "Anaemia"]

CASES = []


def case(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "desc": desc, "lines": lines})


def pair(seed, idx):
    return NAMES[(seed + idx) % len(NAMES)], SYMPTOMS[(seed * 3 + idx) % len(SYMPTOMS)]


def basic_cases():
    case("01_smoke_basic", "smoke", "single add plus list and stats",
         ["ADD Migraine 6 45 throbbing", "LIST", "STATS", "QUIT"])
    case("02_smoke_workflow", "smoke", "log, resolve, list and undo round trip",
         ["ADD Asthma 4 30 wheeze", "LOG 1 5 35 wheeze", "RESOLVE 1",
          "LIST RESOLVED", "STATS ALL", "UNDO", "LIST ALL", "UNDO"])


def functional_cases():
    case("03_func_add_list", "functional", "create, duplicate guard and list filters",
         ["ADD Migraine 6 45 throbbing", "ADD Asthma 4 30 wheeze", "ADD Eczema 2 15 itch",
          "ADD Migraine 9 10 throbbing", "LIST", "LIST ALL", "LIST RESOLVED", "RANK 3 ALL"])
    case("04_func_log_trend", "functional", "log entries drive trend windows and deltas",
         ["ADD Migraine 3 20 throbbing", "LOG 1 5 25 throbbing", "LOG 1 2 10 nausea",
          "LOG 1 9 40 nausea", "TREND 1", "TREND 1 2", "TREND 1 1",
          "UPDATE 1 7 55", "LOG 1 1 5 nausea", "TREND 1 3"])
    case("05_func_update_resolve", "functional", "update then resolve; logging on resolved stays inert",
         ["ADD Anxiety 5 40 racing", "ADD Insomnia 8 90 sleepless", "UPDATE 1 6 45",
          "RESOLVE 1", "RESOLVE 1", "LIST RESOLVED", "LIST ALL",
          "LOG 1 3 20 racing", "LIST ALL", "UPDATE 1 2 10", "LIST ALL"])
    case("06_func_delete_readd", "functional", "delete frees the name but never the id",
         ["ADD Alpha 1 10 x", "ADD Beta 2 20 y", "DEL 1", "ADD Gamma 3 30 z",
          "LIST ALL", "DEL 2", "ADD Beta 4 40 y", "LIST ALL", "DEL 9", "STATS"])
    case("07_func_rank_ties", "functional", "multi key ranking and k truncation",
         ["ADD Alpha 5 100 a", "ADD Beta 5 100 b", "ADD Gamma 5 200 c",
          "ADD Delta 8 10 d", "ADD Epsilon 5 100 e", "RANK 3", "RANK 10",
          "RANK 2 ACTIVE", "RESOLVE 4", "RANK 3 RESOLVED", "RANK 5 RESOLVED", "RANK 1000 ALL"])
    case("08_func_stats_aggregates", "functional", "floored means, empty selection and top row",
         ["ADD Alpha 1 7 x", "ADD Beta 2 11 y", "ADD Gamma 3 13 z",
          "STATS RESOLVED", "LOG 1 4 20 x", "LOG 2 6 30 y", "STATS", "STATS ACTIVE",
          "RESOLVE 3", "STATS RESOLVED", "STATS ALL"])
    case("09_func_undo_chain", "functional", "five stacked undos rebuild every intermediate state",
         ["ADD Migraine 4 30 throbbing", "LOG 1 6 40 throbbing", "UPDATE 1 2 15",
          "RESOLVE 1", "DEL 1", "LIST ALL", "UNDO", "LIST ALL", "UNDO", "LIST ALL",
          "UNDO", "LIST ALL", "UNDO", "TREND 1", "LIST ALL", "UNDO", "UNDO"])
    case("10_func_cross_state", "functional", "commands interleave without losing invariants",
         ["ADD Rhinitis 3 25 sneeze", "ADD Vertigo 7 60 dizzy", "LOG 2 9 75 dizzy",
          "RANK 2", "RESOLVE 1", "STATS ALL", "UPDATE 2 1 5", "TREND 2",
          "DEL 1", "UNDO", "RANK 2 ALL", "STATS ACTIVE", "ADD Tinnitus 4 20 ring",
          "TREND 2 2", "LIST ALL"])


def boundary_cases():
    case("11_edge_empty", "boundary", "blank lines and whitespace only input",
         ["", "   ", "\t", "", "   LIST   ", ""])
    case("12_edge_thresholds", "boundary", "exact inclusive limits and off by one rejects",
         ["ADD Zero 0 0 z", "ADD Max 10 100000 m", "LIST ALL", "RANK 1", "RANK 1000",
          "RANK 0", "RANK 1001", "ADD Bad 11 5 x", "ADD Bad2 -1 5 x",
          "ADD Bad3 5 100001 x", "TREND 1 0", "TREND 1 101", "TREND 1 100",
          "LOG 2 10 100000 m", "TREND 2"])
    case("13_edge_zero_neg_extremes", "boundary", "signed zero, plus signs, leading zeros, huge ints",
         ["ADD Zero 0 0 z", "LOG 1 -0 +0 z", "TREND 1", "ADD Plus +3 +15 zz",
          "LIST ALL", "ADD Lead 007 000120 lead", "TREND 3", "ADD Huge 5 999999999999999999999 x",
          "ADD Huge2 999999999 x", "DEL -3", "RANK -0", "STATS ALL"])
    case("14_edge_single_and_ties", "boundary", "single record, zero logs and full tie groups",
         ["ADD Solo 5 50 ache", "LIST ALL", "RANK 5", "STATS", "TREND 1",
          "ADD T1 5 50 a", "ADD T2 5 50 b", "ADD T3 5 50 c", "RANK 4 ALL",
          "STATS ALL", "TREND 1 100"])
    case("15_edge_filter_matrix", "boundary", "filter token matrix across list, rank and stats",
         ["ADD A 3 30 x", "ADD B 5 50 y", "ADD C 1 10 z", "RESOLVE 2",
          "LIST ACTIVE", "LIST RESOLVED", "LIST ALL", "LIST active", "LIST bogus",
          "RANK 5 ACTIVE", "RANK 5 RESOLVED", "RANK 5 ALL", "STATS ACTIVE",
          "STATS RESOLVED", "STATS ALL", "LIST", "STATS"])


def control_cases():
    case("16_cf_early_exits", "control_flow", "QUIT terminates mid stream and ignores trailing lines",
         ["ADD Alpha 1 10 a", "LIST ALL", "QUIT", "ADD Beta 2 20 b", "LIST ALL",
          "STATS", "UNDO", "DEL 1"])
    case("17_cf_loop_break", "control_flow", "long series with repeated ties exercises window cutoffs",
         ["ADD Long 5 50 ache"] + ["LOG 1 " + str(i % 11) + " " + str((i * 7) % 101) + " ache"
                                   for i in range(1, 41)] +
         ["TREND 1", "TREND 1 1", "TREND 1 2", "TREND 1 40", "TREND 1 100",
          "RANK 1", "RANK 2", "STATS ALL", "RESOLVE 1", "LOG 1 10 99 ache",
          "STATS ACTIVE", "STATS RESOLVED", "TREND 1 7"])
    case("18_cf_guard_clauses", "control_flow", "guards short circuit before range and id lookups",
         ["ADD A 0 0 a", "LOG 9 10 100 a", "LOG 1 10 x a", "LOG 1 10 5 bad!",
          "ADD A 1 1 a", "ADD Bad-Name 2 2 a", "ADD Good 2 2 a", "UPDATE 1 11 5",
          "UPDATE 1 5 -1", "RESOLVE 7", "DEL 0", "TREND 0", "TREND 1 0",
          "LIST ALL", "UNDO", "LIST ALL", "UNDO"])


def error_cases():
    long_name = "A" * 41
    case("19_err_syntax_args", "error_handling", "unknown commands, arity and token charset failures",
         ["BOGUS", "ADD", "ADD OnlyName", "ADD Bad! 5 10 x", "ADD " + long_name + " 5 10 x",
          "ADD Fine 5 10 bad!", "LIST ALL EXTRA", "STATS ALL EXTRA", "RANK",
          "TREND", "TREND 1 5 9", "UNDO now", "DEL 1 2", "add lower 4 20 ok", "LIST ALL"])
    case("20_err_domain_recovery", "error_handling", "each domain error is followed by a valid recovery",
         ["ADD Recovery 5 50 ache", "LOG 99 3 10 ache", "LIST ALL", "UPDATE 99 1 1",
          "UPDATE 1 12 10", "LIST ALL", "LOG 1 10 -1 ache", "LOG 1 2 5 ache",
          "DEL 42", "STATS ALL", "RESOLVE 42", "ADD Second 3 30 ache",
          "RANK 5", "TREND 9", "TREND 1", "LOG 1 1000 10 ache", "ADD Third 4 40 ache",
          "UNDO", "LIST ALL"])


def stress_cases():
    cmds = []
    ids = []
    nid = 0
    for step in range(600):
        pick = RNG.randrange(100)
        if pick < 34 or not ids:
            name = "N" + str(step) + "_" + RNG.choice(NAMES)
            sev = RNG.randrange(0, 11)
            dur = RNG.choice([0, 5, 30, 60, 120, 480, 1440, 10000, 100000])
            sym = RNG.choice(SYMPTOMS)
            cmds.append("ADD " + name + " " + str(sev) + " " + str(dur) + " " + sym)
            nid += 1
            ids.append(nid)
        elif pick < 62:
            cid = RNG.choice(ids)
            sev = RNG.randrange(0, 11)
            dur = RNG.randrange(0, 2001)
            cmds.append("LOG " + str(cid) + " " + str(sev) + " " + str(dur) + " " + RNG.choice(SYMPTOMS))
        elif pick < 74:
            cid = RNG.choice(ids)
            cmds.append("UPDATE " + str(cid) + " " + str(RNG.randrange(0, 11)) + " " + str(RNG.randrange(0, 3001)))
        elif pick < 82:
            cmds.append("RESOLVE " + str(RNG.choice(ids)))
        elif pick < 88:
            cid = RNG.choice(ids)
            cmds.append("DEL " + str(cid))
            if cid in ids:
                ids.remove(cid)
        elif pick < 92:
            cmds.append("UNDO")
        elif pick < 96:
            cmds.append("LIST " + RNG.choice(["ACTIVE", "RESOLVED", "ALL"]))
        elif pick < 99:
            cmds.append("RANK " + str(RNG.choice([1, 3, 5, 10])) + " ALL")
        else:
            cmds.append("STATS ALL")
    cmds.extend(["STATS ALL", "RANK 5 ALL", "TREND 1", "UNDO", "UNDO", "LIST ALL", "STATS ACTIVE"])
    case("21_stress_scale", "stress", "600 deterministic mixed commands", cmds)

    churn = []
    live = []
    for step in range(500):
        mode = step % 10
        if mode in (0, 1, 2):
            name = "C" + str(step)
            churn.append("ADD " + name + " " + str(step % 11) + " " + str((step * 13) % 5000) + " " + SYMPTOMS[step % 8])
            live.append(step)
        elif mode == 3:
            churn.append("LOG " + str(live[-1]) + " " + str((step + 3) % 11) + " " + str((step * 7) % 900) + " " + SYMPTOMS[step % 8])
        elif mode == 4:
            churn.append("UPDATE " + str(live[-1]) + " " + str(step % 11) + " " + str((step * 3) % 4000))
        elif mode == 5:
            churn.append("DEL " + str(live[0]))
            live.pop(0)
        elif mode == 6:
            churn.append("UNDO")
        elif mode == 7:
            churn.append("LIST " + ["ALL", "ACTIVE", "RESOLVED"][step % 3])
        elif mode == 8:
            churn.append("RANK " + str(1 + step % 7))
        else:
            churn.append("STATS " + ["ALL", "ACTIVE", "RESOLVED"][step % 3])
    churn.extend(["LIST ALL", "RANK 10 ALL", "STATS ALL"])
    case("22_stress_adversarial_churn", "stress", "500 interleaved mutations, deletes and undos", churn)


def main():
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p367_medical_condition_tracker_lite",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    order = []
    for item in CASES:
        rel_in = "cases/" + item["id"] + ".in"
        rel_out = "cases/" + item["id"] + ".out"
        path = os.path.join(HERE, rel_in)
        with open(path, "w", encoding="utf-8") as handle:
            for line in item["lines"]:
                handle.write(line + "\n")
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": rel_in,
            "out_file": rel_out,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
        order.append(item["id"])
        if item["tag"] == "stress":
            print(item["id"], "commands=", len(item["lines"]))
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(order))


if __name__ == "__main__":
    main()
