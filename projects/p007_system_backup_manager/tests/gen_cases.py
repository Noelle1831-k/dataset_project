"""Deterministic case generator for p007_system_backup_manager."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
TASK = "p007_system_backup_manager"
rng = random.Random(2026)


def cmd_create(name, size, comp):
    return "CREATE %s %d %d" % (name, size, comp)


def line_create(i, comp=None):
    if comp is None:
        comp = rng.randint(0, 1)
    return cmd_create("vol%d" % i, rng.randrange(0, 1000000001, 1), comp)


def line_backup(nv):
    return "BACKUP V%d %d" % (rng.randint(1, nv), rng.choice([0, 1, rng.randint(2, 2000000000), rng.randint(0, 500)]))


def line_snap(nv):
    kind = rng.choice(["full", "incr", "incr"])
    return "SNAP V%d %s %d" % (rng.randint(1, nv), kind, rng.randint(0, 5000))


def line_restore(nv):
    return "RESTORE V%d %d" % (rng.randint(1, nv), rng.randint(0, 6))


def line_list(nv):
    return "LIST V%d %d" % (rng.randint(1, nv), rng.choice([0, 1, 2, 3, 50, 51, 7]))


def mix(nv):
    r = rng.random()
    if r < 0.15:
        return line_create(rng.randint(100, 120))
    if r < 0.40:
        return line_backup(nv)
    if r < 0.60:
        return line_snap(nv)
    if r < 0.75:
        return line_restore(nv)
    if r < 0.83:
        return line_list(nv)
    if r < 0.92:
        return "UNDO"
    return "STATS"


CASES_LIST = []


def add(cid, tag, desc, lines):
    CASES_LIST.append({"id": cid, "tag": tag, "desc": desc, "lines": lines})


def gen_mix(n, nv, seed_hint=0):
    out = []
    for _ in range(nv):
        out.append(line_create(seed_hint + 1))
        seed_hint += 1
    for _ in range(n):
        out.append(mix(nv))
    return out


# smoke
add("01_smoke_basic", "smoke", "create, backup, restore, list, stats",
    ["CREATE sys 1000 0", "CREATE docs 2500 1", "BACKUP V1 100", "BACKUP V1 40",
     "RESTORE V1 1", "LIST V1 5", "STATS"])
add("02_smoke_workflow", "smoke", "explicit full/incr chain then restore",
    ["CREATE web 8000 1", "SNAP V1 full 300", "SNAP V1 incr 50", "SNAP V1 incr 70",
     "RESTORE V1 2", "RESTORE V1 3", "STATS"])

# functional
add("03_func_create_validations", "functional", "create ids, dup, comp flag",
    ["CREATE a 0 0", "CREATE b 10 1", "CREATE a 5 0", "CREATE c 3 0", "CREATE d 4 1", "STATS"])
add("04_func_backup_kinds", "functional", "backup auto kind full then incr",
    ["CREATE a 100 0", "BACKUP V1 10", "BACKUP V1 20", "BACKUP V1 30", "LIST V1 10"])
add("05_func_snap_chain_labels", "functional", "snap explicit kinds and labels",
    ["CREATE a 100 1", "SNAP V1 full 200", "SNAP V1 incr 100", "SNAP V1 full 50", "SNAP V1 incr 60",
     "LIST V1 10"])
add("06_func_restore_cost", "functional", "restore cost through incr chain vs full",
    ["CREATE a 100 1", "BACKUP V1 90", "BACKUP V1 80", "BACKUP V1 70", "SNAP V1 full 60",
     "SNAP V1 incr 50", "RESTORE V1 1", "RESTORE V1 3", "RESTORE V1 4", "RESTORE V1 5"])
add("07_func_undo_rollback", "functional", "undo over create/backup/snap",
    ["CREATE a 100 1", "BACKUP V1 10", "BACKUP V1 20", "UNDO", "UNDO", "LIST V1 5",
     "UNDO", "UNDO", "STATS"])
add("08_func_list_limit", "functional", "list limit trimming",
    ["CREATE a 100 1"] + ["BACKUP V1 %d" % (i * 7) for i in range(1, 9)] + ["LIST V1 1", "LIST V1 3", "LIST V1 50"])
add("09_func_stats_best_tie", "functional", "stats best tie by id",
    ["CREATE a 100 0", "CREATE b 100 0", "BACKUP V1 10", "BACKUP V2 10", "BACKUP V2 10", "BACKUP V1 10", "STATS"])
add("10_func_cross_state", "functional", "create after undo reuses ids, comp impact",
    ["CREATE a 10 1", "BACKUP V1 1000", "UNDO", "CREATE b 20 1", "BACKUP V2 1000", "STATS",
     "CREATE c 30 1", "BACKUP V3 999", "STATS"])

# boundary
add("11_edge_empty", "boundary", "empty / whitespace only", ["", "   ", "\t", "  \t  "])
add("12_edge_thresholds", "boundary", "limit 1/50/51, items 0, size caps",
    ["CREATE a 1000000000 1", "CREATE b 0 0", "BACKUP V1 0", "SNAP V1 full 2000000000",
     "LIST V1 1", "LIST V1 50", "LIST V1 51", "LIST V1 0", "BACKUP V1 2000000001", "BACKUP V1 2000000000"])
add("13_edge_zero_neg_extremes", "boundary", "negative and huge numbers",
    ["CREATE a -1 0", "CREATE b 1000000001 0", "CREATE c 5 2", "CREATE d 5 -1",
     "BACKUP V1 -5", "SNAP V1 full -1", "RESTORE V1 -1", "LIST V1 -3", "CREATE e 1 0", "BACKUP V1 0", "STATS"])
add("14_edge_single_and_ties", "boundary", "single volume restore of zero items",
    ["CREATE a 1 1", "SNAP V1 full 0", "SNAP V1 incr 0", "RESTORE V1 2", "LIST V1 2", "STATS", "UNDO", "STATS"])
add("15_edge_undo_empty_stack", "boundary", "undo on empty history",
    ["UNDO", "UNDO", "STATS"])

# control flow
add("16_cf_early_exits", "control_flow", "guard clauses short-circuit",
    ["CREATE a 10 0", "CREATE a 11 0", "CREATE b 12 0", "BACKUP V1 5", "BACKUP V99 5",
     "BACKUP V1 5", "BACKUP V1 6", "BACKUP V1 6", "BACKUP V1 7",
     "SNAP V1 bad 5", "SNAP V1 incr 5", "SNAP V9 full 5", "RESTORE V1 9", "RESTORE V2 1"])
add("17_cf_loop_continue_break", "control_flow", "list window loop with continue",
    ["CREATE a 10 1", "CREATE b 20 0", "SNAP V1 incr 1", "SNAP V1 full 3", "SNAP V1 incr 4",
     "SNAP V1 incr 5", "SNAP V1 incr 6", "SNAP V1 incr 7", "LIST V1 2", "LIST V1 6", "BACKUP V2 0", "LIST V1 5"])
tmp = []
for i in range(1, 8):
    tmp.append("BACKUP V1 %d" % (i * 11))
add("18_cf_alternating", "control_flow", "alternating if/else branches",
    ["CREATE a 50 1"] + tmp + ["UNDO", "LIST V1 100", "UNDO", "STATS", "UNDO", "UNDO"])

# errors
add("19_err_syntax_args", "error_handling", "bad syntax/arity/types followed by recovery",
    ["CREATE a", "CREATE a b c", "BACKUP", "BACKUP V1", "SNAP V1 full", "RESTORE V1",
     "UNDO x", "LIST V1", "STATS x", "FOO bar", "CREATE ok 10 1", "BACKUP V1 3", "LIST V1 1", "STATS"])
add("20_err_domain_recovery", "error_handling", "domains and recovery",
    ["CREATE a 10 1", "CREATE a 10 1", "BACKUP V7 3", "SNAP V7 incr 3", "SNAP V1 zz 3",
     "SNAP V1 incr 3", "RESTORE V1 5", "LIST V1 0", "CREATE b 11 0", "BACKUP V2 4", "RESTORE V1 1", "STATS", "UNDO", "STATS"])

# stress
st = gen_mix(700, 12)
add("21_stress_scale", "stress", "700 mixed deterministic commands", st)
churn = []
for k in range(600):
    r = rng.random()
    if r < 0.25:
        churn.append(line_create(rng.randint(1, 40)))
    elif r < 0.45:
        churn.append("BACKUP V%d %d" % (rng.randint(1, 15), rng.randint(0, 900)))
    elif r < 0.60:
        churn.append("SNAP V%d %s %d" % (rng.randint(1, 15), rng.choice(["full", "incr"]), rng.randint(0, 900)))
    elif r < 0.75:
        churn.append("UNDO")
    elif r < 0.88:
        churn.append("RESTORE V%d %d" % (rng.randint(1, 15), rng.randint(1, 4)))
    else:
        churn.append("LIST V%d %d" % (rng.randint(1, 15), rng.randint(1, 4)))
churn.append("STATS")
add("22_stress_adversarial_churn", "stress", "interleaved churn add/del/undo/query", churn)


def write():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    cases = []
    for c in CASES_LIST:
        path = os.path.join(CASES, c["id"] + ".in")
        text = "\n".join(c["lines"])
        if text:
            text += "\n"
        with open(path, "w", encoding="utf-8") as f:
            f.write(text)
        cases.append({
            "id": c["id"],
            "tag": c["tag"],
            "in_file": "cases/%s.in" % c["id"],
            "out_file": "cases/%s.out" % c["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": c["desc"],
        })
    manifest = {"schema_version": "2.0", "task_id": TASK, "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as f:
        json.dump(manifest, f, indent=2)
    print("wrote %d cases" % len(cases))


if __name__ == "__main__":
    write()
