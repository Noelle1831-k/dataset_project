"""Generate deterministic Model-B CLI fixtures and the manifest."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"
CASES = []
RNG = random.Random(7777)


def add_case(case_id, tag, description, lines):
    """Write one input fixture and register its manifest entry."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    body = "\n".join(lines).rstrip() + "\n"
    (CASES_DIR / f"{case_id}.in").write_text(body, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def stress_scale():
    """Build a broad add/play/query workload of nearly 600 commands."""
    lines = ["INIT rows=10 cols=10 budget=500 goal=100000"]
    kinds = ("TILE", "BONUS", "TRAP")
    for i in range(450):
        lines.append(
            f"ADD id=s{i:03d} x={RNG.randrange(10)} y={RNG.randrange(10)} "
            f"value={RNG.randint(1, 999)} cost={RNG.randint(1, 40)} "
            f"kind={RNG.choice(kinds)}")
    for _ in range(100):
        lines.append(f"PLAY id=s{RNG.randrange(450):03d}")
    for _ in range(20):
        field = RNG.choice(("value", "cost", "points", "x", "y", "status"))
        order = RNG.choice(("asc", "desc"))
        lines.append(f"QUERY sort={field} order={order} limit=5")
    for i in range(10):
        lines.append("EVAL" if i % 2 == 0 else "STATS")
    lines.append("QUIT")
    add_case("19_stress_scale", "stress",
             "Large deterministic stage, commit, query, and metric sweep.", lines)


def churn_block(prefix, count, commands, next_id):
    """Create a piece pool and interleave plays, undos, queries, and metrics."""
    ids = []
    for i in range(count):
        piece_id = f"{prefix}{i:03d}"
        ids.append(piece_id)
        commands.append(
            f"ADD id={piece_id} x={RNG.randrange(8)} y={RNG.randrange(8)} "
            f"value={RNG.randint(1, 120)} cost={RNG.randint(1, 25)} "
            f"kind={RNG.choice(('TILE', 'BONUS', 'TRAP'))}")
    for _ in range(220):
        roll = RNG.random()
        if roll < 0.46:
            commands.append(f"PLAY id={RNG.choice(ids)}")
        elif roll < 0.70:
            commands.append("UNDO")
        elif roll < 0.84:
            commands.append("QUERY sort=points order=desc limit=3")
        elif roll < 0.93:
            commands.append("EVAL")
        else:
            commands.append(f"PLAY id=ghost{next_id:04d}")
    return ids


def stress_churn():
    """Build reset-aware create/play/undo/query churn without randomness leaks."""
    commands = ["INIT rows=8 cols=8 budget=500 goal=500"]
    churn_block("c", 80, commands, 100)
    commands.append("INIT rows=8 cols=8 budget=500 goal=900")
    churn_block("d", 50, commands, 200)
    for _ in range(40):
        commands.append(RNG.choice(("STATS", "QUERY limit=2", "UNDO", "EVAL")))
    commands.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress",
             "Interleaved create, commit, rollback, reset, and query churn.", commands)


add_case("01_smoke_basic", "smoke", "Initialization, two commits, evaluation, quit.",
         ["# basic board puzzle", "INIT rows=4 cols=4 budget=10 goal=30",
          "ADD id=alpha x=1 y=2 value=20 cost=4 kind=TILE",
          "ADD id=beta x=3 y=3 value=30 cost=6 kind=BONUS",
          "PLAY id=alpha", "PLAY id=beta", "EVAL", "QUIT"])

add_case("02_smoke_workflow", "smoke", "A short end-to-end planning workflow.",
         ["INIT rows=5 cols=5 budget=20 goal=100",
          "ADD id=a x=1 y=1 value=10 cost=3 kind=TILE",
          "ADD id=b x=2 y=2 value=12 cost=5 kind=BONUS",
          "ADD id=c x=3 y=3 value=8 cost=2 kind=TRAP",
          "PLAY id=a", "EVAL", "QUERY status=PLAYED", "STATS", "UNDO",
          "QUERY limit=2", "EXIT"])

