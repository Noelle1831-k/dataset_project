#!/usr/bin/env python3
"""Generate deterministic ColorBlend cases and the manifest."""

import json
import random
from pathlib import Path


def block(lines):
    """Join command lines with a trailing newline."""
    return "\n".join(lines) + "\n"


def curated_cases():
    """Return the eighteen hand-designed cases, excluding stress."""
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                 ["REPORT", "CREATE dawn #FF8800 5000 2500 horizontal",
                  "REPORT dawn", "FILTER", "EXIT"],
                 "Empty registry, one creation, report and filter."))
    cases.append(("02_smoke_workflow", "smoke",
                 ["CREATE a #112233 4000 1000 vertical",
                  "CREATE b #AABBCC 9000 9000 radial",
                  "UPDATE a opacity=8000", "LEADERBOARD 2", "REPORT",
                  "ROLLBACK 1", "FILTER", "EXIT"],
                 "Create, update, rank, aggregate and undo once."))
    cases.append(("03_func_create_report", "functional",
                 ["CREATE base #AA0000 5000 5000 horizontal",
                  "REPORT base",
                  "CREATE top #00FF00 10000 10000 vertical",
                  "CREATE lead #0000FF 10000 0 diagonal",
                  "FILTER direction=vertical",
                  "FILTER minopacity=10000",
                  "LEADERBOARD 3",
                  "UPDATE base opacity=8000 position=2000",
                  "REPORT base", "REMOVE top", "REPORT", "EXIT"],
                 "Core create, report, filter and rank lifecycle."))
    cases.append(("04_func_update_undo", "functional",
                 ["CREATE a #010203 1000 2000 horizontal",
                  "CREATE b #102030 2000 3000 vertical",
                  "CREATE a #FFFFFF 1 1 radial",
                  "UPDATE a opacity=7000",
                  "UPDATE b color=#445566",
                  "UPDATE b direction=radial",
                  "REPORT b", "FILTER", "LEADERBOARD 3",
                  "ROLLBACK 2", "REPORT b", "FILTER", "EXIT"],
                 "Duplicate rejection, multi-key update and paired undo."))
    cases.append(("05_func_remove_filter", "functional",
                 ["CREATE red #FF0000 0 0 horizontal",
                  "CREATE green #00FF00 5000 5000 vertical",
                  "CREATE blue #0000FF 10000 10000 diagonal",
                  "REMOVE green", "FILTER", "LEADERBOARD 2",
                  "ROLLBACK 1", "REPORT green", "FILTER direction=vertical",
                  "REMOVE red", "REPORT", "EXIT"],
                 "Removal, inclusive filters and restoration."))
    cases.append(("06_func_update_keys", "functional",
                 ["CREATE tone #123456 1234 5678 radial",
                  "UPDATE tone color=#ABCDEF",
                  "UPDATE tone position=0",
                  "UPDATE tone opacity=9999",
                  "UPDATE tone direction=horizontal",
                  "UPDATE tone color=#ABCDEF opacity=9999",
                  "REPORT tone", "FILTER maxposition=0",
                  "UPDATE tone color=#ABCDEF opacity=9999",
                  "LEADERBOARD 1", "ROLLBACK 3", "REPORT tone", "EXIT"],
                 "Every update key, no-op refusal and chained rollback."))
    cases.append(("07_func_filter_matrix", "functional",
                 ["CREATE p0 #111111 0 0 horizontal",
                  "CREATE p1 #222222 2500 2500 vertical",
                  "CREATE p2 #333333 5000 5000 diagonal",
                  "CREATE p3 #444444 7500 7500 radial",
                  "CREATE p4 #555555 10000 10000 vertical",
                  "FILTER minopacity=2500 maxopacity=7500",
                  "FILTER minposition=2500 maxposition=7500 direction=diagonal",
                  "FILTER color=#555555",
                  "FILTER minopacity=8000 maxopacity=2000",
                  "FILTER maxposition=0", "EXIT"],
                 "Conjunctive predicates, exact color and contradictory bounds."))
    cases.append(("08_func_leaderboard_ties", "functional",
                 ["CREATE z #000001 8000 5000 horizontal",
                  "CREATE a #000002 8000 5000 horizontal",
                  "CREATE m #000003 8000 4000 vertical",
                  "CREATE q #000004 10000 0 diagonal",
                  "CREATE n #000005 4000 10000 radial",
                  "LEADERBOARD 0", "LEADERBOARD 1", "LEADERBOARD 3",
                  "LEADERBOARD 10", "EXIT"],
                 "Strength ties resolved by opacity then identifier."))
    cases.append(("09_func_rollback_chain", "functional",
                 ["CREATE j #101010 1000 1000 horizontal",
                  "UPDATE j opacity=2000",
                  "UPDATE j opacity=3000",
                  "REMOVE j", "ROLLBACK 1", "REPORT j",
                  "ROLLBACK 2", "REPORT j", "ROLLBACK 99",
                  "FILTER", "REPORT", "EXIT"],
                 "Nested undo snapshots and overlong rollback."))
    cases.append(("10_func_cross_state", "functional",
                 ["CREATE low #000000 0 0 horizontal",
                  "CREATE high #FFFFFF 10000 10000 horizontal",
                  "CREATE mid #888888 5000 5000 vertical",
                  "REPORT", "UPDATE low opacity=9000 position=10000",
                  "UPDATE high opacity=2000 position=0",
                  "REPORT", "FILTER minopacity=2000 maxopacity=9000",
                  "LEADERBOARD 2", "REMOVE mid", "REPORT",
                  "ROLLBACK 3", "REPORT", "LEADERBOARD 3", "EXIT"],
                 "State changes feeding metrics, filtering and ranking."))
    cases.append(("11_edge_empty", "boundary",
                 ["REPORT", "FILTER", "LEADERBOARD 0", "LEADERBOARD 5",
                  "ROLLBACK 0", "ROLLBACK 10", "FILTER minopacity=10000",
                  "EXIT"],
                 "All queries against an empty registry."))
    cases.append(("12_edge_thresholds", "boundary",
                 ["CREATE z #000000 0 0 horizontal",
                  "CREATE one #000001 1 1 vertical",
                  "CREATE nine #000009 9999 9999 diagonal",
                  "CREATE full #FFFFFF 10000 10000 radial",
                  "FILTER minopacity=0 maxopacity=0",
                  "FILTER minopacity=1 maxopacity=1",
                  "FILTER minposition=9999 maxposition=9999",
                  "FILTER minopacity=9999 maxopacity=10000",
                  "REPORT", "LEADERBOARD 4", "EXIT"],
                 "Exact 0, 1, 9999 and 10000 threshold sweeps."))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                 ["CREATE z #abcdef 0 0 horizontal",
                  "CREATE neg #000000 -1 5000 horizontal",
                  "CREATE big #000000 5000 10001 vertical",
                  "ROLLBACK -1", "LEADERBOARD 1001",
                  "FILTER minposition=-1",
                  "REPORT z", "LEADERBOARD 0",
                  "CREATE longid_1234567890 #123456 1 1 radial",
                  "EXIT"],
                 "Signed extremes, range limits and lowercase color canonicalization."))
    cases.append(("14_edge_single_and_ties", "boundary",
                 ["CREATE solo #010203 5000 5000 horizontal",
                  "REPORT solo", "LEADERBOARD 1", "REMOVE solo",
                  "REPORT", "ROLLBACK 1", "REPORT solo",
                  "CREATE tz #000000 6000 4000 vertical",
                  "CREATE ta #000000 6000 4000 vertical",
                  "CREATE tb #000000 6000 4000 vertical",
                  "FILTER", "LEADERBOARD 3", "EXIT"],
                 "Singleton lifecycle and a three-way deterministic tie."))
    cases.append(("15_cf_early_exits", "control_flow",
                 ["", "REPORT", "", "CREATE early #123456 1000 1000 horizontal",
                  "REPORT early", "", "EXIT",
                  "CREATE ignored #FFFFFF 10000 10000 radial",
                  "REPORT ignored", "FILTER"],
                 "Blank-line skipping and immediate EXIT short circuit."))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                 ["FILTER", "", "CREATE c1 #000001 1 1 horizontal",
                  "UPDATE c1 opacity", "REPORT c1", "",
                  "CREATE c2 #000002 9999 9999 radial",
                  "FILTER maxopacity=5000", "FILTER minopacity=5000",
                  "REMOVE missing", "REPORT", "LEADERBOARD 1",
                  "", "QUIT", "REPORT c2"],
                 "Alternating success/error loop with QUIT break."))
    cases.append(("17_err_syntax_args", "error_handling",
                 ["CREATE a #12345 5000 5000 horizontal",
                  "CREATE a #123456 5000 horizontal",
                  "CREATE a #123456 5000 5000 sideways",
                  "UPDATE a", "UPDATE a opacity", "UPDATE a opacity=5 extra",
                  "FILTER minopacity", "FILTER minopacity=5 minopacity=6",
                  "LEADERBOARD", "LEADERBOARD 1 2", "REPORT a b",
                  "BOGUS x", "CREATE okay #00AA00 2500 7500 vertical",
                  "REPORT okay", "EXIT"],
                 "Syntax and arity failures followed by valid recovery."))
    cases.append(("18_err_domain_recovery", "error_handling",
                 ["CREATE dup #010101 1000 1000 horizontal",
                  "CREATE dup #020202 2000 2000 vertical",
                  "UPDATE ghost opacity=1", "REMOVE ghost",
                  "UPDATE dup foo=1", "UPDATE dup opacity=3000 direction=radial",
                  "UPDATE dup opacity=3000 direction=radial",
                  "FILTER minopacity=9000 maxopacity=1000",
                  "ROLLBACK 0", "REPORT dup", "REMOVE dup",
                  "ROLLBACK 2", "REPORT dup", "UPDATE dup opacity=4000",
                  "FILTER", "REPORT", "EXIT"],
                 "Domain errors, no-op, recovery and rollback after removal."))
    return cases


