"""Generate deterministic Model-B thumbnail CLI test inputs and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def add(case_id, tag, lines, description, timeout=2000):
    """Write one input case and return its manifest record."""
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


def stress_scale():
    """Build a 600-command deterministic scale workload."""
    lines = []
    ids = [f"S{i:02d}" for i in range(24)]
    for i, ident in enumerate(ids):
        width = [640, 960, 1280, 1920, 4096][i % 5]
        height = [360, 540, 720, 1080, 4096][i % 5]
        title = f"Scale{i}"
        style = ["CLEAN", "BOLD", "VIVID"][i % 3]
        filter_name = ["NONE", "WARM", "COOL", "MONO"][i % 4]
        lines.append(f"CREATE {ident} {width} {height} {title} style={style} filter={filter_name}")
    for tick in range(576):
        ident = f"P{tick % 42:02d}"
        action = RNG.randrange(10)
        if action == 0:
            width = RNG.choice((64, 320, 640, 1280, 1920, 4096))
            height = RNG.choice((64, 240, 360, 720, 1080, 4096))
            lines.append(f"CREATE {ident} {width} {height} Tag{tick} style=BOLD filter=WARM")
        elif action == 1:
            lines.append(f"UPDATE {ident} width={RNG.choice((640, 1280, 1920))} title=U{tick}")
        elif action == 2:
            lines.append(f"UPDATE {ident} style={RNG.choice(('CLEAN', 'BOLD', 'VIVID'))}")
        elif action == 3:
            lines.append(f"RENDER {ident}")
        elif action == 4:
            lines.append(f"FILTER min_width={RNG.choice((64, 640, 1280))} state=READY")
        elif action == 5:
            lines.append(f"LEADERBOARD {RNG.choice((1, 3, 10, 50))} sort=score")
        elif action == 6:
            lines.append(f"LEADERBOARD {RNG.choice((1, 5, 20))} sort=area")
        elif action == 7:
            lines.append("REPORT")
        elif action == 8:
            lines.append(f"ROLLBACK {RNG.choice((1, 1, 2, 3))}")
        else:
            lines.append(f"REMOVE {ident}")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Build interleaved create/update/remove/render/rollback cycles."""
    lines = []
    base = [f"C{i}" for i in range(12)]
    for i, ident in enumerate(base):
        lines.append(f"CREATE {ident} {320 + i * 64} {180 + i * 36} Churn{i} filter=COOL")
    for cycle in range(18):
        ident = base[cycle % len(base)]
        lines.append(f"RENDER {ident}")
        lines.append(f"UPDATE {ident} width={RNG.choice((64, 512, 2048))} title=Cycle{cycle}")
        if cycle % 3 == 0:
            lines.append("ROLLBACK 2")
        elif cycle % 3 == 1:
            lines.append("LEADERBOARD 4 sort=area")
            lines.append("ROLLBACK 3")
        else:
            lines.append(f"REMOVE {ident}")
            lines.append("ROLLBACK 1")
        lines.append(f"FILTER style={['CLEAN', 'BOLD', 'VIVID'][cycle % 3]}")
        lines.append("REPORT")
        if cycle % 5 == 4:
            lines.extend(["", "CREATE ? 64 64 Bad"])
    lines.append("ROLLBACK 2")
    lines.append("EXIT")
    return lines


