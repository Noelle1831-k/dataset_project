"""Generate deterministic Model-B protocol cases and their manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, text, description):
    """Write one input case and register its manifest entry."""
    lines = text.strip("\n")
    payload = lines + ("\n" if lines else "")
    (CASE_DIR / f"{case_id}.in").write_text(payload, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", """
REGISTER id=A1 kind=BOARD palette=32 complexity=45 score=780
INSPECT id=A1
REPORT
EXIT
""", "Register one board, inspect it, and report totals.")

add("02_smoke_workflow", "smoke", """
REGISTER id=B1 kind=CARD palette=90 complexity=30 score=640
REGISTER id=B2 kind=TOKEN palette=12 complexity=20 score=880
UPDATE id=B1 status=REVIEW score=710
FILTER kind=CARD
LEADERBOARD n=2
QUIT
""", "Short create-update-query workflow over two kinds.")

add("03_func_register_inspect", "functional", """
REGISTER id=BOARD_A kind=BOARD palette=255 complexity=100 score=1000
REGISTER id=CARD_A kind=CARD palette=0 complexity=1 score=0 status=REVIEW
INSPECT id=BOARD_A
INSPECT id=CARD_A
REGISTER id=BOARD_A kind=DIE palette=5 complexity=5 score=5
INSPECT id=MISSING
""", "Cover register bounds plus duplicate and missing inspection.")

add("04_func_update_policy", "functional", """
REGISTER id=U1 kind=TILE palette=10 complexity=20 score=300
UPDATE id=U1 status=REVIEW
UPDATE id=U1 status=APPROVED score=990
UPDATE id=U1 status=ARCHIVED
UPDATE id=U1 status=DRAFT
UPDATE id=U1 palette=11 complexity=21 score=301
INSPECT id=U1
""", "Exercise legal transitions, one illegal transition, and numeric patch fields.")

add("05_func_remove_restore", "functional", """
REGISTER id=R1 kind=DIE palette=7 complexity=33 score=500
UPDATE id=R1 score=550 status=REVIEW
REMOVE id=R1
INSPECT id=R1
ROLLBACK id=R1
INSPECT id=R1
REMOVE id=R1
ROLLBACK id=R1 steps=2
INSPECT id=R1
""", "Remove then rollback restore points and inspect recovery.")

add("06_func_filter_sort", "functional", """
REGISTER id=F1 kind=BOARD palette=1 complexity=70 score=400 status=APPROVED
REGISTER id=F2 kind=BOARD palette=2 complexity=20 score=900
REGISTER id=F3 kind=CARD palette=3 complexity=20 score=400
REGISTER id=F4 kind=BOARD palette=4 complexity=90 score=700 status=REVIEW
FILTER kind=BOARD min_score=400 max_score=800 sort=score order=desc
FILTER sort=complexity order=asc
FILTER status=REVIEW sort=id
FILTER min_score=901
""", "Cover equality, inclusive ranges, three sort keys, and empty result header.")

add("07_func_leaderboard_ties", "functional", """
REGISTER id=L1 kind=CARD palette=1 complexity=50 score=800
REGISTER id=L2 kind=CARD palette=2 complexity=70 score=800
REGISTER id=L3 kind=CARD palette=3 complexity=70 score=800
REGISTER id=L4 kind=BOARD palette=4 complexity=99 score=800
REGISTER id=L5 kind=CARD palette=5 complexity=10 score=1000
LEADERBOARD n=3 kind=CARD
LEADERBOARD kind=BOARD
LEADERBOARD n=20
""", "Multi-key leaderboard ordering and top-K truncation.")

add("08_func_report_metrics", "functional", """
REGISTER id=M1 kind=BOARD palette=1 complexity=10 score=0
REGISTER id=M2 kind=CARD palette=2 complexity=20 score=250
REGISTER id=M3 kind=TOKEN palette=3 complexity=90 score=1000
REGISTER id=M4 kind=TILE palette=4 complexity=89 score=751
UPDATE id=M2 status=REVIEW
UPDATE id=M3 status=REVIEW
UPDATE id=M3 status=APPROVED
UPDATE id=M4 status=REVIEW
UPDATE id=M4 status=APPROVED
REPORT
""", "Report status counts, floor mean, even median, max, and alerts.")

add("09_func_rollback_chain", "functional", """
REGISTER id=J1 kind=BOARD palette=1 complexity=10 score=100
UPDATE id=J1 score=200
UPDATE id=J1 score=300
UPDATE id=J1 score=400
ROLLBACK id=J1 steps=2
INSPECT id=J1
ROLLBACK id=J1 steps=2
REPORT
ROLLBACK id=J1
""", "Replay two snapshots twice then attempt an exhausted rollback.")

add("10_func_cross_state", "functional", """
REGISTER id=X1 kind=DIE palette=8 complexity=44 score=600
REGISTER id=X2 kind=TILE palette=9 complexity=88 score=240
UPDATE id=X2 complexity=90 status=REVIEW
FILTER status=REVIEW
LEADERBOARD n=2
REMOVE id=X1
UPDATE id=X1 score=610
ROLLBACK id=X1
INSPECT id=X1
REPORT
""", "Carry registry, journal, alerts, and metrics across commands.")

add("11_edge_empty", "boundary", "\n\n   \nEXIT\n", "Empty and whitespace-only lines produce no output.")

add("12_edge_thresholds", "boundary", """
REGISTER id=T249 kind=BOARD palette=0 complexity=89 score=249
REGISTER id=T250 kind=CARD palette=255 complexity=90 score=250
REGISTER id=T251 kind=TOKEN palette=1 complexity=100 score=251
UPDATE id=T249 score=250
UPDATE id=T249 score=249
UPDATE id=T250 status=REVIEW
REPORT
""", "Sweep score 249/250/251 and complexity 89/90/100 policy edges.")

add("13_edge_zero_neg_extremes", "boundary", """
REGISTER id=E0 kind=DIE palette=0 complexity=1 score=0
REGISTER id=E1 kind=BOARD palette=255 complexity=100 score=1000
REGISTER id=E2 kind=TILE palette=-1 complexity=1 score=50
REGISTER id=E3 kind=CARD palette=0 complexity=0 score=50
REGISTER id=E4 kind=TOKEN palette=0 complexity=1 score=1001
UPDATE id=E0 score=-1 palette=256 complexity=101
FILTER min_score=-1
LEADERBOARD n=21
""", "Check inclusive extremes and rejection just outside every range.")

add("14_edge_single_and_ties", "boundary", """
REGISTER id=S1 kind=TOKEN palette=4 complexity=60 score=500 status=APPROVED
FILTER sort=score order=desc
LEADERBOARD n=1
REPORT
REGISTER id=S2 kind=TOKEN palette=5 complexity=60 score=500 status=APPROVED
REGISTER id=S3 kind=TOKEN palette=6 complexity=60 score=500 status=APPROVED
FILTER sort=score order=desc
LEADERBOARD n=3 status=APPROVED
""", "Single-asset queries followed by fully tied ranking.")

add("15_cf_early_exits", "control_flow", """
REGISTER id=Q1 kind=CARD palette=1 complexity=10 score=100
FILTER status=DRAFT
EXIT
REGISTER id=Q2 kind=BOARD palette=2 complexity=20 score=200
REPORT
""", "EXIT stops before later valid commands.")

add("16_cf_loop_continue_break", "control_flow", """
REGISTER id=C1 kind=BOARD palette=1 complexity=10 score=100
BROKEN
REGISTER id=C2 kind=CARD palette=2 complexity=20 score=200
UPDATE id=C2
UPDATE id=C2 status=REVIEW
FILTER kind=CARD
FILTER kind=CARD min_score=900 max_score=100
REPORT
QUIT
REPORT
""", "Malformed and failing lines are skipped while state continues.")

add("17_err_syntax_args", "error_handling", """
REGISTER id=A1 kind=BOARD palette=12 complexity=40 score=700
REGISTER id=A2 id=A3 kind=CARD palette=1 complexity=2 score=3
UPDATE id=A1 score
UPDATE id=A1
UPDATE id=A1 kind=CARD
FILTER min_score=800 max_score=700
FILTER sort=palette
REPORT extra=1
LEADERBOARD n=0
INSPECT
ROLLBACK steps=2
REGISTER id=ok kind=DIE palette=1 complexity=2 score=3
INSPECT id=OK
""", "Malformed tokens, unknown/extra args, and a valid recovery record.")

add("18_err_domain_recovery", "error_handling", """
REGISTER id=V1 kind=BOARD palette=1 complexity=10 score=10
UPDATE id=V1 status=APPROVED
UPDATE id=V1 status=DRAFT
REMOVE id=V1
REMOVE id=V1
ROLLBACK id=V1
ROLLBACK id=V1
UPDATE id=V1 score=20 status=REVIEW
REGISTER id=V2 kind=NOPE palette=1 complexity=2 score=3
REGISTER id=V2 kind=BOARD palette=1 complexity=2 score=3
INSPECT id=V2
""", "Domain state, duplicate removal, rollback, and invalid-kind recovery.")

stress = []
for index in range(140):
    ident = f"P{index:03d}"
    kind = RNG.choice(["BOARD", "CARD", "TOKEN", "TILE", "DIE"])
    palette = RNG.randint(0, 255)
    complexity = RNG.randint(1, 100)
    score = RNG.randint(0, 1000)
    stress.append(f"REGISTER id={ident} kind={kind} palette={palette} complexity={complexity} score={score}")
for index in range(140):
    ident = f"P{index:03d}"
    mode = RNG.randint(0, 3)
    if mode == 0:
        stress.append(f"UPDATE id={ident} score={RNG.randint(0, 1000)}")
    elif mode == 1:
        stress.append(f"UPDATE id={ident} complexity={RNG.randint(1, 100)}")
    elif mode == 2:
        stress.append(f"UPDATE id={ident} status=REVIEW")
    else:
        stress.append(f"UPDATE id={ident} palette={RNG.randint(0, 255)} status=APPROVED")
for index in range(80):
    stress.append(f"FILTER kind={RNG.choice(['BOARD', 'CARD', 'TOKEN', 'TILE', 'DIE'])} min_score={RNG.randint(0, 500)} sort=score order=desc")
for index in range(60):
    stress.append(f"LEADERBOARD n={RNG.randint(1, 20)}")
for index in range(60):
    stress.append(f"INSPECT id=P{RNG.randint(0, 139):03d}")
for index in range(60):
    ident = f"P{RNG.randint(0, 139):03d}"
    stress.append(f"REMOVE id={ident}" if index % 2 == 0 else f"ROLLBACK id={ident}")
for index in range(60):
    stress.append("REPORT" if index % 10 == 0 else f"UPDATE id=P{RNG.randint(0, 139):03d} score={RNG.randint(0, 1000)}")
stress.append("EXIT")
add("19_stress_scale", "stress", "\n".join(stress), "More than 500 deterministic mixed commands at scale.")

churn = []
for index in range(30):
    churn.append(f"REGISTER id=Z{index:02d} kind={RNG.choice(['BOARD', 'CARD', 'TOKEN', 'TILE', 'DIE'])} palette={RNG.randint(0, 255)} complexity={RNG.randint(1, 100)} score={RNG.randint(0, 1000)}")
for cycle in range(8):
    for index in range(30):
        ident = f"Z{index:02d}"
        action = (cycle + index) % 5
        if action == 0:
            churn.append(f"UPDATE id={ident} score={RNG.randint(0, 1000)}")
        elif action == 1:
            churn.append(f"UPDATE id={ident} status=REVIEW")
        elif action == 2:
            churn.append(f"FILTER kind=BOARD min_score={RNG.randint(0, 400)} sort=complexity order=desc")
        elif action == 3:
            churn.append(f"REMOVE id={ident}")
        else:
            churn.append(f"ROLLBACK id={ident} steps={RNG.randint(1, 3)}")
    for query in range(12):
        churn.append("REPORT" if query % 4 == 0 else f"LEADERBOARD n={RNG.randint(1, 8)}")
churn.append("QUIT")
add("20_stress_adversarial_churn", "stress", "\n".join(churn), "Interleaved create/update/remove/rollback/query churn cycles.")

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p273_board_game_art_designer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
