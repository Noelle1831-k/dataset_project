import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)


def build_scale():
    lines = ["INIT 1000000 16"]
    roles = ["dev", "qa", "ops", "analyst", "designer", "lead"]
    for emp_id in range(1, 13):
        role = roles[emp_id % len(roles)]
        lines.append(f"HIRE {emp_id} {role} {RNG.randint(15, 95)} {RNG.randint(40, 500)}")
    for _ in range(620):
        roll = RNG.random()
        if roll < 0.30:
            lines.append("TICK")
        elif roll < 0.48:
            lines.append(f"FEEDBACK {RNG.randint(1, 16)} {RNG.randint(-15, 20)}")
        elif roll < 0.65:
            lines.append(f"ASSIGN {RNG.randint(1, 16)} job{RNG.randint(1, 9)} {RNG.randint(1, 5)} {RNG.randint(1, 80)}")
        elif roll < 0.78:
            lines.append(f"TRAIN {RNG.randint(1, 16)} {RNG.randint(1, 3)}")
        elif roll < 0.84:
            lines.append(f"RANK {RNG.randint(1, 8)}")
        elif roll < 0.90:
            lines.append(f"QUERY {roles[RNG.randrange(len(roles))]}")
        elif roll < 0.95:
            lines.append("STATS")
        else:
            lines.append("LIST")
    lines.append("QUIT")
    return lines


