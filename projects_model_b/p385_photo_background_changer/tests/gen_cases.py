"""Deterministically generate the 20-case semantic preservation suite."""
import json
import random
from pathlib import Path

SEED = 7777
ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)


def register(photo_id, width, height, subject, style):
    return (f"REGISTER id={photo_id} width={width} height={height} "
            f"subject_px={subject} bg_style={style}")


def mask(photo_id, x, y, w, h, op="add"):
    return f"MASK id={photo_id} x={x} y={y} w={w} h={h} op={op}"


def write_case(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def base_cases():
    entries = []
    entries.append(write_case(
        "01_smoke_basic", "smoke",
        [register("p1", 640, 480, 120000, "blur"),
         mask("p1", 80, 60, 500, 300), "REPORT id=p1", "EXIT"],
        "Register, select, and inspect one photo."))
    entries.append(write_case(
        "02_smoke_workflow", "smoke",
        [register("p1", 320, 240, 30000, "color"),
         mask("p1", 20, 20, 280, 180, "cut"),
         "REPLACE id=p1 bg_style=gradient",
         "REFINE id=p1 radius=4 tolerance=30",
         "FILTER state=edited sort=score order=desc",
         "ROLLBACK id=p1 steps=1", "REPORT id=p1", "QUIT"],
        "End-to-end edit, query, and one-step replay."))

    entries.append(write_case(
        "03_func_register_mask", "functional",
        [register("a", 800, 600, 180000, "color"),
         mask("a", 100, 120, 600, 400), "REPORT id=a",
         mask("a", 600, 400, 800, 800, "cut"),
         "REPORT id=a", "FILTER sort=mask_px order=desc"],
        "Clipped mask add/cut and score recovery."))
    entries.append(write_case(
        "04_func_replace_refine", "functional",
        [register("a", 300, 200, 30000, "gradient"),
         "REPLACE id=a bg_style=color",
         "REFINE id=a radius=0 tolerance=100",
         "REFINE id=a radius=20 tolerance=0",
         "REPORT id=a", "FILTER bg_style=color"],
        "Replacement and both refinement extremes."))
    entries.append(write_case(
        "05_func_filter_sort", "functional",
        [register("c", 400, 300, 90000, "blur"),
         register("a", 400, 300, 60000, "color"),
         register("b", 400, 300, 120000, "gradient"),
         mask("a", 10, 10, 100, 100),
         mask("b", 20, 20, 50, 50, "cut"),
         "FILTER sort=score order=desc limit=3",
         "FILTER sort=mask_px order=asc limit=2"],
        "Multi-row descending and ascending ranking."))
    entries.append(write_case(
        "06_func_filter_limit", "functional",
        [register("p5", 100, 100, 4000, "color"),
         register("p1", 100, 100, 4000, "color"),
         register("p3", 100, 100, 4000, "color"),
         register("p2", 100, 100, 4000, "color"),
         register("p4", 100, 100, 4000, "color"),
         "FILTER sort=score order=asc limit=2",
         "FILTER sort=id order=desc limit=3",
         "FILTER limit=0"],
        "Limit caps and ascending id tie-breaking."))
    entries.append(write_case(
        "07_func_report_summary", "functional",
        [register("r1", 200, 100, 8000, "color"),
         register("r2", 200, 100, 10000, "blur"),
         register("r3", 200, 100, 12000, "gradient"),
         "REPORT", "FILTER state=ready", "REPORT id=r2"],
        "Aggregate stats with three styles and detail."))
    entries.append(write_case(
        "08_func_rollback_chain", "functional",
        [register("q", 120, 80, 3000, "blur"),
         mask("q", 0, 0, 60, 40),
         "REFINE id=q radius=2 tolerance=10",
         "REPLACE id=q bg_style=color",
         "ROLLBACK id=q steps=2", "REPORT id=q",
         "ROLLBACK id=q steps=1", "REPORT id=q",
         "ROLLBACK id=q steps=1"],
        "Replay two versions, then one, then exhausted history."))
    entries.append(write_case(
        "09_func_cross_state", "functional",
        [register("s1", 100, 100, 5000, "color"),
         register("s2", 100, 100, 4000, "blur"),
         mask("s1", 0, 0, 100, 100),
         "REPLACE id=s1 bg_style=gradient",
         "FILTER state=edited", "FILTER state=ready",
         "ROLLBACK id=s1 steps=2", "FILTER state=ready sort=score",
         "REPORT"],
        "Cross-command state transitions and summary."))
    entries.append(write_case(
        "10_func_ties_sort", "functional",
        [register("z", 50, 50, 1000, "blur"),
         register("m", 50, 50, 1000, "blur"),
         register("a", 50, 50, 1000, "blur"),
         mask("z", 0, 0, 10, 10), mask("m", 0, 0, 10, 10),
         "FILTER sort=mask_px order=desc limit=3",
         "FILTER sort=id order=desc limit=3",
         "FILTER sort=score order=asc limit=3"],
        "Equal keys always fall back to ascending id."))

    entries.append(write_case(
        "11_edge_empty", "boundary",
        ["", "   ", "\t", "EXIT"], "Blank input lines produce no output."))
    entries.append(write_case(
        "12_edge_thresholds", "boundary",
        [register("e1", 100, 100, 100, "color"),
         "FILTER min_score=6000 max_score=6000",
         "REFINE id=e1 radius=20 tolerance=0",
         "FILTER min_score=7000 max_score=7000",
         "FILTER min_score=7001 max_score=6999",
         "MASK id=e1 x=0 y=0 w=100 h=99 op=add",
         "FILTER min_score=0 max_score=10000 limit=1"],
        "Exact inclusive score bounds and off-by-one filters."))
    entries.append(write_case(
        "13_edge_zero_neg_extremes", "boundary",
        [register("zero", 10, 10, 0, "color"),
         "REPLACE id=zero bg_style=blur",
         mask("zero", 0, 0, 10, 10),
         "REPORT id=zero",
         mask("zero", -1, 0, 1, 1),
         register("full", 10, 10, 100, "gradient"),
         "REPLACE id=full bg_style=color",
         "REFINE id=full radius=0 tolerance=100"],
        "Zero subject, empty mask, negatives, and full coverage."))
    entries.append(write_case(
        "14_edge_single_and_ties", "boundary",
        [register("only", 1, 1, 1, "blur"),
         "REPORT id=only", "FILTER -limit=1",
         "FILTER sort=id order=asc limit=1",
         "MASK id=only x=0 y=0 w=1 h=1 op=cut",
         "ROLLBACK id=only steps=1", "REPORT"],
        "One-pixel image, single row, and invalid negative limit."))

    entries.append(write_case(
        "15_cf_early_exits", "control_flow",
        [register("stop1", 64, 48, 1000, "color"),
         "FILTER sort=id", "QUIT",
         "BOGUS should_not_run", register("stop2", 8, 8, 1, "blur")],
        "QUIT terminates immediately and ignores later commands."))
    entries.append(write_case(
        "16_cf_loop_continue_break", "control_flow",
        ["", "   BAD   ", register("w1", 40, 30, 400, "blur"),
         "FILTER min_score=99999", "", "NOOP x=1", "REPORT id=missing",
         "REPORT", "    ", "EXIT args=bad", register("w2", 2, 2, 1, "color")],
        "Alternating invalid and valid lines continue the loop."))

    entries.append(write_case(
        "17_err_syntax_args", "error_handling",
        ["bogus", "REGISTER", "REGISTER id", "REGISTER id=p width=one height=2 "
         "subject_px=1 bg_style=color",
         register("p", 10, 10, 5, "color"),
         "REGISTER id=p width=10 height=10 subject_px=5 bg_style=color",
         "MASK id=p x=1 y=1 w=2 h=2 op=multiply",
         "FILTER sort=unknown", "FILTER state=ready min_score=5 max_score=1",
         "REPORT id=p extra=1", "EXIT"],
        "Syntax, duplicate, enum, extra-key, and range failures."))
    entries.append(write_case(
        "18_err_domain_recovery", "error_handling",
        [register("ok", 50, 40, 600, "blur"),
         register("ok", 50, 40, 600, "blur"),
         "MASK id=none x=0 y=0 w=1 h=1 op=add",
         "MASK id=ok x=50 y=0 w=1 h=1 op=add",
         "REFINE id=ok radius=21 tolerance=0",
         "REPORT id=none",
         mask("ok", 0, 0, 25, 20),
         "REPLACE id=ok bg_style=color",
         "ROLLBACK id=ok steps=99", "REPORT id=ok", "FILTER"],
        "Domain failures followed by valid recovery commands."))

    entries.append(write_case(
        "19_stress_scale", "stress", stress_scale(),
        "Deterministic 700-command mixed scale run."))
    entries.append(write_case(
        "20_stress_adversarial_churn", "stress", stress_churn(),
        "Interleaved create, update, replay, and query churn."))
    return entries


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    ids = []
    styles = ("color", "blur", "gradient")
    for index in range(70):
        pid = f"bulk{index:03d}"
        ids.append(pid)
        width = 40 + rng.randrange(461)
        height = 30 + rng.randrange(371)
        subject = rng.randrange(width * height + 1)
        lines.append(register(pid, width, height, subject,
                              styles[index % 3]))
    for _ in range(430):
        pid = rng.choice(ids)
        choice = rng.randrange(5)
        if choice == 0:
            lines.append(mask(pid, 0, 0, 1, 1, "add"))
        elif choice == 1:
            lines.append(mask(pid, rng.randrange(40), rng.randrange(30),
                              rng.randrange(1, 200), rng.randrange(1, 200),
                              "cut"))
        elif choice == 2:
            lines.append(f"REPLACE id={pid} bg_style={rng.choice(styles)}")
        elif choice == 3:
            lines.append(f"REFINE id={pid} radius={rng.randrange(21)} "
                         f"tolerance={rng.randrange(101)}")
        else:
            lines.append(f"ROLLBACK id={pid} steps={rng.randrange(1, 4)}")
    for index in range(100):
        if index % 4 == 0:
            lines.append("REPORT")
        elif index % 4 == 1:
            lines.append(f"REPORT id={rng.choice(ids)}")
        elif index % 4 == 2:
            lines.append("FILTER sort=score order=desc limit=5")
        else:
            lines.append("FILTER state=edited min_score=5000 limit=6")
    for _ in range(95):
        lines.append(rng.choice(("FILTER limit=0", "REPORT",
                                 "FILTER sort=id order=desc limit=2",
                                 "BOGUS x=1", "FILTER min_score=99999")))
    lines.append("EXIT")
    return lines


def stress_churn():
    rng = random.Random(SEED + 1)
    styles = ("color", "blur", "gradient")
    lines = []
    ids = [f"churn{i:02d}" for i in range(40)]
    for index, pid in enumerate(ids):
        lines.append(register(pid, 90, 70, 2000 + index * 37,
                              styles[index % 3]))
    counter = 0
    while len(lines) < 660:
        counter += 1
        pid = rng.choice(ids)
        action = rng.randrange(7)
        if action == 0 and len(ids) < 120:
            new_id = f"new{counter:03d}"
            ids.append(new_id)
            lines.append(register(new_id, 32 + counter % 60,
                                  24 + counter % 40, 500, styles[counter % 3]))
        elif action == 1:
            lines.append(mask(pid, 0, 0, 30, 20, "add"))
        elif action == 2:
            lines.append(mask(pid, 0, 0, 10, 10, "cut"))
        elif action == 3:
            lines.append(f"REPLACE id={pid} bg_style={rng.choice(styles)}")
        elif action == 4:
            lines.append(f"REFINE id={pid} radius={counter % 21} "
                         f"tolerance={(counter * 7) % 101}")
        elif action == 5:
            lines.append(f"ROLLBACK id={pid} steps={1 + counter % 3}")
        else:
            query = counter % 5
            if query == 0:
                lines.append("FILTER state=edited sort=id limit=7")
            elif query == 1:
                lines.append("REPORT")
            elif query == 2:
                lines.append(f"REPORT id={pid}")
            elif query == 3:
                lines.append("FILTER sort=mask_px order=desc limit=4")
            else:
                lines.append("FILTER bg_style=color min_score=6000 limit=5")
    lines.append("EXIT")
    return lines


def main():
    cases = base_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p385_photo_background_changer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
