"""Deterministic generation of the twenty-case Model-B conformance suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
MOTIFS = ("dot", "stripe", "wave", "grid")
BLENDS = ("normal", "multiply", "screen")


def define(pid, motif, scale, rotation, opacity, blend, tiles):
    """Format one complete DEFINE command."""
    return f"DEFINE id={pid} motif={motif} scale={scale} rotation={rotation} opacity={opacity} blend={blend} tiles={tiles}"


def update(pid, **values):
    """Format an UPDATE command from named attributes."""
    return f"UPDATE id={pid} " + " ".join(f"{key}={value}" for key, value in values.items())


def write_case(case_id, tag, lines, description, manifest):
    """Write one input file and register its manifest entry."""
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    (CASES / f"{case_id}.out").write_text("", encoding="utf-8")
    manifest.append({
        "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


def curated_cases():
    """Return the nineteen hand-shaped semantic cases."""
    return [
        ("01_smoke_basic", "smoke", [
            define("dot_01", "dot", 120, 15, 8000, "normal", 4),
            define("wave_01", "wave", 240, -30, 6000, "screen", 6),
            "FILTER motif=dot",
            "LEADERBOARD k=2", "REPORT", "UPDATE id=dot_01 opacity=2500 scale=180",
            "REPORT", "EXIT"], "Basic define, query, update and report"),
        ("02_smoke_workflow", "smoke", [
            "",
            define("seed", "grid", 50, 0, 5000, "normal", 2),
            update("seed", scale=75, opacity=4000, blend="multiply"),
            define("echo", "wave", 300, 45, 10000, "screen", 8),
            "REMOVE id=seed", "ROLLBACK steps=2", "FILTER sort=score order=desc",
            "QUIT"], "Small end-to-end workflow with snapshot recovery"),
        ("03_func_define_update", "functional", [
            define("low", "dot", 10, -180, 0, "multiply", 1),
            define("high", "grid", 1000, 180, 10000, "screen", 64),
            update("low", motif="grid", scale=1000, rotation=180, opacity=10000, blend="screen", tiles=64),
            update("high", opacity=1, rotation=-90),
            "FILTER sort=score order=desc limit=10", "REPORT"],
            "Every editable attribute and both score extremes"),
        ("04_func_filter_predicates", "functional", [
            define("mist", "stripe", 60, -20, 2500, "multiply", 3),
            define("dune", "stripe", 180, 40, 7000, "multiply", 5),
            define("reed", "grid", 90, 10, 9000, "normal", 2),
            define("foam", "wave", 420, 75, 3000, "screen", 7),
            define("glint", "dot", 35, -5, 1200, "normal", 1),
            "FILTER motif=stripe blend=multiply min_scale=50 max_scale=200 min_opacity=2000 max_opacity=8000",
            "FILTER min_scale=90 max_scale=420 min_score=800 max_score=4000 sort=score order=desc limit=4"],
            "Combined equality, range and score predicates"),
        ("05_func_sort_ties", "functional", [
            define("cora", "dot", 100, 0, 5000, "normal", 4),
            define("alba", "dot", 100, 0, 5000, "normal", 4),
            define("bryn", "dot", 100, 0, 5000, "normal", 4),
            "FILTER sort=score order=desc limit=3",
            "FILTER sort=scale order=asc limit=3",
            "FILTER sort=id order=desc limit=3", "LEADERBOARD k=3"],
            "Identity tie-breaks for descending primary keys"),
        ("06_func_rollback_chain", "functional", [
            define("a", "wave", 80, 30, 6000, "normal", 2),
            update("a", opacity=2000), "REMOVE id=a", define("b", "grid", 55, -15, 900, "multiply", 3),
            "ROLLBACK steps=2", "FILTER sort=id order=asc",
            "ROLLBACK steps=1", "FILTER", "REPORT",
            "ROLLBACK steps=1", "FILTER", "ROLLBACK steps=1"],
            "Nested rollback chain and exhaustion error"),
        ("07_func_remove_redefine", "functional", [
            define("again", "dot", 40, 5, 3000, "normal", 2),
            update("again", opacity=100),
            "REMOVE id=again", "FILTER",
            define("again", "stripe", 500, -120, 999, "screen", 9),
            "FILTER sort=score order=desc",
            "ROLLBACK steps=1", "FILTER", "ROLLBACK steps=1", "FILTER"],
            "Remove, re-create and dual-snapshot recovery"),
        ("08_func_leaderboard_ties", "functional", [
            define("one", "dot", 100, 0, 5000, "normal", 5),
            define("two", "dot", 100, 0, 9000, "normal", 5),
            define("three", "dot", 100, 0, 5000, "normal", 5),
            define("four", "wave", 900, -180, 0, "multiply", 64),
            "LEADERBOARD k=2", "LEADERBOARD k=5", "FILTER sort=score order=desc limit=2"],
            "Score, opacity and identity leaderboard tie-breaks"),
        ("09_func_metrics_mixed", "functional", [
            define("m10", "dot", 10, 0, 0, "normal", 1),
            define("m40", "dot", 40, 0, 1000, "normal", 2),
            define("m70", "stripe", 70, 0, 4000, "normal", 3),
            define("m100", "wave", 100, 0, 10000, "normal", 4),
            "REPORT", "REMOVE id=m10",
            define("m1000", "grid", 1000, 180, 2500, "screen", 64),
            "REPORT"], "Even and odd median, p90 and motif rollups"),
        ("10_func_cross_state", "functional", [
            define("x", "grid", 25, -170, 200, "multiply", 2),
            define("y", "wave", 620, 95, 7800, "screen", 12),
            define("z", "stripe", 140, 0, 4400, "normal", 6),
            update("x", scale=500, rotation=170, opacity=9999),
            "REMOVE id=y", "ROLLBACK steps=2",
            "FILTER sort=rotation order=desc",
            update("z", motif="dot", blend="multiply", tiles=1),
            "REPORT", "LEADERBOARD k=3"],
            "Cross-command state, revision and filter behavior"),
        ("11_edge_empty", "boundary", [
            "", "   ", "FILTER order=desc", "FILTER sort=score order=desc",
            "LEADERBOARD k=3", "REPORT", "ROLLBACK steps=1", ""],
            "Empty registry queries and empty rollback"),
        ("12_edge_thresholds", "boundary", [
            define("floor", "dot", 10, -180, 0, "normal", 1),
            define("ceil", "grid", 1000, 180, 10000, "screen", 64),
            define("edge", "stripe", 250, 0, 999, "multiply", 4),
            "FILTER min_scale=10 max_scale=10 min_opacity=0 max_opacity=999",
            "FILTER min_scale=1000 min_opacity=10000 max_score=100000",
            "FILTER min_score=425 max_score=425",
            "REPORT", "ROLLBACK steps=1", "FILTER"],
            "Inclusive lower/upper bounds and exact score sweep"),
        ("13_edge_zero_neg_extremes", "boundary", [
            define("neg", "wave", 10, -180, 0, "multiply", 1),
            define("maxed", "grid", 1000, 180, 10000, "screen", 64),
            define("zeroish", "dot", 10, 0, 0, "normal", 1),
            "FILTER min_scale=0 max_scale=1000 min_opacity=0 max_opacity=0 sort=rotation order=desc",
            "UPDATE id=neg rotation=180 scale=10",
            "FILTER sort=rotation order=asc limit=2",
            "REPORT", "REMOVE id=maxed", "ROLLBACK steps=2", "REPORT"],
            "Signed zero and extreme integer domain values"),
        ("14_edge_single_and_ties", "boundary", [
            define("only", "dot", 200, 45, 7000, "normal", 3),
            update("only", scale=200, rotation=45, opacity=7000, blend="normal", tiles=3),
            "FILTER", "LEADERBOARD k=1", "REPORT",
            "FILTER min_score=1200 max_score=1200 sort=score order=desc"],
            "Single entity, idempotent update and one-row ties"),
        ("15_cf_early_exits", "control_flow", [
            define("gate", "stripe", 33, 7, 1001, "normal", 2),
            "NOPE x=1", "FILTER motif=stripe", "EXIT trailing=1",
            define("must_not_appear", "dot", 12, 0, 5, "normal", 1),
            "REPORT"],
            "Error guard followed by early EXIT and ignored tail"),
        ("16_cf_loop_continue_break", "control_flow", [
            define("a", "dot", 20, 0, 100, "normal", 1),
            "FILTER limit=0", "UPDATE id=missing opacity=50",
            "FILTER sort=score order=desc limit=1",
            "ROLLBACK steps=9", "UPDATE id=a opacity=10000",
            "FILTER sort=opacity order=asc limit=1", "LEADERBOARD k=1",
            "FILTER min_scale=20 max_scale=20 limit=1", "REPORT"],
            "Recoverable branch errors alternated with filtered loops"),
        ("17_err_syntax_args", "error_handling", [
            "DEFINE", "DEFINE id=a motif=dot", "DEFINE id=a id=b motif=grid scale=10 rotation=0 opacity=0 blend=normal tiles=1",
            "NOPE", "FILTER motif", "FILTER bad=1", "UPDATE id=a", "REPORT x=1",
            "EXIT x=1", define("ok", "wave", 90, 0, 2000, "screen", 2),
            "FILTER sort=id order=asc", "REPORT"],
            "Syntax and argument failures followed by recovery"),
        ("18_err_domain_recovery", "error_handling", [
            "DEFINE id=Bad motif=dot scale=10 rotation=0 opacity=0 blend=normal tiles=1",
            "DEFINE id=ok motif=dot scale=10 rotation=0 opacity=0 blend=normal tiles=1",
            "DEFINE id=ok motif=dot scale=10 rotation=0 opacity=0 blend=normal tiles=1",
            "UPDATE id=absent opacity=5", "REMOVE id=absent",
            "DEFINE id=badmotif motif=spiral scale=10 rotation=0 opacity=0 blend=normal tiles=1",
            "DEFINE id=lo motif=dot scale=9 rotation=0 opacity=0 blend=normal tiles=1",
            "DEFINE id=hi motif=dot scale=1001 rotation=0 opacity=0 blend=normal tiles=1",
            "DEFINE id=rot motif=dot scale=10 rotation=181 opacity=0 blend=normal tiles=1",
            "DEFINE id=opa motif=dot scale=10 rotation=0 opacity=-1 blend=normal tiles=1",
            "DEFINE id=tile motif=dot scale=10 rotation=0 opacity=0 blend=normal tiles=65",
            "ROLLBACK steps=0", "ROLLBACK steps=4", "FILTER min_scale=99 max_scale=10",
            "FILTER sort=nope", "FILTER limit=0", "UPDATE id=ok opacity=5000 rotation=-45",
            "FILTER", "REPORT"],
            "Domain invariant errors with a working recovery tail"),
        ("19_stress_scale", "stress", [], "Six hundred deterministic mixed operations"),
        ("20_stress_adversarial_churn", "stress", [], "Interleaved mutation and rollback churn"),
    ]


def stress_scale(rng):
    """Build a fixed 600-command high-volume scenario."""
    lines = []
    for index in range(200):
        lines.append(define(f"s{index:03d}", rng.choice(MOTIFS), rng.randint(10, 1000),
                            rng.randint(-180, 180), rng.randint(0, 10000),
                            rng.choice(BLENDS), rng.randint(1, 64)))
    for round_index in range(400):
        pid = f"s{rng.randrange(200):03d}"
        action = round_index % 10
        if action in (0, 1, 2, 3):
            lines.append(update(pid, scale=rng.randint(10, 1000), opacity=rng.randint(0, 10000),
                                rotation=rng.randint(-180, 180)))
        elif action == 4:
            lines.append(f"REMOVE id={pid}")
        elif action == 5:
            lines.append(f"ROLLBACK steps={rng.randint(1, 3)}")
        elif action == 6:
            lines.append("FILTER sort=score order=desc limit=8")
        elif action == 7:
            lines.append("LEADERBOARD k=8")
        elif action == 8:
            lines.append(f"FILTER motif={rng.choice(MOTIFS)} min_scale={rng.randint(10, 500)} limit=6")
        else:
            lines.append("REPORT")
    return lines


def stress_churn(rng):
    """Build interleaved create/update/remove/rollback/query cycles."""
    lines = []
    for cycle in range(9):
        for slot in range(7):
            pid = f"c{cycle:02d}{slot:02d}"
            lines.append(define(pid, rng.choice(MOTIFS), rng.randint(20, 800),
                                rng.randint(-120, 120), rng.randint(0, 9000),
                                rng.choice(BLENDS), rng.randint(1, 30)))
        lines.append(f"FILTER motif={rng.choice(MOTIFS)} sort=score order=desc limit=5")
        for slot in range(7):
            pid = f"c{cycle:02d}{slot:02d}"
            lines.append(update(pid, opacity=rng.randint(0, 10000), tiles=rng.randint(1, 64)))
        lines.append("REMOVE id=c%02d05" % cycle)
        lines.append("ROLLBACK steps=1")
        lines.append("LEADERBOARD k=5")
        lines.append("FILTER sort=id order=desc limit=4")
        lines.append("ROLLBACK steps=2")
        lines.append("REPORT")
    return lines


def main():
    """Generate all inputs, blank oracle slots and the manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    rng = random.Random(7777)
    manifest = []
    curated = curated_cases()
    for case_id, tag, lines, description in curated:
        if case_id == "19_stress_scale":
            lines = stress_scale(rng)
        elif case_id == "20_stress_adversarial_churn":
            lines = stress_churn(rng)
        write_case(case_id, tag, lines, description, manifest)
    document = {"schema_version": "2.0", "task_id": "p266_graphic_pattern_maker",
                "default_timeout_ms": 2000, "float_tol": None, "cases": manifest}
    (ROOT / "manifest.json").write_text(json.dumps(document, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
