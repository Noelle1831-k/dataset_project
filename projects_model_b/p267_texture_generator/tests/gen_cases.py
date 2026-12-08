#!/usr/bin/env python3
"""Deterministic generator for the texture-engine conformance suite (seed 7777)."""

import json
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, "py", "src"))

import main as engine_main  # noqa: E402

BLENDS = ["NORMAL", "ADD", "MULTIPLY", "OVERLAY"]
TILINGS = ["CLAMP", "SEAMLESS"]
SORT_KEYS = ["id", "contrast", "scale", "seed", "octaves"]
CASES = []


def case(cid, tag, description, lines):
    """Register one case with its raw request lines."""
    CASES.append({"id": cid, "tag": tag, "description": description, "lines": lines})


def expected_text(lines):
    """Run the Python reference engine in-process to freeze the oracle."""
    engine = engine_main.OperationEngine()
    out = []
    stop = False
    for raw in lines:
        produced, stop = engine_main.handle_line(raw, engine)
        out.extend(produced)
        if stop:
            break
    if not out:
        return ""
    return "\n".join(out) + "\n"


def swarm(prefix, count):
    """Deterministic family of fully specified definitions."""
    rng = random.Random(7777)
    lines = []
    for i in range(count):
        lines.append(
            "DEFINE id=%s%d seed=%d scale=%d octaves=%d contrast=%d blend=%s tiling=%s"
            % (prefix, i, rng.randrange(0, 65536), rng.randrange(1, 65),
               rng.randrange(1, 9), rng.randrange(0, 101),
               BLENDS[rng.randrange(4)], TILINGS[rng.randrange(2)]))
    return lines


case("01_smoke_basic", "smoke", "Two layers, single report and aggregate report.",
     ["", "DEFINE id=canvas_a seed=101 scale=4 octaves=3 contrast=60 blend=NORMAL tiling=CLAMP",
      "DEFINE id=canvas_b seed=202 scale=8 octaves=5 contrast=40 blend=add tiling=seamless",
      "", "REPORT id=canvas_a", "REPORT mode=ALL", "", "EXIT"])

case("02_smoke_workflow", "smoke", "Full happy path across six commands.",
     ["DEFINE id=stone seed=11 scale=6 octaves=4 contrast=65 blend=overlay tiling=seamless",
      "DEFINE id=sand seed=12 scale=3 octaves=2 contrast=25 blend=normal tiling=clamp",
      "DEFINE id=rust seed=13 scale=12 octaves=6 contrast=88 blend=multiply tiling=seamless",
      "UPDATE id=sand contrast=45 scale=5",
      "FILTER sort=contrast order=desc",
      "LEADERBOARD key=scale top=2",
      "REPORT id=rust",
      "ROLLBACK steps=1",
      "FILTER blend=MULTIPLY",
      "EXIT"])

case("03_func_define_update", "functional", "Defaults, all-field defines and wholesale update.",
     ["DEFINE id=plain", "REPORT id=plain",
      "DEFINE id=full seed=65535 scale=64 octaves=8 contrast=100 blend=ADD tiling=SEAMLESS",
      "REPORT id=full",
      "UPDATE id=plain seed=512 scale=16 octaves=7 contrast=12 blend=MULTIPLY tiling=SEAMLESS",
      "REPORT id=plain",
      "UPDATE id=full contrast=0 blend=normal",
      "REPORT id=full", "EXIT"])

case("04_func_remove_redefine", "functional", "Remove, filter visibility and re-definition.",
     ["DEFINE id=tile_a seed=1 contrast=10", "DEFINE id=tile_b seed=2 contrast=20",
      "DEFINE id=tile_c seed=3 contrast=30",
      "REMOVE id=tile_b", "FILTER sort=id", "REPORT mode=ALL",
      "DEFINE id=tile_b seed=99 scale=32 contrast=99 tiling=SEAMLESS",
      "FILTER sort=contrast order=desc", "REPORT id=tile_b",
      "REMOVE id=tile_c", "REMOVE id=tile_a", "FILTER", "EXIT"])