records = []
records.append(add("01_smoke_basic", "smoke", [
    "CREATE HERO 1280 720 Launch style=BOLD filter=WARM",
    "RENDER HERO",
    "REPORT HERO",
    "FILTER state=READY",
    "LEADERBOARD 5",
    "EXIT",
], "Smoke: create, render, inspect and rank one project."))
records.append(add("02_smoke_workflow", "smoke", [
    "CREATE RED 1920 1080 Sunset style=VIVID filter=WARM",
    "CREATE BLUE 1280 720 Ocean filter=COOL",
    "UPDATE BLUE title=Waves style=BOLD",
    "RENDER RED",
    "FILTER style=BOLD",
    "REPORT",
    "ROLLBACK 2",
    "REPORT",
    "EXIT",
], "Smoke: two-project lifecycle with a two-step rollback."))
records.append(add("03_func_crud_render", "functional", [
    "CREATE ALPHA 1920 1080 Opening",
    "FILTER",
    "RENDER ALPHA",
    "REPORT ALPHA",
    "UPDATE ALPHA width=1280 title=Hero style=VIVID filter=COOL",
    "RENDER ALPHA",
    "REPORT ALPHA",
    "REMOVE ALPHA",
    "REPORT",
    "EXIT",
], "Functional: create/list/render/update/remove across all CRUD verbs."))
records.append(add("04_func_filter_ranges", "functional", [
    "CREATE SMALL 640 360 Tiny",
    "CREATE MID 1280 720 Medium style=BOLD",
    "CREATE BIG 1920 1080 Large style=VIVID filter=MONO",
    "RENDER SMALL",
    "RENDER MID",
    "FILTER min_width=640 max_width=1280",
    "FILTER style=VIVID",
    "FILTER filter=NONE min_height=300",
    "FILTER min_score=1 max_score=9000",
    "EXIT",
], "Functional: inclusive range, style and filter predicates."))
records.append(add("05_func_leader_score_ties", "functional", [
    "CREATE ZED 1280 720 TieA style=BOLD",
    "CREATE ACE 1280 720 TieB style=BOLD",
    "CREATE BOB 1280 720 TieC style=BOLD",
    "RENDER ZED",
    "RENDER ACE",
    "RENDER BOB",
    "CREATE HIGH 1920 1080 Leader style=VIVID filter=COOL",
    "RENDER HIGH",
    "LEADERBOARD 4",
    "LEADERBOARD 2 sort=score",
    "EXIT",
], "Functional: score leaderboard with explicit ID tie-breaking."))
records.append(add("06_func_leader_area", "functional", [
    "CREATE A1 640 360 One",
    "CREATE A2 1280 720 Two",
    "CREATE A3 1920 1080 Three",
    "CREATE A4 1280 720 Four",
    "RENDER A1",
    "RENDER A2",
    "RENDER A3",
    "LEADERBOARD 3 sort=area",
    "LEADERBOARD 9 sort=area",
    "REPORT",
    "EXIT",
], "Functional: area ranking excludes drafts and honors ID ties."))
records.append(add("07_func_rollback_chain", "functional", [
    "CREATE R1 1280 720 First",
    "CREATE R2 1920 1080 Second style=BOLD",
    "UPDATE R1 title=Changed filter=WARM",
    "RENDER R2",
    "REMOVE R1",
    "REPORT",
    "ROLLBACK 2",
    "REPORT",
    "ROLLBACK 3",
    "FILTER",
    "ROLLBACK 1",
    "EXIT",
], "Functional: chained rollbacks across update, render and remove."))
records.append(add("08_func_metadata", "functional", [
    "CREATE META 960 540 Base style=CLEAN filter=MONO",
    "UPDATE META style=VIVID filter=WARM title=Promo",
    "RENDER META",
    "REPORT META",
    "UPDATE META height=1080",
    "REPORT META",
    "RENDER META",
    "REPORT META",
    "EXIT",
], "Functional: metadata updates reset state and revision."))
records.append(add("09_func_multi_filter", "functional", [
    "CREATE F1 800 450 DraftOne",
    "CREATE F2 1024 576 ReadyOne style=BOLD",
    "CREATE F3 1600 900 ReadyTwo filter=COOL",
    "RENDER F2",
    "RENDER F3",
    "FILTER state=READY style=BOLD",
    "FILTER state=READY filter=COOL",
    "FILTER state=DRAFT",
    "FILTER min_height=500 max_height=600",
    "EXIT",
], "Functional: state combined with style/filter and dimensions."))
records.append(add("10_func_cross_state", "functional", [
    "CREATE X1 1280 720 Original style=BOLD",
    "RENDER X1",
    "RENDER X1",
    "REPORT X1",
    "UPDATE X1 style=CLEAN",
    "FILTER state=DRAFT",
    "REPORT X1",
    "LEADERBOARD 1",
    "REPORT",
    "EXIT",
], "Functional: repeat renders, draft reset and post-update queries."))
records.append(add("11_edge_empty", "boundary", [
    "",
    "   ",
    "REPORT",
    "FILTER",
    "LEADERBOARD 1",
    "ROLLBACK 1",
    "EXIT",
], "Boundary: all queries against an empty registry."))
records.append(add("12_edge_thresholds", "boundary", [
    "CREATE MIN 64 64 Lower",
    "CREATE MAX 4096 4096 Upper",
    "CREATE BAD1 63 64 Under",
    "CREATE BAD2 4096 4097 Over",
    "RENDER MIN",
    "RENDER MAX",
    "FILTER min_width=64 max_width=64",
    "FILTER min_width=4096 max_width=4096",
    "LEADERBOARD 1",
    "LEADERBOARD 50",
    "LEADERBOARD 51",
    "ROLLBACK 0",
    "REPORT",
    "EXIT",
], "Boundary: dimension and ranking limits with exact inclusive sweeps."))
records.append(add("13_edge_zero_neg_extremes", "boundary", [
    "CREATE ZERO 0 0 Zero",
    "CREATE NEG -64 128 Negative",
    "CREATE HUGE 999999 64 Huge",
    "CREATE OK 640 360 Valid",
    "FILTER min_width=-5",
    "FILTER min_score=-1",
    "LEADERBOARD -1",
    "ROLLBACK -2",
    "UPDATE OK width=-1",
    "UPDATE OK title=",
    "REPORT OK",
    "EXIT",
], "Boundary: zero, negative, oversized and empty values."))
records.append(add("14_edge_single_and_ties", "boundary", [
    "CREATE T1 800 600 Same style=BOLD filter=WARM",
    "CREATE T2 800 600 Same style=BOLD filter=WARM",
    "CREATE T3 800 600 Same style=BOLD filter=WARM",
    "CREATE T4 1600 600 Wide style=CLEAN filter=NONE",
    "RENDER T1",
    "RENDER T2",
    "RENDER T3",
    "RENDER T4",
    "LEADERBOARD 2",
    "LEADERBOARD 3 sort=area",
    "REPORT T1",
    "REPORT",
    "EXIT",
], "Boundary: equal scores/areas and even-count aggregate median."))
records.append(add("15_cf_early_exits", "control_flow", [
    "CREATE EARLY 1280 720 Stop",
    "RENDER EARLY",
    "",
    "QUIT",
    "CREATE NEVER 640 360 Ignored",
    "EXIT",
], "Control flow: QUIT short-circuits the remaining loop body."))
records.append(add("16_cf_loop_continue_break", "control_flow", [
    "BOGUS one two",
    "CREATE 640 360 MissingId",
    "CREATE OKAY 640 360 Good style=NONE",
    "UPDATE OKAY",
    "UPDATE OKAY width=abc",
    "FILTER style=UNKNOWN",
    "LEADERBOARD k",
    "REPORT MISSING",
    "CREATE SECOND 1280 720 Recovery filter=COOL",
    "RENDER SECOND",
    "REPORT",
], "Control flow: guarded invalid lines continue, valid work resumes, EOF breaks."))
records.append(add("17_err_syntax_args", "error_handling", [
    "NOPE",
    "CREATE",
    "CREATE A 640",
    "CREATE A 640 360",
    "CREATE A 640 360 T extra=1",
    "CREATE A 640 360 T style=NOPE",
    "UPDATE A style=BOLD style=VIVID",
    "CREATE B 640 360 Ok style=BOLD",
    "REPORT B",
    "EXIT",
], "Error handling: unknown commands, arity and key-value syntax failures recover."))
records.append(add("18_err_domain_recovery", "error_handling", [
    "CREATE D 640 360 First",
    "CREATE D 1280 720 Duplicate",
    "UPDATE MISSING title=X",
    "RENDER MISSING",
    "REMOVE MISSING",
    "ROLLBACK 99",
    "RENDER D",
    "UPDATE D filter=WARM",
    "FILTER state=READY",
    "REMOVE D",
    "FILTER",
    "REPORT",
    "ROLLBACK 2",
    "REPORT",
    "EXIT",
], "Error handling: domain errors leave state intact and rollback recovers."))
records.append(add("19_stress_scale", "stress", stress_scale(),
                   "Stress: 600 deterministic mixed commands over a 24-project seed set.", 4000))
records.append(add("20_stress_adversarial_churn", "stress", stress_churn(),
                   "Stress: adversarial create/update/remove/rollback churn cycles.", 4000))

manifest = {
    "schema_version": "2.0",
    "task_id": "p407_thumbnail_maker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(records)} cases")
