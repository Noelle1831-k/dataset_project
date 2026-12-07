#!/usr/bin/env python3
"""Deterministic case generator for the BookTrack four-language parity suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add_case(case_id, tag, lines, description):
    """Register one deterministic input transcript."""
    CASES.append((case_id, tag, list(lines), description))


def emit(case_id, lines):
    """Write a transcript with a final newline and return its relative path."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    path = CASES_DIR / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return f"cases/{case_id}.in"


def user_name(index):
    return f"reader{index}"


def book_name(index):
    return f"book{index:02d}"


# 01-02: smoke coverage, explicit exit and clean EOF.
add_case("01_smoke_basic", "smoke", [
    "PROFILE user=u1 name=Ada goal=500",
    "ADD user=u1 book=b1 title=Dune pages=200",
    "READ user=u1 book=b1 delta=40",
    "REPORT user=u1",
    "EXIT",
], "One profile and one book through read and report.")
add_case("02_smoke_workflow", "smoke", [
    "PROFILE user=u1 name=Ada goal=400",
    "PROFILE user=u2 name=Ben goal=300",
    "ADD user=u1 book=b1 title=Dune pages=200",
    "ADD user=u2 book=b2 title=Emma pages=120 state=read",
    "READ user=u1 book=b1 delta=80",
    "REPORT user=u1",
    "REPORT scope=filter user=u1 state=reading sort=progress order=desc",
    "REPORT scope=leaderboard top=3",
    "ROLLBACK steps=1",
    "REPORT user=u1",
], "Two-profile cross-command workflow ending at EOF.")

# 03-10: functional coverage for every command and algorithm branch.
add_case("03_func_profile_crud", "functional", [
    "PROFILE user=u1 name=Ada goal=300",
    "PROFILE user=u1 name=Ada_Lovelace goal=450",
    "PROFILE user=u2 name=Ben goal=200",
    "ADD user=u1 book=b1 title=Notes pages=90",
    "READ user=u1 book=b1 delta=30",
    "REPORT user=u1",
    "EXIT",
], "Profile creation and in-place update preserve entries.")
add_case("04_func_add_states", "functional", [
    "PROFILE user=u1 name=Ada goal=500",
    "ADD user=u1 book=a title=Alpha pages=20 state=want",
    "ADD user=u1 book=b title=Beta pages=40 state=reading",
    "ADD user=u1 book=c title=Gamma pages=60 state=read",
    "REPORT user=u1",
    "REPORT scope=filter user=u1 sort=title",
    "EXIT",
], "All three legal ADD starting states.")
add_case("05_func_read_progress", "functional", [
    "PROFILE user=u1 name=Ada goal=500",
    "ADD user=u1 book=b1 title=Atlas pages=30",
    "READ user=u1 book=b1 delta=1",
    "READ user=u1 book=b1 delta=9",
    "READ user=u1 book=b1 delta=10",
    "READ user=u1 book=b1 delta=10",
    "REPORT user=u1",
    "REPORT scope=filter user=u1 sort=progress order=desc",
    "EXIT",
], "Incremental reads reach an exact full-book threshold.")
add_case("06_func_status_transitions", "functional", [
    "PROFILE user=u1 name=Ada goal=250",
    "ADD user=u1 book=a title=Alpha pages=50",
    "STATUS user=u1 book=a state=reading",
    "STATUS user=u1 book=a state=read",
    "ADD user=u1 book=b title=Beta pages=80",
    "STATUS user=u1 book=b state=read",
    "STATUS user=u1 book=b state=read",
    "REPORT user=u1",
    "EXIT",
], "Want to reading to read, plus a direct jump and idempotent read.")
add_case("07_func_rollback_chain", "functional", [
    "PROFILE user=u1 name=Ada goal=300",
    "ADD user=u1 book=b1 title=One pages=100",
    "READ user=u1 book=b1 delta=25",
    "STATUS user=u1 book=b1 state=read",
    "REMOVE user=u1 book=b1",
    "ROLLBACK steps=1",
    "REPORT user=u1",
    "ROLLBACK steps=2",
    "REPORT user=u1",
    "ROLLBACK steps=2",
    "REPORT scope=leaderboard top=2",
    "EXIT",
], "Rollback restores remove, status and read snapshots in order.")
add_case("08_func_report_stats", "functional", [
    "PROFILE user=u1 name=Ada goal=360",
    "ADD user=u1 book=b1 title=One pages=80",
    "ADD user=u1 book=b2 title=Two pages=120",
    "ADD user=u1 book=b3 title=Three pages=160",
    "READ user=u1 book=b1 delta=40",
    "READ user=u1 book=b2 delta=120",
    "READ user=u1 book=b3 delta=20",
    "REPORT user=u1",
    "EXIT",
], "Mean, median, percentages and score with mixed statuses.")
add_case("09_func_filter_sort", "functional", [
    "PROFILE user=u1 name=Ada goal=500",
    "ADD user=u1 book=d title=Delta pages=100",
    "ADD user=u1 book=a title=Alpha pages=100",
    "ADD user=u1 book=c title=Charlie pages=100 state=read",
    "READ user=u1 book=d delta=50",
    "READ user=u1 book=a delta=50",
    "REPORT scope=filter user=u1 sort=title order=desc",
    "REPORT scope=filter user=u1 state=reading sort=progress order=desc",
    "REPORT scope=filter user=u1 min=50 sort=book order=desc",
    "EXIT",
], "Filtering by state and page floor across every sort mode.")
add_case("10_func_leaderboard_ties", "functional", [
    "PROFILE user=u3 name=Cy goal=200",
    "PROFILE user=u1 name=Ada goal=300",
    "PROFILE user=u2 name=Ben goal=300",
    "ADD user=u1 book=a title=Alpha pages=100 state=read",
    "ADD user=u1 book=b title=Beta pages=100 state=read",
    "ADD user=u2 book=c title=Gamma pages=100 state=read",
    "ADD user=u2 book=d title=Delta pages=100 state=read",
    "REPORT scope=leaderboard top=2",
    "REPORT scope=leaderboard top=5",
    "EXIT",
], "Leaderboard multi-key tie breaking and top-K truncation.")

