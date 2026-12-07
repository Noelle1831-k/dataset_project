"""Generate deterministic Gravity Speedway test inputs and manifest entries."""
import json
import random
from pathlib import Path

SEED = 7777
RNG = random.Random(SEED)
HERE = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, lines):
    CASES.append((case_id, tag, description, "\n".join(lines) + "\n"))


def reg(racer_id, craft, accel, handling):
    return f"REGISTER id={racer_id} craft={craft} accel={accel} handling={handling}"


add("01_smoke_basic", "smoke", "Register, run, filter, and rank one racer.", [
    reg("v1", "VECTOR", 10, 10),
    "RUN id=v1 throttle=5 steer=0",
    "FILTER",
    "LEADERBOARD stats=1",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Multi-command workflow with tune and rollback.", [
    reg("alpha", "PHOTON", 12, 8),
    reg("beta", "NEBULA", 9, 12),
    "RUN id=alpha throttle=4 steer=1",
    "RUN id=beta throttle=6 steer=-2",
    "TUNE id=alpha accel=14 handling=9",
    "RUN id=alpha throttle=7 steer=0",
    "FILTER",
    "LEADERBOARD stats=1",
    "ROLLBACK n=1",
    "FILTER status=READY",
    "EXIT",
])
add("03_func_crafts", "functional", "Exercise all craft profiles and craft filtering.", [
    reg("v", "VECTOR", 11, 9),
    reg("p", "PHOTON", 18, 6),
    reg("n", "NEBULA", 7, 17),
    "RUN id=v throttle=3 steer=2",
    "RUN id=p throttle=8 steer=-1",
    "RUN id=n throttle=5 steer=4",
    "FILTER craft=PHOTON",
    "FILTER craft=VECTOR",
    "LEADERBOARD craft=NEBULA stats=1",
    "EXIT",
])
add("04_func_run_physics", "functional", "Compare throttle and steering branches.", [
    reg("smooth", "VECTOR", 16, 14),
    reg("drift", "PHOTON", 16, 14),
    "RUN id=smooth throttle=9 steer=0",
    "RUN id=drift throttle=9 steer=-5",
    "RUN id=smooth throttle=2 steer=3",
    "RUN id=drift throttle=10 steer=5",
    "FILTER",
    "LEADERBOARD limit=1 stats=1",
    "EXIT",
])
add("05_func_tune", "functional", "Tune one or both attributes between runs.", [
    reg("t1", "NEBULA", 5, 5),
    "RUN id=t1 throttle=3 steer=0",
    "TUNE id=t1 accel=20",
    "RUN id=t1 throttle=3 steer=0",
    "TUNE id=t1 handling=20",
    "RUN id=t1 throttle=3 steer=-2",
    "TUNE id=t1 accel=1 handling=1",
    "FILTER",
    "EXIT",
])
add("06_func_rollback_chain", "functional", "Replay one, then two mutations from history.", [
    reg("j1", "VECTOR", 8, 8),
    reg("j2", "PHOTON", 8, 8),
    "RUN id=j1 throttle=4 steer=0",
    "TUNE id=j2 accel=12",
    "RUN id=j1 throttle=6 steer=1",
    "LEADERBOARD stats=1",
    "ROLLBACK n=1",
    "FILTER",
    "ROLLBACK n=2",
    "FILTER",
    "ROLLBACK n=1",
    "FILTER",
    "EXIT",
])
add("07_func_filter_combos", "functional", "Match craft and status combinations.", [
    reg("a", "VECTOR", 20, 20),
    reg("b", "PHOTON", 17, 13),
    reg("c", "NEBULA", 5, 20),
    "RUN id=a throttle=10 steer=0",
    "RUN id=b throttle=10 steer=0",
    "RUN id=b throttle=10 steer=0",
    "RUN id=c throttle=10 steer=0",
    "RUN id=c throttle=10 steer=0",
    "FILTER status=FINISHED",
    "FILTER craft=VECTOR status=ACTIVE",
    "FILTER status=LOW",
    "FILTER craft=NEBULA",
    "EXIT",
])
add("08_func_leaderboard_sort", "functional", "Stable distance, best, runs, and id ordering.", [
    reg("id-z", "VECTOR", 10, 10),
    reg("id-a", "VECTOR", 10, 10),
    reg("id-m", "PHOTON", 10, 10),
    "RUN id=id-z throttle=4 steer=0",
    "RUN id=id-a throttle=4 steer=0",
    "RUN id=id-m throttle=4 steer=0",
    "RUN id=id-m throttle=1 steer=0",
    "TUNE id=id-z accel=12",
    "RUN id=id-z throttle=5 steer=0",
    "LEADERBOARD limit=2 stats=1",
    "LEADERBOARD limit=64",
    "EXIT",
])
add("09_func_leaderboard_stats", "functional", "Stats over empty, singleton, and mixed sets.", [
    "LEADERBOARD stats=1",
    reg("only", "NEBULA", 3, 3),
    "LEADERBOARD stats=1",
    reg("two", "VECTOR", 19, 19),
    "RUN id=two throttle=2 steer=-1",
    "LEADERBOARD status=ACTIVE stats=1",
    "LEADERBOARD craft=PHOTON stats=1",
    "EXIT",
])
add("10_func_mixed_state", "functional", "Cross-command state and post-rollback leaderboard.", [
    reg("m1", "PHOTON", 14, 10),
    reg("m2", "NEBULA", 10, 14),
    "RUN id=m1 throttle=5 steer=-2",
    "RUN id=m2 throttle=5 steer=2",
    "TUNE id=m1 handling=18",
    "RUN id=m1 throttle=8 steer=0",
    "ROLLBACK n=3",
    "FILTER",
    "RUN id=m2 throttle=9 steer=-4",
    "LEADERBOARD stats=1",
    "ROLLBACK n=2",
    "LEADERBOARD stats=1",
    "EXIT",
])
add("11_edge_empty", "boundary", "Only blanks, comments, and an empty leaderboard.", [
    "",
    "# empty paddock",
    "   ",
    "LEADERBOARD stats=1",
    "FILTER",
    "",
    "EXIT",
])
add("12_edge_thresholds", "boundary", "Finish line and energy boundary sweeps.", [
    reg("line", "PHOTON", 17, 13),
    "RUN id=line throttle=10 steer=0",
    "RUN id=line throttle=10 steer=0",
    "RUN id=line throttle=1 steer=0",
    reg("drain", "NEBULA", 5, 20),
    "RUN id=drain throttle=10 steer=0",
    "RUN id=drain throttle=10 steer=0",
    "RUN id=drain throttle=10 steer=0",
    "RUN id=drain throttle=10 steer=0",
    "FILTER",
    "EXIT",
])
add("13_edge_zero_neg_extremes", "boundary", "Minimum stats, signed steering, invalid rollback.", [
    reg("min", "VECTOR", 1, 1),
    "RUN id=min throttle=1 steer=-5",
    "RUN id=min throttle=1 steer=5",
    "TUNE id=min accel=1 handling=1",
    "RUN id=min throttle=1 steer=-1",
    "ROLLBACK n=32",
    "ROLLBACK n=1",
    "FILTER",
    "EXIT",
])
add("14_edge_single_and_ties", "boundary", "Exact ties resolved by id with a one-row limit.", [
    reg("tie-c", "PHOTON", 10, 10),
    reg("tie-a", "PHOTON", 10, 10),
    reg("tie-b", "PHOTON", 10, 10),
    "RUN id=tie-c throttle=3 steer=0",
    "RUN id=tie-a throttle=3 steer=0",
    "RUN id=tie-b throttle=3 steer=0",
    "LEADERBOARD limit=1 stats=1",
    "FILTER status=ACTIVE",
    "EXIT",
])
add("15_cf_early_exits", "control_flow", "EXIT stops the loop before trailing commands.", [
    "# commands after EXIT must never execute",
    reg("early", "VECTOR", 9, 9),
    "RUN id=early throttle=2 steer=0",
    "FILTER",
    "EXIT",
    "REGISTER id=late craft=PHOTON accel=20 handling=20",
    "RUN id=late throttle=10 steer=0",
    "LEADERBOARD stats=1",
])
add("16_cf_loop_continue_break", "control_flow", "Guards and continue paths recover into valid work.", [
    "",
    "FILTER craft=WARP",
    "ROLLBACK n=0",
    "RUN id=missing throttle=4 steer=0",
    "LEADERBOARD limit=0",
    reg("rc", "VECTOR", 7, 7),
    "TUNE id=rc accel=0",
    "TUNE id=rc handling=20",
    "RUN id=rc throttle=6 steer=5",
    "FILTER status=ACTIVE",
    "TUNE id=rc accel=2",
    "RUN id=rc throttle=1 steer=-1",
    "LEADERBOARD stats=1",
    "QUIT",
])
add("17_err_syntax_args", "error_handling", "Malformed tokens, keys, enums, and ranges.", [
    "BOGUS",
    "REGISTER",
    "REGISTER id=a craft=VECTOR accel=abc handling=10",
    "REGISTER id=a craft=WARP accel=10 handling=10",
    "RUN id=a throttle",
    "RUN id=a throttle=2 throttle=3 steer=0",
    "RUN id=a throttle=11 steer=0",
    "FILTER craft=VECTOR extra=1",
    "LEADERBOARD stats=2",
    "REGISTER id=ok craft=VECTOR accel=10 handling=10",
    "LEADERBOARD stats=1",
    "EXIT",
])
add("18_err_domain_recovery", "error_handling", "Duplicate, missing, energy, finish, rollback recovery.", [
    reg("dup", "VECTOR", 10, 10),
    reg("dup", "PHOTON", 10, 10),
    "RUN id=ghost throttle=2 steer=0",
    "RUN id=dup throttle=10 steer=0",
    "RUN id=dup throttle=10 steer=0",
    "ROLLBACK n=9",
    "TUNE id=ghost accel=4",
    "FILTER craft=PHOTON",
    "ROLLBACK n=1",
    "FILTER",
    "RUN id=ghost throttle=1 steer=0",
    "LEADERBOARD stats=1",
    "EXIT",
])
stress_lines = []
for index in range(25):
    crafts = ("VECTOR", "PHOTON", "NEBULA")
    stress_lines.append(reg(f"sc{index}", crafts[index % 3], 1 + index % 20, 1 + index * 7 % 20))
