"""Deterministic case generator for the Model-B palette CLI."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def joined(lines):
    """Normalize a command list into a newline-terminated input fixture."""
    return "\n".join(lines) + "\n"


def build_manifest(entries):
    """Write the required manifest after all input files exist."""
    cases = []
    for ident, tag, description in entries:
        cases.append({
            "id": ident,
            "tag": tag,
            "in_file": f"cases/{ident}.in",
            "out_file": f"cases/{ident}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    document = {
        "schema_version": "2.0",
        "task_id": "p290_colorpalette_customizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(document, indent=2) + "\n", encoding="utf-8")


def add(entries, ident, tag, description, lines):
    """Materialize one case and remember its manifest metadata."""
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / f"{ident}.in").write_text(joined(lines), encoding="utf-8")
    entries.append((ident, tag, description))


def stress_lines(count):
    """Generate a deterministic high-volume register/filter/rank workload."""
    lines = []
    live = []
    serial = 0
    while len(lines) < count:
        choice = RNG.randrange(10)
        if not live or choice < 4:
            ident = f"c{serial:04d}"
            serial += 1
            hue = RNG.randrange(360)
            sat = RNG.randrange(101)
            light = RNG.randrange(101)
            contrast = RNG.randrange(101)
            lines.append(
                f"REGISTER id={ident} hue={hue} sat={sat} light={light} contrast={contrast}"
            )
            live.append(ident)
        elif choice < 6:
            target = RNG.choice(live)
            lines.append(
                f"ADJUST id={target} hue_delta={RNG.randrange(-40, 41)} "
                f"sat_delta={RNG.randrange(-20, 21)} light_delta={RNG.randrange(-20, 21)} "
                f"contrast_delta={RNG.randrange(-10, 11)}"
            )
        elif choice < 7:
            target = RNG.choice(live)
            lines.append(f"REMOVE id={target}")
            live.remove(target)
        elif choice < 8:
            lo = RNG.randrange(101)
            lines.append(f"FILTER min_sat={lo} max_sat={min(100, lo + RNG.randrange(11))}")
        elif choice < 9:
            lines.append(
                f"LEADERBOARD metric={RNG.choice(['vibrancy', 'sat', 'light', 'hue', 'contrast'])} "
                f"limit={RNG.randrange(1, 9)}"
            )
        else:
            lines.append("REPORT")
    lines.append("EXIT")
    return lines


def churn_lines(cycles):
    """Interleave creates, updates, removals, rollbacks, and queries."""
    lines = []
    serial = 0
    for cycle in range(cycles):
        for _ in range(2):
            ident = f"k{serial:04d}"
            serial += 1
            lines.append(
                f"REGISTER id={ident} hue={(serial * 37) % 360} sat={(serial * 11) % 101} "
                f"light={(serial * 17) % 101} contrast={(serial * 7) % 101}"
            )
        target = f"k{max(0, serial - 3):04d}"
        lines.append(
            f"ADJUST id={target} hue_delta={(cycle % 31) - 15} sat_delta={(cycle % 17) - 8} "
            f"light_delta={(cycle % 13) - 6}"
        )
        lines.append(f"FILTER min_light={cycle % 50} max_light={50 + cycle % 51}")
        lines.append(f"REMOVE id=k{max(0, serial - 5):04d}")
        lines.append("ROLLBACK steps=1")
        lines.append(f"LEADERBOARD metric=vibrancy limit={1 + cycle % 5}")
        lines.append(f"REPORT")
    lines.append("EXIT")
    return lines


def main():
    """Create exactly twenty mixed-tag fixtures plus the manifest."""
    entries = []
    add(entries, "01_smoke_basic", "smoke", "Register one swatch and report.",
        ["REGISTER id=rose hue=350 sat=70 light=45", "REPORT", "EXIT"])
    add(entries, "02_smoke_workflow", "smoke", "Create two swatches, adjust and query.",
        ["REGISTER id=sky hue=205 sat=64 light=58", "REGISTER id=sand hue=38 sat=45 light=72",
         "ADJUST id=sky sat_delta=6 light_delta=-4", "FILTER min_sat=50",
         "LEADERBOARD metric=vibrancy limit=2", "ROLLBACK steps=1", "REPORT", "QUIT"])
    add(entries, "03_func_register_adjust", "functional", "Create and transform hue/saturation.",
        ["REGISTER id=coral hue=12 sat=80 light=60 contrast=70",
         "ADJUST id=coral hue_delta=40", "ADJUST id=coral sat_delta=-25 contrast_delta=9",
         "ADJUST id=coral hue_delta=-359", "REPORT", "EXIT"])
    add(entries, "04_func_remove", "functional", "Removal, counters, and missing-id recovery.",
        ["REGISTER id=oak hue=30 sat=20 light=30", "REGISTER id=leaf hue=110 sat=55 light=48",
         "REGISTER id=berry hue=325 sat=62 light=41", "REMOVE id=leaf",
         "FILTER min_sat=0", "REMOVE id=berry", "REMOVE id=missing", "REPORT", "EXIT"])
    add(entries, "05_func_filter", "functional", "Combined inclusive and hue filters.",
        ["REGISTER id=a hue=5 sat=15 light=80 contrast=25",
         "REGISTER id=b hue=45 sat=55 light=55 contrast=65",
         "REGISTER id=c hue=95 sat=95 light=25 contrast=90",
         "FILTER min_sat=15 max_sat=55", "FILTER min_light=25 max_light=55 min_contrast=65",
         "FILTER min_hue=5 max_hue=45", "FILTER min_hue=0 max_hue=359", "EXIT"])
    add(entries, "06_func_leaderboard", "functional", "Every ranking metric and top-K limits.",
        ["REGISTER id=red hue=0 sat=85 light=50 contrast=78",
         "REGISTER id=green hue=120 sat=35 light=42 contrast=52",
         "REGISTER id=blue hue=240 sat=90 light=30 contrast=88",
         "LEADERBOARD metric=sat limit=2", "LEADERBOARD metric=hue limit=3",
         "LEADERBOARD metric=light limit=1", "LEADERBOARD metric=contrast limit=2",
         "LEADERBOARD metric=vibrancy limit=20", "EXIT"])
    add(entries, "07_func_ties", "functional", "Multi-key descending value and ascending id ties.",
        ["REGISTER id=zulu hue=10 sat=60 light=50 contrast=50",
         "REGISTER id=alpha hue=20 sat=60 light=50 contrast=50",
         "REGISTER id=middle hue=30 sat=60 light=50 contrast=50",
         "REGISTER id=top hue=40 sat=75 light=50 contrast=50",
         "LEADERBOARD metric=sat limit=4", "LEADERBOARD metric=vibrancy limit=3",
         "LEADERBOARD metric=hue limit=2", "EXIT"])
    add(entries, "08_func_rollback_chain", "functional", "Nested checkpoint replay and chained rollback.",
        ["REGISTER id=p hue=10 sat=10 light=10", "REGISTER id=q hue=20 sat=20 light=20",
         "ADJUST id=p sat_delta=30", "REMOVE id=q", "REPORT", "ROLLBACK steps=2",
         "REPORT", "ROLLBACK steps=1", "FILTER min_sat=0", "REPORT", "EXIT"])
    add(entries, "09_func_report_metrics", "functional", "Median, mean, p90, and hue-span rollups.",
        ["REGISTER id=a hue=350 sat=20 light=10 contrast=10",
         "REGISTER id=b hue=10 sat=40 light=20 contrast=30",
         "REGISTER id=c hue=40 sat=60 light=30 contrast=50",
         "REGISTER id=d hue=70 sat=80 light=40 contrast=70",
         "REPORT", "ADJUST id=a light_delta=80", "REPORT", "EXIT"])
    add(entries, "10_func_cross_state", "functional", "Commands observe and revise shared state.",
        ["REGISTER id=a hue=0 sat=50 light=50", "REGISTER id=b hue=90 sat=70 light=40",
         "REGISTER id=c hue=180 sat=30 light=60", "ADJUST id=b light_delta=25",
         "FILTER min_light=50", "REMOVE id=a", "LEADERBOARD metric=light limit=2",
         "ROLLBACK steps=3", "FILTER min_hue=0 max_hue=359", "REPORT", "EXIT"])
    add(entries, "11_edge_empty", "boundary", "Empty registry queries and empty rollback.",
        ["", "REPORT", "FILTER", "LEADERBOARD metric=vibrancy limit=5",
         "ROLLBACK steps=1", "ROLLBACK steps=0", "EXIT"])
    add(entries, "12_edge_thresholds", "boundary", "Exact inclusive boundary sweeps.",
        ["REGISTER id=zero hue=0 sat=0 light=0 contrast=0",
         "REGISTER id=max hue=359 sat=100 light=100 contrast=100",
         "REGISTER id=mid hue=180 sat=50 light=50 contrast=50",
         "FILTER min_sat=0 max_sat=0", "FILTER min_sat=100 max_sat=100",
         "FILTER min_light=0 max_light=0", "FILTER min_contrast=100 max_contrast=100",
         "FILTER min_hue=359 max_hue=359", "ADJUST id=max sat_delta=1 light_delta=1",
         "ADJUST id=zero sat_delta=-1 light_delta=-1", "REPORT", "EXIT"])
    add(entries, "13_edge_zero_neg_extremes", "boundary", "Signed deltas, modulo wrap, and clamps.",
        ["REGISTER id=neg hue=1 sat=2 light=3 contrast=4",
         "ADJUST id=neg hue_delta=-359 sat_delta=-100 light_delta=-100 contrast_delta=-100",
         "FILTER min_sat=0 max_sat=0 min_light=0 max_light=0",
         "ADJUST id=neg hue_delta=359 sat_delta=100 light_delta=100 contrast_delta=100",
         "FILTER min_sat=100 max_sat=100 min_hue=1 max_hue=1",
         "ADJUST id=neg hue_delta=-1 sat_delta=-999", "EXIT"])
    add(entries, "14_edge_single_and_ties", "boundary", "Single-row metrics and lexical tie breaks.",
        ["REGISTER id=only hue=359 sat=0 light=100 contrast=0", "REPORT",
         "LEADERBOARD metric=vibrancy limit=1", "REGISTER id=aa hue=0 sat=25 light=75",
         "REGISTER id=ab hue=0 sat=25 light=75", "LEADERBOARD metric=sat limit=3",
         "REMOVE id=only", "REMOVE id=aa", "REPORT", "ROLLBACK steps=2", "REPORT", "EXIT"])
    add(entries, "15_cf_early_exits", "control_flow", "Terminator guards, blank lines, and restart-free recovery.",
        ["EXIT stray=1", "", "QUIT", "REGISTER id=a hue=0 sat=40 light=40",
         "ADJUST id=a hue_delta=1", "REPORT", "QUIT"])
    add(entries, "16_cf_loop_continue_break", "control_flow", "Alternating accepted and rejected branches.",
        ["REGISTER id=a hue=0 sat=0 light=0", "REPORT", "ADJUST id=a", "FILTER",
         "ADJUST id=a sat_delta=5", "LEADERBOARD metric=nope", "REGISTER id=a hue=1 sat=1 light=1",
         "REMOVE id=ghost", "ROLLBACK steps=2", "FILTER min_hue=0", "REPORT", "EXIT"])
    add(entries, "17_err_syntax_args", "error_handling", "Bad token and argument grammar recovery.",
        ["NOPE", "REGISTER id=a hue", "REGISTER id=a id=b hue=1 sat=2 light=3",
         "REGISTER id=a hue=1 sat=2 light=3 ghost=4", "REGISTER id=a hue=x sat=2 light=3",
         "REGISTER id=a hue=360 sat=2 light=3", "REGISTER id=bad! hue=1 sat=2 light=3",
         "REGISTER id=a hue=1", "REPORT extra=1", "REGISTER id=ok hue=1 sat=2 light=3",
         "REPORT", "EXIT"])
    add(entries, "18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery.",
        ["REGISTER id=dup hue=0 sat=0 light=0", "REGISTER id=dup hue=1 sat=1 light=1",
         "ADJUST id=missing sat_delta=1", "REMOVE id=missing", "ROLLBACK steps=1",
         "FILTER min_sat=90 max_sat=10", "LEADERBOARD metric=invalid",
         "LEADERBOARD metric=sat limit=0", "ADJUST id=dup sat_delta=25",
         "REGISTER id=fresh hue=200 sat=45 light=65", "REPORT", "EXIT"])
    add(entries, "19_stress_scale", "stress", "Deterministic 600-line mixed workload.",
        stress_lines(600))
    add(entries, "20_stress_adversarial_churn", "stress", "Interleaved churn with rollback and reports.",
        churn_lines(60))
    build_manifest(entries)
    print(f"generated {len(entries)} cases")


if __name__ == "__main__":
    main()