# 11-14: boundary sweeps for emptiness, thresholds, signs and ties.
add_case("11_edge_empty", "boundary", [
    "REPORT scope=leaderboard top=1",
    "ROLLBACK steps=1",
    "REPORT scope=filter user=ghost",
    "EXIT",
], "Empty registry queries and rollback on an empty journal.")
add_case("12_edge_thresholds", "boundary", [
    "PROFILE user=u1 name=Edge goal=100",
    "ADD user=u1 book=b1 title=Threshold pages=100",
    "READ user=u1 book=b1 delta=99",
    "READ user=u1 book=b1 delta=1",
    "READ user=u1 book=b1 delta=1",
    "ADD user=u1 book=b2 title=Half pages=50",
    "READ user=u1 book=b2 delta=25",
    "REPORT scope=filter user=u1 min=25 sort=progress",
    "REPORT scope=filter user=u1 min=26 sort=progress",
    "EXIT",
], "Exact equality, one-past overflow and inclusive minimum filters.")
add_case("13_edge_zero_neg_extremes", "boundary", [
    "PROFILE user=u1 name=Zero goal=-1",
    "PROFILE user=u1 name=Zero goal=1",
    "ADD user=u1 book=b1 title=Zero pages=0",
    "ADD user=u1 book=b1 title=Zero pages=1",
    "READ user=u1 book=b1 delta=-5",
    "READ user=u1 book=b1 delta=999999",
    "READ user=u1 book=b1 delta=1",
    "REPORT user=u1",
    "EXIT",
], "Negative controls, zero pages and extreme numeric bounds.")
add_case("14_edge_single_and_ties", "boundary", [
    "PROFILE user=u1 name=Ada goal=100",
    "PROFILE user=u2 name=Ben goal=100",
    "ADD user=u1 book=a title=Same pages=100 state=read",
    "ADD user=u2 book=b title=Same pages=100 state=read",
    "REPORT scope=leaderboard top=2",
    "REPORT scope=filter user=u1 sort=title",
    "REPORT scope=filter user=u1 sort=book order=desc",
    "EXIT",
], "Single-row filters and complete leaderboard ties.")

# 15-16: control flow, early termination and recovery loops.
add_case("15_cf_early_exits", "control_flow", [
    "PROFILE user=u1 name=Ada goal=100",
    "ADD user=u1 book=a title=Alpha pages=20",
    "EXIT",
    "READ user=u1 book=a delta=10",
    "REPORT user=u1",
], "EXIT stops immediately; trailing commands are unreachable.")
add_case("16_cf_loop_continue_break", "control_flow", [
    "",
    "PROFILE user=u1 name=Ada goal=200",
    "NOPE user=u1",
    "READ user=u1 book=missing delta=1",
    "ADD user=u1 book=a title=Alpha pages=40",
    "READ user=u1 book=a delta=20",
    "REPORT user=u1",
    "QUIT",
], "Blank and failing lines are skipped, then a guarded QUIT exits.")