for _ in range(675):
    action = RNG.randrange(100)
    racer = f"sc{RNG.randrange(32)}"
    if action < 50:
        stress_lines.append(f"RUN id={racer} throttle={RNG.randrange(1, 11)} steer={RNG.randrange(-5, 6)}")
    elif action < 65:
        stress_lines.append(f"TUNE id={racer} accel={RNG.randrange(1, 21)} handling={RNG.randrange(1, 21)}")
    elif action < 75:
        stress_lines.append(f"ROLLBACK n={RNG.randrange(1, 8)}")
    elif action < 89:
        craft = ("VECTOR", "PHOTON", "NEBULA")[RNG.randrange(3)]
        stress_lines.append(f"FILTER craft={craft}")
    elif action < 97:
        stress_lines.append("LEADERBOARD limit=5 stats=1")
    else:
        stress_lines.append("LEADERBOARD stats=1")
stress_lines.append("EXIT")
add("19_stress_scale", "stress", "Seven hundred deterministic command lines at scale.", stress_lines)
churn = [reg(f"ch{i}", ("VECTOR", "PHOTON", "NEBULA")[i % 3], 4 + i, 5 + i % 15) for i in range(12)]
for cycle in range(80):
    rider = f"ch{RNG.randrange(16)}"
    churn.append(f"RUN id={rider} throttle={RNG.randrange(1, 11)} steer={RNG.randrange(-5, 6)}")
    churn.append(f"TUNE id={rider} handling={RNG.randrange(1, 21)}")
    if cycle % 4 == 0:
        churn.append(f"ROLLBACK n={RNG.randrange(1, 5)}")
    if cycle % 7 == 0:
        churn.append(f"FILTER status={('READY','ACTIVE','LOW','FINISHED')[RNG.randrange(4)]}")
    if cycle % 5 == 0:
        churn.append("LEADERBOARD limit=4 stats=1")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved run, tune, rollback, and query churn.", churn)


def main():
    cases_dir = HERE / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, content in CASES:
        in_name = f"{case_id}.in"
        out_name = f"{case_id}.out"
        (cases_dir / in_name).write_text(content, encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{in_name}",
            "out_file": f"cases/{out_name}",
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p018_gravity_speedway",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(manifest_cases)} cases with seed {SEED}")


if __name__ == "__main__":
    main()
