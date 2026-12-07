"""Deterministic generator for the dice engine semantic test corpus."""

import json
import os
import random
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, "py", "src"))

import ranking
import store

CASES_DIR = os.path.join(ROOT, "tests", "cases")


def simulate(seed, dice, sides, count):
    """Replay the reference generator to obtain (faces, total, score, kind)."""
    st = {"rng": 1 if seed == 0 else seed, "sides": sides}
    out = []
    for _ in range(count):
        faces = [store.next_value(st) for _ in range(dice)]
        total = sum(faces)
        score, kind = ranking.score_roll(faces, total, sides)
        out.append((faces, total, score, kind))
    return out


def find_seed(dice, sides, predicate, span=4000):
    """Search the low seed space for a scenario satisfying predicate."""
    seed = 1
    while seed < span:
        res = simulate(seed, dice, sides, 12)
        if predicate(res):
            return seed
        seed += 1
    raise RuntimeError("no seed found for scenario")


def uniform_seed():
    return find_seed(2, 2, lambda r: any(x[3] == "UNIFORM" for x in r))


def straight_seed():
    return find_seed(3, 6, lambda r: any(x[3] == "STRAIGHT" for x in r))


def mixed_seed():
    def pred(res):
        kinds = {x[3] for x in res}
        return "HIGH" in kinds and "PLAIN" in kinds
    return find_seed(4, 6, pred)


def tie_seed():
    def pred(res):
        keys = [(x[2], x[1]) for x in res[:6]]
        return len(set(keys)) < len(keys)
    return find_seed(2, 6, pred)


def tie_seed_single():
    def pred(res):
        keys = [x[1] for x in res[:40]]
        return len(set(keys)) < 3
    return find_seed(1, 2, pred)