case("05_func_filter_predicates", "functional", "Every predicate branch of FILTER.",
     ["DEFINE id=fx_a seed=5 contrast=10 blend=ADD tiling=SEAMLESS",
      "DEFINE id=fx_b seed=6 contrast=50 blend=ADD tiling=CLAMP",
      "DEFINE id=fx_c seed=7 contrast=90 blend=NORMAL tiling=SEAMLESS",
      "DEFINE id=fx_d seed=8 contrast=50 blend=OVERLAY tiling=CLAMP",
      "FILTER blend=ADD", "FILTER tiling=SEAMLESS", "FILTER min_contrast=50",
      "FILTER max_contrast=50", "FILTER min_contrast=40 max_contrast=60",
      "FILTER blend=NORMAL tiling=CLAMP", "FILTER blend=MULTIPLY", "EXIT"])

case("06_func_filter_sorting", "functional", "Sort keys, both orders, limits and tie-breaks.",
     swarm("srt_", 7) + ["FILTER sort=contrast order=asc",
                         "FILTER sort=contrast order=desc",
                         "FILTER sort=scale order=asc limit=3",
                         "FILTER sort=seed order=desc limit=2",
                         "FILTER sort=octaves order=desc",
                         "FILTER sort=id order=desc limit=4",
                         "FILTER sort=id order=asc limit=1", "EXIT"])

case("07_func_leaderboard", "functional", "Leaderboard keys, top bounds and tie ordering.",
     ["DEFINE id=lb_a seed=40 scale=9 octaves=4 contrast=50",
      "DEFINE id=lb_b seed=30 scale=9 octaves=6 contrast=50",
      "DEFINE id=lb_c seed=20 scale=2 octaves=1 contrast=90",
      "DEFINE id=lb_d seed=10 scale=9 octaves=2 contrast=50",
      "LEADERBOARD key=contrast top=1", "LEADERBOARD key=contrast top=4",
      "LEADERBOARD key=scale top=3", "LEADERBOARD key=octaves top=2",
      "LEADERBOARD key=seed top=5", "EXIT"])

case("08_func_rollback_chain", "functional", "Sequential rollbacks across mixed mutations.",
     ["DEFINE id=rb_a seed=1 contrast=10", "DEFINE id=rb_b seed=2 contrast=20",
      "DEFINE id=rb_c seed=3 contrast=30",
      "UPDATE id=rb_a contrast=80", "REMOVE id=rb_b", "UPDATE id=rb_c scale=40",
      "ROLLBACK steps=1", "FILTER sort=id",
      "REPORT mode=ALL",
      "ROLLBACK steps=2", "FILTER sort=id",
      "ROLLBACK steps=2", "FILTER", "ROLLBACK steps=1", "EXIT"])

case("09_func_report_metrics", "functional", "Metric extremes across contrast and tiling modes.",
     ["DEFINE id=m_zero seed=7 contrast=0", "REPORT id=m_zero",
      "DEFINE id=m_hundred seed=7 contrast=100 tiling=SEAMLESS", "REPORT id=m_hundred",
      "DEFINE id=m_low seed=65535 scale=64 octaves=8 contrast=1", "REPORT id=m_low",
      "DEFINE id=m_high seed=0 scale=1 octaves=1 contrast=99 tiling=SEAMLESS", "REPORT id=m_high",
      "REPORT mode=ALL", "EXIT"])

case("10_func_cross_command_state", "functional", "Shared state across filter, report and rollback.",
     ["DEFINE id=cs_a seed=21 scale=4 octaves=2 contrast=33 tiling=SEAMLESS",
      "DEFINE id=cs_b seed=22 scale=5 octaves=3 contrast=66",
      "FILTER min_contrast=40",
      "UPDATE id=cs_a contrast=77 blend=ADD",
      "FILTER min_contrast=40 blend=ADD",
      "LEADERBOARD key=contrast top=2",
      "REMOVE id=cs_b", "REPORT mode=ALL",
      "ROLLBACK steps=2", "FILTER sort=id", "REPORT mode=ALL",
      "LEADERBOARD key=octaves top=1", "EXIT"])

case("11_edge_empty", "boundary", "Empty store behaviour for every read command.",
     ["", "FILTER", "FILTER sort=contrast order=desc limit=5",
      "LEADERBOARD key=contrast", "REPORT mode=ALL", "REPORT id=ghost",
      "ROLLBACK steps=1",
      "DEFINE id=only_one", "REMOVE id=only_one", "FILTER", "REPORT mode=ALL", "EXIT"])