add_case("03_func_init_place", "functional", "Initialization gates, placement, reset.",
         ["ADD id=early x=0 y=0 value=3 cost=1 kind=TILE",
          "INIT rows=4 cols=5 budget=12 goal=40",
          "ADD id=p1 x=0 y=0 value=7 cost=2 kind=TILE",
          "ADD id=p2 x=3 y=4 value=9 cost=3 kind=BONUS",
          "ADD id=p3 x=1 y=2 value=4 cost=1 kind=TRAP",
          "QUERY", "QUERY kind=BONUS",
          "INIT rows=3 cols=3 budget=9 goal=10", "QUERY", "STATS", "QUIT"])

add_case("04_func_play_scoring", "functional", "Kind multipliers and play state changes.",
         ["INIT rows=3 cols=4 budget=50 goal=100",
          "ADD id=trap x=0 y=0 value=5 cost=4 kind=TRAP",
          "ADD id=bonus x=1 y=1 value=8 cost=3 kind=BONUS",
          "ADD id=tile x=2 y=2 value=7 cost=2 kind=TILE",
          "PLAY id=trap", "EVAL", "PLAY id=bonus", "PLAY id=tile",
          "QUERY status=PLAYED", "UNDO", "EVAL", "STATS", "QUIT"])

add_case("05_func_undo_chain", "functional", "Nested rollback chain and replay.",
         ["INIT rows=4 cols=4 budget=15 goal=50",
          "ADD id=p1 x=0 y=0 value=5 cost=2 kind=TILE",
          "ADD id=p2 x=0 y=1 value=8 cost=4 kind=BONUS",
          "ADD id=p3 x=1 y=1 value=6 cost=6 kind=TILE",
          "PLAY id=p1", "PLAY id=p2", "PLAY id=p3", "EVAL", "UNDO",
          "PLAY id=p2", "PLAY id=p3", "UNDO", "UNDO", "QUERY status=PLAYED",
          "STATS", "EXIT"])

add_case("06_func_query_filter", "functional", "Kind, value, status, and limit filters.",
         ["INIT rows=5 cols=5 budget=30 goal=60",
          "ADD id=q1 x=0 y=0 value=3 cost=2 kind=TILE",
          "ADD id=q2 x=0 y=1 value=8 cost=1 kind=BONUS",
          "ADD id=q3 x=1 y=0 value=3 cost=4 kind=TRAP",
          "ADD id=q4 x=1 y=1 value=12 cost=3 kind=TILE",
          "ADD id=q5 x=2 y=2 value=7 cost=2 kind=BONUS",
          "ADD id=q6 x=2 y=3 value=3 cost=1 kind=TILE",
          "ADD id=q7 x=3 y=3 value=10 cost=5 kind=TRAP",
          "ADD id=q8 x=4 y=4 value=5 cost=2 kind=TILE",
          "PLAY id=q2", "PLAY id=q4", "PLAY id=q7",
          "QUERY min_value=7", "QUERY kind=TRAP",
          "QUERY status=STAGED order=desc sort=value limit=3", "QUERY limit=0",
          "QUERY badkey=1", "QUERY status=PLAYED", "STATS", "QUIT"])

add_case("07_func_query_sort_tie", "functional", "Primary sort directions and id tie-breaks.",
         ["INIT rows=4 cols=4 budget=20 goal=50",
          "ADD id=aa x=0 y=0 value=5 cost=1 kind=TILE",
          "ADD id=bb x=0 y=0 value=5 cost=2 kind=TILE",
          "ADD id=cc x=1 y=0 value=5 cost=1 kind=BONUS",
          "ADD id=dd x=2 y=2 value=9 cost=3 kind=TILE",
          "ADD id=ee x=2 y=2 value=9 cost=3 kind=TRAP",
          "PLAY id=bb", "PLAY id=dd",
          "QUERY sort=value order=asc", "QUERY sort=value order=desc",
          "QUERY sort=x order=desc", "QUERY sort=cost order=desc",
          "QUERY sort=status order=desc", "QUERY sort=points order=asc limit=4",
          "STATS", "QUIT"])

