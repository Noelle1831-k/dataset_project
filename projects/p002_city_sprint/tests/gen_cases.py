import json
import random
from pathlib import Path


ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def write_case(cid, tag, body, description, timeout=2000):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (cid + ".in")
    text = body if body.endswith("\n") else body + "\n"
    path.write_text(text, encoding="utf-8")
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


def basic_racers(prefix, amounts):
    lines = []
    for index in range(amounts):
        rid = index + 1
        speed = 220 + (index * 17) % 160
        handling = index % 11
        stamina = 30 + (index * 13) % 70
        lines.append("ADD {} {}Car {} {} {}".format(rid, prefix, speed, handling, stamina))
    return lines


def build_cases():
    cases = []
    cases.append(write_case(
        "01_smoke_basic", "smoke",
        "INIT 4\nADD 1 Blaze 320 7 80\nQUERY 1\nSTEP 2\nSTATS\nQUIT",
        "Initialize, add one racer, inspect it, step twice and print stats."))
    cases.append(write_case(
        "02_smoke_workflow", "smoke",
        "INIT 6\nADD 1 Apex 280 5 70\nADD 2 Bolt 310 8 90\nADD 3 Comet 260 2 50\n"
        "STEP 4\nQUERY ALL\nRANK 3\nUNDO\nSTATS\nQUIT",
        "Small end-to-end race workflow with query, ranking and rollback."))

    cases.append(write_case(
        "03_func_management", "functional",
        "INIT 3\nADD 10 Cruiser 250 4 60\nADD 11 Phantom 330 9 85\n"
        "ADD 10 Again 200 2 20\nQUERY 10\nDEL 10\nQUERY 10\nUNDO\nQUERY 10\n"
        "QUERY ALL 0\nQUIT",
        "Exercise duplicate rejection, deletion, not-found lookup and undo of delete."))
    lines = ["INIT 5"] + basic_racers("Grid", 4) + [
        "STEP 5", "QUERY ALL 0", "STEP 4", "QUERY ALL 800", "STATS", "RANK 4", "QUIT"]
    cases.append(write_case(
        "04_func_step_filter", "functional", "\n".join(lines),
        "Advance several ticks, filter by progress and rank a four-car grid."))
    cases.append(write_case(
        "05_func_tie_order", "functional",
        "INIT 5\nADD 5 TieFive 300 5 75\nADD 3 TieThree 300 5 75\n"
        "ADD 4 TieFour 300 5 75\nSTEP 1\nRANK 3\nSTEP 30\nRANK 3\nSTATS\nQUIT",
        "Identical cars force deterministic ascending-id tie breaking before and after finishing."))
    cases.append(write_case(
        "06_func_delete_filter", "functional",
        "INIT 5\nADD 1 One 210 1 25\nADD 2 Two 240 3 45\nADD 3 Three 270 5 65\n"
        "ADD 4 Four 300 7 85\nDEL 3\nQUERY ALL 0\nQUERY 3\nUNDO\n"
        "QUERY ALL 0\nRANK 4\nQUIT",
        "Delete, filter and restore a racer while preserving insertion-independent ordering."))
    cases.append(write_case(
        "07_func_undo_add", "functional",
        "INIT 4\nADD 1 One 260 4 50\nADD 2 Two 290 6 70\nUNDO\nQUERY 2\n"
        "ADD 2 Two 290 6 70\nSTEP 2\nUNDO\nQUERY 2\nSTATS\nQUIT",
        "Undo both an add and a later step, then inspect restored state."))
    cases.append(write_case(
        "08_func_undo_step", "functional",
        "INIT 3\nADD 1 Red 330 8 90\nADD 2 Blue 280 4 60\nADD 3 Green 310 6 75\n"
        "STEP 8\nRANK 3\nUNDO\nQUERY ALL\nSTEP 3\nQUERY 1\nQUERY 2\nQUIT",
        "Step snapshot rollback must restore progress, stamina and elapsed tick."))
    cases.append(write_case(
        "09_func_ranking", "functional",
        "INIT 6\nADD 1 Slip 180 2 30\nADD 2 Turbo 390 9 95\nADD 3 Mid 260 5 60\n"
        "ADD 4 Quick 350 7 80\nADD 5 Utility 230 3 45\nSTEP 12\n"
        "RANK 4\nRANK 1\nQUERY ALL 700\nSTATS\nQUIT",
        "Mixed speeds and handling produce a non-trivial top-K ranking."))
    cases.append(write_case(
        "10_func_finish", "functional",
        "INIT 3\nADD 1 Rocket 400 10 100\nADD 2 Steady 240 5 60\nADD 3 Late 180 2 40\n"
        "STEP 30\nQUERY 1\nRANK 3\nSTATS\nSTEP 60\nQUERY ALL 5000\nRANK 3\n"
        "UNDO\nSTATS\nQUIT",
        "Full race completion, finish-order ranking and rollback of a long step batch."))

    cases.append(write_case(
        "11_edge_empty", "boundary", "\n   \n\t\n",
        "Empty and whitespace-only stdin must terminate cleanly with no output."))
    cases.append(write_case(
        "12_edge_thresholds", "boundary",
        "INIT 1\nADD 1 Edge 100 0 0\nSTEP 1\nQUERY 1\nQUERY ALL 0\nQUERY ALL 125\n"
        "ADD 2 Top 400 10 100\nRANK 2\nQUERY ALL 0\nSTEP 1\nSTATS\nQUIT",
        "Exact lower and upper attribute bounds plus progress filter cutoffs."))
    cases.append(write_case(
        "13_edge_zero_neg_extremes", "boundary",
        "INIT 2\nADD 1 Low 99 0 0\nADD 2 Neg -1 0 0\nADD 3 NegSpeed 100 -1 0\n"
        "ADD 4 NegStam 100 0 -1\nADD 5 ZeroFine 100 0 0\nSTEP 0\nSTEP -1\n"
        "STEP 200\nQUERY 5\nRANK 5\nSTATS\nQUIT",
        "Zero and negative attributes, ids and tick counts are rejected before valid recovery."))
    cases.append(write_case(
        "14_edge_single_and_ties", "boundary",
        "INIT 1\nADD 7 Solo 200 3 40\nRANK 9\nQUERY ALL 0\nSTEP 1\nSTATS\n"
        "INIT 3\nADD 9 T9 260 4 50\nADD 8 T8 260 4 50\nADD 6 T6 260 4 50\n"
        "RANK 3\nSTEP 20\nRANK 3\nQUIT",
        "Single-racer ranking and a three-way tie with reversed insertion order."))

    cases.append(write_case(
        "15_cf_early_exits", "control_flow",
        "INIT 2\nADD 1 First 250 5 60\nQUIT now\nQUIT\nADD 2 Ignored 300 6 70\n",
        "Malformed QUIT is a syntax error; the next QUIT stops input processing early."))
    cases.append(write_case(
        "16_cf_loop_continue_break", "control_flow",
        "INIT 4\nADD 1 Flash 400 10 100\nADD 2 Slow 120 0 5\nADD 3 Mid 260 5 40\n"
        "STEP 40\nQUERY 1\nQUERY ALL 5000\nSTEP 40\nRANK 4\nQUERY ALL 0\n"
        "STATS\nQUIT",
        "Finished racers are skipped by the tick loop while filters include boundary progress."))

    cases.append(write_case(
        "17_err_syntax_args", "error_handling",
        "INIT\nINIT 2 extra\nADD 1\nADD 2 Bad! 300 2 3\nADD 2 Good 300 2\n"
        "QUERY ALL 1 2\nRANK\nUNDO now\nINIT 2\nADD 2 Good 300 2 3\nQUERY 2\nQUIT",
        "Malformed argument counts and names produce SYNTAX errors followed by recovery."))
    cases.append(write_case(
        "18_err_domain_recovery", "error_handling",
        "INIT 0\nINIT 2\nADD 1 A 99 0 0\nADD 2 B 401 0 0\nADD 3 C 300 11 0\n"
        "ADD 4 D 300 0 101\nADD 5 Good 300 5 50\nDEL 99\nUNDO\nQUERY 5\n"
        "ADD 5 Good 300 5 50\nSTEP 5\nQUERY 5\nSTATS\nQUIT",
        "Out-of-domain values fail, missing delete fails, undo recovers and the race continues."))

    scale = ["INIT 64"]
    for rid in range(1, 61):
        speed = 140 + (rid * 7) % 261
        handling = rid % 11
        stamina = (rid * 17) % 101
        scale.append("ADD {} Grid{} {} {} {}".format(rid, rid, speed, handling, stamina))
    for tick in range(400):
        scale.append("STEP {}".format(1 + (tick % 2)))
    for item in range(140):
        mode = item % 5
        if mode == 0:
            scale.append("RANK 10")
        elif mode == 1:
            scale.append("QUERY ALL 1000")
        elif mode == 2:
            scale.append("STATS")
        elif mode == 3:
            scale.append("QUERY ALL 0")
        else:
            scale.append("UNDO")
    scale.append("QUIT")
    cases.append(write_case(
        "19_stress_scale", "stress", "\n".join(scale),
        "601-command volume race with 60 cars, repeated steps, rank, query and rollback.", 5000))

    churn = ["INIT 64"]
    next_id = 1
    known = 0
    for op in range(520):
        kind = RNG.randrange(8)
        if kind == 0:
            speed = RNG.randint(100, 400)
            handling = RNG.randint(0, 10)
            stamina = RNG.randint(0, 100)
            churn.append("ADD {} Churn{} {} {} {}".format(next_id, next_id, speed, handling, stamina))
            next_id += 1
            known = next_id - 1
        elif kind == 1 and known > 0:
            churn.append("DEL {}".format(RNG.randint(1, known)))
        elif kind == 2:
            churn.append("STEP {}".format(RNG.randint(1, 3)))
        elif kind == 3:
            churn.append("UNDO")
        elif kind == 4 and known > 0:
            churn.append("QUERY {}".format(RNG.randint(1, known)))
        elif kind == 5:
            churn.append("RANK 10")
        elif kind == 6:
            churn.append("STATS")
        else:
            churn.append("QUERY ALL {}".format(RNG.choice([0, 250, 750, 1500])))
    churn.append("QUIT")
    cases.append(write_case(
        "20_stress_adversarial_churn", "stress", "\n".join(churn),
        "Interleaved adds, deletes, short steps, queries and undos stress state restoration.", 5000))

    return cases


def main():
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p002_city_sprint",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
