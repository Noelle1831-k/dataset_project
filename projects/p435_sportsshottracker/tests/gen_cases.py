import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
TYPES = ("2PT", "3PT", "FT")


def command_lines(cases):
    manifest_cases = []
    for ident, tag, description, text in cases:
        path = CASES_DIR / (ident + ".in")
        path.write_text(text, encoding="utf-8")
        manifest_cases.append(
            {
                "id": ident,
                "tag": tag,
                "in_file": "cases/" + ident + ".in",
                "out_file": "cases/" + ident + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )
    return manifest_cases


def make_shot(ident, player, kind, distance, made):
    return "ADD {} {} {} {} {}".format(ident, player, kind, distance, made)


def stress_scale():
    rng = random.Random(2026)
    lines = []
    for index in range(260):
        lines.append(
            make_shot(
                "T{:03d}".format(index),
                "p{}".format(index % 10),
                TYPES[index % 3],
                (index * 7) % 100,
                1 if index % 5 < 3 else 0,
            )
        )
    for index in range(260):
        action = rng.randrange(8)
        target = "T{:03d}".format(rng.randrange(260))
        player = "p{}".format(index % 10)
        if action == 0:
            lines.append(
                "UPDATE {} {} {} {} {}".format(
                    target,
                    player,
                    TYPES[rng.randrange(3)],
                    rng.randrange(100),
                    1 if rng.randrange(2) == 0 else 0,
                )
            )
        elif action == 1:
            lines.append("DEL " + target)
        elif action == 2:
            lines.append("UNDO")
        elif action == 3:
            lines.append("LIST {} {}".format(player, ("all", "made", "missed")[index % 3]))
        elif action == 4:
            lines.append("STATS " + player)
        elif action == 5:
            lines.append("RANK {} 3".format(("accuracy", "points", "volume")[index % 3]))
        elif action == 6:
            lines.append("LIST * all")
        else:
            lines.append(
                make_shot(
                    "X{:03d}".format(index),
                    "p{}".format((index + 3) % 10),
                    TYPES[(index + 1) % 3],
                    (index * 11) % 100,
                    (index + 1) % 2,
                )
            )
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for index in range(200):
        lines.append(
            make_shot(
                "C{:03d}".format(index),
                "q{}".format(index % 7),
                TYPES[index % 3],
                (index * 13) % 100,
                1 if index % 4 != 0 else 0,
            )
        )
    for index in range(300):
        action = rng.randrange(9)
        target = "C{:03d}".format(rng.randrange(200))
        player = "q{}".format(index % 7)
        if action == 0:
            lines.append(
                "UPDATE {} {} {} {} {}".format(
                    target,
                    player,
                    TYPES[rng.randrange(3)],
                    rng.randrange(100),
                    rng.randrange(2),
                )
            )
        elif action == 1:
            lines.append("DEL " + target)
        elif action == 2:
            lines.append("UNDO")
        elif action == 3:
            lines.append("DEL " + target)
        elif action == 4:
            lines.append("LIST {} all".format(player))
        elif action == 5:
            lines.append("RANK points 4")
        elif action == 6:
            lines.append("STATS *")
        elif action == 7:
            lines.append("UNDO")
        else:
            lines.append(
                make_shot(
                    "Z{:03d}".format(index),
                    player,
                    TYPES[(index + 2) % 3],
                    (index * 17) % 100,
                    index % 2,
                )
            )
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_cases():
    cases = []
    cases.append(
        (
            "01_smoke_basic",
            "smoke",
            "Add two shots, list all, and print overall stats.",
            "\n".join(
                [
                    "ADD S1 alice 2PT 5 1",
                    "ADD S2 bob 3PT 24 0",
                    "LIST * all",
                    "STATS *",
                    "QUIT",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "02_smoke_workflow",
            "smoke",
            "Update, undo, delete, restore, filter, rank, and stats in one flow.",
            "\n".join(
                [
                    "ADD S1 alice 2PT 4 1",
                    "ADD S2 alice 3PT 22 0",
                    "ADD S3 bob FT 15 1",
                    "UPDATE S2 alice 3PT 23 1",
                    "UNDO",
                    "DEL S3",
                    "UNDO",
                    "LIST alice made",
                    "RANK accuracy 5",
                    "STATS alice",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "03_func_crud_and_stats",
            "functional",
            "Full create/update/delete cycle with stats and undo.",
            "\n".join(
                [
                    "ADD A1 amy 2PT 2 1",
                    "ADD A2 ben 3PT 25 0",
                    "ADD A3 amy FT 14 1",
                    "UPDATE A2 ben 2PT 8 1",
                    "DEL A3",
                    "LIST * all",
                    "STATS *",
                    "UNDO",
                    "LIST * all",
                    "STATS amy",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "04_func_filters",
            "functional",
            "Player and made/missed filters with distance/id ordering.",
            "\n".join(
                [
                    "ADD B1 cat 2PT 3 1",
                    "ADD B2 cat 3PT 20 0",
                    "ADD B3 dan 2PT 10 1",
                    "ADD B4 dan FT 3 0",
                    "ADD B5 cat FT 4 1",
                    "LIST cat all",
                    "LIST cat made",
                    "LIST dan missed",
                    "LIST zed all",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "05_func_rank_metrics",
            "functional",
            "Ranking by accuracy, points, volume, and top-N tie breaks.",
            "\n".join(
                [
                    "ADD P1 p1 3PT 24 1",
                    "ADD P2 p1 2PT 5 1",
                    "ADD P3 p1 2PT 6 0",
                    "ADD P4 p1 2PT 7 1",
                    "ADD P5 p2 3PT 25 1",
                    "ADD P6 p2 2PT 8 1",
                    "ADD P7 p2 FT 10 0",
                    "ADD P8 p3 2PT 9 0",
                    "ADD P9 p3 2PT 11 0",
                    "ADD P10 p3 3PT 23 1",
                    "ADD P11 p4 2PT 1 1",
                    "RANK accuracy 3",
                    "RANK points 2",
                    "RANK volume 2",
                    "RANK accuracy 0",
                    "RANK accuracy 51",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "06_func_zone_analytics",
            "functional",
            "Eight distance-boundary shots exercise zones, averages, and hotspots.",
            "\n".join(
                [
                    "ADD Z0 zoe 2PT 0 1",
                    "ADD Z1 zoe 2PT 3 0",
                    "ADD Z2 zoe 2PT 4 1",
                    "ADD Z3 zoe 2PT 15 0",
                    "ADD Z4 zoe 2PT 16 1",
                    "ADD Z5 zoe 2PT 23 0",
                    "ADD Z6 zoe 3PT 24 1",
                    "ADD Z7 zoe 3PT 99 0",
                    "STATS zoe",
                    "STATS *",
                    "STATS unknown",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "07_func_undo_chain",
            "functional",
            "Four mutations are replayed in reverse order, then exhausted.",
            "\n".join(
                [
                    "ADD U1 una 2PT 4 1",
                    "ADD U2 uma 3PT 21 1",
                    "UPDATE U1 una FT 12 0",
                    "UPDATE U2 uma 2PT 6 1",
                    "LIST * all",
                    "UNDO",
                    "UNDO",
                    "LIST * all",
                    "UNDO",
                    "UNDO",
                    "LIST * all",
                    "UNDO",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "08_func_undo_delete",
            "functional",
            "Deleted shots are restored by undo and immediately queryable.",
            "\n".join(
                [
                    "ADD D1 dana 2PT 2 1",
                    "ADD D2 dana 3PT 24 1",
                    "ADD D3 derek FT 10 0",
                    "DEL D2",
                    "LIST * all",
                    "UNDO",
                    "STATS dana",
                    "DEL D1",
                    "UNDO",
                    "STATS dana",
                    "UNDO",
                    "LIST * all",
                    "UNDO",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "09_func_cross_state",
            "functional",
            "Updates move shots between players and affect later rankings.",
            "\n".join(
                [
                    "ADD X1 p1 2PT 4 1",
                    "ADD X2 p1 3PT 20 1",
                    "UPDATE X1 p2 FT 9 1",
                    "ADD X3 p2 2PT 9 0",
                    "ADD X4 p1 FT 9 1",
                    "ADD X5 p1 2PT 4 0",
                    "RANK accuracy 3",
                    "LIST p1 all",
                    "STATS p1",
                    "STATS p2",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "10_func_streak_points",
            "functional",
            "Sequence streak changes after update, delete, and undo.",
            "\n".join(
                [
                    "ADD K1 kim 2PT 1 1",
                    "ADD K2 kim 2PT 2 1",
                    "ADD K3 kim 3PT 24 0",
                    "ADD K4 kim 2PT 3 1",
                    "ADD K5 kim FT 10 1",
                    "ADD K6 kim 3PT 26 1",
                    "STATS kim",
                    "UPDATE K6 kim 3PT 26 0",
                    "STATS kim",
                    "DEL K4",
                    "STATS kim",
                    "UNDO",
                    "STATS kim",
                    "",
                ]
            ),
        )
    )
    cases.append(("11_edge_empty", "boundary", "Blank and whitespace-only stdin emits nothing.", "\n   \n\t\n\n"))
    cases.append(
        (
            "12_edge_thresholds",
            "boundary",
            "Every zone boundary, range endpoint, and top-N limit is exercised.",
            "\n".join(
                [
                    "ADD E0 eve 2PT 0 1",
                    "ADD E1 eve 2PT 3 1",
                    "ADD E2 eve 2PT 4 1",
                    "ADD E3 eve 2PT 15 1",
                    "ADD E4 eve 2PT 16 1",
                    "ADD E5 eve 2PT 23 1",
                    "ADD E6 eve 3PT 24 1",
                    "ADD E7 eve 3PT 99 1",
                    "LIST * all",
                    "STATS eve",
                    "RANK accuracy 1",
                    "RANK accuracy 50",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "13_edge_zero_neg_extremes",
            "boundary",
            "Zero, negative, over-range, signed, and wrong-type arguments recover cleanly.",
            "\n".join(
                [
                    "ADD N1 p 2PT -1 1",
                    "ADD N2 p 2PT 100 1",
                    "ADD N3 p 2PT +5 1",
                    "ADD N4 p 2PT 5 2",
                    "ADD N5 p 2PT 5 -1",
                    "ADD N6 p 2pt 5 1",
                    "ADD N7 p 4PT 5 1",
                    "ADD N8 p 2PT 5",
                    "ADD bad!id p 2PT 5 1",
                    "ADD N0 p 2PT 0 1",
                    "UPDATE N0 p 2PT 99 0",
                    "STATS p",
                    "UNDO",
                    "DEL N0",
                    "UNDO",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "14_edge_single_and_ties",
            "boundary",
            "Single-shot stats, lexicographic id ties, and equal-accuracy player ties.",
            "\n".join(
                [
                    "ADD S10 zed 2PT 5 1",
                    "ADD S2 zed 2PT 5 1",
                    "ADD S3 zed 2PT 5 0",
                    "LIST zed all",
                    "STATS zed",
                    "ADD T1 p1 2PT 2 1",
                    "ADD T2 p1 2PT 2 1",
                    "ADD T3 p1 2PT 2 1",
                    "ADD T4 p2 2PT 4 1",
                    "ADD T5 p2 2PT 4 1",
                    "ADD T6 p2 2PT 4 1",
                    "RANK accuracy 2",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "15_cf_early_exits",
            "control_flow",
            "Invalid lines are rejected, QUIT terminates, and trailing input is ignored.",
            "\n".join(
                [
                    "ADD Q1 quinn 2PT 5 1",
                    "BOGUS quinn",
                    "ADD Q2 quinn 2PT 5 0 trailing",
                    "QUIT now",
                    "STATS quinn",
                    "QUIT",
                    "ADD Q9 quinn 2PT 9 1",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "16_cf_loop_continue_break",
            "control_flow",
            "Short-circuit validation and filtered scans across many records.",
            "\n".join(
                [
                    "ADD R1 ray 2PT 1 1",
                    "ADD R2 ray 3PT 24 0",
                    "ADD R3 ray FT 10 1",
                    "ADD R4 rob 2PT 4 1",
                    "ADD R5 rob 2PT 12 0",
                    "ADD R6 rob 3PT 25 1",
                    "ADD R7 rob FT 10 1",
                    "ADD R8 rio 2PT 2 0",
                    "ADD R9 rio 2PT 8 1",
                    "ADD R10 rio 3PT 26 1",
                    "LIST * missed",
                    "LIST rob made",
                    "LIST rio all",
                    "RANK points 2",
                    "STATS ray",
                    "STATS rob",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "17_err_syntax_args",
            "error_handling",
            "Syntax, arity, domain, and range errors are followed by recovery.",
            "\n".join(
                [
                    "ADD",
                    "ADD T1 only",
                    "ADD T1 player 2PT five 1",
                    "ADD T1 player 2PT 5 1 extra",
                    "DEL",
                    "LIST * bogus",
                    "RANK accuracy",
                    "RANK bogus 3",
                    "RANK accuracy 0",
                    "RANK accuracy 51",
                    "STATS * extra",
                    "UPDATE NOPE p 2PT 5 1",
                    "UNDO",
                    "ADD OK1 player 2PT 5 1",
                    "STATS *",
                    "",
                ]
            ),
        )
    )
    cases.append(
        (
            "18_err_domain_recovery",
            "error_handling",
            "Duplicate, missing-id, missing-player, and empty-history errors recover.",
            "\n".join(
                [
                    "ADD E1 p 2PT 5 1",
                    "ADD E1 p 2PT 5 1",
                    "UPDATE E2 p 2PT 5 1",
                    "DEL E2",
                    "STATS nobody",
                    "UNDO",
                    "UNDO",
                    "ADD E2 p 3PT 25 1",
                    "UPDATE E2 q FT 10 0",
                    "ADD E3 p FT 15 1",
                    "STATS p",
                    "STATS q",
                    "LIST * all",
                    "RANK accuracy 3",
                    "",
                ]
            ),
        )
    )
    cases.append(("19_stress_scale", "stress", "520 deterministic add/update/delete/undo/query operations.", stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "500 interleaved churn operations with repeated undo and deletes.", stress_churn()))
    return cases


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p435_sportsshottracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": command_lines(cases),
    }
    manifest_path = BASE / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(manifest["cases"])))


if __name__ == "__main__":
    main()