def build_churn():
    lines = ["INIT 1000000000 8", "HIRE 1 dev 40 100", "HIRE 2 qa 50 120", "HIRE 3 ops 60 140"]
    next_id = 100
    roles = ["dev", "qa", "ops", "analyst"]
    for block in range(70):
        lines.append(f"HIRE {next_id} {roles[block % 4]} {RNG.randint(10, 90)} {RNG.randint(20, 300)}")
        next_id += 1
        lines.append(f"FEEDBACK {RNG.randint(1, next_id)} {RNG.randint(-20, 20)}")
        lines.append(f"ASSIGN {RNG.randint(1, next_id)} task{block % 6} {RNG.randint(1, 5)} {RNG.randint(5, 70)}")
        lines.append("TICK")
        lines.append("UNDO")
        lines.append(f"FEEDBACK {RNG.randint(1, next_id)} {RNG.randint(-10, 10)}")
        lines.append(f"FIRE {RNG.randint(1, next_id)}")
        lines.append("TICK")
        lines.append(f"RANK {RNG.randint(1, 5)}")
        lines.append(f"QUERY {roles[(block + 1) % 4]}")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def build_loop():
    lines = ["INIT 50000 6", "HIRE 10 dev 25 50", "HIRE 20 qa 45 100", "HIRE 30 lead 65 150"]
    for i in range(31):
        if i % 4 == 0:
            lines.append(f"ASSIGN {10 + (i % 3) * 10} job{i % 7} {1 + i % 5} {5 + i * 2}")
        if i % 6 == 0:
            lines.append(f"FEEDBACK {10 + (i % 3) * 10} {(-8, 4, 12)[i % 3]}")
        if i % 5 == 0:
            lines.append(f"TRAIN {10 + (i % 3) * 10} {1 + i % 3}")
        if i % 3 == 0:
            lines.append("RANK 3")
        if i % 7 == 0:
            lines.append("QUERY dev" if i % 2 == 0 else "QUERY qa")
        lines.append("TICK")
    lines.append("LIST")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def cases():
    return [
        ("01_smoke_basic", "smoke", "Basic initialization, hire, list and tick.", [
            "INIT 500 4", "HIRE 1 analyst 50 100", "LIST", "TICK", "LIST", "STATS", "QUIT"
        ]),
        ("02_smoke_workflow", "smoke", "Full workflow with feedback, training, ranking and undo.", [
            "INIT 2000 5", "HIRE 4 mentor 70 350", "HIRE 2 builder 55 220",
            "ASSIGN 2 api 3 12", "FEEDBACK 2 8", "TRAIN 4 2", "TICK",
            "ASSIGN 4 review 2 6", "TICK", "RANK 4", "QUERY mentor", "STATS", "UNDO", "STATS", "QUIT"
        ]),
        ("03_func_hire_assign_tick", "functional", "Task progress over several ticks with completion rewards.", [
            "INIT 3000 6", "HIRE 10 coder 20 100", "HIRE 3 tester 40 160", "HIRE 7 lead 80 500",
            "ASSIGN 10 fix 2 5", "ASSIGN 3 check 5 7", "ASSIGN 7 plan 1 25", "FEEDBACK 10 10",
            "TICK", "TICK", "TICK", "TICK", "TICK", "LIST", "RANK 3", "STATS", "QUERY coder", "QUIT"
        ]),
        ("04_func_feedback_clamp", "functional", "Feedback repeatedly clamps performance and undo restores it.", [
            "INIT 800 4", "HIRE 9 support 30 120", "FEEDBACK 9 20", "FEEDBACK 9 20",
            "FEEDBACK 9 -20", "FEEDBACK 9 -20", "FEEDBACK 9 -20", "FEEDBACK 9 -20",
            "FEEDBACK 9 -20", "LIST", "UNDO", "LIST", "STATS", "QUIT"
        ]),
        ("05_func_train_budget", "functional", "Training costs hit exact budget boundaries and clamp skills.", [
            "INIT 150 3", "HIRE 2 junior 95 10", "HIRE 5 senior 99 20",
            "TRAIN 2 1", "TRAIN 5 2", "TRAIN 2 1", "LIST", "UNDO", "STATS", "QUIT"
        ]),
        ("06_func_rank_ties", "functional", "Ranking uses descending efficiency with ascending id ties.", [
            "INIT 1000 5", "HIRE 9 alpha 40 200", "HIRE 2 beta 40 200", "HIRE 6 gamma 40 200",
            "RANK 2", "FEEDBACK 9 1", "RANK 3", "FEEDBACK 2 1", "RANK 3", "UNDO", "RANK 3", "QUIT"
        ]),
        ("07_func_query_filters", "functional", "Role queries filter exactly and preserve ascending id order.", [
            "INIT 900 5", "HIRE 8 analyst 30 50", "HIRE 1 analyst 80 400", "HIRE 4 designer 60 200",
            "HIRE 2 analyst 20 80", "QUERY analyst", "QUERY designer", "QUERY missing", "RANK 5",
            "LIST", "QUIT"
        ]),
        ("08_func_undo_chain", "functional", "Seven undo steps replay inverse state transitions.", [
            "INIT 900 4", "HIRE 1 dev 30 100", "HIRE 2 qa 20 50", "ASSIGN 1 sprint 3 10",
            "FEEDBACK 1 7", "TRAIN 1 2", "TICK", "FIRE 2", "LIST", "UNDO", "UNDO", "UNDO",
            "UNDO", "UNDO", "UNDO", "UNDO", "LIST", "STATS", "UNDO", "QUIT"
        ]),
        ("09_func_fire_stats", "functional", "Firing removes active work and later rehiring reuses the id.", [
            "INIT 500 3", "HIRE 7 ops 70 200", "HIRE 3 dev 40 100", "ASSIGN 7 incident 5 9",
            "TICK", "FIRE 7", "STATS", "QUERY dev", "HIRE 7 ops 80 300", "LIST", "STATS", "QUIT"
        ]),
        ("10_func_cross_state", "functional", "Ticks, training, assignment failure and undo interact.", [
            "INIT 120 3", "HIRE 1 gen 15 20", "HIRE 2 gen 25 30", "ASSIGN 1 job 2 2",
            "TICK", "TRAIN 1 1", "UNDO", "TICK", "RANK 2", "ASSIGN 2 job2 3 4", "TICK",
            "UNDO", "STATS", "LIST", "QUIT"
        ]),
        ("11_edge_empty", "boundary", "Whitespace-only input exits cleanly with no output.", [
            "", "   ", "\t", ""
        ]),
        ("12_edge_thresholds", "boundary", "Effort <= progress, exact payroll and post-zero budget.", [
            "INIT 100 2", "HIRE 1 edge 0 100", "ASSIGN 1 tiny 1 1", "TICK", "LIST", "STATS",
            "TICK", "INIT 400 4", "HIRE 2 step 19 100", "ASSIGN 2 slow 2 2", "TICK", "LIST",
            "TICK", "TICK", "TICK", "TICK", "STATS", "QUIT"
        ]),
        ("13_edge_zero_neg_extremes", "boundary", "Zero budget, zero skill, negative delta and negative arguments.", [
            "INIT 0 1", "HIRE 1 x 0 1", "FEEDBACK 1 -20", "ASSIGN 1 a 1 1",
            "TRAIN 1 1", "TICK", "LIST", "UNDO", "LIST", "HIRE 0 x 0 0", "HIRE -1 x 0 1",
            "HIRE 2 x 101 1", "HIRE 3 x 0 10001", "RANK 0", "FEEDBACK 1 -21", "FEEDBACK 1 20",
            "STATS", "QUIT"
        ]),
        ("14_edge_single_and_ties", "boundary", "Single-employee capacity, empty ranking and repeated undo.", [
            "INIT 1 1", "HIRE 1 solo 100 1", "RANK 5", "QUERY solo", "FEEDBACK 1 -20",
            "RANK 1", "UNDO", "STATS", "FIRE 1", "STATS", "RANK 1", "UNDO", "LIST",
            "HIRE 2 second 50 5", "QUIT"
        ]),
        ("15_cf_early_exits", "control_flow", "Guards reject bad arity and state, then valid work resumes.", [
            "BOGUS", "STATS", "HIRE 1 a 1 1", "INIT 100 2", "HIRE 1 a 10 10",
            "HIRE 1 b 20 20", "ASSIGN 1 t 1 5", "ASSIGN 1 u 1 5", "HIRE 2 b 20 20",
            "ASSIGN 2 u 2 6", "RANK 1", "STATS", "QUIT"
        ]),
        ("16_cf_loop_continue_break", "control_flow", "Thirty-one ticks with interleaved assignments and guards.", build_loop()),
        ("17_err_syntax_args", "error_handling", "Bad arity, malformed numbers, range errors and recovery.", [
            "HIRE 1 a 1 1", "INIT 100 2", "HIRE 1 a 10", "HIRE x a 10 10",
            "HIRE 1 a 101 10", "HIRE 1 a 10 0", "HIRE 1 bad!role 10 10",
            "ASSIGN 1 t 6 10", "ASSIGN 1 t 3 101", "FEEDBACK 1 21", "TRAIN 1 4",
            "FIRE 1 2", "RANK 0", "RANK 101", "QUERY bad!", "LIST 1", "TICK 1",
            "UNDO 1", "QUIT 1", "HIRE 5 ok 50 10", "LIST", "STATS", "QUIT"
        ]),
        ("18_err_domain_recovery", "error_handling", "Duplicate, capacity, missing, busy, budget failures then recovery.", [
            "INIT 100 2", "HIRE 1 a 10 90", "HIRE 2 b 20 10", "HIRE 1 c 30 10",
            "HIRE 3 c 30 10", "ASSIGN 9 t 1 1", "ASSIGN 2 t 1 1", "ASSIGN 2 u 1 1",
            "TRAIN 9 1", "TRAIN 2 1", "TICK", "UNDO", "TICK", "FIRE 9", "FIRE 1",
            "RANK 1", "STATS", "QUIT"
        ]),
        ("19_stress_scale", "stress", "Six hundred twenty mixed deterministic operations over twelve staff.", build_scale()),
        ("20_stress_adversarial_churn", "stress", "Interleaved hire, feedback, assign, tick, undo, fire and query churn.", build_churn()),
        ("21_edge_capacity", "boundary", "Capacity and duplicate guards followed by fire, hire and multi-undo.", [
            "INIT 1000 2", "HIRE 2 a 10 100", "HIRE 1 b 20 100", "HIRE 3 c 30 100",
            "HIRE 2 a 40 100", "LIST", "FIRE 2", "HIRE 3 c 30 100", "LIST", "RANK 2",
            "UNDO", "UNDO", "LIST", "QUIT"
        ]),
    ]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for name, tag, description, lines in cases():
        text = "\n".join(lines) + "\n"
        (CASES / f"{name}.in").write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": name,
            "tag": tag,
            "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p198_staffefficiency",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