add_case("08_func_stats_metrics", "functional", "Mean, median, p90, and post-undo counters.",
         ["INIT rows=5 cols=5 budget=40 goal=80",
          "ADD id=m1 x=0 y=0 value=4 cost=2 kind=TILE",
          "ADD id=m2 x=0 y=1 value=6 cost=2 kind=TILE",
          "ADD id=m3 x=1 y=1 value=8 cost=2 kind=TILE",
          "ADD id=m4 x=1 y=2 value=10 cost=3 kind=TILE",
          "ADD id=m5 x=2 y=2 value=12 cost=3 kind=BONUS",
          "ADD id=m6 x=3 y=3 value=14 cost=4 kind=TRAP",
          "ADD id=m7 x=4 y=4 value=16 cost=4 kind=TILE",
          "PLAY id=m1", "PLAY id=m3", "PLAY id=m5", "PLAY id=m7",
          "STATS", "UNDO", "STATS", "QUERY status=PLAYED", "EVAL", "QUIT"])

add_case("09_func_eval_thresholds", "functional", "Goal equality and progress clamping.",
         ["INIT rows=2 cols=2 budget=50 goal=10",
          "ADD id=e1 x=0 y=0 value=10 cost=1 kind=TILE", "PLAY id=e1", "EVAL",
          "INIT rows=3 cols=3 budget=50 goal=100",
          "ADD id=e2 x=0 y=0 value=99 cost=1 kind=TILE", "PLAY id=e2", "EVAL",
          "INIT rows=2 cols=2 budget=50 goal=0",
          "ADD id=e3 x=0 y=0 value=5 cost=1 kind=TILE", "PLAY id=e3", "EVAL",
          "INIT rows=2 cols=2 budget=50 goal=5",
          "ADD id=e4 x=0 y=0 value=3 cost=1 kind=BONUS", "PLAY id=e4", "EVAL",
          "QUIT"])

add_case("10_func_multi_init_reset", "functional", "Repeated resets clear every state store.",
         ["INIT rows=2 cols=2 budget=5 goal=10",
          "ADD id=a x=0 y=0 value=9 cost=2 kind=TILE", "PLAY id=a", "QUERY",
          "UNDO", "INIT rows=3 cols=3 budget=6 goal=20",
          "ADD id=b x=0 y=0 value=9 cost=2 kind=TILE", "PLAY id=b", "UNDO",
          "QUERY", "STATS", "QUIT"])

add_case("11_edge_empty", "boundary", "Blank lines, comments, and empty statistics.",
         ["", "   ", "# no pieces yet", "INIT rows=2 cols=2 budget=1 goal=0",
          "EVAL", "STATS", "QUERY", "QUIT"])

add_case("12_edge_thresholds", "boundary", "Inclusive bounds and exact budget exhaustion.",
         ["INIT rows=2 cols=2 budget=5 goal=10",
          "ADD id=low x=0 y=0 value=1 cost=1 kind=TILE",
          "ADD id=high x=1 y=1 value=999 cost=200 kind=TILE",
          "QUERY limit=1000", "PLAY id=low", "EVAL",
          "ADD id=huge x=2 y=0 value=5 cost=1 kind=TILE",
          "ADD id=zero x=0 y=0 value=0 cost=1 kind=TILE",
          "PLAY id=high", "INIT rows=2 cols=2 budget=1 goal=0",
          "ADD id=c1 x=0 y=0 value=1 cost=1 kind=TILE", "PLAY id=c1",
          "ADD id=c2 x=0 y=1 value=1 cost=2 kind=TILE", "PLAY id=c2",
          "INIT rows=2 cols=2 budget=500 goal=100000",
          "ADD id=goal x=0 y=0 value=999 cost=1 kind=BONUS", "PLAY id=goal",
          "EVAL", "QUIT"])

add_case("13_edge_zero_neg_extremes", "boundary", "Negative trap points and goal zero.",
         ["INIT rows=3 cols=3 budget=20 goal=0",
          "ADD id=neg1 x=0 y=0 value=999 cost=5 kind=TRAP",
          "ADD id=neg2 x=1 y=1 value=1 cost=1 kind=TRAP",
          "ADD id=pos x=2 y=2 value=1 cost=1 kind=TILE",
          "PLAY id=neg1", "EVAL", "PLAY id=neg2", "PLAY id=pos", "UNDO",
          "QUERY sort=points order=asc", "STATS", "UNDO", "EVAL", "QUIT"])