case("12_edge_thresholds", "boundary", "Exact bound sweeps and inclusive comparisons.",
     ["DEFINE id=th_zero seed=0 scale=1 octaves=1 contrast=0",
      "DEFINE id=th_max seed=65535 scale=64 octaves=8 contrast=100 tiling=SEAMLESS",
      "DEFINE id=th_mid seed=32767 scale=32 octaves=4 contrast=50",
      "REPORT id=th_zero", "REPORT id=th_max",
      "FILTER min_contrast=50", "FILTER max_contrast=50",
      "FILTER min_contrast=50 max_contrast=50",
      "FILTER min_contrast=51", "FILTER max_contrast=49",
      "FILTER limit=1", "FILTER limit=500",
      "LEADERBOARD key=contrast top=1", "LEADERBOARD key=seed top=50", "EXIT"])

case("13_edge_zero_neg_extremes", "boundary", "Zero, negative and out-of-range numeric inputs.",
     ["DEFINE id=neg_a seed=-1", "DEFINE id=neg_b contrast=-5",
      "DEFINE id=neg_c scale=0", "DEFINE id=neg_d octaves=9",
      "DEFINE id=neg_e seed=65536", "DEFINE id=zero_ok seed=0 scale=1 octaves=1 contrast=0",
      "REPORT id=zero_ok",
      "ROLLBACK steps=0", "ROLLBACK steps=-2", "ROLLBACK steps=50",
      "FILTER min_contrast=-1", "FILTER max_contrast=101",
      "LEADERBOARD key=contrast top=0", "LEADERBOARD key=contrast top=51", "EXIT"])

case("14_edge_single_and_ties", "boundary", "Single entity, saturated ties and minimal limits.",
     ["DEFINE id=solo seed=123 scale=7 octaves=3 contrast=50",
      "REPORT id=solo", "FILTER limit=1", "FILTER sort=contrast order=desc limit=1",
      "LEADERBOARD key=contrast top=1",
      "DEFINE id=t2 seed=1 contrast=50", "DEFINE id=t1 seed=2 contrast=50",
      "DEFINE id=t3 seed=3 contrast=50",
      "FILTER sort=contrast order=desc", "FILTER sort=contrast order=asc",
      "LEADERBOARD key=contrast top=4",
      "REPORT mode=ALL", "EXIT"])

case("15_cf_early_exits", "control_flow", "EXIT and QUIT stop the stream, trailing lines dropped.",
     ["DEFINE id=cut_a seed=3", "EXIT", "DEFINE id=ghost_a seed=4", "REPORT id=cut_a"])

case("16_cf_loop_continue_break", "control_flow", "Blank lines, errors and guard clauses interleaved.",
     ["", "DEFINE id=loop_a seed=1", "", "FILTER blend=ADD", "  ",
      "UPDATE id=loop_a contrast=20", "FILTER min_contrast=15",
      "LEADERBOARD key=contrast", "BOGUS", "FILTER min_contrast=abc",
      "FILTER min_contrast=90 max_contrast=10", "REPORT id=loop_a",
      "QUIT", "REPORT id=loop_a"])

case("17_err_syntax_args", "error_handling", "Malformed tokens, keys, identifiers and types.",
     ["FROBNICATE id=x", "DEFINE id=bad_syntax", "DEFINE id=bad_syntax some_key=1",
      "DEFINE id=dupk seed=1 seed=2", "DEFINE id=a=b", "DEFINE id=Upper",
      "DEFINE id=9lead", "DEFINE id=", "DEFINE", "DEFINE seed=5",
      "DEFINE id=int_bad seed=12x", "DEFINE id=float_bad scale=2.5",
      "DEFINE id=mode_bad blend=SCREEN", "DEFINE id=tile_bad tiling=WRAP",
      "UPDATE id=new_one", "REMOVE id=new_one",
      "FILTER min_contrast=0 max_contrast=0 min_contrast=1",
      "REPORT id=a mode=ALL", "REPORT",
      "EXIT"])

case("18_err_domain_recovery", "error_handling", "Domain rejections each followed by recovery.",
     ["DEFINE id=rec_a seed=1", "DEFINE id=rec_a seed=2",
      "UPDATE id=missing_a contrast=10", "DEFINE id=rec_b seed=5",
      "REMOVE id=missing_b", "FILTER sort=contrast",
      "ROLLBACK steps=10", "UPDATE id=rec_b contrast=70",
      "ROLLBACK steps=1", "REPORT id=rec_b",
      "REPORT mode=ALL", "LEADERBOARD key=nope",
      "LEADERBOARD key=seed top=1", "REMOVE id=rec_a", "REMOVE id=rec_b",
      "REPORT mode=ALL", "LEADERBOARD key=seed", "EXIT"])


