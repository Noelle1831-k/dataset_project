import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES = ROOT / "tests" / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def block(*lines):
    return "\n".join(lines) + "\n"


records = []


def add(cid, tag, description, content):
    path = CASES / f"{cid}.in"
    path.write_text(content, encoding="utf-8")
    records.append({
        "id": cid,
        "tag": tag,
        "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Create, deploy, rank, simulate, undo, and summarize a small squad.",
    block(
        "INIT", "RECRUIT 1 TANK 80 120 900", "RECRUIT 2 DPS 160 40 500",
        "DEPLOY 1", "DEPLOY 2", "RANK 5", "STATS",
        "BATTLE 120 30 1200", "UNDO", "UNDO", "STATS", "QUIT"))

add("02_smoke_workflow", "smoke", "Mixed-role workflow with battle, filtered rank, dismissal, and undo.",
    block(
        "INIT", "RECRUIT 10 SUPPORT 70 30 400", "RECRUIT 11 DPS 200 20 600",
        "RECRUIT 12 TANK 60 180 1500", "DEPLOY 10", "DEPLOY 11", "DEPLOY 12",
        "BATTLE 300 60 5000", "RANK 3 ALL 50", "DISMISS 11", "UNDO", "STATS", "QUIT"))

add("03_func_recruit_dismiss", "functional", "Recruit validation, duplicate ids, dismissal, and undo restoration.",
    block(
        "INIT", "RECRUIT 5 DPS 100 20 400", "RECRUIT 5 TANK 10 10 20",
        "RECRUIT 6 BAD 10 10 20", "DISMISS 5", "DISMISS 5", "DISMISS 6",
        "RANK 3", "STATS", "UNDO", "RANK 3", "QUIT"))

add("04_func_deploy_capacity", "functional", "Deployment cap, already-deployed guards, removal, and re-deployment.",
    block(
        "INIT", "RECRUIT 1 TANK 10 20 100", "RECRUIT 2 DPS 20 10 100",
        "RECRUIT 3 DPS 30 10 100", "RECRUIT 4 SUPPORT 40 10 100",
        "RECRUIT 5 TANK 50 20 100", "RECRUIT 6 DPS 60 10 100", "RECRUIT 7 DPS 70 10 100",
        "DEPLOY 1", "DEPLOY 2", "DEPLOY 3", "DEPLOY 4", "DEPLOY 5",
        "DEPLOY 6", "DEPLOY 1", "DISMISS 1", "DEPLOY 6", "DEPLOY 7",
        "UNDO", "DEPLOY 7", "STATS", "QUIT"))

add("05_func_undo_layers", "functional", "Nested inverse replay through dismiss, deploy, and recruit history.",
    block(
        "INIT", "RECRUIT 1 DPS 90 30 450", "RECRUIT 2 TANK 40 150 1200",
        "RECRUIT 3 SUPPORT 60 25 350", "DISMISS 2", "DEPLOY 1", "UNDO",
        "STATS", "UNDO", "STATS", "UNDO", "RANK 5", "BATTLE 40 0 300", "QUIT"))

add("06_func_rank_ties", "functional", "Score ties are resolved by ascending id, independent of insertion order.",
    block(
        "INIT", "RECRUIT 9 DPS 100 50 500", "RECRUIT 7 DPS 100 50 500",
        "RECRUIT 8 DPS 100 50 500", "RECRUIT 10 TANK 100 50 500",
        "RECRUIT 3 DPS 40 10 120", "RANK 5", "RANK 2 DPS", "STATS", "QUIT"))

add("07_func_rank_filter", "functional", "Role filters, minimum-power scans, zero limit, and ALL semantics.",
    block(
        "INIT", "RECRUIT 1 TANK 30 80 600", "RECRUIT 2 DPS 120 20 400",
        "RECRUIT 3 SUPPORT 45 15 300", "RECRUIT 4 DPS 220 30 700",
        "RECRUIT 5 TANK 10 200 1500", "RECRUIT 6 SUPPORT 90 25 500",
        "RANK 3 DPS", "RANK 2 ALL 100", "RANK 10 SUPPORT 0",
        "RANK 0", "RANK 4 ALL 45", "RANK 4 TANK 200", "QUIT"))

add("08_func_stats_values", "functional", "Empty and non-empty integer averages, medians, and totals.",
    block(
        "INIT", "STATS", "RECRUIT 1 TANK 1 0 20", "STATS",
        "RECRUIT 2 DPS 2 1 21", "STATS", "RECRUIT 3 SUPPORT 3 2 22",
        "STATS", "INIT", "STATS", "QUIT"))

add("09_func_battle_win", "functional", "Support healing, tank mitigation, and a winning multi-round battle.",
    block(
        "INIT", "RECRUIT 1 TANK 50 120 1000", "RECRUIT 2 DPS 120 25 500",
        "RECRUIT 3 SUPPORT 60 15 400", "DEPLOY 1", "DEPLOY 2",
        "BATTLE 100 20 900", "DEPLOY 3", "BATTLE 180 40 1500",
        "RANK 3", "STATS", "QUIT"))

add("10_func_battle_lose", "functional", "Defeat path, no-squad guard, and battle parameter domain validation.",
    block(
        "INIT", "BATTLE 10 0 10", "RECRUIT 1 DPS 5 0 25",
        "DEPLOY 1", "BATTLE 9999 500 99999", "BATTLE 0 0 1",
        "BATTLE 10 10000 10", "BATTLE 10 0 0", "UNDO", "STATS", "QUIT"))

add("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.",
    "\n   \n\t\n  \t  \n")

add("12_edge_thresholds", "boundary", "Exact lower and upper field limits, just-outside values, and full cap.",
    block(
        "INIT", "RECRUIT 1 TANK 1 0 20", "RECRUIT 9999 DPS 500 300 2000",
        "RECRUIT 0 TANK 1 0 20", "RECRUIT 10000 TANK 1 0 20",
        "RECRUIT 2 SUPPORT 0 0 20", "RECRUIT 3 SUPPORT 1 -1 20",
        "RECRUIT 4 SUPPORT 501 0 2000", "RECRUIT 5 SUPPORT 1 301 2000",
        "RECRUIT 6 SUPPORT 1 0 19", "RECRUIT 7 SUPPORT 1 0 2001",
        "RECRUIT 8 SUPPORT 1 0 20", "RECRUIT 9 SUPPORT 1 0 20",
        "RECRUIT 10 SUPPORT 1 0 20", "RANK 32 ALL 0",
        "DEPLOY 1", "DEPLOY 9999", "DEPLOY 3", "DEPLOY 4", "DEPLOY 5",
        "DEPLOY 1", "RANK 32", "BATTLE 9999 9999 99999",
        "BATTLE 1 9999 1", "STATS", "QUIT"))

add("13_edge_zero_neg_extremes", "boundary", "Signs, zero padding, negative values, and extreme battle arguments.",
    block(
        "INIT", "RECRUIT -1 DPS 10 10 100", "RECRUIT +2 DPS +100 010 0400",
        "RECRUIT 0003 TANK 0001 000 0020", "RECRUIT 4 SUPPORT 1 0 19",
        "RECRUIT 5 SUPPORT 1 0 2001", "STATS", "RANK 5",
        "DEPLOY +2", "DEPLOY 0003", "BATTLE +1 +0 +1",
        "BATTLE -1 0 1", "BATTLE 1 -1 1", "BATTLE 1 0 0", "QUIT"))

add("14_edge_single_and_ties", "boundary", "Single-unit state, zero/oversized ranks, tie groups, and undo tail.",
    block(
        "INIT", "RECRUIT 42 DPS 100 50 500", "RANK 1", "RANK 5",
        "STATS", "BATTLE 1 0 1", "RECRUIT 41 DPS 100 50 500",
        "RECRUIT 40 DPS 100 50 500", "RANK 3 DPS", "RANK 3 ALL 0",
        "UNDO", "UNDO", "RANK 2", "QUIT"))

add("15_cf_early_exits", "control_flow", "Unknown and invalid commands recover, and QUIT stops later input.",
    block(
        "INIT", "BOGUS", "", "RECRUIT 1 TANK 10 10 100",
        "DISMISS 99", "DEPLOY 1", "QUIT",
        "RECRUIT 2 DPS 20 20 200", "STATS"))

add("16_cf_loop_continue_break", "control_flow", "Filtered scans skip rows, rank limit breaks early, and battle loop terminates.",
    block(
        "INIT", "RECRUIT 1 TANK 50 100 500", "RECRUIT 2 TANK 50 100 500",
        "RECRUIT 3 DPS 80 20 400", "RECRUIT 4 SUPPORT 40 10 300",
        "RECRUIT 5 DPS 120 30 600", "DEPLOY 1", "DEPLOY 3", "DEPLOY 4",
        "RANK 2 DPS", "RANK 2 ALL 50", "BATTLE 50 0 500",
        "BATTLE 300 40 900", "UNDO", "STATS", "QUIT"))

add("17_err_syntax_args", "error_handling", "Wrong arity, malformed integers, bad roles, and unknown commands.",
    block(
        "INIT extra", "RECRUIT", "RECRUIT 1", "RECRUIT 1 TANK",
        "RECRUIT 1 TANK 10 10", "RECRUIT 1 TANK x 10 20",
        "RECRUIT 1 TANK 10 y 20", "RECRUIT 1 TANK 10 10 z",
        "DEPLOY", "DISMISS", "UNDO 1", "STATS x", "BATTLE 1 2",
        "BATTLE x 0 1", "RANK", "RANK x", "RANK 1 BAD",
        "RANK 1 ALL x", "NOPE", "RECRUIT 2 DPS 30 10 100",
        "RANK 2", "STATS", "QUIT"))

add("18_err_domain_recovery", "error_handling", "Duplicate, capacity, missing unit, squad-full, and no-history errors followed by recovery.",
    block(
        "INIT", "UNDO", "DISMISS 1", "DEPLOY 1", "BATTLE 1 0 1",
        "RECRUIT 1 TANK 10 10 100", "RECRUIT 1 DPS 20 20 200",
        "DEPLOY 1", "DEPLOY 1",
        "RECRUIT 2 DPS 20 20 200", "RECRUIT 3 DPS 20 20 200",
        "RECRUIT 4 DPS 20 20 200", "RECRUIT 5 DPS 20 20 200",
        "RECRUIT 6 DPS 20 20 200", "DEPLOY 2", "DEPLOY 3", "DEPLOY 4",
        "DEPLOY 5", "DEPLOY 6", "DISMISS 1", "UNDO", "DEPLOY 6",
        "BATTLE 0 0 1", "BATTLE 1 0 100000", "UNDO", "STATS", "QUIT"))

rng = random.Random(2026)
roles = ["TANK", "DPS", "SUPPORT"]


def recruit_line(uid):
    role = rng.choice(roles)
    return f"RECRUIT {uid} {role} {rng.randint(1, 500)} {rng.randint(0, 300)} {rng.randint(20, 2000)}"


stress = ["INIT"]
for uid in range(1, 29):
    stress.append(recruit_line(uid))
for uid in range(1, 6):
    stress.append(f"DEPLOY {uid}")
for step in range(600):
    kind = rng.randrange(12)
    uid = rng.randint(1, 40)
    if kind <= 2:
        stress.append(recruit_line(uid))
    elif kind == 3:
        stress.append(f"DISMISS {uid}")
    elif kind == 4:
        stress.append(f"DEPLOY {uid}")
    elif kind == 5:
        stress.append("UNDO")
    elif kind == 6:
        stress.append(f"RANK {rng.randint(0, 6)} {rng.choice(['ALL', 'TANK', 'DPS', 'SUPPORT'])}")
    elif kind == 7:
        stress.append("STATS")
    elif kind == 8:
        stress.append(f"BATTLE {rng.randint(1, 900)} {rng.randint(0, 300)} {rng.randint(1, 5000)}")
    elif kind == 9:
        stress.append(f"DISMISS {uid}")
        stress.append(recruit_line(uid))
    elif kind == 10:
        stress.append(f"DEPLOY {uid}")
        stress.append("UNDO")
    else:
        stress.append(f"RANK {rng.randint(1, 5)} ALL {rng.randint(0, 200)}")
stress.append("QUIT")
add("19_stress_scale", "stress", "Six hundred mixed deterministic operations over a churning roster.",
    block(*stress))

churn = ["INIT"]
for uid in range(1, 11):
    churn.append(f"RECRUIT {uid} {roles[uid % 3]} {20 + uid * 7} {uid % 30} {100 + uid * 11}")
for uid in range(1, 6):
    churn.append(f"DEPLOY {uid}")
for step in range(240):
    uid = rng.randint(1, 14)
    action = rng.randrange(9)
    if action == 0:
        churn.append(f"RECRUIT {uid} {rng.choice(roles)} {rng.randint(5, 300)} {rng.randint(0, 150)} {rng.randint(50, 1200)}")
    elif action == 1:
        churn.append(f"DISMISS {uid}")
    elif action == 2:
        churn.append(f"DEPLOY {uid}")
    elif action == 3:
        churn.append("UNDO")
    elif action == 4:
        churn.append(f"RANK {rng.randint(1, 5)} {rng.choice(['ALL', 'TANK', 'DPS', 'SUPPORT'])}")
    elif action == 5:
        churn.append("STATS")
    elif action == 6:
        churn.append(f"BATTLE {rng.randint(1, 600)} {rng.randint(0, 200)} {rng.randint(1, 2500)}")
    elif action == 7:
        churn.append(f"DISMISS {uid}")
        churn.append("UNDO")
    else:
        churn.append(f"DEPLOY {uid}")
        churn.append(f"DEPLOY {uid}")
churn.append("QUIT")
add("20_stress_adversarial_churn", "stress", "Interleaved add, delete, deploy, undo, rank, and battle churn.",
    block(*churn))

manifest = {
    "schema_version": "2.0",
    "task_id": "p458_battle_squad",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "tests" / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(records)} cases")