add_case("14_edge_single_and_ties", "boundary", "Single-record stats and duplicate sort keys.",
         ["INIT rows=2 cols=2 budget=20 goal=10",
          "ADD id=only x=1 y=1 value=6 cost=3 kind=BONUS", "PLAY id=only",
          "STATS", "ADD id=tieA x=0 y=0 value=6 cost=3 kind=TILE",
          "ADD id=tieB x=0 y=0 value=6 cost=3 kind=TILE",
          "QUERY sort=value order=desc", "QUERY sort=status order=desc",
          "UNDO", "QUERY", "STATS", "QUIT"])

add_case("15_cf_early_exits", "control_flow", "Argument guards and stop-command control.",
         ["QUIT trailing=1", "INIT rows=2 cols=2 budget=6 goal=8",
          "ADD id=only x=1 y=1 value=9 cost=2 kind=TILE",
          "EVAL extra=1", "PLAY id=only", "EVAL", "QUERY sort=id limit=1",
          "EXIT trailing=2", "STATS", "EXIT", "EVAL"])

add_case("16_cf_loop_continue_break", "control_flow", "Invalid lines are skipped and state recovers.",
         ["INIT rows=3 cols=3 budget=8 goal=12",
          "ADD id=a x=0 y=0 value=5 cost=2 kind=TILE",
          "# comment while looping", "PLAY id=ghost", "PLAY id=a", "PLAY id=a",
          "   ", "ADD id=b x=1 y=1 value=7 cost=3 kind=BONUS", "PLAY id=b",
          "UNDO", "UNDO", "EVAL", "QUERY sort=id", "QUIT"])

add_case("17_err_syntax_args", "error_handling", "Malformed commands followed by recovery.",
         ["BOGUS", "INIT", "INIT rows=2 cols=2 budget=5",
          "INIT rows=2 cols=2 budget=5 goal=1 extra=3",
          "INIT rows=two cols=2 budget=5 goal=1",
          "INIT rows=1 cols=2 budget=5 goal=1",
          "ADD id=a id=b x=0 y=0 value=1 cost=1 kind=TILE",
          "ADD id=a x=0 y=0 value=1 cost=1 kind=TILE extra=1",
          "ADD id=a x=0 y=0 value=1 cost=1 kind=NOPE", "PLAY", "PLAY id=a extra=1",
          "QUERY sort=bogus", "QUERY order=up",
          "INIT rows=2 cols=2 budget=5 goal=1",
          "ADD id=ok x=0 y=0 value=1 cost=1 kind=TILE", "PLAY id=ok", "EVAL",
          "QUIT"])

add_case("18_err_domain_recovery", "error_handling", "Duplicate ids, bounds, states, and undo recovery.",
         ["INIT rows=3 cols=3 budget=10 goal=10",
          "ADD id=a x=0 y=0 value=5 cost=1 kind=TILE",
          "ADD id=a x=1 y=1 value=5 cost=1 kind=TILE",
          "ADD id=b x=3 y=0 value=5 cost=1 kind=TILE",
          "ADD id=c x=0 y=0 value=0 cost=1 kind=TILE",
          "ADD id=d x=0 y=0 value=5 cost=201 kind=TILE",
          "ADD id=e x=0 y=0 value=5 cost=1 kind=KING", "PLAY id=ghost",
          "PLAY id=a", "PLAY id=a", "UNDO", "UNDO", "QUERY",
          "ADD id=recover x=2 y=2 value=7 cost=2 kind=BONUS",
          "PLAY id=recover", "STATS", "QUIT"])

add_case("19_err_budget_occupied", "error_handling", "Occupied cells and budget refusals recover.",
         ["INIT rows=3 cols=3 budget=3 goal=20",
          "ADD id=a x=0 y=0 value=8 cost=2 kind=TILE",
          "ADD id=b x=0 y=1 value=9 cost=2 kind=TILE", "PLAY id=a",
          "PLAY id=b", "ADD id=c x=0 y=0 value=10 cost=2 kind=TILE",
          "PLAY id=c", "ADD id=d x=0 y=1 value=9 cost=1 kind=TILE",
          "PLAY id=d", "EVAL", "UNDO", "PLAY id=b",
          "ADD id=e x=0 y=2 value=10 cost=1 kind=TILE", "PLAY id=e",
          "QUERY status=PLAYED", "QUIT"])

stress_scale()
stress_churn()

manifest = {
    "schema_version": "2.0",
    "task_id": "p111_board_game_puzzle_solver",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                   encoding="utf-8")
print(f"generated {len(CASES)} cases")