def stress_scale(rng):
    """Build a 500-plus-command deterministic scale workload."""
    lines = []
    colors = ["#101010", "#202020", "#303030", "#404040", "#506070", "#ABCDEF"]
    directions = ["horizontal", "vertical", "diagonal", "radial"]
    live = []
    for index in range(140):
        ident = "stop%03d" % index
        live.append(ident)
        lines.append("CREATE %s %s %d %d %s" % (
            ident, colors[index % len(colors)], (index * 83 + 17) % 10001,
            (index * 211 + 29) % 10001, directions[index % 4]))
    for _ in range(150):
        ident = rng.choice(live)
        key = rng.choice(["opacity", "position", "color", "direction"])
        if key == "color":
            value = rng.choice(colors)
        elif key == "direction":
            value = rng.choice(directions)
        else:
            value = str(rng.randrange(0, 10001))
        lines.append("UPDATE %s %s=%s" % (ident, key, value))
    for _ in range(60):
        low = rng.randrange(0, 5001)
        high = low + rng.randrange(0, 5001)
        lines.append("FILTER minopacity=%d maxopacity=%d" % (low, high))
    for _ in range(60):
        lines.append("LEADERBOARD %d" % rng.randrange(0, 21))
    for _ in range(60):
        lines.append("REPORT %s" % rng.choice(live))
    for ident in rng.sample(live, 60):
        lines.append("REMOVE " + ident)
    lines.extend(["REPORT", "LEADERBOARD 10", "FILTER direction=vertical", "EXIT"])
    return lines