def build_stress_scale():
    """Roughly 560 commands: bulk creation, churn, queries, reports and rollbacks."""
    rng = random.Random(7777)
    lines = []
    ids = []
    for i in range(180):
        tid = "bulk_%03d" % i
        ids.append(tid)
        lines.append(
            "DEFINE id=%s seed=%d scale=%d octaves=%d contrast=%d blend=%s tiling=%s"
            % (tid, rng.randrange(0, 65536), rng.randrange(1, 65), rng.randrange(1, 9),
               rng.randrange(0, 101), BLENDS[rng.randrange(4)], TILINGS[rng.randrange(2)]))
    fields = [("seed", 0, 65535), ("scale", 1, 64), ("octaves", 1, 8), ("contrast", 0, 100)]
    for _ in range(220):
        tid = ids[rng.randrange(len(ids))]
        name, lo, hi = fields[rng.randrange(4)]
        lines.append("UPDATE id=%s %s=%d" % (tid, name, rng.randrange(lo, hi + 1)))
    for _ in range(60):
        lines.append("FILTER sort=%s order=%s limit=%d"
                     % (SORT_KEYS[rng.randrange(5)],
                        "asc" if rng.randrange(2) == 0 else "desc",
                        rng.randrange(1, 21)))
    for _ in range(40):
        lines.append("LEADERBOARD key=%s top=%d"
                     % (SORT_KEYS[1 + rng.randrange(4)], rng.randrange(1, 11)))
    for _ in range(24):
        lines.append("REPORT id=%s" % ids[rng.randrange(len(ids))])
    for _ in range(6):
        lines.append("ROLLBACK steps=%d" % rng.randrange(1, 4))
    lines.append("REPORT mode=ALL")
    lines.append("FILTER sort=contrast order=desc limit=5")
    lines.append("EXIT")
    return lines


def build_stress_churn():
    """Interleaved create/update/remove/rollback cycles around a live core set."""
    rng = random.Random(7777)
    lines = ["DEFINE id=core_%02d seed=%d contrast=%d" % (i, rng.randrange(1000), rng.randrange(101))
             for i in range(12)]
    for cycle in range(100):
        tid = "churn_%03d" % cycle
        lines.append("DEFINE id=%s seed=%d scale=%d octaves=%d contrast=%d"
                     % (tid, rng.randrange(65536), rng.randrange(1, 65),
                        rng.randrange(1, 9), rng.randrange(0, 101)))
        lines.append("UPDATE id=%s contrast=%d" % (tid, rng.randrange(0, 101)))
        lines.append("UPDATE id=core_%02d scale=%d" % (rng.randrange(12), rng.randrange(1, 65)))
        if cycle % 3 == 0:
            lines.append("ROLLBACK steps=1")
        elif cycle % 3 == 1:
            lines.append("REMOVE id=%s" % tid)
        else:
            lines.append("FILTER blend=ADD")
        if cycle % 4 == 0:
            lines.append("LEADERBOARD key=contrast top=3")
        if cycle % 5 == 0:
            lines.append("REPORT mode=ALL")
    lines.append("FILTER sort=id")
    lines.append("REPORT mode=ALL")
    lines.append("EXIT")
    return lines


case("19_stress_scale", "stress", "Bulk corpus of 180 layers with mixed churn and queries.",
     build_stress_scale())
case("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.",
     build_stress_churn())


def write_cases():
    """Emit .in/.out pairs plus manifest.json."""
    cases_dir = os.path.join(HERE, "cases")
    os.makedirs(cases_dir, exist_ok=True)
    manifest_cases = []
    for entry in CASES:
        text = "\n".join(entry["lines"]) + "\n"
        in_rel = "cases/%s.in" % entry["id"]
        out_rel = "cases/%s.out" % entry["id"]
        with open(os.path.join(HERE, in_rel), "w", encoding="utf-8") as handle:
            handle.write(text)
        with open(os.path.join(HERE, out_rel), "w", encoding="utf-8") as handle:
            handle.write(expected_text(entry["lines"]))
        manifest_cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": in_rel,
            "out_file": out_rel,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p267_texture_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(manifest_cases)


if __name__ == "__main__":
    count = write_cases()
    print("generated %d cases" % count)