def stress_lines(count, seed):
    """Build a long deterministic command stream that mirrors valid ids."""
    rnd = random.Random(seed)
    lines = ["INIT 4 10 90210", "ROLL 40", "ROLL 40", "RANK 10"]
    live = list(range(1, 81))
    nxt = 81
    stack = []
    while len(lines) < count:
        roll = rnd.random()
        if roll < 0.34 and len(live) < 190:
            batch = rnd.randint(1, 3)
            stack.append((list(live), nxt))
            lines.append("ROLL %d" % batch)
            for _ in range(batch):
                live.append(nxt)
                nxt += 1
        elif roll < 0.52 and len(live) > 4:
            victim = live[rnd.randrange(len(live))]
            stack.append((list(live), nxt))
            live.remove(victim)
            lines.append("DROP %d" % victim)
        elif roll < 0.70:
            lines.append("RANK %d" % rnd.randint(1, 12))
        elif roll < 0.86:
            lines.append("QUERY %d" % live[rnd.randrange(len(live))])
        elif roll < 0.93:
            lines.append("QUERY LOG %d" % rnd.randint(1, 20))
        elif roll < 0.98 and len(stack) > 0:
            live, nxt = stack.pop()
            lines.append("UNDO")
        else:
            lines.append("STATS")
    return lines


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = []

    def add(cid, tag, desc, text):
        body = text if text.endswith("\n") else text + "\n"
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 4000 if tag == "stress" else 2000,
            "description": desc,
        })

    add("01_smoke_basic", "smoke", "INIT plus one roll and stats",
        "INIT 2 6 2026\nROLL 1\nSTATS")
    add("02_smoke_workflow", "smoke", "roll, query, rank, log workflow",
        "INIT 3 6 77\nROLL 2\nQUERY 2\nRANK 2\nQUERY LOG 3")

    add("03_func_single_die", "functional", "single die high/plain faces",
        "INIT 1 20 7\nROLL 5\nQUERY 3\nRANK 3\nSTATS")
    add("04_func_multi_dice", "functional", "five dice batch with ranking",
        "INIT 5 6 424242\nROLL 2\nRANK 5\nQUERY 2\nSTATS")
    seed = uniform_seed()
    add("05_func_uniform_combo", "functional", "uniform doubles bonus path",
        "INIT 2 2 %d\nROLL 6\nRANK 4\nSTATS" % seed)
    seed = straight_seed()
    add("06_func_straight_combo", "functional", "consecutive straight bonus path",
        "INIT 3 6 %d\nROLL 12\nRANK 6\nQUERY 4\nSTATS" % seed)
    seed = mixed_seed()
    add("07_func_high_plain", "functional", "high band and plain score branches",
        "INIT 4 6 %d\nROLL 8\nRANK 8\nSTATS" % seed)
    seed = tie_seed()
    add("08_func_rank_ties", "functional", "score ties resolved by id ascending",
        "INIT 2 6 %d\nROLL 6\nRANK 6\nSTATS" % seed)
    add("09_func_undo_rollback", "functional", "undo restores drop and roll batch",
        "INIT 2 6 9001\nROLL 3\nDROP 2\nQUERY 2\nUNDO\nQUERY 2\nUNDO\n"
        "QUERY 2\nSTATS\nROLL 1\nQUERY 1")
    add("10_func_cross_command", "functional", "drop best roll then rerank and log",
        "INIT 3 8 31337\nROLL 4\nRANK 3\nDROP 1\nSTATS\nRANK 2\nQUERY LOG 8")
    add("21_func_undo_rng_parity", "functional", "undo replays generator stream",
        "INIT 3 6 55\nROLL 2\nUNDO\nROLL 2\nUNDO\nQUERY 1\nUNDO\nROLL 1\nSTATS")
    add("22_func_drop_rebuild", "functional", "drop several rolls then undo twice",
        "INIT 2 6 880\nROLL 4\nDROP 1\nDROP 3\nSTATS\nUNDO\nSTATS\n"
        "UNDO\nROLL 2\nRANK 4")

    add("11_edge_empty", "boundary", "blank and whitespace-only input",
        "\n   \n\t\n\nQUIT")
    add("12_edge_thresholds", "boundary", "exact command bounds at min and max",
        "INIT 1 2 0\nROLL 50\nRANK 1\nRANK 200\nQUERY LOG 64\nSTATS\n"
        "INIT 8 100 2147483646\nROLL 1\nSTATS\nROLL 0\nROLL 51\nRANK 0")
    add("13_edge_zero_neg_extremes", "boundary", "signed tokens, seed zero, overflow",
        "INIT -1 6 5\nINIT 2 -6 5\nINIT 2 6 -1\nINIT 2 6 -0\n"
        "INIT +2 6 +42\nINIT 02 06 007\nINIT 2 6 2147483647\nROLL 2\n"
        "QUERY 1\nQUERY -3\nDROP 0\nDROP 9999999999999999999999")
    seed = tie_seed_single()
    add("14_edge_single_and_ties", "boundary", "single die ties and k above count",
        "INIT 1 2 %d\nROLL 40\nRANK 30\nSTATS\nQUERY 40" % seed)

    add("15_cf_early_exits", "control_flow", "guards before INIT and QUIT short circuit",
        "STATS\nROLL 1\nUNDO\nRANK 1\nQUERY 1\nBOGUS 1\nINIT 2 6 3\n"
        "ROLL 1\nQUIT\nROLL 5\nSTATS")
    add("16_cf_loop_continue_break", "control_flow", "blank skips and undo drain",
        "\n\nINIT 2 4 11\n\nROLL 2\n\nROLL 3\n\nUNDO\nUNDO\nUNDO\nUNDO\n"
        "UNDO\nSTATS\nROLL 1\nQUERY LOG 4")

    add("17_err_syntax_args", "error_handling", "bad verbs, arities and types then recovery",
        "ROLL\nINIT 2 6\nINIT 2 6 5 extra\nFROB 1\nquery 1\n"
        "INIT 2 6 5\nROLL abc\nROLL 1 2\nQUERY\nQUERY LOG x\nQUERY LOG\n"
        "STATS extra\nROLL 1\nSTATS")
    add("18_err_domain_recovery", "error_handling", "range errors, capacity full, recovery",
        "INIT 0 6 1\nINIT 9 6 1\nINIT 2 1 1\nINIT 2 101 1\nINIT 2 6 -5\n"
        "INIT 4 6 4321\nROLL 50\nROLL 50\nROLL 50\nROLL 50\nROLL 1\n"
        "DROP 1\nROLL 1\nDROP 99\nSTATS\nQUERY 999")

    add("19_stress_scale", "stress", "620 deterministic mixed commands",
        "\n".join(stress_lines(620, 2026)))
    add("20_stress_adversarial_churn", "stress", "560 churn commands with invalid ids",
        "\n".join(stress_lines(560, 777)))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p235_dice_roll_simulator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(ROOT, "tests", "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(cases))


if __name__ == "__main__":
    main()
