"""Generate the deterministic 20-case semantic-preservation suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
CASES = []


def emit(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def basic_cases():
    """Two smoke cases exercising the whole happy path."""
    emit(
        "01_smoke_basic",
        "smoke",
        "Create, add, query, rank, and stats on a small grid.",
        [
            "CREATE demo 2 3",
            "ADD demo a1 0 1200 10000",
            "ADD demo a2 1 800 5000",
            "ADD demo a3 2 2000 2500",
            "QUERY demo",
            "STATS demo",
            "RANK demo 2",
            "QUIT",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "Stateful move, update, remove, and undo workflow.",
        [
            "CREATE cut 3 3",
            "ADD cut c1 0 4000 10000",
            "ADD cut c2 1 900 3000",
            "ADD cut c3 2 1500 6000",
            "MOVE c1 4",
            "UPDATE c2 500 20000",
            "REMOVE c3",
            "QUERY cut",
            "UNDO",
            "RANK cut 9",
            "STATS cut",
            "QUIT",
        ],
    )


def functional_cases():
    """Nine command-focused functional and tie-breaking scenarios."""
    emit(
        "03_func_crud",
        "functional",
        "Full create/add/move/update/remove lifecycle across two projects.",
        [
            "CREATE alpha 2 2",
            "CREATE beta 1 4",
            "ADD alpha a 0 1000 10000",
            "ADD alpha b 1 1100 10000",
            "ADD beta c 0 1700 8000",
            "MOVE a 2",
            "MOVE a 2",
            "UPDATE b 600 5000",
            "REMOVE c",
            "QUERY alpha",
            "QUERY beta",
            "STATS alpha",
        ],
    )
    emit(
        "04_func_query_filters",
        "functional",
        "Cell, raw-duration, and speed range filters with inclusive edges.",
        [
            "CREATE grid 4 4",
            "ADD grid v1 0 500 10000",
            "ADD grid v2 1 1000 5000",
            "ADD grid v3 2 1500 2500",
            "ADD grid v4 3 2000 20000",
            "ADD grid v5 8 2500 1250",
            "ADD grid v6 9 3000 40000",
            "QUERY grid cell 2 5",
            "QUERY grid duration 1000 2000",
            "QUERY grid speed 5000 15000",
            "QUERY grid duration 4000 9000",
            "QUERY grid",
            "STATS grid",
        ],
    )
    emit(
        "05_func_ranking_ties",
        "functional",
        "Effective-duration ranking with cell and id tie-breakers.",
        [
            "CREATE ties 3 3",
            "ADD ties z9 5 500 5000",
            "ADD ties a1 2 1000 10000",
            "ADD ties m4 4 2000 20000",
            "ADD ties fast 7 100 250",
            "ADD ties slow 6 4000 2500",
            "RANK ties 9",
            "RANK ties 3",
            "RANK ties 1",
            "STATS ties",
        ],
    )
    emit(
        "06_func_undo_chain",
        "functional",
        "Five inverse actions replayed in strict LIFO order.",
        [
            "CREATE hist 2 3",
            "ADD hist first 0 1000 10000",
            "UPDATE first 4000 2000",
            "MOVE first 5",
            "ADD hist second 1 700 10000",
            "REMOVE second",
            "UNDO",
            "QUERY hist",
            "UNDO",
            "UNDO",
            "UNDO",
            "QUERY hist",
            "UNDO",
            "QUERY hist",
            "UNDO",
        ],
    )
    emit(
        "09_func_multi_project",
        "functional",
        "Global clip identity while cell numbers repeat per project.",
        [
            "CREATE left 2 2",
            "CREATE right 2 2",
            "ADD left l0 0 1000 10000",
            "ADD left l1 1 2000 10000",
            "ADD right r0 0 3000 10000",
            "ADD right r1 3 4000 10000",
            "MOVE l1 3",
            "QUERY left cell 0 2",
            "QUERY right duration 3000 4000",
            "RANK left 5",
            "RANK right 5",
            "STATS left",
            "STATS right",
        ],
    )
    emit(
        "08_func_speed_math",
        "functional",
        "Ceiling integer conversion over awkward basis-point speeds.",
        [
            "CREATE speed 2 4",
            "ADD speed s1 0 101 300",
            "ADD speed s2 1 999 700",
            "ADD speed s3 2 12345 3333",
            "ADD speed s4 3 600000 40000",
            "ADD speed s5 4 100 250",
            "ADD speed s6 5 777 9999",
            "STATS speed",
            "RANK speed 6",
            "QUERY speed speed 250 300",
        ],
    )
    emit(
        "07_func_remove_recovery",
        "functional",
        "Removal changes stats and ranking until undo restores both.",
        [
            "CREATE rem 2 3",
            "ADD rem x 0 5000 10000",
            "ADD rem y 1 5000 10000",
            "ADD rem z 2 1000 10000",
            "REMOVE x",
            "QUERY rem",
            "STATS rem",
            "RANK rem 2",
            "UNDO",
            "STATS rem",
            "RANK rem 2",
            "QUERY rem cell 0 0",
        ],
    )
    emit(
        "10_func_full_cycle",
        "functional",
        "Interleaved edits and reads with a large filter window.",
        [
            "CREATE cycle 3 3",
            "ADD cycle k1 0 2400 4000",
            "ADD cycle k2 4 3600 6000",
            "ADD cycle k3 8 4800 8000",
            "MOVE k1 1",
            "UPDATE k2 3000 12000",
            "QUERY cycle duration 2000 4000",
            "RANK cycle 3",
            "REMOVE k3",
            "UNDO",
            "MOVE k3 0",
            "STATS cycle",
            "REMOVE k3",
            "QUERY cycle cell 0 2",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "QUERY cycle",
        ],
    )


def boundary_cases():
    """Four threshold, empty, negative, and singleton edge cases."""
    emit(
        "11_edge_empty",
        "boundary",
        "Whitespace-only input and EOF terminate cleanly.",
        ["", "   ", "\t", "QUIT"],
    )
    emit(
        "12_edge_thresholds",
        "boundary",
        "Maximum grid, maximum duration, minimum speed, and exact boundaries.",
        [
            "CREATE max 8 8",
            "ADD max last 63 600000 250",
            "ADD max first 0 100 40000",
            "QUERY max cell 0 0",
            "QUERY max cell 63 63",
            "STATS max",
            "RANK max 2",
            "CREATE live 1 1",
            "ADD live only 0 100 250",
            "MOVE only 0",
        ],
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero, negative, and reversed-range inputs recover without crashing.",
        [
            "CREATE bad 0 2",
            "CREATE bad 2 9",
            "ADD bad c 0 0 10000",
            "ADD bad c 0 1000 100",
            "MOVE c -1",
            "QUERY bad cell -5 2",
            "QUERY bad duration 900 100",
            "CREATE good 2 2",
            "ADD good neg 0 100 250",
            "UPDATE neg 600000 40000",
            "QUERY good duration 0 1000000000",
            "STATS good",
            "UNDO",
            "QUERY good",
            "UNDO",
            "QUERY good",
            "UNDO",
            "QUERY good",
        ],
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        "One-cell project and singleton ranking/statistics behavior.",
        [
            "CREATE solo 1 1",
            "QUERY solo",
            "STATS solo",
            "RANK solo 4",
            "ADD solo one 0 2500 5000",
            "QUERY solo",
            "RANK solo 4",
            "REMOVE one",
            "STATS solo",
            "QUERY solo",
            "UNDO",
            "RANK solo 2",
            "STATS solo",
        ],
    )


def control_cases():
    """Guard clauses and filter loops with break/continue style behavior."""
    emit(
        "15_cf_early_exits",
        "control_flow",
        "Many early validation guards followed by valid recovery paths.",
        [
            "NOPE",
            "ADD missing c 0 100 10000",
            "CREATE gates 3 3",
            "ADD gates c 9 100 10000",
            "ADD gates c 0 100 10000",
            "ADD gates c 0 200 10000",
            "ADD gates d 1 0 10000",
            "ADD gates d 1 100 99999",
            "ADD gates d 1 100 10000",
            "MOVE d 9",
            "MOVE d 2",
            "UPDATE d 1000000 10000",
            "UPDATE d 100 600000",
            "REMOVE ghost",
            "QUERY gates duration 99 101",
            "RANK gates 2",
            "QUIT",
        ],
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        "Range scans skip rows, empty windows short-circuit, and limits clip.",
        [
            "CREATE scan 5 5",
            "ADD scan a 0 100 10000",
            "ADD scan b 3 700 10000",
            "ADD scan c 7 1400 10000",
            "ADD scan d 11 2100 10000",
            "ADD scan e 18 2800 10000",
            "ADD scan f 24 3500 10000",
            "QUERY scan cell 4 7",
            "QUERY scan cell 8 10",
            "QUERY scan duration 701 1399",
            "QUERY scan duration 3000 4000",
            "QUERY scan speed 10001 40000",
            "RANK scan 100",
            "STATS scan",
            "UNDO",
            "UNDO",
            "STATS scan",
        ],
    )


def error_cases():
    """Exact syntax and domain failures followed by valid commands."""
    emit(
        "17_err_syntax_args",
        "error_handling",
        "Unknown, short, long, non-integer, and malformed-id commands.",
        [
            "HELLO",
            "CREATE",
            "CREATE onlyone",
            "CREATE p 2 2 extra",
            "CREATE p 2 2",
            "ADD p",
            "ADD p c",
            "ADD p c 0 100",
            "ADD p c 0 100 10000 extra",
            "ADD p c x 100 10000",
            "ADD p c 0 1x0 10000",
            "ADD p bad!id 0 100 10000",
            "ADD p c 0 100 10000",
            "QUERY p nope 0 9",
            "RANK p zero",
            "STATS p extra",
            "QUIT extra",
            "QUERY p",
            "STATS p",
        ],
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        "Duplicates, occupancy, missing ids, and empty undo with recovery.",
        [
            "UNDO",
            "CREATE dup 1 1",
            "CREATE dup 1 1",
            "ADD dup a 0 100 250",
            "ADD dup b 0 100 250",
            "ADD dup a 0 100 250",
            "MOVE ghost 0",
            "MOVE a -1",
            "UPDATE ghost 100 250",
            "REMOVE ghost",
            "CREATE room 2 2",
            "ADD room r1 0 600 5000",
            "ADD room r2 1 600 5000",
            "MOVE r1 1",
            "QUERY room",
            "UNDO",
            "QUERY room",
            "UPDATE r1 -100 5000",
            "UPDATE r1 600 100000",
            "UPDATE r1 600 40000",
            "REMOVE r2",
            "UNDO",
            "STATS room",
            "UNDO",
            "UNDO",
            "QUERY room",
        ],
    )


def stress_cases():
    """Two deterministic 500-800 command workloads."""
    rng = random.Random(2026)
    lines = ["CREATE scale 8 8"]
    for cell in range(60):
        duration = 200 + ((cell * 137) % 5000)
        speed = 250 + ((cell * 731) % 39000)
        lines.append("ADD scale s%02d %d %d %d" % (cell, cell, duration, speed))
    while len(lines) < 660:
        pick = rng.randrange(60)
        cid = "s%02d" % pick
        action = rng.randrange(4)
        if action == 0:
            duration = 100 + rng.randrange(600000)
            speed = 250 + rng.randrange(40000)
            lines.append("UPDATE %s %d %d" % (cid, duration, speed))
        elif action == 1:
            lines.append("QUERY scale duration %d %d" % (pick * 100, pick * 100 + 5000))
        elif action == 2:
            lines.append("RANK scale %d" % (1 + rng.randrange(60)))
        else:
            lines.append("STATS scale")
    lines.extend(["QUERY scale cell 0 63", "RANK scale 60", "STATS scale", "QUIT"])
    emit("19_stress_scale", "stress", "Sixty clips and hundreds of ranking/query reads.", lines)

    churn = ["CREATE aa 4 4", "CREATE bb 4 4", "CREATE cc 4 4"]
    for cell in range(16):
        churn.append("ADD aa a%d %d %d %d" % (cell, cell, 300 + cell * 31, 5000 + cell * 101))
        churn.append("ADD bb b%d %d %d %d" % (cell, cell, 400 + cell * 37, 6000 + cell * 103))
        churn.append("ADD cc c%d %d %d %d" % (cell, cell, 500 + cell * 41, 7000 + cell * 107))
    cycle = 0
    while len(churn) < 700:
        project = ("aa", "bb", "cc")[cycle % 3]
        prefix = project[0]
        cell = (cycle * 5) % 16
        cid = "%s%d" % (prefix, cell)
        mode = cycle % 7
        if mode == 0:
            churn.append("MOVE %s %d" % (cid, cell))
        elif mode == 1:
            churn.append("UPDATE %s %d %d" % (cid, 1000 + cycle, 10000 + cycle * 3))
        elif mode == 2:
            churn.append("REMOVE %s" % cid)
            churn.append("ADD %s %sx%d 1 777 5000" % (project, prefix, cycle))
            churn.append("UNDO")
            churn.append("UNDO")
        elif mode == 3:
            churn.append("QUERY %s cell %d %d" % (project, cell, cell + 3))
        elif mode == 4:
            churn.append("RANK %s %d" % (project, 1 + cycle % 16))
        elif mode == 5:
            churn.append("STATS %s" % project)
        else:
            churn.append("UNDO")
        cycle += 1
    churn.extend(["QUERY aa", "QUERY bb", "QUERY cc", "STATS aa", "STATS bb", "STATS cc", "QUIT"])
    emit("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn.", churn)


def main():
    """Build every case and the schema-versioned manifest."""
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p146_video_mosaic_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