# 17-18: syntax/argument failures and domain recovery with valid follow-ups.
add_case("17_err_syntax_args", "error_handling", [
    "BOGUS x=1",
    "PROFILE user=u1 name=Ada",
    "PROFILE user=u1 name=Ada goal=oops",
    "PROFILE user=u1 name=Ada goal=100 extra=x",
    "PROFILE user=u1 name=Ada goal=100",
    "ADD user=u1 book=b1 title=Alpha pages=40",
    "ADD user=u1 book=b1 title=Duplicate pages=40",
    "STATUS user=u1 book=b1 state=sideways",
    "REPORT user=u1",
    "EXIT",
], "Malformed syntax and bad arguments are followed by clean recovery.")
add_case("18_err_domain_recovery", "error_handling", [
    "PROFILE user=u1 name=Ada goal=100",
    "ADD user=u1 book=a title=Alpha pages=30",
    "ADD user=u1 book=b title=Beta pages=20",
    "READ user=u1 book=missing delta=2",
    "READ user=u1 book=a delta=31",
    "STATUS user=u1 book=b state=read",
    "STATUS user=u1 book=b state=want",
    "REMOVE user=u1 book=missing",
    "ROLLBACK steps=1",
    "REPORT user=u1",
    "EXIT",
], "Missing IDs, overrun, illegal demotion and one-step recovery.")

# 19-20: deterministic large-scale and adversarial churn transcripts.
scale = []
for i in range(1, 13):
    scale.append(f"PROFILE user={user_name(i)} name=Reader{i} goal={100 + i * 50}")
for b in range(1, 41):
    scale.append(f"ADD user={user_name((b % 12) + 1)} book={book_name(b)} "
                 f"title=Title{b} pages={50 + b * 10}")
for step in range(560):
    reader = user_name(RNG.randint(1, 12))
    book = book_name(RNG.randint(1, 40))
    action = RNG.randrange(6)
    if action == 0:
        scale.append(f"READ user={reader} book={book} delta={RNG.randint(1, 40)}")
    elif action == 1:
        state = RNG.choice(["want", "reading", "read"])
        scale.append(f"STATUS user={reader} book={book} state={state}")
    elif action == 2:
        scale.append(f"REPORT user={reader}")
    elif action == 3:
        sort_key = RNG.choice(["book", "title", "progress"])
        order = RNG.choice(["asc", "desc"])
        scale.append(f"REPORT scope=filter user={reader} min={RNG.randint(0, 60)} "
                     f"sort={sort_key} order={order}")
    elif action == 4:
        scale.append(f"REPORT scope=leaderboard top={RNG.randint(1, 12)}")
    else:
        scale.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
scale.append("EXIT")
add_case("19_stress_scale", "stress", scale,
         "613-command deterministic scale run across 12 readers and 40 books.")

churn = []
for i in range(1, 9):
    churn.append(f"PROFILE user={user_name(i)} name=Reader{i} goal={200 + i * 20}")
for b in range(1, 31):
    churn.append(f"ADD user={user_name((b % 8) + 1)} book={book_name(b)} "
                 f"title=Churn{b} pages={20 + b * 3}")
for step in range(380):
    reader = user_name(RNG.randint(1, 8))
    book = book_name(RNG.randint(1, 34))
    action = RNG.randrange(7)
    if action == 0:
        churn.append(f"ADD user={reader} book={book} title=Cycle{step} "
                     f"pages={20 + step % 70}")
    elif action == 1:
        churn.append(f"READ user={reader} book={book} delta={1 + step % 25}")
    elif action == 2:
        state = RNG.choice(["want", "reading", "read"])
        churn.append(f"STATUS user={reader} book={book} state={state}")
    elif action == 3:
        churn.append(f"REMOVE user={reader} book={book}")
    elif action == 4:
        churn.append(f"REPORT scope=filter user={reader} "
                     f"sort={RNG.choice(['book', 'title', 'progress'])}")
    elif action == 5:
        churn.append(f"ROLLBACK steps={RNG.randint(0, 3)}")
    else:
        churn.append(f"PROFILE user={reader} name=Reader{RNG.randint(1, 8)} "
                     f"goal={100 + RNG.randint(1, 500)}")
churn.append("EXIT")
add_case("20_stress_adversarial_churn", "stress", churn,
         "419-command create/update/remove/rollback/query churn cycle.")


def main():
    """Write every transcript and the canonical manifest."""
    cases = []
    for case_id, tag, lines, description in CASES:
        in_file = emit(case_id, lines)
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p329_booktrack",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
