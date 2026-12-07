"""Generate deterministic Model-B cases for the office RSVP tracker."""

import json
import os
import random

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CASES = os.path.join(ROOT, "tests", "cases")
MANIFEST = os.path.join(ROOT, "tests", "manifest.json")
RNG = random.Random(7777)


def write_case(case_id, tag, lines, description):
    """Persist one input case and its manifest metadata."""
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def base_cases():
    """Hand-authored semantic, boundary, and recovery scenarios."""
    cases = []

    def add(case_id, tag, lines, description):
        cases.append(write_case(case_id, tag, lines, description))

    add("01_smoke_basic", "smoke", [
        "CREATE event=E1 capacity=4",
        "RSVP event=E1 guest=g1 status=yes",
        "RSVP event=E1 guest=g2 status=no",
        "FILTER event=E1 status=yes",
        "REPORT event=E1",
        "EXIT",
    ], "Create an event, record two responses, filter and report.")

    add("02_smoke_workflow", "smoke", [
        "CREATE event=townhall capacity=3",
        "RSVP event=townhall guest=ana status=yes",
        "RSVP event=townhall guest=bo status=wait",
        "RSVP event=townhall guest=cy status=no",
        "FILTER event=townhall status=wait",
        "REPORT event=townhall",
        "LEADERBOARD",
        "QUIT",
    ], "Full small workflow ending through QUIT.")

    add("03_func_create_duplicate", "functional", [
        "CREATE event=E1 capacity=5",
        "CREATE event=E1 capacity=9",
        "CREATE event=E2 capacity=2",
        "CREATE event=E2 capacity=2",
        "REPORT event=E1",
        "REPORT event=E2",
    ], "Duplicate creates are rejected without mutating history.")

    add("04_func_rsvp_upsert", "functional", [
        "CREATE event=E1 capacity=5",
        "RSVP event=E1 guest=g1 status=yes",
        "RSVP event=E1 guest=g2 status=wait",
        "RSVP event=E1 guest=g1 status=no",
        "RSVP event=E1 guest=g2 status=yes",
        "FILTER event=E1 status=yes",
        "FILTER event=E1 status=no",
    ], "Repeated RSVP changes one guest rather than adding rows.")

    add("05_func_capacity_full", "functional", [
        "CREATE event=E1 capacity=1",
        "RSVP event=E1 guest=g1 status=yes",
        "RSVP event=E1 guest=g2 status=yes",
        "RSVP event=E1 guest=g3 status=wait",
        "RSVP event=E1 guest=g1 status=no",
        "RSVP event=E1 guest=g2 status=yes",
        "REPORT event=E1",
    ], "Confirmed capacity, waitlist bypass, and release of a seat.")

    add("06_func_cancel_and_requery", "functional", [
        "CREATE event=E1 capacity=4",
        "RSVP event=E1 guest=g4 status=yes",
        "RSVP event=E1 guest=g3 status=yes",
        "RSVP event=E1 guest=g2 status=no",
        "CANCEL event=E1 guest=g3",
        "CANCEL event=E1 guest=g3",
        "FILTER event=E1 status=yes",
        "FILTER event=E1 status=no",
    ], "Cancellation removes state and missing cancels are errors.")

    add("07_func_filter_order", "functional", [
        "CREATE event=order capacity=8",
        "RSVP event=order guest=g2 status=yes",
        "RSVP event=order guest=g10 status=yes",
        "RSVP event=order guest=a1 status=yes",
        "RSVP event=order guest=G1 status=wait",
        "RSVP event=order guest=g-1 status=yes",
        "FILTER event=order status=yes",
        "FILTER event=order status=wait",
    ], "Filters sort identifiers using stable byte ordering.")

    add("08_func_rollback_chain", "functional", [
        "CREATE event=E1 capacity=3",
        "RSVP event=E1 guest=g1 status=yes",
        "RSVP event=E1 guest=g2 status=wait",
        "CANCEL event=E1 guest=g1",
        "ROLLBACK event=E1 steps=2",
        "FILTER event=E1 status=yes",
        "FILTER event=E1 status=wait",
        "ROLLBACK event=E1 steps=3",
        "REPORT event=E1",
    ], "Multi-step rollback replays prior snapshots and creation.")

    add("09_func_leaderboard_ties", "functional", [
        "CREATE event=Z9 capacity=2",
        "CREATE event=A1 capacity=4",
        "CREATE event=M5 capacity=2",
        "RSVP event=Z9 guest=g1 status=yes",
        "RSVP event=A1 guest=h1 status=yes",
        "RSVP event=M5 guest=i1 status=yes",
        "LEADERBOARD",
        "REPORT event=Z9",
    ], "Leaderboard resolves equal counts by fill rate then id.")

    add("10_func_multi_event_state", "functional", [
        "CREATE event=alpha capacity=4",
        "CREATE event=beta capacity=4",
        "RSVP event=alpha guest=g1 status=yes",
        "RSVP event=beta guest=g1 status=no",
        "RSVP event=alpha guest=g2 status=wait",
        "CANCEL event=beta guest=g1",
        "RSVP event=alpha guest=g2 status=yes",
        "REPORT event=alpha",
        "REPORT event=beta",
        "LEADERBOARD",
    ], "Independent event maps and cross-event ranking state.")

    add("11_edge_empty", "boundary", [
        "",
        "   ",
        "LEADERBOARD",
        "REPORT event=missing",
        "FILTER event=missing status=yes",
        "REPORT event=empty",
        "CREATE event=empty capacity=1",
        "FILTER event=empty status=yes",
        "REPORT event=empty",
        "LEADERBOARD",
    ], "Empty inputs, missing identifiers, and zero-count reports.")

    add("12_edge_thresholds", "boundary", [
        "CREATE event=e1 capacity=1",
        "CREATE event=e2 capacity=2",
        "RSVP event=e1 guest=g1 status=yes",
        "RSVP event=e1 guest=g2 status=yes",
        "RSVP event=e2 guest=g1 status=yes",
        "RSVP event=e2 guest=g2 status=yes",
        "RSVP event=e2 guest=g3 status=wait",
        "RSVP event=e2 guest=g1 status=no",
        "RSVP event=e2 guest=g3 status=yes",
        "REPORT event=e1",
        "REPORT event=e2",
    ], "Exact capacity comparisons at one and two confirmations.")

    add("13_edge_zero_neg_extremes", "boundary", [
        "CREATE event=z0 capacity=0",
        "CREATE event=zn capacity=-1",
        "CREATE event=zx capacity=100001",
        "CREATE event=ok capacity=100000",
        "ROLLBACK event=ok steps=0",
        "ROLLBACK event=ok steps=201",
        "ROLLBACK event=ok steps=-4",
        "CREATE event=ok capacity=1",
        "REPORT event=ok",
    ], "Zero, negative, over-limit capacities and rollback bounds.")

    add("14_edge_single_and_ties", "boundary", [
        "CREATE event=b capacity=1",
        "CREATE event=a capacity=1",
        "RSVP event=b guest=x status=wait",
        "RSVP event=a guest=x status=yes",
        "RSVP event=b guest=x status=yes",
        "ROLLBACK event=b steps=1",
        "LEADERBOARD",
        "FILTER event=b status=yes",
        "FILTER event=b status=wait",
        "REPORT event=b",
    ], "One-seat event, duplicate tokens, and deterministic ties.")

    add("15_cf_early_exits", "control_flow", [
        "CREATE event=E1 capacity=2",
        "RSVP event=E1 guest=g1 status=yes",
        "EXIT",
        "CREATE event=E2 capacity=2",
        "REPORT event=E2",
    ], "EXIT short-circuits all subsequent input.")

    add("16_cf_loop_continue_break", "control_flow", [
        "",
        "CREATE event=E1 capacity=2",
        "BADCMD stray",
        "RSVP event=E1 guest=g1 status=yes",
        "RSVP event=E1 guest=g1 status=maybe",
        "RSVP event=E1 guest=g2 status=wait",
        "CANCEL event=E1 guest=none",
        "RSVP event=E1 guest=g2 status=yes",
        "FILTER event=E1 status=yes",
        "",
        "QUIT",
    ], "Blank and bad lines are skipped while valid commands continue.")

    add("17_err_syntax_args", "error_handling", [
        "CREATE event=E1 capacity",
        "CREATE event=E1",
        "CREATE event=E1 capacity=2 extra=1",
        "RSVP event=E1 guest=g1",
        "RSVP event=E1 guest=g1 status=yes extra=1",
        "CREATE event=E1 capacity=2",
        "RSVP event=E1 guest=g1 status=maybe",
        "RSVP event=E1 guest= status=yes",
        "FILTER event=E1 status=yes",
        "REPORT event=E1",
    ], "Syntax and argument failures followed by valid recovery.")

    add("18_err_domain_recovery", "error_handling", [
        "CREATE event=E1 capacity=1",
        "RSVP event=nope guest=g1 status=yes",
        "RSVP event=E1 guest=g1 status=yes",
        "RSVP event=E1 guest=g2 status=yes",
        "CANCEL event=E1 guest=g2",
        "CANCEL event=E1 guest=g1",
        "CANCEL event=E1 guest=g1",
        "ROLLBACK event=E1 steps=1",
        "ROLLBACK event=E1 steps=9",
        "RSVP event=E1 guest=g2 status=yes",
        "REPORT event=E1",
    ], "Domain failures do not corrupt state and recovery succeeds.")

    add("19_stress_scale", "stress", build_scale(), "Six hundred deterministic commands.")
    add("20_stress_adversarial_churn", "stress", build_churn(),
        "Interleaved create, RSVP, cancel, rollback and query cycles.")
    return cases


