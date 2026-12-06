"""Deterministic generator for the VideoSubtitleSync semantic test suite."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(2026)
MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p065_videosubtitlesync",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def emit(case_id, tag, description, lines):
    os.makedirs(CASES, exist_ok=True)
    in_path = os.path.join(CASES, case_id + ".in")
    body = "\n".join(lines)
    if body:
        body += "\n"
    with open(in_path, "w", encoding="utf-8") as handle:
        handle.write(body)
    MANIFEST["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    emit("01_smoke_basic", "smoke", "Load one track, add cues, query and stats", [
        "LOAD t1 900001 24 5",
        "CUE t1 1000 2500 111",
        "CUE t1 3000 4200 222",
        "QUERY t1 0 5000",
        "STATS t1",
        "DROP t1",
    ])
    emit("02_smoke_workflow", "smoke", "Shift, drift, top ranking and undo", [
        "LOAD a 500001 30 4",
        "LOAD b 500002 25 4",
        "CUE a 1000 2000 11",
        "CUE a 4000 5200 12",
        "CUE b 1000 3000 21",
        "SHIFT a 750",
        "DRIFT b 9000",
        "QUERY a 0 6000",
        "TOP 2",
        "UNDO",
        "TOP 2",
    ])


def functional_cases():
    emit("03_func_load_drop", "functional", "Load lifecycle, duplicate ids and drop counters", [
        "LOAD alpha 111111 24 3",
        "LOAD beta 222222 60 3",
        "LOAD alpha 333333 24 3",
        "CUE alpha 100 900 41",
        "DROP alpha",
        "DROP alpha",
        "INFO",
        "DROP beta",
        "INFO",
    ])
    emit("04_func_cue_capacity", "functional", "Cue insertion until capacity then recovery", [
        "LOAD cap 700001 24 2",
        "CUE cap 100 500 1",
        "CUE cap 600 900 2",
        "CUE cap 1000 1200 3",
        "UNDO",
        "CUE cap 1000 1200 3",
        "STATS cap",
        "QUERY cap 0 2000",
    ])
    emit("05_func_shift_negative", "functional", "Negative shifts clamp ends at zero", [
        "LOAD neg 800001 24 3",
        "CUE neg 1000 2000 31",
        "CUE neg 5000 6500 32",
        "SHIFT neg -900",
        "STATS neg",
        "SHIFT neg -1200",
        "QUERY neg 0 10000",
        "SHIFT neg 100000",
        "STATS neg",
    ])
    emit("06_func_drift_scale", "functional", "Basis point drift scaling with half-up rounding", [
        "LOAD dft 800002 24 3",
        "CUE dft 101 333 51",
        "CUE dft 1001 2999 52",
        "DRIFT dft 15000",
        "QUERY dft 0 6000",
        "DRIFT dft 5000",
        "STATS dft",
        "DRIFT dft 20001",
        "STATS dft",
    ])
    emit("07_func_query_overlap", "functional", "Overlap filtering and ordered range projection", [
        "LOAD q 800003 24 4",
        "CUE q 100 400 61",
        "CUE q 500 900 62",
        "CUE q 2000 2400 63",
        "CUE q 2400 3000 64",
        "SHIFT q 50",
        "QUERY q 380 560",
        "QUERY q 560 2050",
        "QUERY q 9000 9000",
        "QUERY q 2500 0",
    ])
    emit("08_func_stats_outliers", "functional", "Integer mean and outlier threshold stats", [
        "LOAD st 800004 24 5",
        "CUE st 0 100 71",
        "CUE st 200 300 72",
        "CUE st 400 500 73",
        "CUE st 600 1900 74",
        "STATS st",
        "CUE st 2000 2400 75",
        "STATS st",
        "DROP st",
        "STATS st",
    ])
    emit("09_func_top_tiebreak", "functional", "Ranking tie-breaks by duration then id", [
        "LOAD tz 900001 24 2",
        "LOAD ta 900002 24 2",
        "LOAD tm 900003 24 2",
        "CUE tz 0 500 81",
        "CUE ta 0 500 82",
        "CUE tm 0 400 83",
        "CUE tm 400 600 84",
        "TOP 3",
        "TOP 1",
        "TOP 101",
    ])
    emit("10_func_undo_chain", "functional", "Mixed undo chain restoring offsets and cues", [
        "LOAD u 900004 24 4",
        "CUE u 100 400 91",
        "CUE u 500 800 92",
        "SHIFT u 300",
        "DRIFT u 12000",
        "SHIFT u -100",
        "UNDO",
        "STATS u",
        "UNDO",
        "STATS u",
        "UNDO",
        "STATS u",
        "UNDO",
        "STATS u",
        "UNDO",
        "STATS u",
        "UNDO",
        "UNDO",
    ])


def boundary_cases():
    emit("11_edge_empty", "boundary", "Blank and whitespace-only stdin yields empty output", [
        "",
        "   ",
        "\t\t",
        "",
        "QUIT",
    ])
    emit("12_edge_thresholds", "boundary", "Exact range and boundary comparisons", [
        "LOAD bd 1000000000 120 2000",
        "CUE bd 0 1 1",
        "CUE bd 999999999 1000000000 1000000000",
        "SHIFT bd 1000000",
        "SHIFT bd 1000000",
        "SHIFT bd 1000000",
        "DRIFT bd 5000",
        "QUERY bd 0 2000000",
        "STATS bd",
        "SHIFT bd -1000000",
        "SHIFT bd -1000000",
        "SHIFT bd -1000000",
        "STATS bd",
    ])
    emit("13_edge_zero_neg_extremes", "boundary", "Zero-length caps, extreme offsets and no cues", [
        "LOAD z0 450001 1 0",
        "CUE z0 10 20 5",
        "STATS z0",
        "QUERY z0 0 0",
        "LOAD z1 450002 1 1",
        "CUE z1 0 1 1",
        "SHIFT z1 -2000000",
        "STATS z1",
        "SHIFT z1 -1",
        "SHIFT z1 2000000",
        "STATS z1",
    ])
    emit("14_edge_single_and_ties", "boundary", "Single cue tracks and equal score ties", [
        "LOAD aa 460001 24 1",
        "LOAD bb 460002 24 1",
        "LOAD cc 460003 24 1",
        "CUE aa 0 1000 9",
        "CUE bb 0 1000 9",
        "CUE cc 0 1000 9",
        "TOP 5",
        "QUERY aa 1000 1000",
        "QUERY aa 0 0",
        "STATS cc",
    ])


def control_flow_cases():
    emit("15_cf_early_exits", "control_flow", "QUIT and EOF stop processing remaining lines", [
        "LOAD e1 700001 24 2",
        "CUE e1 10 20 1",
        "QUIT",
        "CUE e1 30 40 2",
        "STATS e1",
    ])
    emit("16_cf_loop_continue_break", "control_flow", "Interleaved guarded mutations and range scans", [
        "LOAD lf1 710001 24 3",
        "LOAD lf2 710002 24 3",
        "CUE lf1 0 100 1",
        "CUE lf2 50 150 2",
        "SHIFT lf1 -10",
        "CUE lf1 200 300 3",
        "SHIFT lf1 10",
        "DRIFT lf2 12000",
        "QUERY lf1 0 500",
        "SHIFT lf2 25",
        "QUERY lf2 0 300",
        "UNDO",
        "QUERY lf2 0 300",
        "EOF",
        "STATS lf1",
    ])


def error_cases():
    emit("17_err_syntax_args", "error_handling", "Bad tokens, arity and unknown commands recover", [
        "LOAD",
        "LOAD a 1 24",
        "LOAD a b 24 2",
        "LOAD a 1 0 2",
        "LOAD a 1 24 2001",
        "QUERY",
        "QUERY a 1",
        "STATS",
        "SHIFT a",
        "DRIFT a 4999",
        "TOP 0",
        "TOP 101",
        "UNDO extra",
        "BOGUS 1 2",
        "LOAD ok 55 24 2",
        "CUE ok 10 20 5",
        "STATS ok",
    ])
    emit("18_err_domain_recovery", "error_handling", "Domain violations followed by valid recovery", [
        "LOAD d 810001 24 2",
        "CUE d 100 100 1",
        "CUE d 500 400 2",
        "CUE d 0 10 0",
        "CUE missing 0 10 3",
        "SHIFT d 1000001",
        "DRIFT d 20001",
        "QUERY d 900 100",
        "QUERY d -1 10",
        "QUERY missing 0 10",
        "STATS missing",
        "DROP missing",
        "CUE d 100 200 3",
        "SHIFT d 5",
        "QUERY d 0 300",
        "STATS d",
    ])


def stress_cases():
    lines = []
    for index in range(8):
        lines.append("LOAD s%d %d 24 500" % (index, 910000 + index))
    loads = 8
    counter = 0
    while counter < 600:
        kind = counter % 9
        track = "s" + str(RNG.randrange(0, 8))
        if kind == 0 or kind == 1:
            start = RNG.randrange(0, 200000)
            length = RNG.randrange(50, 2000)
            lines.append("CUE " + track + " " + str(start) + " " + str(start + length) + " " + str(RNG.randrange(1, 1000000)))
        elif kind == 2 or kind == 3:
            lines.append("QUERY " + track + " " + str(RNG.randrange(0, 150000)) + " " + str(RNG.randrange(150000, 300000)))
        elif kind == 4:
            lines.append("SHIFT " + track + " " + str(RNG.randrange(-500, 500)))
        elif kind == 5:
            lines.append("DRIFT " + track + " " + str(RNG.randrange(5000, 20001)))
        elif kind == 6:
            lines.append("STATS " + track)
        elif kind == 7:
            lines.append("TOP " + str(RNG.randrange(1, 6)))
        else:
            lines.append("UNDO")
        counter += 1
        if loads < 6 and counter % 50 == 0:
            lines.append("DROP " + track)
            lines.append("LOAD " + "x" + str(loads) + " " + str(920000 + loads) + " 30 10")
            loads += 1
    lines.append("TOP 8")
    lines.append("INFO")
    emit("19_stress_scale", "stress", "600 deterministic mixed commands across eight tracks", lines)

    churn = []
    for index in range(3):
        churn.append("LOAD c%d %d 60 20" % (index, 930000 + index))
    for index in range(200):
        track = "c" + str(index % 3)
        kind = index % 10
        if kind < 4:
            start = (index * 37) % 50000
            churn.append("CUE " + track + " " + str(start) + " " + str(start + 100 + index) + " " + str(index + 1))
        elif kind == 4:
            churn.append("SHIFT " + track + " " + str((index % 41) - 20))
        elif kind == 5:
            churn.append("DRIFT " + track + " " + str(9000 + (index % 7) * 500))
        elif kind == 6:
            churn.append("QUERY " + track + " " + str(index) + " " + str(index + 900))
        elif kind == 7:
            churn.append("UNDO")
        elif kind == 8:
            churn.append("STATS " + track)
        else:
            churn.append("DROP " + track)
            churn.append("UNDO")
            churn.append("TOP 3")
    churn.append("INFO")
    emit("20_stress_adversarial_churn", "stress", "Interleaved add, update, drop, undo and query churn", churn)


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest_path = os.path.join(ROOT, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(MANIFEST, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated", len(MANIFEST["cases"]), "cases")


if __name__ == "__main__":
    main()
