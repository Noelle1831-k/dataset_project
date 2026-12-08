#!/usr/bin/env python3
"""Generate deterministic Model-B protocol cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
RNG = random.Random(7777)
CASES = []

def add(name, tag, description, lines):
    CASES.append({"id": name, "tag": tag, "description": description, "lines": lines})

add("01_smoke_basic", "smoke", "Create, move, inspect and rank one challenge.", [
    "INIT id=S1 difficulty=easy size=6 energy=20 limit=10 target=40",
    "MOVE id=S1 points=10 cost=3",
    "SCORE id=S1",
    "QUERY sort=id order=asc",
    "STATS",
    "EXIT",
])
add("02_smoke_workflow", "smoke", "Two scenarios with rollback and status query.", [
    "INIT id=W1 difficulty=normal size=8 energy=15 limit=6 target=50",
    "INIT id=W2 difficulty=hard size=10 energy=30 limit=9 target=80",
    "MOVE id=W1 points=20 cost=4",
    "MOVE id=W2 points=30 cost=7",
    "UNDO id=W2",
    "SCORE id=W2",
    "QUERY status=active sort=weighted",
    "STATS",
    "QUIT",
])
add("03_func_init_entities", "functional", "Difficulty variants and duplicate registration.", [
    "INIT id=E difficulty=easy size=4 energy=0 limit=1 target=1",
    "INIT id=N difficulty=normal size=8 energy=40 limit=20 target=200",
    "INIT id=H difficulty=hard size=12 energy=100 limit=200 target=10000",
    "INIT id=N difficulty=easy size=5 energy=5 limit=5 target=5",
    "QUERY sort=id order=asc",
    "STATS",
    "EXIT",
])
add("04_func_move_scoring", "functional", "Weighted scoring and single-step rollback.", [
    "INIT id=M difficulty=normal size=8 energy=12 limit=5 target=100",
    "MOVE id=M points=25 cost=2",
    "SCORE id=M",
    "MOVE id=M points=30 cost=4",
    "SCORE id=M",
    "UNDO id=M",
    "SCORE id=M",
    "STATS",
    "EXIT",
])
add("05_func_completion", "functional", "Completion wins and undo reopens the challenge.", [
    "INIT id=C difficulty=easy size=6 energy=10 limit=5 target=50",
    "MOVE id=C points=20 cost=1",
    "MOVE id=C points=30 cost=2",
    "SCORE id=C",
    "MOVE id=C points=1 cost=0",
    "UNDO id=C",
    "UNDO id=C",
    "SCORE id=C",
    "STATS",
    "EXIT",
])
add("06_func_failure_energy", "functional", "Energy exhaustion fails the attempt.", [
    "INIT id=E difficulty=normal size=5 energy=3 limit=10 target=100",
    "MOVE id=E points=1 cost=1",
    "MOVE id=E points=1 cost=2",
    "SCORE id=E",
    "MOVE id=E points=9 cost=0",
    "UNDO id=E",
    "SCORE id=E",
    "EXIT",
])
add("07_func_failure_limit", "functional", "Turn limit failure and restoration.", [
    "INIT id=L difficulty=hard size=7 energy=20 limit=2 target=100",
    "MOVE id=L points=10 cost=0",
    "MOVE id=L points=10 cost=0",
    "SCORE id=L",
    "UNDO id=L",
    "SCORE id=L",
    "UNDO id=L",
    "SCORE id=L",
    "EXIT",
])
add("08_func_undo_chain", "functional", "Long rollback chain ending in empty history.", [
    "INIT id=U difficulty=easy size=9 energy=50 limit=8 target=500",
    "MOVE id=U points=12 cost=3",
    "MOVE id=U points=18 cost=5",
    "MOVE id=U points=24 cost=7",
    "SCORE id=U",
    "UNDO id=U",
    "UNDO id=U",
    "UNDO id=U",
    "UNDO id=U",
    "SCORE id=U",
    "STATS",
    "EXIT",
])
add("09_func_query_filters", "functional", "Combined difficulty, status and score filters.", [
    "INIT id=F1 difficulty=easy size=4 energy=10 limit=4 target=20",
    "MOVE id=F1 points=20 cost=0",
    "INIT id=F2 difficulty=normal size=5 energy=10 limit=4 target=30",
    "MOVE id=F2 points=31 cost=0",
    "INIT id=F3 difficulty=normal size=6 energy=10 limit=4 target=50",
    "MOVE id=F3 points=10 cost=10",
    "INIT id=F4 difficulty=hard size=7 energy=10 limit=4 target=90",
    "QUERY difficulty=normal status=completed",
    "QUERY status=completed min=25 max=100",
    "QUERY difficulty=all status=all min=0 max=0 sort=id",
    "EXIT",
])
add("10_func_query_sort_ties", "functional", "Multi-key ranking and top-K truncation.", [
    "INIT id=A difficulty=hard size=4 energy=20 limit=8 target=100",
    "MOVE id=A points=10 cost=0",
    "MOVE id=A points=0 cost=0",
    "INIT id=B difficulty=normal size=5 energy=20 limit=8 target=100",
    "MOVE id=B points=15 cost=0",
    "INIT id=C difficulty=easy size=6 energy=20 limit=8 target=100",
    "MOVE id=C points=30 cost=0",
    "MOVE id=C points=0 cost=0",
    "MOVE id=C points=0 cost=0",
    "QUERY sort=weighted order=desc top=2",
    "QUERY sort=moves order=asc",
    "QUERY sort=score order=desc",
    "EXIT",
])
add("11_func_stats_rollup", "functional", "Even median, percentile and deterministic best.", [
    "INIT id=A difficulty=easy size=4 energy=20 limit=6 target=50",
    "MOVE id=A points=4 cost=2",
    "INIT id=B difficulty=normal size=5 energy=20 limit=6 target=50",
    "MOVE id=B points=2 cost=2",
    "INIT id=C difficulty=easy size=6 energy=20 limit=6 target=50",
    "MOVE id=C points=6 cost=2",
    "INIT id=D difficulty=hard size=7 energy=20 limit=6 target=50",
    "MOVE id=D points=2 cost=2",
    "STATS",
    "QUERY sort=weighted order=desc",
    "EXIT",
])
add("12_edge_empty", "boundary", "Blank lines and empty registry aggregates.", [
    "",
    "   ",
    "STATS",
    "QUERY",
    "QUERY top=1 sort=id",
    "EXIT",
])
add("13_edge_thresholds", "boundary", "Exact target, energy and turn-limit boundaries.", [
    "INIT id=T1 difficulty=easy size=4 energy=2 limit=5 target=10",
    "MOVE id=T1 points=9 cost=0",
    "SCORE id=T1",
    "MOVE id=T1 points=1 cost=0",
    "SCORE id=T1",
    "INIT id=T2 difficulty=easy size=4 energy=1 limit=1 target=100",
    "MOVE id=T2 points=1 cost=0",
    "INIT id=T3 difficulty=easy size=4 energy=5 limit=5 target=5",
    "MOVE id=T3 points=5 cost=5",
    "INIT id=T4 difficulty=normal size=4 energy=1 limit=5 target=10",
    "MOVE id=T4 points=10 cost=1",
    "STATS",
    "EXIT",
])
add("14_edge_zero_neg_extremes", "boundary", "Zero resources, maximum fields and rejected negatives.", [
    "INIT id=N1 difficulty=easy size=4 energy=-1 limit=1 target=1",
    "INIT id=N2 difficulty=easy size=4 energy=1 limit=0 target=1",
    "INIT id=N3 difficulty=easy size=3 energy=1 limit=1 target=1",
    "INIT id=N4 difficulty=easy size=4 energy=1 limit=1 target=10001",
    "INIT id=Z difficulty=hard size=12 energy=0 limit=2 target=100",
    "MOVE id=Z points=0 cost=0",
    "UNDO id=Z",
    "SCORE id=Z",
    "INIT id=X difficulty=hard size=12 energy=100 limit=200 target=10000",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "MOVE id=X points=1000 cost=0",
    "SCORE id=X",
    "STATS",
    "EXIT",
])
add("15_edge_single_and_ties", "boundary", "Single-row top-K and equal-score ordering.", [
    "INIT id=T difficulty=easy size=6 energy=10 limit=4 target=20",
    "MOVE id=T points=10 cost=0",
    "QUERY top=1 sort=score order=asc",
    "INIT id=A difficulty=easy size=4 energy=10 limit=4 target=100",
    "MOVE id=A points=10 cost=0",
    "INIT id=B difficulty=easy size=4 energy=10 limit=4 target=100",
    "MOVE id=B points=10 cost=0",
    "INIT id=C difficulty=easy size=4 energy=10 limit=4 target=100",
    "MOVE id=C points=10 cost=0",
    "QUERY sort=id order=desc",
    "QUERY top=2 sort=moves order=desc",
    "EXIT",
])
add("16_cf_early_exits", "control_flow", "Ignored trailing input after EXIT and guarded QUIT.", [
    "INIT id=Q difficulty=easy size=4 energy=10 limit=3 target=20",
    "MOVE id=Q points=20 cost=1",
    "EXIT extra",
    "STATS",
    "QUIT",
    "STATS",
    "INIT id=NEVER difficulty=easy size=4 energy=1 limit=1 target=1",
])
add("17_cf_loop_continue_break", "control_flow", "Guard clauses, failed actions and repeated undos.", [
    "",
    "INIT id=R difficulty=normal size=5 energy=8 limit=4 target=80",
    "MOVE id=R points=25 cost=0",
    "MOVE id=R points=25 cost=100",
    "MOVE id=R points=25 cost=0",
    "SCORE id=R",
    "UNDO id=R",
    "UNDO id=R",
    "SCORE id=R",
    "UNDO id=R",
    "UNDO id=R",
    "MOVE id=R points=80 cost=0",
    "MOVE id=R points=0 cost=0",
    "QUERY status=completed",
    "EXIT",
])
add("18_err_syntax_args", "error_handling", "Unknown commands, malformed fields and bad bounds.", [
    "init id=A difficulty=easy size=4 energy=1 limit=1 target=1",
    "BOGUS id=A",
    "INIT id=A difficulty=easy size=4 energy=1 limit=1 target=1 extra=2",
    "INIT id=A id=B difficulty=easy size=4 energy=1 limit=1 target=1",
    "INIT id=A difficulty=EASY size=4 energy=1 limit=1 target=1",
    "INIT id=A difficulty=easy size=12 energy=1 limit=1 target=1",
    "MOVE id=A points=-1 cost=0",
    "MOVE id=A points=1 cost=0 ignored=9",
    "SCORE",
    "STATS extra",
    "QUERY top=0",
    "QUERY order=sideways",
    "QUERY min=9 max=2",
    "QUIT trailing",
    "EXIT",
])
add("19_err_domain_recovery", "error_handling", "Missing entities followed by valid recovery flows.", [
    "MOVE id=missing points=10 cost=0",
    "UNDO id=missing",
    "SCORE id=missing",
    "INIT id=G difficulty=normal size=6 energy=6 limit=3 target=50",
    "MOVE id=G points=500 cost=1",
    "MOVE id=G points=1 cost=0",
    "UNDO id=G",
    "MOVE id=G points=10 cost=100",
    "MOVE id=G points=10 cost=1",
    "INIT id=G difficulty=hard size=6 energy=6 limit=3 target=50",
    "QUERY sort=id",
    "STATS",
    "EXIT",
])

def stress_scale():
    lines = []
    ids = ["S{:03d}".format(i) for i in range(90)]
    for cid in ids:
        diff = RNG.choice(["easy", "normal", "hard"])
        size = RNG.randint(4, 12)
        energy = RNG.randint(0, 100)
        limit = RNG.randint(1, 10)
        target = RNG.randint(1, 600)
        lines.append("INIT id={} difficulty={} size={} energy={} limit={} target={}".format(
            cid, diff, size, energy, limit, target))
    for cid in ids:
        for _ in range(5):
            lines.append("MOVE id={} points={} cost={}".format(
                cid, RNG.randint(0, 120), RNG.randint(0, 12)))
    for i in range(50):
        diff = RNG.choice(["easy", "normal", "hard", "all"])
        status = RNG.choice(["active", "completed", "failed", "all"])
        lines.append("QUERY difficulty={} status={} sort={} order={} top={}".format(
            diff, status, RNG.choice(["score", "weighted", "moves", "id"]),
            RNG.choice(["asc", "desc"]), RNG.randint(1, 12)))
    for _ in range(10):
        lines.append("STATS")
    lines.append("EXIT")
    return lines

def adversarial_churn():
    lines = []
    ids = ["C{:02d}".format(i) for i in range(40)]
    for cid in ids:
        lines.append("INIT id={} difficulty={} size={} energy=50 limit=40 target=800".format(
            cid, RNG.choice(["easy", "normal", "hard"]), RNG.randint(4, 12)))
    for cycle in range(13):
        for cid in ids:
            action = RNG.randint(0, 9)
            if action < 6:
                lines.append("MOVE id={} points={} cost={}".format(
                    cid, RNG.randint(0, 75), RNG.randint(0, 9)))
            elif action < 8:
                lines.append("UNDO id={}".format(cid))
            elif action == 8:
                lines.append("SCORE id={}".format(cid))
            else:
                lines.append("QUERY status={} sort=id top=3".format(
                    RNG.choice(["active", "completed", "failed", "all"])))
    lines.append("STATS")
    lines.append("QUERY sort=weighted order=desc top=25")
    lines.append("EXIT")
    return lines

add("20_stress_scale", "stress", "Ninety scenarios, four hundred moves and repeated queries.", stress_scale())
add("21_stress_adversarial_churn", "stress", "Interleaved move, undo, score and filter cycles.", adversarial_churn())

def main():
    cases_dir = ROOT / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p295_board_game_challenge",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case in CASES:
        in_name = case["id"] + ".in"
        out_name = case["id"] + ".out"
        text = "\n".join(case["lines"])
        if text:
            text += "\n"
        (cases_dir / in_name).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": case["id"], "tag": case["tag"], "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name, "expected_exit_code": 0,
            "timeout_ms": 2000, "description": case["description"]})
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(CASES), "cases")

if __name__ == "__main__":
    main()