def build_scale():
    lines = []
    for index in range(20):
        lines.append("CREATE event=S%02d capacity=%d" % (index, 10 + index))
        for guest in range(1, 6):
            lines.append("RSVP event=S%02d guest=g%02d status=yes" % (index, guest))
    while len(lines) < 590:
        event = RNG.randrange(20)
        guest = RNG.randrange(1, 30)
        status = RNG.choice(["yes", "no", "wait"])
        lines.append("RSVP event=S%02d guest=g%02d status=%s" % (event, guest, status))
    lines.extend(["REPORT event=S00", "REPORT event=S07", "FILTER event=S12 status=wait",
                  "LEADERBOARD", "EXIT"])
    return lines


def build_churn():
    lines = []
    for index in range(6):
        lines.append("CREATE event=C%d capacity=3" % index)
    for step in range(330):
        event = RNG.randrange(6)
        guest = RNG.randrange(1, 12)
        action = RNG.randrange(10)
        if action < 6:
            status = RNG.choice(["yes", "no", "wait"])
            lines.append("RSVP event=C%d guest=g%02d status=%s" % (event, guest, status))
        elif action < 8:
            lines.append("CANCEL event=C%d guest=g%02d" % (event, guest))
        elif action == 8:
            lines.append("ROLLBACK event=C%d steps=%d" % (event, RNG.randrange(1, 4)))
        else:
            lines.append(RNG.choice(["FILTER event=C%d status=yes" % event,
                                     "REPORT event=C%d" % event,
                                     "LEADERBOARD"]))
    lines.extend(["REPORT event=C0", "REPORT event=C5", "FILTER event=C3 status=yes", "QUIT"])
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = base_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p410_office_event_rsvp_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
