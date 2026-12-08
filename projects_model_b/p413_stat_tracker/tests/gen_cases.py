"""Generate the deterministic Model-B stat-tracker case corpus."""

import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SPORTS = ("soccer", "basketball", "hockey")
ROLES = ("forward", "guard", "goalie", "midfielder", "center", "winger")
OUTS = []


def add_case(case_id, tag, lines, description):
    """Write one input file and append its manifest descriptor."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    OUTS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def register(pid, name, sport, role):
    """Build a canonical registration line."""
    return "REGISTER id=%s name=%s sport=%s role=%s" % (pid, name, sport, role)


def record(pid, goals=0, assists=0, saves=0):
    """Build a canonical stat increment line."""
    return "RECORD id=%s goals=%d assists=%d saves=%d" % (pid, goals, assists, saves)


def loaderboard_typo(metric):
    """Keep leaderboard construction terse inside generated templates."""
    return "LEADERBOARD metric=%s limit=4" % metric


def build_fixed_cases():
    """Write the 18 hand-shaped cases covering commands and edge sweeps."""
    rng = random.Random(SEED)
    add_case("01_smoke_basic", "smoke", [
        register("p1", "Alice", "soccer", "forward"),
        register("p2", "Bob", "soccer", "midfielder"),
        record("p1", 2, 1, 0),
        record("p2", 0, 2, 0),
        "FILTER sport=soccer sort=score order=desc limit=5",
        "LEADERBOARD sport=soccer metric=score limit=3",
        "EXIT",
    ], "Register two players, record stats, filter and rank them.")
    add_case("02_smoke_workflow", "smoke", [
        register("g1", "Zoe", "basketball", "guard"),
        "UPDATE id=g1 name=Zoe_Star",
        record("g1", 3, 4, 1),
        register("h1", "Ivan", "hockey", "goalie"),
        record("h1", 0, 1, 5),
        "FILTER role=guard",
        "REMOVE id=h1",
        "ROLLBACK steps=2",
        "LEADERBOARD limit=4",
        "QUIT",
    ], "Cross-command workflow with update, remove, rollback and quit.")
    add_case("03_func_register_update", "functional", [
        register("s1", "Sam", "soccer", "forward"),
        register("s2", "Sara", "soccer", "forward"),
        "UPDATE id=s1 name=Sammy",
        "UPDATE id=s1 role=goalie",
        "UPDATE id=s2 name=Sara_B",
        "FILTER sport=soccer sort=name order=asc",
        "LEADERBOARD sport=soccer metric=score",
        "EXIT",
    ], "Profile updates are visible to subsequent sorted queries.")
    add_case("04_func_record_metrics", "functional", [
        register("a", "Ann", "soccer", "forward"),
        register("b", "Ben", "basketball", "guard"),
        register("c", "Cid", "hockey", "goalie"),
        register("d", "Dee", "soccer", "center"),
        record("a", 2, 1, 0),
        record("b", 0, 3, 2),
        record("c", 1, 0, 4),
        record("d", 5, 2, 1),
        "FILTER limit=100",
        "FILTER sort=goals order=asc",
        "LEADERBOARD metric=score limit=5",
        "EXIT",
    ], "Exercise accumulators, summaries and all score components.")
    add_case("05_func_filter_predicates", "functional", [
        register("f1", "Finn", "soccer", "forward"),
        register("f2", "Faye", "soccer", "forward"),
        register("f3", "Gus", "soccer", "goalie"),
        register("f4", "Hana", "basketball", "guard"),
        register("f5", "Iris", "hockey", "winger"),
        register("f6", "Jax", "soccer", "midfielder"),
        record("f1", 1, 1, 0),
        record("f2", 3, 0, 1),
        record("f3", 0, 0, 4),
        record("f4", 2, 2, 0),
        record("f5", 1, 0, 3),
        record("f6", 0, 1, 0),
        "FILTER sport=soccer role=forward min_score=3 max_score=20 sort=id order=asc limit=2",
        "FILTER role=goalie",
        "FILTER sport=soccer max_score=5 sort=assists order=desc",
        "EXIT",
    ], "Combine sport, role and score-range predicates.")
    add_case("06_func_sort_ties", "functional", [
        register("z9", "Tie", "soccer", "forward"),
        register("a1", "Tie", "soccer", "forward"),
        register("m5", "Alpha", "soccer", "forward"),
        register("b2", "Zulu", "soccer", "forward"),
        record("z9", 1, 0, 0),
        record("a1", 1, 0, 0),
        record("m5", 1, 0, 0),
        record("b2", 1, 0, 0),
        "FILTER sort=score order=desc",
        "FILTER sort=name order=desc",
        "FILTER sort=score order=asc limit=2",
        "LEADERBOARD metric=goals limit=4",
        "EXIT",
    ], "Verify multi-key sorting and id-ascending tie breaks.")
    add_case("07_func_leaderboard_metrics", "functional", [
        register("l1", "Lea", "basketball", "guard"),
        register("l2", "Moe", "basketball", "center"),
        register("l3", "Nia", "soccer", "forward"),
        register("l4", "Oli", "hockey", "goalie"),
        record("l1", 4, 1, 0),
        record("l2", 2, 5, 0),
        record("l3", 0, 3, 1),
        record("l4", 0, 0, 6),
        "LEADERBOARD metric=goals limit=3",
        "LEADERBOARD metric=assists limit=2",
        "LEADERBOARD metric=saves limit=2",
        "LEADERBOARD sport=soccer metric=score limit=5",
        "EXIT",
    ], "Rank by every supported metric and by sport scope.")
    add_case("08_func_rollback_chain", "functional", [
        register("r1", "Rae", "soccer", "forward"),
        register("r2", "Rio", "soccer", "midfielder"),
        record("r1", 2, 1, 0),
        record("r2", 0, 2, 1),
        "UPDATE id=r1 role=goalie",
        "ROLLBACK steps=1",
        "FILTER sort=id",
        "ROLLBACK steps=2",
        register("r3", "Remy", "hockey", "goalie"),
        "ROLLBACK",
        "FILTER sort=id",
        "EXIT",
    ], "Overlapping rollback chains truncate history exactly.")
    add_case("09_func_remove_restore", "functional", [
        register("d1", "Dana", "soccer", "forward"),
        register("d2", "Eli", "soccer", "forward"),
        record("d1", 3, 1, 0),
        record("d2", 1, 2, 0),
        "REMOVE id=d1",
        "FILTER sort=id",
        "ROLLBACK steps=1",
        "FILTER sort=id",
        "REMOVE id=d2",
        "ROLLBACK steps=2",
        "LEADERBOARD metric=score",
        "EXIT",
    ], "Removal is journaled and fully restorable.")
    add_case("10_func_cross_state", "functional", [
        register("c1", "Cleo", "basketball", "guard"),
        record("c1", 6, 2, 0),
        "UPDATE id=c1 role=center name=Cleo_Prime",
        "FILTER role=center",
        "REMOVE id=c1",
        "FILTER sport=basketball",
        "ROLLBACK steps=2",
        "LEADERBOARD sport=basketball metric=score limit=1",
        "EXIT",
    ], "State transitions remain coherent across query boundaries.")
    add_case("11_edge_empty", "boundary", [
        "",
        "FILTER",
        "LEADERBOARD limit=0",
        "ROLLBACK",
        "ROLLBACK steps=1",
        "",
        "EXIT",
    ], "Empty registry and empty history are graceful no-crash edges.")
    add_case("12_edge_thresholds", "boundary", [
        register("t1", "Tess", "soccer", "forward"),
        "FILTER min_score=0 max_score=0",
        record("t1", 2, 0, 0),
        "FILTER min_score=10 max_score=10",
        "FILTER min_score=9 max_score=9",
        "FILTER min_score=11 max_score=10",
        "FILTER limit=0",
        "LEADERBOARD limit=50",
        record("t1", 1000000, 1000000, 1000000),
        record("t1", 1, 0, 0),
        "FILTER min_score=5000000",
        "EXIT",
    ], "Sweep exact inclusive score and stat-cap thresholds.")
    add_case("13_edge_zero_neg_extremes", "boundary", [
        register("x1", "Xray", "hockey", "goalie"),
        record("x1", 0, 0, -1),
        "RECORD id=x1 goals=0 assists=0 saves=01",
        record("x1", 1000001, 0, 0),
        "FILTER min_score=-3",
        "FILTER min_score=100 max_score=50",
        "FILTER order=sideways",
        "FILTER sort=bogus",
        "REGISTER id=!bad name=N sport=soccer role=forward",
        "REGISTER id=ok name=TwentyFourCharsNameHere sport=soccer role=forward",
        "UPDATE id=x1 name=",
        "EXIT",
    ], "Reject negatives, malformed numbers, bad ranges and overlong names.")
    add_case("14_edge_single_and_ties", "boundary", [
        register("one", "Solo", "soccer", "forward"),
        record("one", 1, 1, 1),
        "FILTER sort=score order=desc",
        "LEADERBOARD metric=score limit=1",
        register("two", "Twin", "soccer", "forward"),
        register("three", "Twin", "soccer", "forward"),
        record("two", 1, 1, 1),
        record("three", 1, 1, 1),
        "FILTER sort=score order=desc",
        "LEADERBOARD metric=score limit=0",
        "LEADERBOARD metric=score limit=2",
        "EXIT",
    ], "Single-player queries and three-way ties stay deterministic.")
    add_case("15_cf_early_exits", "control_flow", [
        "",
        register("e1", "Early", "soccer", "forward"),
        "EXIT",
        register("e2", "Late", "soccer", "forward"),
        "FILTER",
        "QUIT",
        "",
    ], "EXIT short-circuits the loop and later lines are ignored.")
    add_case("16_cf_loop_continue_break", "control_flow", [
        register("k1", "Kai", "soccer", "forward"),
        "BOGUS id=k1",
        register("k2", "Lia", "basketball", "guard"),
        "RECORD id=k1 goals=two",
        record("k1", 1, 1, 0),
        "UPDATE id=k2",
        "UPDATE id=k2 name=Lia_B",
        "FILTER sort=id limit=1",
        "REMOVE id=missing",
        "LEADERBOARD metric=saves limit=2",
        "EXIT",
        "FILTER",
    ], "Guard clauses and continue-style recovery across mixed input.")
    add_case("17_err_syntax_args", "error_handling", [
        "HELLO id=x",
        "REGISTER noeq",
        "REGISTER id=a id=b name=N sport=soccer role=forward",
        "REGISTER id=a",
        "REGISTER id=a name=Bob sport=soccer role=forward extra=1",
        register("a", "Bob", "soccer", "forward"),
        "UPDATE id=a",
        "RECORD id=a",
        "FILTER limit=-1",
        "LEADERBOARD metric=points",
        "ROLLBACK steps=0",
        "RECORD id=a goals=1.5",
        "EXIT",
    ], "Every syntax and schema failure returns an ERR code.")
    add_case("18_err_domain_recovery", "error_handling", [
        register("q1", "Quinn", "soccer", "forward"),
        register("q1", "Duplicate", "soccer", "forward"),
        "UPDATE id=ghost name=Nobody",
        "RECORD id=ghost goals=1",
        "REMOVE id=ghost",
        "ROLLBACK steps=99",
        record("q1", 1000000, 1000000, 1000000),
        record("q1", 0, 1, 0),
        "FILTER id=q1",
        record("q1", 1, 0, 0),
        "UPDATE id=q1 name=Quinn_Recovered",
        "FILTER sort=id",
        "EXIT",
    ], "Domain failures are followed by successful recovery commands.")
    return rng


def build_stress_scale():
    """Create a 600-plus command registration and recording workload."""
    rng = random.Random(SEED)
    lines = []
    for index in range(120):
        sport = SPORTS[index % len(SPORTS)]
        role = ROLES[index % len(ROLES)]
        lines.append(register("s%03d" % index, "N%03d" % index, sport, role))
        for tick in range(4):
            lines.append(record("s%03d" % index,
                                rng.randint(0, 4), rng.randint(0, 3),
                                rng.randint(0, 2)))
        if index % 10 == 9:
            lines.append("FILTER sport=soccer sort=score order=desc limit=5")
            lines.append("LEADERBOARD metric=score limit=3")
    lines.append("FILTER sort=id limit=10")
    lines.append("EXIT")
    add_case("19_stress_scale", "stress", lines,
             "600-plus deterministic registrations, increments and queries.")


def build_stress_churn():
    """Create interleaved create/update/remove/rollback/query cycles."""
    rng = random.Random(SEED)
    lines = []
    for index in range(12):
        sport = SPORTS[index % 3]
        role = ROLES[index % 6]
        lines.append(register("base%02d" % index, "Base%02d" % index, sport, role))
        lines.append(record("base%02d" % index, rng.randint(1, 5), rng.randint(0, 3),
                            rng.randint(0, 2)))
    for cycle in range(40):
        pid = "c%02d" % cycle
        lines.append(register(pid, "Churn%02d" % cycle,
                              SPORTS[cycle % 3], ROLES[(cycle + 2) % 6]))
        lines.append("UPDATE id=%s name=Churn_%02d role=%s" % (
            pid, cycle, ROLES[(cycle + 3) % 6]))
        lines.append(record(pid, rng.randint(0, 3), rng.randint(0, 2),
                            rng.randint(0, 2)))
        victim = "base%02d" % (cycle % 12)
        if cycle % 3 == 0:
            lines.append("REMOVE id=" + victim)
        if cycle % 4 == 0:
            lines.append("ROLLBACK steps=%d" % (1 + cycle % 2))
        if cycle % 2 == 0:
            lines.append("FILTER sport=%s limit=3 sort=score order=desc" %
                         SPORTS[cycle % 3])
        if cycle % 5 == 0:
            lines.append(loaderboard_typo(("score", "goals", "assists", "saves")[cycle % 4]))
        if cycle % 7 == 0:
            lines.append("FILTER role=%s min_score=0 limit=2" % ROLES[cycle % 6])
    lines.append("LEADERBOARD limit=5")
    lines.append("EXIT")
    add_case("20_stress_adversarial_churn", "stress", lines,
             "Interleaved create, mutate, remove, rollback and query churn.")


def main():
    """Generate all inputs and the schema-v2 manifest."""
    random.seed(SEED)
    build_fixed_cases()
    build_stress_scale()
    build_stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p413_stat_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": OUTS,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(OUTS))


if __name__ == "__main__":
    main()
