"""Deterministically generate semantic-preservation cases for the puzzle solver."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def valid_case(cid, tag, description, text):
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "text": text,
    }


def stress_scale():
    lines = []
    ids = []
    history = {}
    for index in range(20):
        puzzle_id = "p%02d" % index
        ids.append(puzzle_id)
        rows = 1 + index % 4
        cols = 1 + (index // 4) % 4
        lines.append(
            "ADD %s %s %d %d %d"
            % (puzzle_id, ("landscape", "animals", "landmarks")[index % 3], rows, cols, index * 31)
        )
        history[puzzle_id] = 0
    commands = 0
    while commands < 690:
        pick = RNG.randrange(len(ids))
        puzzle_id = ids[pick]
        kind = RNG.randrange(100)
        if kind < 25 and history[puzzle_id] > 0:
            steps = RNG.randint(1, min(4, history[puzzle_id]))
            lines.append("UNDO %s %d" % (puzzle_id, steps))
            history[puzzle_id] -= steps
        elif kind < 42:
            size = 4 + pick % 12
            a = RNG.randrange(size)
            b = (a + 1 + RNG.randrange(size - 1)) % size
            lines.append("SWAP %s %d %d" % (puzzle_id, a, b))
            history[puzzle_id] += 1
        elif kind < 56:
            slot = RNG.randrange(4 + pick % 12)
            lines.append("ROTATE %s %d %d" % (puzzle_id, slot, RNG.choice((90, 180, 270))))
            history[puzzle_id] += 1
        elif kind < 72:
            lines.append("HINT %s" % puzzle_id)
        elif kind < 80:
            lines.append("SOLVE %s" % puzzle_id)
            history[puzzle_id] += 5
        elif kind < 90:
            lines.append("LIST * %d" % RNG.randrange(0, 8))
        else:
            lines.append("STATS")
        commands += 1
    return "\n".join(lines) + "\n"


def stress_churn():
    lines = []
    ids = []
    history = {}
    for index in range(18):
        puzzle_id = "c%02d" % index
        ids.append(puzzle_id)
        lines.append(
            "ADD %s churn %d %d %d"
            % (puzzle_id, 1 + index % 5, 1 + (index // 5) % 4, 100 + index)
        )
        history[puzzle_id] = 0
    for step in range(620):
        puzzle_id = ids[RNG.randrange(len(ids))]
        mode = step % 9
        if mode == 0:
            size = 4 + ids.index(puzzle_id) % 10
            first = RNG.randrange(size)
            second = RNG.randrange(size)
            if first == second:
                second = (second + 1) % size
            lines.append("SWAP %s %d %d" % (puzzle_id, first, second))
            history[puzzle_id] += 1
        elif mode == 1:
            lines.append("ROTATE %s %d %d" % (puzzle_id, RNG.randrange(4), 90))
            history[puzzle_id] += 1
        elif mode == 2 and history[puzzle_id] > 0:
            lines.append("UNDO %s 1" % puzzle_id)
            history[puzzle_id] -= 1
        elif mode == 3:
            lines.append("HINT %s" % puzzle_id)
        elif mode == 4:
            lines.append("LIST churn %d" % (step % 7))
        elif mode == 5:
            lines.append("STATS")
        elif mode == 6:
            lines.append("SWAP %s 0 0" % puzzle_id)
        elif mode == 7:
            lines.append("UNDO %s 0" % puzzle_id)
        else:
            lines.append("SOLVE %s" % puzzle_id)
            history[puzzle_id] += 5
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []
    cases.append(valid_case(
        "01_smoke_basic", "smoke", "Basic add, mutate, hint, solve and report flow.",
        "ADD p1 landscape 2 2 7\n"
        "HINT p1\nSWAP p1 0 1\nROTATE p1 2 90\nSOLVE p1\n"
        "LIST landscape\nSTATS\n"
    ))
    cases.append(valid_case(
        "02_smoke_workflow", "smoke", "Several puzzles, wildcard ranking and rollback.",
        "ADD a animals 3 3 11\nADD b animals 2 3 11\nADD c landmarks 2 2 99\n"
        "HINT a\nSWAP a 0 4\nSOLVE a\nUNDO a 2\nLIST * 5\nSTATS\n"
    ))
    cases.append(valid_case(
        "03_func_create_duplicate", "functional", "Creation validation and duplicate identifiers.",
        "ADD alpha animals 2 2 5\nADD beta animals 2 2 5\nADD alpha animals 3 3 1\n"
        "HINT alpha\nLIST animals\nSTATS\n"
    ))
    cases.append(valid_case(
        "04_func_rotate_hints", "functional", "Rotation effects, hint priority and score changes.",
        "ADD rot landscape 3 2 41\nROTATE rot 0 90\nHINT rot\nROTATE rot 0 270\n"
        "HINT rot\nSOLVE rot\nUNDO rot 3\nLIST landscape\n"
    ))
    cases.append(valid_case(
        "05_func_solve_undo", "functional", "Greedy solve followed by multi-step rollback.",
        "ADD s1 landmarks 3 3 123\nSOLVE s1\nUNDO s1 4\nSTATS\nSOLVE s1\n"
        "UNDO s1 100\nUNDO s1 1\nLIST *\n"
    ))
    cases.append(valid_case(
        "06_func_ranking_ties", "functional", "Stable identifier ties and rank ordering.",
        "ADD zeta landmarks 2 2 77\nADD alpha landmarks 2 2 77\n"
        "ADD mike landmarks 2 2 77\nLIST landmarks\nLIST landmarks 2\n"
        "ADD best landmarks 1 1 0\nSTATS\n"
    ))
    cases.append(valid_case(
        "07_func_categories_wildcard", "functional", "Category filtering versus global wildcard list.",
        "ADD tree landscape 2 2 3\nADD cat animals 2 2 4\nADD tower landmarks 2 2 5\n"
        "LIST animals\nLIST landscape 1\nLIST nope\nLIST * 10\n"
    ))
    cases.append(valid_case(
        "08_func_stats_median", "functional", "Aggregate counts and even-sized median calculation.",
        "ADD q1 nature 1 1 0\nADD q2 nature 1 2 2\nADD q3 nature 2 1 4\n"
        "ADD q4 nature 2 2 6\nSOLVE q2\nSTATS\nSOLVE q3\nSTATS\n"
    ))
    cases.append(valid_case(
        "09_func_cross_state", "functional", "Mutations affect later hints, solving and stats.",
        "ADD cross animals 2 3 88\nSWAP cross 1 4\nHINT cross\n"
        "ADD side animals 3 1 8\nROTATE side 2 180\nSOLVE cross\n"
        "LIST animals 3\nUNDO cross 2\nSTATS\n"
    ))
    cases.append(valid_case(
        "10_func_undo_isolation", "functional", "Undo only touches the selected puzzle.",
        "ADD left landscape 2 2 9\nADD right landscape 2 2 9\n"
        "SWAP left 0 1\nSWAP right 0 2\nUNDO left 1\n"
        "LIST landscape\nUNDO right 0\nHINT right\nSTATS\n"
    ))
    cases.append(valid_case(
        "11_edge_empty", "boundary", "Whitespace-only input produces no output.",
        "   \n\n\t\n  \n"
    ))
    cases.append(valid_case(
        "12_edge_thresholds", "boundary", "Side, cell, seed and list-limit boundaries.",
        "ADD one edge 1 1 0\nADD max edge 6 6 1000000\nADD wide edge 6 7 1\n"
        "LIST edge 0\nUNDO one 0\nROTATE one 0 360\nSWAP one 0 0\n"
        "ADD two edge 2 2 1000000\nLIST edge 99\n"
    ))
    cases.append(valid_case(
        "13_edge_zero_negative", "boundary", "Zero seeds, negatives and oversized dimensions.",
        "ADD z zero 2 2 -1\nADD z2 zero 2 2 0\nADD z3 zero 8 8 5\n"
        "SWAP z2 -1 0\nSWAP z2 0 4\nROTATE z2 0 -90\nUNDO z2 -1\n"
        "SOLVE z2\nSTATS\n"
    ))
    cases.append(valid_case(
        "14_edge_single_ties", "boundary", "Single-piece puzzles and identical score ties.",
        "ADD solo single 1 1 0\nADD twin single 1 1 0\nADD dup single 1 1 0\n"
        "SOLVE solo\nLIST single\nSTATS\n"
    ))
    cases.append(valid_case(
        "15_cf_early_exits", "control_flow", "Blank lines, unknown commands, missing ids and QUIT.",
        "\nADD exit flow 2 2 3\n\nBOGUS\nHINT missing\nSWAP missing 0 1\n"
        "QUIT\nADD ignored flow 1 1 1\nSTATS\n"
    ))
    cases.append(valid_case(
        "16_cf_loop_break", "control_flow", "Alternating mutations, no-ops and bounded loops.",
        "ADD loop flow 3 2 15\nSWAP loop 0 3\nSWAP loop 1 4\nUNDO loop 1\n"
        "ROTATE loop 5 90\nROTATE loop 5 180\nHINT loop\n"
        "LIST flow\nSOLVE loop\nUNDO loop 2\nLIST * 2\n"
    ))
    cases.append(valid_case(
        "17_err_syntax_args", "error_handling", "Malformed arity and types followed by recovery.",
        "ADD\nADD ok/noad animals 2 2 5\nADD ok animals two 2 5\n"
        "SWAP ok 0\nSWAP ok x 1\nROTATE ok 0 45\nHINT\n"
        "UNDO ok many\nADD good animals 2 2 5\nHINT good\n"
    ))
    cases.append(valid_case(
        "18_err_domain_recovery", "error_handling", "Domain/range failures do not corrupt state.",
        "ADD bad1 animals 0 2 1\nADD bad2 animals 8 8 1\nADD bad3 animals 2 2 9999999\n"
        "ADD safe animals 2 2 22\nADD safe animals 2 2 22\n"
        "SWAP safe 0 9\nROTATE safe -1 90\nUNDO safe 9\n"
        "HINT safe\nSOLVE safe\nSTATS\n"
    ))
    cases.append(valid_case(
        "19_stress_scale", "stress", "700 deterministic interleaved board operations.",
        stress_scale()
    ))
    cases.append(valid_case(
        "20_stress_adversarial_churn", "stress", "620 adversarial churn, undo and ranking commands.",
        stress_churn()
    ))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case in cases:
        text = case.pop("text")
        (CASES / (case["id"] + ".in")).write_text(text, encoding="utf-8")
        manifest_cases.append(case)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p468_photo_puzzle_solver",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )


if __name__ == "__main__":
    main()