def stress_churn(rng):
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = []
    directions = ["horizontal", "vertical", "diagonal", "radial"]
    for cycle in range(40):
        ident = "c%03d" % cycle
        other = "d%03d" % cycle
        lines.append("CREATE %s #%06X %d %d %s" % (
            ident, (cycle * 40507) % 0x1000000, (cycle * 313) % 10001,
            (cycle * 719) % 10001, directions[cycle % 4]))
        lines.append("UPDATE %s opacity=%d position=%d" % (
            ident, (cycle * 577) % 10001, (cycle * 331) % 10001))
        lines.append("FILTER minopacity=%d" % ((cycle * 251) % 10001))
        lines.append("REPORT %s" % ident)
        lines.append("LEADERBOARD %d" % (cycle % 7))
        lines.append("ROLLBACK %d" % rng.randrange(0, 4))
        lines.append("REMOVE %s" % ident)
        lines.append("CREATE %s #%06X %d %d %s" % (
            other, (cycle * 91009) % 0x1000000, (cycle * 887) % 10001,
            (cycle * 443) % 10001, directions[(cycle + 2) % 4]))
        lines.append("REPORT")
        lines.append("FILTER direction=%s" % directions[cycle % 4])
    lines.extend(["LEADERBOARD 10", "ROLLBACK 100", "REPORT", "EXIT"])
    return lines


def main():
    """Write all case inputs and the 2.0 manifest."""
    tests_dir = Path(__file__).resolve().parent
    cases_dir = tests_dir / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    rng = random.Random(7777)
    generated = curated_cases()
    generated.append(("19_stress_scale", "stress", stress_scale(rng),
                      "520-command scale run over creation, updates and queries."))
    generated.append(("20_stress_adversarial_churn", "stress", stress_churn(rng),
                      "Four hundred interleaved mutation, rollback and query steps."))
    entries = []
    for case_id, tag, lines, description in generated:
        input_path = cases_dir / (case_id + ".in")
        input_path.write_text(block(lines), encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p289_colorblend",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (tests_dir / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
