"""Deterministic case generator for the sport event organiser (seed 7777)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
RNG = random.Random(7777)
SPORTS = ("SOCCER", "HOOPS", "TENNIS", "RELAY")
SCORES = ((0, 0), (1, 0), (0, 1), (2, 1), (1, 1), (3, 2), (2, 2), (4, 0), (5, 3))
CASES = []


def add(cid, tag, description, lines):
    """Write one .in file and register its manifest entry."""
    os.makedirs(CASES_DIR, exist_ok=True)
    body = "\n".join(lines)
    if not body.endswith("\n"):
        body += "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8", newline="\n") as fh:
        fh.write(body)
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add("01_smoke_basic", "smoke", "Create an event, roster a team, assign a referee and inspect it.",
        ["EVENT id=S1 sport=SOCCER capacity=4 fee=2500",
         "TEAM event=S1 team=HAWKS seed=1",
         "REF event=S1 ref=WHISTLE grade=4",
         "REPORT kind=event event=S1",
         "EXIT"])
    add("02_smoke_workflow", "smoke", "Full happy path through fixture, result, table, stats and leaderboard.",
        ["EVENT id=S2 sport=HOOPS capacity=2 fee=0",
         "TEAM event=S2 team=ALPHA seed=1",
         "TEAM event=S2 team=BETA seed=2",
         "REF event=S2 ref=ZEBRA grade=2",
         "FIXTURE event=S2 fixture=M1 home=ALPHA away=BETA ref=ZEBRA slot=4",
         "PLAY fixture=M1 home_score=88 away_score=91",
         "REPORT kind=table event=S2",
         "REPORT kind=stats",
         "REPORT kind=top event=S2 k=2",
         "quit"])


def functional_cases():
    add("03_func_event_create", "functional", "Several sports, capacities and fees with event reports.",
        ["EVENT id=A1 sport=SOCCER capacity=6 fee=1200",
         "EVENT id=A2 sport=TENNIS capacity=2 fee=500",
         "EVENT id=A3 sport=RELAY capacity=4 fee=0",
         "REPORT kind=event event=A1",
         "REPORT kind=event event=A2",
         "REPORT kind=filter",
         "EXIT"])
    add("04_func_team_roster", "functional", "Roster fills capacity, flips to FULL and rejects overflow.",
        ["EVENT id=B1 sport=SOCCER capacity=3 fee=900",
         "TEAM event=B1 team=ONE seed=1",
         "TEAM event=B1 team=TWO seed=2",
         "TEAM event=B1 team=THREE seed=3",
         "REPORT kind=event event=B1",
         "TEAM event=B1 team=FOUR seed=4",
         "REPORT kind=table event=B1",
         "EXIT"])
    add("05_func_ref_crew", "functional", "Referee grades 1..5 and the four-official crew ceiling.",
        ["EVENT id=C1 sport=RELAY capacity=4 fee=100",
         "REF event=C1 ref=R1 grade=1",
         "REF event=C1 ref=R2 grade=2",
         "REF event=C1 ref=R3 grade=3",
         "REF event=C1 ref=R4 grade=5",
         "REF event=C1 ref=R5 grade=4",
         "REPORT kind=event event=C1",
         "EXIT"])
    add("06_func_fixture_schedule", "functional", "Multiple fixtures, duplicate slot and duplicate id rejection.",
        ["EVENT id=D1 sport=SOCCER capacity=4 fee=700",
         "TEAM event=D1 team=RED seed=1",
         "TEAM event=D1 team=BLUE seed=2",
         "TEAM event=D1 team=GREEN seed=3",
         "REF event=D1 ref=R1 grade=3",
         "REF event=D1 ref=R2 grade=4",
         "FIXTURE event=D1 fixture=G1 home=RED away=BLUE ref=R1 slot=1",
         "FIXTURE event=D1 fixture=G2 home=GREEN away=RED ref=R2 slot=2",
         "FIXTURE event=D1 fixture=G3 home=BLUE away=GREEN ref=R1 slot=2",
         "FIXTURE event=D1 fixture=G1 home=BLUE away=GREEN ref=R2 slot=3",
         "REPORT kind=table event=D1",
         "REPORT kind=event event=D1",
         "EXIT"])
    add("07_func_play_results", "functional", "Home win, draw and away win all reshape the standings.",
        ["EVENT id=E1 sport=SOCCER capacity=4 fee=300",
         "TEAM event=E1 team=A seed=1",
         "TEAM event=E1 team=B seed=2",
         "TEAM event=E1 team=C seed=3",
         "TEAM event=E1 team=D seed=4",
         "REF event=E1 ref=R1 grade=2",
         "FIXTURE event=E1 fixture=P1 home=A away=B ref=R1 slot=1",
         "FIXTURE event=E1 fixture=P2 home=C away=D ref=R1 slot=2",
         "FIXTURE event=E1 fixture=P3 home=A away=C ref=R1 slot=3",
         "PLAY fixture=P1 home_score=2 away_score=1",
         "PLAY fixture=P2 home_score=0 away_score=0",
         "PLAY fixture=P3 home_score=1 away_score=3",
         "REPORT kind=table event=E1",
         "REPORT kind=top event=E1 k=4",
         "REPORT kind=stats",
         "EXIT"])
    add("08_func_rollback_chain", "functional", "Chained rollbacks unwind play, fixture and roster mutations.",
        ["EVENT id=F1 sport=SOCCER capacity=4 fee=250",
         "TEAM event=F1 team=T1 seed=1",
         "TEAM event=F1 team=T2 seed=2",
         "REF event=F1 ref=R1 grade=3",
         "FIXTURE event=F1 fixture=Q1 home=T1 away=T2 ref=R1 slot=5",
         "PLAY fixture=Q1 home_score=3 away_score=0",
         "REPORT kind=event event=F1",
         "ROLLBACK n=1",
         "REPORT kind=event event=F1",
         "ROLLBACK n=3",
         "REPORT kind=event event=F1",
         "ROLLBACK n=99",
         "REPORT kind=filter",
         "EXIT"])
    add("09_func_stats_rollup", "functional", "Cross-event rollups exercise mean_bp and the lower median.",
        ["EVENT id=H1 sport=SOCCER capacity=2 fee=400",
         "EVENT id=H2 sport=HOOPS capacity=2 fee=800",
         "TEAM event=H1 team=A seed=1",
         "TEAM event=H1 team=B seed=2",
         "TEAM event=H2 team=C seed=1",
         "TEAM event=H2 team=D seed=2",
         "REF event=H1 ref=R1 grade=1",
         "REF event=H2 ref=R2 grade=5",
         "FIXTURE event=H1 fixture=N1 home=A away=B ref=R1 slot=1",
         "FIXTURE event=H1 fixture=N2 home=B away=A ref=R1 slot=2",
         "FIXTURE event=H2 fixture=N3 home=C away=D ref=R2 slot=1",
         "PLAY fixture=N1 home_score=1 away_score=1",
         "PLAY fixture=N2 home_score=4 away_score=0",
         "PLAY fixture=N3 home_score=2 away_score=3",
         "REPORT kind=stats",
         "REPORT kind=table event=H1",
         "REPORT kind=table event=H2",
         "EXIT"])
    add("10_func_filter_leaderboard", "functional", "Sport and status filters plus top-K cutoffs over live events.",
        ["EVENT id=J1 sport=SOCCER capacity=2 fee=10",
         "EVENT id=J2 sport=SOCCER capacity=3 fee=20",
         "EVENT id=J3 sport=TENNIS capacity=2 fee=30",
         "EVENT id=J4 sport=SOCCER capacity=2 fee=40",
         "TEAM event=J1 team=A seed=1",
         "TEAM event=J1 team=B seed=2",
         "TEAM event=J2 team=C seed=1",
         "TEAM event=J3 team=D seed=1",
         "TEAM event=J3 team=E seed=2",
         "TEAM event=J4 team=F seed=1",
         "TEAM event=J4 team=G seed=2",
         "REF event=J1 ref=R1 grade=2",
         "REF event=J4 ref=R2 grade=3",
         "FIXTURE event=J1 fixture=K1 home=A away=B ref=R1 slot=1",
         "FIXTURE event=J4 fixture=K2 home=F away=G ref=R2 slot=1",
         "PLAY fixture=K2 home_score=5 away_score=1",
         "REPORT kind=filter sport=SOCCER",
         "REPORT kind=filter status=LIVE",
         "REPORT kind=filter sport=SOCCER status=LIVE",
         "REPORT kind=top event=J4 k=1",
         "REPORT kind=top event=J4 k=2",
         "EXIT"])


def boundary_cases():
    add("11_edge_empty", "boundary", "Whitespace-only input, empty aggregates and a missing event lookup.",
        ["", "   ", "\t",
         "REPORT kind=filter",
         "REPORT kind=stats",
         "REPORT kind=table event=NONE",
         "ROLLBACK n=1",
         "REPORT kind=filter status=OPEN",
         "EXIT"])
    add("12_edge_thresholds", "boundary", "Exact score, slot, seed, grade and k boundaries.",
        ["EVENT id=G1 sport=TENNIS capacity=2 fee=0",
         "TEAM event=G1 team=A seed=1",
         "TEAM event=G1 team=B seed=2",
         "REF event=G1 ref=RA grade=1",
         "REF event=G1 ref=RB grade=5",
         "FIXTURE event=G1 fixture=H1 home=A away=B ref=RA slot=1",
         "PLAY fixture=H1 home_score=0 away_score=0",
         "FIXTURE event=G1 fixture=H2 home=A away=B ref=RB slot=99",
         "PLAY fixture=H2 home_score=99 away_score=0",
         "REPORT kind=top event=G1 k=32",
         "REPORT kind=stats",
         "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero fees, maximum capacity and out-of-range negatives.",
        ["EVENT id=Z1 sport=SOCCER capacity=0 fee=0",
         "EVENT id=Z1 sport=SOCCER capacity=33 fee=0",
         "EVENT id=Z1 sport=SOCCER capacity=2 fee=100001",
         "EVENT id=Z1 sport=SOCCER capacity=2 fee=0",
         "TEAM event=Z1 team=A seed=1",
         "TEAM event=Z1 team=B seed=2",
         "REF event=Z1 ref=R grade=0",
         "REF event=Z1 ref=R grade=6",
         "REF event=Z1 ref=R grade=1",
         "FIXTURE event=Z1 fixture=X home=A away=B ref=R slot=0",
         "FIXTURE event=Z1 fixture=X home=A away=B ref=R slot=100",
         "FIXTURE event=Z1 fixture=X home=A away=B ref=R slot=1",
         "PLAY fixture=X home_score=-1 away_score=2",
         "PLAY fixture=X home_score=99 away_score=99",
         "REPORT kind=table event=Z1",
         "REPORT kind=stats",
         "EXIT"])
    add("14_edge_single_and_ties", "boundary", "Single-team table plus seed tie-breaks on equal records.",
        ["EVENT id=TA sport=TENNIS capacity=2 fee=1",
         "TEAM event=TA team=X seed=1",
         "REPORT kind=table event=TA",
         "EVENT id=TB sport=RELAY capacity=3 fee=2",
         "TEAM event=TB team=P seed=2",
         "TEAM event=TB team=Q seed=1",
         "TEAM event=TB team=R seed=3",
         "REPORT kind=table event=TB",
         "EVENT id=TC sport=SOCCER capacity=2 fee=3",
         "TEAM event=TC team=M seed=1",
         "TEAM event=TC team=N seed=2",
         "REF event=TC ref=R1 grade=2",
         "FIXTURE event=TC fixture=W1 home=M away=N ref=R1 slot=1",
         "PLAY fixture=W1 home_score=1 away_score=1",
         "REPORT kind=table event=TC",
         "EXIT"])


def control_cases():
    add("15_cf_early_exits", "control_flow", "EXIT terminates before trailing junk; guard clauses short-circuit.",
        ["EVENT id=L1 sport=SOCCER capacity=2 fee=0",
         "REPORT kind=event event=L1",
         "EXIT",
         "EVENT id=L2 sport=SOCCER capacity=2 fee=0",
         "GARBAGE nonsense",
         "REPORT kind=stats"])
    add("16_cf_loop_continue_break", "control_flow", "Blank lines, malformed lines and unknown verbs are skipped without stopping.",
        ["", "REPORT kind=filter", "   ", "NOPE", "EVENT id=M1",
         "EVENT id=M1 sport=SOCCER capacity=3 fee=5",
         "TEAM event=M1 team=A seed=1",
         "   ", "EVENT id=M2 sport=HOOPS capacity=2 fee=6",
         "TEAM event=M2 team=B seed=2",
         "TEAM event=M2 team=C seed=1",
         "REF event=M2 ref=R grade=4",
         "FIXTURE event=M2 fixture=F home=C away=B ref=R slot=2",
         "PLAY fixture=F home_score=7 away_score=2",
         "REPORT kind=table event=M2",
         "EXIT"])


def error_cases():
    add("17_err_syntax_args", "error_handling", "Malformed tokens, bad types, bad enums and bad keys, then recovery.",
        ["EVENT id=K1 sport=SOCCER",
         "EVENT id=K1 sport=SOCCER capacity=4 fee=0 extra=1",
         "EVENT id=K1 sport=CHESS capacity=4 fee=0",
         "EVENT id=K1 sport=SOCCER capacity=0 fee=0",
         "EVENT id=K1 sport=SOCCER capacity=4 fee=999999",
         "EVENT id=1BAD sport=SOCCER capacity=4 fee=0",
         "EVENT id=K1 sport=SOCCER capacity=4 fee=-5",
         "EVENT invalid",
         "EVENT id=K1 id=K2 sport=SOCCER capacity=4 fee=0",
         "WHATEVER x=1",
         "TEAM event=K1 team=T1 seed=1",
         "EVENT id=K1 sport=SOCCER capacity=4 fee=0",
         "TEAM event=K1 team=T1 seed=1",
         "REPORT kind=nope event=K1",
         "REPORT kind=event",
         "EXIT"])
    add("18_err_domain_recovery", "error_handling", "Duplicate, missing, state and limit errors each followed by a valid command.",
        ["EVENT id=L1 sport=SOCCER capacity=2 fee=0",
         "EVENT id=L1 sport=HOOPS capacity=4 fee=1",
         "TEAM event=NOPE team=X seed=1",
         "TEAM event=L1 team=T1 seed=1",
         "TEAM event=L1 team=T1 seed=2",
         "TEAM event=L1 team=T2 seed=1",
         "REF event=L1 ref=R1 grade=2",
         "REF event=L1 ref=R1 grade=3",
         "TEAM event=L1 team=T2 seed=2",
         "FIXTURE event=L1 fixture=X1 home=T1 away=T2 ref=R1 slot=1",
         "FIXTURE event=L1 fixture=X1 home=T2 away=T1 ref=R1 slot=2",
         "REF event=L1 ref=R2 grade=4",
         "FIXTURE event=L1 fixture=X2 home=T1 away=T2 ref=R2 slot=1",
         "PLAY fixture=X1 home_score=0 away_score=2",
         "PLAY fixture=X1 home_score=1 away_score=1",
         "PLAY fixture=NOPE home_score=1 away_score=1",
         "REPORT kind=table event=L1",
         "ROLLBACK n=0",
         "ROLLBACK n=1",
         "REPORT kind=table event=L1",
         "EXIT"])


def stress_cases():
    lines = []
    for e in range(10):
        lines.append("EVENT id=E%d sport=%s capacity=10 fee=%d" % (e, SPORTS[e % 4], 100 * (e + 1)))
    for e in range(10):
        for t in range(10):
            lines.append("TEAM event=E%d team=T%d seed=%d" % (e, t, t + 1))
    for e in range(10):
        for r in range(4):
            lines.append("REF event=E%d ref=R%d grade=%d" % (e, r, (r % 5) + 1))
    for e in range(10):
        for i in range(8):
            home = i % 10
            away = (i + 3) % 10
            lines.append("FIXTURE event=E%d fixture=F%d%d home=T%d away=T%d ref=R%d slot=%d"
                         % (e, e, i, home, away, i % 4, i + 1))
    for e in range(10):
        for i in range(8):
            hs, as_ = SCORES[(e + i) % len(SCORES)]
            lines.append("PLAY fixture=F%d%d home_score=%d away_score=%d" % (e, i, hs, as_))
    for i in range(200):
        e = i % 10
        kind = i % 5
        if kind == 0:
            lines.append("REPORT kind=table event=E%d" % e)
        elif kind == 1:
            lines.append("REPORT kind=stats")
        elif kind == 2:
            lines.append("REPORT kind=filter sport=%s" % SPORTS[i % 4])
        elif kind == 3:
            lines.append("REPORT kind=top event=E%d k=%d" % (e, (i % 32) + 1))
        else:
            lines.append("REPORT kind=event event=E%d" % e)
    lines.append("EXIT")
    add("19_stress_scale", "stress", "511-command scale run across ten events and eighty fixtures.", lines)

    churn = []
    for e in range(4):
        churn.append("EVENT id=C%d sport=%s capacity=8 fee=%d" % (e, SPORTS[e], 500 + e))
        for t in range(4):
            churn.append("TEAM event=C%d team=T%d seed=%d" % (e, t, t + 1))
        for r in range(2):
            churn.append("REF event=C%d ref=R%d grade=%d" % (e, r, r + 2))
    for e in range(4):
        for rnd in range(6):
            for i in range(3):
                fid = "C%d_R%d_%d" % (e, rnd, i)
                home = (rnd + i) % 4
                away = (home + 1 + (i % 2)) % 4
                if away == home:
                    away = (home + 2) % 4
                churn.append("FIXTURE event=C%d fixture=%s home=T%d away=T%d ref=R%d slot=%d"
                             % (e, fid, home, away, i % 2, rnd * 3 + i + 1))
                hs, as_ = SCORES[(e + rnd + i) % len(SCORES)]
                churn.append("PLAY fixture=%s home_score=%d away_score=%d" % (fid, hs, as_))
                if (rnd + i) % 3 == 0:
                    churn.append("ROLLBACK n=1")
                    churn.append("REPORT kind=event event=C%d" % e)
                elif (rnd + i) % 3 == 1:
                    churn.append("REPORT kind=table event=C%d" % e)
                else:
                    churn.append("ROLLBACK n=2")
                    churn.append("REPORT kind=top event=C%d k=2" % e)
    churn.append("REPORT kind=stats")
    churn.append("REPORT kind=filter status=FULL")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress",
        "Interleaved create/play/rollback/query churn over four events.", churn)


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p067_sport_event_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    path = os.path.join(ROOT, "manifest.json")
    with open(path, "w", encoding="utf-8", newline="\n") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    main()
