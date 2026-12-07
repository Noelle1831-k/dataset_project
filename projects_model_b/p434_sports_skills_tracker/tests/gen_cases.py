"""Deterministic case generator for the Sports Skills Tracker."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = []
RNG = random.Random(7777)


def emit(name, tag, description, commands):
    """Write one stdin case and register its manifest entry."""
    case_id = name
    in_file = "cases/{0}.in".format(case_id)
    out_file = "cases/{0}.out".format(case_id)
    path = BASE / in_file
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text("\n".join(commands) + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": in_file,
        "out_file": out_file,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def reg(sid, sport="tennis", level=3, target=100):
    return "REGISTER id={0} name=drill_{1} sport={2} level={3} target={4}".format(
        sid, sid, sport, level, target)


def main():
    emit("01_smoke_basic", "smoke", "Register, log, filter, and leaderboard",
         [reg("serve01"), "LOG id=serve01 reps=40 score=72", "FILTER", "LEADERBOARD"])
    emit("02_smoke_workflow", "smoke", "Cross-command workflow with update and undo",
         [reg("rally01", level=2, target=200), reg("putt01", "golf", 4, 50),
          "LOG id=rally01 reps=120 score=80", "LOG id=putt01 reps=30 score=65",
          "UPDATE id=rally01 target=250", "LEADERBOARD k=2", "ROLLBACK",
          "FILTER sport=golf", "REMOVE id=putt01", "FILTER", "LEADERBOARD k=2"])

    emit("03_func_register", "functional", "Register several sports and reject duplicate",
         [reg("tennis_a"), reg("golf_b", "golf", 5, 20), reg("swim_c", "swimming", 1, 900),
          reg("tennis_a"), reg("sprint_d", "track", 4, 12), "FILTER sort=id"])
    emit("04_func_log", "functional", "Best score and cumulative repetitions",
         [reg("log01", target=50), "LOG id=log01 reps=10 score=40",
          "LOG id=log01 reps=25 score=90", "LOG id=log01 reps=30 score=60",
          "FILTER", "LEADERBOARD k=1"])
    emit("05_func_update", "functional", "Update target, level, and both",
         [reg("upd01", target=80), "UPDATE id=upd01 level=5",
          "UPDATE id=upd01 target=300", "LOG id=upd01 reps=60 score=70",
          "UPDATE id=upd01 target=200 level=4", "FILTER sort=id"])
    emit("06_func_remove", "functional", "Removal and exact restoration",
         [reg("rem01"), reg("rem02", "golf", 2, 45), "LOG id=rem02 reps=20 score=55",
          "REMOVE id=rem01", "FILTER sort=id", "ROLLBACK", "FILTER sort=id"])

    emit("07_func_rollback", "functional", "Multi-step rollback chain",
         [reg("rb01"), "LOG id=rb01 reps=1 score=10", "LOG id=rb01 reps=2 score=20",
          "UPDATE id=rb01 target=7", "REMOVE id=rb01", "ROLLBACK steps=2", "FILTER",
          "ROLLBACK", "FILTER"])
    emit("08_func_filter", "functional", "Combined predicates and all sort modes",
         [reg("f01", "tennis", 1, 100), reg("f02", "tennis", 3, 50),
          reg("f03", "golf", 3, 25), reg("f04", "golf", 5, 10),
          "LOG id=f01 reps=50 score=40", "LOG id=f02 reps=50 score=40",
          "LOG id=f03 reps=50 score=80", "LOG id=f04 reps=25 score=100",
          "FILTER sport=tennis", "FILTER level=3", "FILTER min=6000",
          "FILTER sport=golf min=5000 sort=id", "FILTER sort=reps"])
    emit("09_func_leaderboard", "functional", "Top-K truncation and ordering",
         [reg("ld01", "tennis", 2, 30), reg("ld02", "golf", 4, 60),
          reg("ld03", "track", 5, 120), "LOG id=ld01 reps=5 score=30",
          "LOG id=ld02 reps=30 score=55", "LOG id=ld03 reps=110 score=80",
          "LEADERBOARD k=1", "LEADERBOARD k=2", "LEADERBOARD k=10"])
    emit("10_func_tiebreak", "functional", "Equal mastery resolved by best, reps, id",
         [reg("tie_a", target=100), reg("tie_b", target=100), reg("tie_c", target=100),
          "LOG id=tie_a reps=50 score=50", "LOG id=tie_b reps=50 score=50",
          "LOG id=tie_c reps=50 score=50", "LEADERBOARD k=10",
          "UPDATE id=tie_b target=200", "LOG id=tie_b reps=50 score=50",
          "LEADERBOARD k=10"])

    emit("11_edge_empty", "boundary", "Empty repository and exhausted journal",
         ["FILTER", "LEADERBOARD", "ROLLBACK", "ROLLBACK steps=1000",
          "FILTER sport=tennis", "LEADERBOARD k=100"])
    emit("12_edge_thresholds", "boundary", "Exact score, target, and filter thresholds",
         [reg("th01", target=100), "LOG id=th01 reps=1 score=0",
          "FILTER min=40", "FILTER min=41", "LOG id=th01 reps=99 score=100",
          "FILTER min=9999", "FILTER min=10000", "UPDATE id=th01 level=1",
          "UPDATE id=th01 level=5", "FILTER level=1", "FILTER level=5"])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and upper-bound rejection",
         [reg("ext01", target=1), "LOG id=ext01 reps=0 score=0",
          "LOG id=ext01 reps=-5 score=50", "LOG id=ext01 reps=1 score=-1",
          "LOG id=ext01 reps=10001 score=100", "LOG id=ext01 reps=1 score=100",
          "REGISTER id=bad1 name=x sport=y level=0 target=1",
          "REGISTER id=bad2 name=x sport=y level=6 target=1",
          "REGISTER id=bad3 name=x sport=y level=1 target=0",
          "FILTER min=-1", "LEADERBOARD k=0", "FILTER", "LEADERBOARD k=1"])
    emit("14_edge_single_and_ties", "boundary", "Single record and identical ranking keys",
         [reg("only01", "swimming", 5, 1), "LOG id=only01 reps=100 score=100",
          "LOG id=only01 reps=1000 score=100", "FILTER min=10000",
          "LEADERBOARD k=100", reg("only02", "swimming", 5, 1),
          "LOG id=only02 reps=100 score=100", "LEADERBOARD k=2"])

    emit("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit the input loop",
         ["FILTER", "LEADERBOARD k=1", "EXIT", "REGISTER id=dead name=dead sport=x level=1 target=1",
          "NOPE", "QUIT"])
    lines16 = [reg("cf{0}".format(i), "tennis", (i % 5) + 1, 20 + i) for i in range(5)]
    for i in range(5):
        lines16 += ["LOG id=cf{0} reps={1} score={2}".format(i, i + 1, 20 * i),
                    "FILTER level={0}".format((i % 5) + 1),
                    "BADLINE {0}".format(i), "", "LEADERBOARD k={0}".format(i + 1)]
    lines16 += ["REMOVE id=cf4", "FILTER", "ROLLBACK", "LEADERBOARD k=5", "EXIT",
                "REGISTER id=ignored name=x sport=x level=1 target=1"]
    emit("16_cf_loop_continue_break", "control_flow", "Blank and malformed lines continue; exit breaks", lines16)

    emit("17_err_syntax_args", "error_handling", "Malformed syntax and typed arguments then recovery",
         ["REGISTER id=x name=n sport=s level=3 target=10 extra=1",
          "REGISTER id=x id=y name=n sport=s level=3 target=10",
          "REGISTER id=x name=n sport=s level=3 target",
          "REGISTER id=bad name=n sport=s level=x target=10",
          "LOG id=missing reps=2 score=3", "LOG id=missing reps=2",
          "UPDATE id=missing", "ROLLBACK steps=abc", "FILTER sort=wrong",
          "LEADERBOARD k=2 extra=1", "UNKNOWN a=b",
          reg("recover01"), "LOG id=recover01 reps=10 score=50", "FILTER"])
    emit("18_err_domain_recovery", "error_handling", "Missing IDs, duplicates, empty journal, then repair",
         ["LOG id=ghost reps=1 score=1", "UPDATE id=ghost target=5",
          "REMOVE id=ghost", reg("rec01"), reg("rec01"), "ROLLBACK",
          "LOG id=rec01 reps=30 score=60", "REMOVE id=rec01", "ROLLBACK",
          "FILTER", "UPDATE id=rec01 target=90", "ROLLBACK steps=2",
          "FILTER sort=id", "ROLLBACK steps=5", "LEADERBOARD k=3"])

    lines19 = []
    ids = ["scale{0:03d}".format(i) for i in range(180)]
    sports = ["tennis", "golf", "swimming", "track", "cycling"]
    for i, sid in enumerate(ids):
        lines19.append(reg(sid, sports[i % 5], (i % 5) + 1, 30 + (i % 120)))
    for _ in range(300):
        sid = RNG.choice(ids)
        lines19.append("LOG id={0} reps={1} score={2}".format(
            sid, RNG.randint(1, 50), RNG.randint(0, 100)))
    for _ in range(60):
        sid = RNG.choice(ids)
        lines19.append("UPDATE id={0} {1}={2}".format(
            sid, "target" if RNG.randint(0, 1) == 0 else "level",
            RNG.randint(20, 150) if RNG.randint(0, 1) == 0 else RNG.randint(1, 5)))
    for i in range(30):
        lines19.append("FILTER sport={0} min={1}".format(sports[i % 5], (i * 300) % 10000))
    for i in range(30):
        lines19.append("LEADERBOARD k={0}".format((i % 10) + 1))
    emit("19_stress_scale", "stress", "Six hundred deterministic register/log/update/query commands", lines19)

    lines20 = []
    for i in range(120):
        sid = "churn{0:03d}".format(i)
        lines20 += [reg(sid, sports[i % 5], (i % 5) + 1, 20 + i),
                    "LOG id={0} reps={1} score={2}".format(sid, (i % 40) + 1, i % 101),
                    "UPDATE id={0} target={1}".format(sid, 30 + (i % 70)),
                    "REMOVE id={0}".format(sid), "ROLLBACK"]
        if i % 10 == 0:
            lines20 += ["FILTER sort=reps", "LEADERBOARD k=3"]
    emit("20_stress_adversarial_churn", "stress", "Interleaved create/log/update/remove/rollback churn", lines20)

    manifest = {
        "schema_version": "2.0",
        "task_id": "p434_sports_skills_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
