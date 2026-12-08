"""Deterministic high-difficulty case generator (seed 7777)."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
rng = random.Random(7777)
MANIFEST = {"schema_version": "2.0", "task_id": "p415_board_game_strategy_tracker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}
ARCH = ["RUSH", "CONTROL", "ECON", "HYBRID"]
ACT = ["CLAIM", "BUILD", "STRIKE", "ADAPT"]


def case(cid, tag, description, lines):
    text = "\n".join(lines) + "\n"
    (CASES / f"{cid}.in").write_text(text, encoding="utf-8")
    MANIFEST["cases"].append({"id": cid, "tag": tag,
        "in_file": f"cases/{cid}.in", "out_file": f"cases/{cid}.out",
        "expected_exit_code": 0, "timeout_ms": 2000, "description": description})


case("01_smoke_basic", "smoke", "create, move, evaluate, filter and report", [
    "INIT alpha RUSH 40 50", "MOVE alpha STRIKE 12 8", "EVAL alpha",
    "FILTER limit=3", "REPORT", "QUIT"])
case("02_smoke_workflow", "smoke", "rollback and cross-command state", [
    "INIT alpha CONTROL 55 60", "INIT beta ECON 20 70",
    "MOVE alpha BUILD 5 9", "MOVE beta CLAIM 21 7", "MOVE alpha ADAPT 44 12",
    "UNDO alpha 1", "EVAL alpha", "FILTER sort=score limit=2", "REPORT", "EXIT"])
case("03_func_init_eval", "functional", "all archetypes and graders", [
    "INIT r RUSH 80 30", "INIT c CONTROL 30 80", "INIT e ECON 20 20",
    "INIT h HYBRID 50 50", "EVAL r", "EVAL c", "EVAL e", "EVAL h",
    "REPORT", "QUIT"])
case("04_func_move_actions", "functional", "every move branch including tile remainders", [
    "INIT act CONTROL 37 44", "MOVE act CLAIM 7 11", "MOVE act BUILD 15 4",
    "MOVE act STRIKE 23 9", "MOVE act ADAPT 46 0", "EVAL act",
    "MOVE act CLAIM 63 50", "MOVE act BUILD 0 50", "EVAL act", "QUIT"])
case("05_func_synergy", "functional", "archetype bonuses on identical moves", [
    "INIT r RUSH 50 50", "INIT c CONTROL 50 50", "INIT e ECON 50 50",
    "INIT h HYBRID 50 50", "MOVE r STRIKE 33 6", "MOVE c STRIKE 33 6",
    "MOVE e STRIKE 33 6", "MOVE h STRIKE 33 6", "MOVE r ADAPT 9 2",
    "MOVE c ADAPT 9 2", "MOVE e ADAPT 9 2", "MOVE h ADAPT 9 2",
    "FILTER sort=id", "REPORT", "QUIT"])
case("06_func_undo_chain", "functional", "multi-step rollback restores exact snapshots", [
    "INIT u ECON 90 10", "MOVE u BUILD 2 5", "MOVE u CLAIM 8 6",
    "MOVE u STRIKE 61 7", "EVAL u", "UNDO u 2", "EVAL u", "UNDO u 1",
    "EVAL u", "MOVE u ADAPT 12 3", "FILTER", "QUIT"])
case("07_func_filter_score", "functional", "score sorting, inclusive threshold, top-K", [
    "INIT s1 RUSH 30 30", "INIT s2 RUSH 30 30", "INIT s3 RUSH 30 30",
    "MOVE s1 STRIKE 10 10", "MOVE s2 STRIKE 20 10", "MOVE s3 STRIKE 40 10",
    "MOVE s1 CLAIM 1 10", "FILTER sort=score min_score=30 limit=2",
    "FILTER archetype=RUSH min_score=0 limit=50", "QUIT"])
case("08_func_filter_id", "functional", "id ordering, constraints and empty selection", [
    "INIT zeta CONTROL 10 10", "INIT alpha CONTROL 10 10",
    "INIT mike CONTROL 10 10", "MOVE zeta BUILD 9 9", "MOVE alpha BUILD 9 9",
    "MOVE mike BUILD 9 9", "FILTER sort=id limit=2",
    "FILTER archetype=RUSH", "FILTER min_score=99999", "QUIT"])
case("09_func_report_metrics", "functional", "even and odd median rollups", [
    "INIT a RUSH 11 12", "INIT b CONTROL 13 14", "INIT c ECON 15 16",
    "MOVE a CLAIM 0 3", "MOVE b BUILD 7 5", "MOVE c STRIKE 25 4",
    "REPORT", "INIT d HYBRID 17 18", "MOVE d ADAPT 50 6", "REPORT", "QUIT"])
case("10_func_cross_state", "functional", "mutations, queries and replay interaction", [
    "INIT core HYBRID 60 40", "MOVE core CLAIM 31 8", "MOVE core ADAPT 32 5",
    "EVAL core", "FILTER sort=score", "UNDO core 1", "REPORT",
    "MOVE core BUILD 33 11", "EVAL core", "FILTER sort=id", "QUIT"])
case("11_edge_empty", "boundary", "empty repository report and filter", [
    "REPORT", "FILTER", "FILTER sort=id limit=50", "REPORT", "QUIT"])
case("12_edge_thresholds", "boundary", "clamping and inclusive score boundary sweeps", [
    "INIT lo RUSH 0 0", "MOVE lo STRIKE 0 0", "EVAL lo",
    "INIT hi RUSH 100 100", "MOVE hi CLAIM 63 0", "MOVE hi BUILD 0 1",
    "EVAL hi", "INIT fl CONTROL 0 0", "MOVE fl ADAPT 0 0",
    "INIT fh CONTROL 0 100", "MOVE fh BUILD 63 50", "EVAL fh",
    "FILTER min_score=10 limit=4", "FILTER min_score=11 limit=4", "REPORT", "QUIT"])
case("13_edge_zero_extremes", "boundary", "zero commits, max tile, max meters", [
    "INIT z RUSH 0 0", "MOVE z CLAIM 0 0", "MOVE z CLAIM 63 50",
    "MOVE z BUILD 63 0", "INIT h HYBRID 100 100", "MOVE h ADAPT 0 50",
    "MOVE h STRIKE 63 50", "EVAL z", "EVAL h", "FILTER limit=1", "QUIT"])
case("14_edge_single_ties", "boundary", "identical scores force deterministic id tie-break", [
    "INIT tie_a RUSH 25 25", "INIT tie_b RUSH 25 25", "INIT tie_c RUSH 25 25",
    "MOVE tie_a STRIKE 5 5", "MOVE tie_b STRIKE 5 5", "MOVE tie_c STRIKE 5 5",
    "FILTER sort=score limit=2", "FILTER sort=id limit=2",
    "FILTER sort=score limit=50", "REPORT", "QUIT"])
case("15_cf_early_exits", "control_flow", "blank lines and QUIT short-circuit", [
    "", "", "REPORT", "", "INIT before RUSH 1 2", "MOVE before CLAIM 2 3",
    "QUIT", "INIT ignored ECON 99 99", "MOVE ignored BUILD 5 5", "REPORT"])
case("16_cf_loop_continue_break", "control_flow", "skips blanks, empty filters, EXIT guard", [
    "", "FILTER", "", "INIT live HYBRID 5 6", "", "MOVE live ADAPT 7 8",
    "FILTER min_score=999", "", "FILTER archetype=ECON", "",
    "EVAL live", "", "REPORT", "EXIT", "FILTER limit=1"])
case("17_err_syntax_args", "error_handling", "bad commands, arity and key-value syntax", [
    "NOPE", "INIT onlyone", "INIT badid! RUSH 1 2", "EVAL", "EVAL missing extra",
    "MOVE x STRIKE 1", "MOVE x STRIKE 1 2 3", "FILTER archetype",
    "FILTER sort=sideways", "FILTER limit=0", "REPORT extra", "QUIT"])
case("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery", [
    "MOVE ghost CLAIM 1 1", "INIT good RUSH 10 10", "INIT good ECON 2 2",
    "UNDO good 1", "MOVE good WALK 1 1", "MOVE good CLAIM 64 1",
    "MOVE good CLAIM 1 51", "UNDO good 2", "MOVE good BUILD 8 8",
    "UNDO good 1", "EVAL good", "FILTER", "REPORT", "QUIT"])
stress = ["INIT s00 RUSH 10 20", "INIT s01 CONTROL 20 30",
          "INIT s02 ECON 30 40", "INIT s03 HYBRID 40 50"]
for i in range(4, 18):
    stress.append(f"INIT s{i:02d} {ARCH[i % 4]} {i * 5} {100 - i * 4}")
for i in range(600):
    ident = f"s{rng.randrange(18):02d}"
    stress.append(f"MOVE {ident} {rng.choice(ACT)} {rng.randrange(64)} {rng.randrange(51)}")
for i in range(10):
    if i % 3 == 0:
        stress.append("REPORT")
    elif i % 3 == 1:
        stress.append(f"EVAL s{rng.randrange(18):02d}")
    else:
        stress.append(f"FILTER min_score={i} sort=score limit=5")
stress.append("QUIT")
case("19_stress_scale", "stress", "628 deterministic create/move/query commands", stress)
churn = ["INIT c0 RUSH 5 5", "INIT c1 CONTROL 6 6", "INIT c2 ECON 7 7",
         "INIT c3 HYBRID 8 8", "INIT c4 RUSH 9 9", "INIT c5 CONTROL 10 10"]
for i in range(500):
    ident = f"c{rng.randrange(6)}"
    mode = rng.randrange(100)
    if mode < 62:
        churn.append(f"MOVE {ident} {rng.choice(ACT)} {rng.randrange(64)} {rng.randrange(51)}")
    elif mode < 76:
        churn.append(f"UNDO {ident} 1")
    elif mode < 86:
        churn.append(f"EVAL {ident}")
    elif mode < 95:
        churn.append(f"FILTER archetype={ARCH[rng.randrange(4)]} limit={rng.randrange(1, 8)}")
    else:
        churn.append(f"REPORT")
churn.append("QUIT")
case("20_stress_adversarial_churn", "stress", "500-command interleaved mutation/query/rollback cycle", churn)
(BASE / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print(f"generated_cases={len(MANIFEST['cases'])}")
