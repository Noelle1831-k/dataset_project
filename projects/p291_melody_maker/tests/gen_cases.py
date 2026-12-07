"""Deterministic generator for the 22-case Melody Maker semantic suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.dirname(HERE)
CASES = os.path.join(HERE, "cases")

STYLES = ["RAW", "POP", "JAZZ", "FOLK", "CLASSICAL"]
SCALES = {
    "RAW": [0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11],
    "POP": [0, 2, 4, 5, 7, 9, 11],
    "JAZZ": [0, 3, 5, 6, 7, 10],
    "FOLK": [0, 2, 4, 7, 9],
    "CLASSICAL": [0, 2, 3, 5, 7, 8, 11],
}

CASES_LIST = []


def emit(cid, tag, desc, lines):
    if not lines or lines[-1] != "QUIT":
        if tag != "control_flow" or "QUIT" not in lines:
            lines = lines + ["QUIT"]
    text = "\n".join(lines)
    if text.strip():
        text += "\n"
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    CASES_LIST.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


def basic_cases():
    emit(
        "01_smoke_basic",
        "smoke",
        "Load a preset, add two notes, list and summarize",
        [
            "LOAD POP",
            "ADD a1 60 500 100",
            "ADD b2 64 250 80",
            "LIST",
            "STATS",
        ],
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        "Full add/set/copy/rank/undo round trip",
        [
            "LOAD JAZZ",
            "ADD n1 62 480 96",
            "ADD n2 65 320 110",
            "SET n1 vel 120",
            "COPY n2 n3",
            "LIST",
            "RANK 2",
            "STATS",
            "UNDO",
            "STATS",
        ],
    )


def functional_cases():
    lines = []
    for idx, style in enumerate(STYLES):
        lines.append("LOAD " + style)
        root = SCALES[style][0] + 12 * (idx % 3)
        lines.append("ADD %s%d %d %d %d" % (style[:3].lower(), idx + 1, root + 12, 400, 100))
        lines.append("ADD %sx %d %d %d" % (style[:3].lower(), root + 13, 400, 100))
    lines.append("LIST")
    lines.append("STATS")
    lines.append("RANK 4")
    emit("03_func_style_presets", "functional", "Every preset re-scores scale membership", lines)

    emit(
        "04_func_add_set_delete",
        "functional",
        "All three editable fields plus deletion",
        [
            "LOAD FOLK",
            "ADD m1 57 900 64",
            "ADD m2 60 300 100",
            "SET m1 pitch 62",
            "SET m2 dur 250",
            "SET m1 vel 127",
            "LIST",
            "DEL m2",
            "LIST",
            "STATS",
        ],
    )
    emit(
        "05_func_copy_paste_chain",
        "functional",
        "Copies of copies keep pitch/dur/vel and append order",
        [
            "LOAD CLASSICAL",
            "ADD base 55 640 88",
            "COPY base dup1",
            "SET dup1 pitch 57",
            "COPY dup1 dup2",
            "SET dup2 dur 120",
            "COPY dup2 dup3",
            "LIST",
            "RANK 3",
            "UNDO",
            "UNDO",
            "LIST",
        ],
    )
    emit(
        "06_func_undo_stack",
        "functional",
        "Deep undo replay restores order, values and presets",
        [
            "LOAD RAW",
            "ADD u1 40 120 40",
            "ADD u2 41 240 50",
            "SET u2 dur 260",
            "COPY u1 u3",
            "DEL u2",
            "LOAD FOLK",
            "LIST",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "LIST",
            "STATS",
        ],
    )
    emit(
        "07_func_query_window",
        "functional",
        "Inclusive duration windows including exact bounds",
        [
            "ADD q1 60 100 100",
            "ADD q2 62 200 100",
            "ADD q3 64 300 100",
            "ADD q4 65 400 100",
            "LIST 200 300",
            "LIST 100 100",
            "LIST 400 400",
            "LIST 300 200",
            "LIST 0 9",
            "LIST 60001 70000",
        ],
    )
    emit(
        "08_func_ranking_tiebreak",
        "functional",
        "Score ties resolve by ascending identifier",
        [
            "LOAD POP",
            "ADD c1 60 500 100",
            "ADD b3 60 500 100",
            "ADD a2 60 500 100",
            "ADD hi 60 600 100",
            "ADD low 60 100 100",
            "ADD odd 61 500 100",
            "RANK 3",
            "RANK 6",
            "STATS",
        ],
    )
    emit(
        "09_func_stats_median",
        "functional",
        "Odd and even medians plus distinct pitch counting",
        [
            "LOAD JAZZ",
            "ADD s1 60 100 10",
            "ADD s2 60 300 10",
            "STATS",
            "ADD s3 67 500 10",
            "STATS",
            "ADD s4 64 700 10",
            "ADD s5 64 900 10",
            "STATS",
            "DEL s5",
            "STATS",
        ],
    )
    emit(
        "10_func_cross_state",
        "functional",
        "Ranking reacts to preset swaps and rollbacks",
        [
            "LOAD RAW",
            "ADD k1 61 1000 100",
            "ADD k2 60 1000 100",
            "RANK 2",
            "LOAD POP",
            "RANK 2",
            "STATS",
            "UNDO",
            "RANK 2",
            "SET k1 dur 1200",
            "RANK 1",
            "DEL k1",
            "LIST",
        ],
    )


def boundary_cases():
    emit("11_edge_empty", "boundary", "Whitespace-only input terminates cleanly", ["   ", "\t", "", "  \t  "])
    emit(
        "12_edge_thresholds",
        "boundary",
        "Exact min/max boundaries for pitch, duration, velocity and k",
        [
            "ADD p0 0 10 1",
            "ADD p1 127 60000 127",
            "ADD d9 60 9 100",
            "ADD d10 60 10 100",
            "ADD d11 60 11 100",
            "ADD d59999 60 59999 100",
            "ADD d60000 60 60000 100",
            "ADD d60001 60 60001 100",
            "ADD v0 60 100 0",
            "ADD v1 60 100 1",
            "ADD v128 60 100 128",
            "ADD hi128 128 100 100",
            "ADD neg -1 100 100",
            "LIST",
            "RANK 1",
            "RANK 2",
            "RANK 100",
            "STATS",
        ],
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Signed literals, leading zeros and oversized integers",
        [
            "ADD z0 0 10 1",
            "ADD zeros 007 0100 007",
            "SET z0 dur -5",
            "SET z0 pitch -0",
            "SET z0 vel +100",
            "ADD huge 99999999 100 100",
            "ADD huge2 60 99999999 100",
            "ADD zeroVel 60 100 -0",
            "ADD plusAll +60 +100 +100",
            "LIST",
            "RANK 2",
            "STATS",
        ],
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        "One-note state then a perfect three-way score tie",
        [
            "ADD solo 60 1000 100",
            "LIST",
            "RANK 5",
            "STATS",
            "UNDO",
            "LIST",
            "STATS",
            "RANK 2",
            "ADD c1 60 500 100",
            "ADD a3 60 500 100",
            "ADD b2 60 500 100",
            "RANK 3",
            "RANK 1",
        ],
    )


def control_cases():
    emit(
        "15_cf_early_exits",
        "control_flow",
        "Guard clauses reject bad arity before touching state; QUIT stops the loop",
        [
            "ADD",
            "ADD x1",
            "SET x9 dur 100",
            "DEL",
            "COPY x1",
            "RANK -1",
            "LOAD",
            "LIST 5",
            "STATS extra",
            "ADD n1 60 400 100",
            "LIST",
            "QUIT",
            "ADD after_quit 60 100 100",
            "STATS",
        ],
    )
    lines = []
    for i in range(18):
        pitch = 48 + (i % 12)
        dur = 120 + (i % 5) * 60
        vel = 40 + (i % 7) * 10
        lines.append("ADD L%d %d %d %d" % (i, pitch, dur, vel))
        if i % 4 == 3:
            lines.append("SET L%d dur %d" % (i - 1, dur + 30))
        if i % 5 == 2:
            lines.append("ADD L%d %d %d %d" % (i - 2, pitch, dur, vel))
        if i % 6 == 5:
            lines.append("DEL L%d" % (i - 3))
    lines += ["LIST", "RANK 5", "STATS", "UNDO", "UNDO", "UNDO", "LIST", "STATS"]
    emit("16_cf_loop_continue_break", "control_flow", "Interleaved loop of adds, edits, duplicate rejects and deletes", lines)


def error_cases():
    emit(
        "17_err_syntax_args",
        "error_handling",
        "Wrong arity, bad identifiers, bad integers and unknown commands",
        [
            "ADD a 60 100",
            "ADD a 60 100 100 7",
            "SET a dur",
            "SET a",
            "DEL",
            "COPY a",
            "COPY a b c",
            "LOAD POP extra",
            "LIST 1 2 3",
            "RANK 1 2",
            "RANK abc",
            "STATS x",
            "UNDO 1",
            "ADD 1a 60 100 100",
            "ADD a_b 60 100 100",
            "ADD -x 60 100 100",
            "ADD abcdefghijklmnop 60 100 100",
            "FOO",
            "LIST",
            "STATS",
        ],
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        "Domain rejections followed by valid recovery and undo arithmetic",
        [
            "LOAD NOPE",
            "ADD n1 200 100 100",
            "ADD n1 60 5 100",
            "ADD n1 60 100 200",
            "ADD n1 60 100 100",
            "ADD n1 61 100 100",
            "UNDO",
            "LIST",
            "UNDO",
            "ADD n2 61 200 50",
            "SET n2 tempo 3",
            "SET n2 dur 5",
            "SET ghost dur 100",
            "DEL ghost",
            "COPY ghost n3",
            "COPY n2 n2",
            "LIST",
            "UNDO",
            "STATS",
        ],
    )
    emit(
        "21_err_undo_after_failure",
        "error_handling",
        "Failed edits never consume undo history",
        [
            "LOAD FOLK",
            "ADD f1 64 300 90",
            "SET f1 pitch 300",
            "SET f1 nope 1",
            "SET f1 dur abc",
            "SET missing dur 100",
            "COPY f1 f1",
            "COPY missing f2",
            "UNDO",
            "UNDO",
            "LIST",
            "STATS",
            "UNDO",
            "UNDO",
        ],
    )


def stress_cases():
    rng = random.Random(2026)
    lines = []
    live = []
    counter = 0
    for step in range(600):
        roll = rng.randrange(100)
        if roll < 58 or len(live) < 3:
            counter += 1
            sid = "n%d" % counter
            pitch = rng.randrange(0, 128)
            dur = rng.randrange(10, 60001)
            vel = rng.randrange(1, 128)
            lines.append("ADD %s %d %d %d" % (sid, pitch, dur, vel))
            live.append(sid)
        elif roll < 78:
            sid = live[rng.randrange(len(live))]
            field = ("pitch", "dur", "vel")[rng.randrange(3)]
            value = rng.randrange(0, 130) if field == "pitch" else rng.randrange(1, 60001)
            lines.append("SET %s %s %d" % (sid, field, value))
            if field == "dur" and value < 10:
                lines.append("STATS")
        elif roll < 88:
            idx = rng.randrange(len(live))
            sid = live[idx]
            live.pop(idx)
            lines.append("DEL " + sid)
        elif roll < 94:
            lines.append("UNDO")
            if len(live) < 2:
                lines.append("LIST")
        elif roll < 97:
            lo = rng.randrange(0, 30000)
            hi = lo + rng.randrange(0, 30000)
            lines.append("LIST %d %d" % (lo, hi))
        else:
            lines.append("RANK %d" % rng.randrange(1, 6))
    lines += ["STATS", "LIST", "RANK 8"]
    emit("19_stress_scale", "stress", "600 deterministic mixed commands over a large orchestration", lines)

    rng2 = random.Random(2026)
    lines = ["LOAD POP"]
    live = []
    counter = 0
    for step in range(420):
        roll = rng2.randrange(100)
        if roll < 40 or not live:
            counter += 1
            sid = "z%d" % counter
            dur = rng2.randrange(10, 20001)
            lines.append("ADD %s %d %d %d" % (sid, 24 + rng2.randrange(0, 96), dur, 1 + rng2.randrange(0, 127)))
            live.append(sid)
        elif roll < 62:
            sid = live[rng2.randrange(len(live))]
            field = ("pitch", "dur", "vel")[rng2.randrange(3)]
            if field == "pitch":
                lines.append("SET %s pitch %d" % (sid, rng2.randrange(0, 128)))
            elif field == "dur":
                lines.append("SET %s dur %d" % (sid, rng2.randrange(10, 60001)))
            else:
                lines.append("SET %s vel %d" % (sid, rng2.randrange(1, 128)))
        elif roll < 72:
            sid = live[rng2.randrange(len(live))]
            lines.append("COPY %s p%d" % (sid, counter + 1))
            counter += 1
            live.append("p%d" % counter)
        elif roll < 82:
            idx = rng2.randrange(len(live))
            lines.append("DEL " + live[idx])
            live.pop(idx)
        elif roll < 90:
            lines.append("UNDO")
        elif roll < 95:
            lines.append("RANK %d" % rng2.randrange(1, 7))
        else:
            lines.append("LOAD " + STYLES[rng2.randrange(len(STYLES))])
    lines += ["STATS", "RANK 10", "LIST 100 5000", "STATS"]
    emit("20_stress_adversarial_churn", "stress", "Interleaved copy/delete/undo/preset churn with wide pitch spread", lines)


def main():
    os.makedirs(CASES, exist_ok=True)
    for name in os.listdir(CASES):
        if name.endswith(".in") or name.endswith(".out"):
            os.remove(os.path.join(CASES, name))
    basic_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p291_melody_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": sorted(CASES_LIST, key=lambda c: c["id"]),
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("generated %d cases" % len(CASES_LIST))


if __name__ == "__main__":
    main()
