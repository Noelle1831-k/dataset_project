#!/usr/bin/env python3
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(2026)
CASES.mkdir(parents=True, exist_ok=True)
records = []


def add_case(case_id, tag, lines, description):
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    records.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "CONFIG 128 50 4",
    "ADD kick1 kick 0 100",
    "ADD snare1 snare 4 90",
    "STATS",
    "RANK 2",
    "QUERY * 0 4",
    "QUIT",
], "Configure transport, add two hits, query and rank them.")

add_case("02_smoke_workflow", "smoke", [
    "CONFIG 96 60 8",
    "ADD h1 kick 0 110",
    "ADD h2 hat 2 64",
    "ADD h3 clap 8 96",
    "SET h2 vel 72",
    "QUERY * 0 8",
    "RANK 3",
    "STATS",
    "DEL h1",
    "UNDO",
    "STATS",
], "A short end-to-end edit with update, delete and undo.")

add_case("03_func_all_commands", "functional", [
    "CONFIG 100 40 8",
    "ADD a1 kick 0 100",
    "ADD a2 snare 4 90",
    "ADD a3 hat 2 60",
    "SET a1 vel 110",
    "SET a2 sound clap",
    "QUERY * 0 8",
    "RANK 3",
    "STATS",
    "DEL a3",
    "QUERY * 0 8",
    "UNDO",
    "QUERY * 0 8",
    "UNDO",
    "STATS",
], "Every command exercised in a single stateful session.")

add_case("04_func_query_filters", "functional", [
    "ADD ka kick 8 80",
    "ADD kb kick 8 120",
    "ADD kc kick 8 80",
    "ADD s1 snare 4 90",
    "ADD s2 snare 16 30",
    "ADD h1 hat 1 70",
    "QUERY * 4 16",
    "QUERY kick 8 8",
    "QUERY snare 0 63",
    "QUERY hat 4 8",
    "QUERY * 32 40",
], "Sound filters, inclusive ranges, empty matches and multi-key ordering.")

add_case("05_func_ranking_ties", "functional", [
    "CONFIG 120 50 2",
    "ADD r1 kick 0 90",
    "ADD r2 kick 1 90",
    "ADD r3 hat 32 90",
    "ADD r4 snare 2 50",
    "ADD r5 clap 63 127",
    "ADD r6 tom 8 90",
    "RANK 3",
    "RANK 100",
    "CONFIG 140 80 8",
    "RANK 4",
], "Top-K truncation, shared scores and deterministic id tie-breaking.")

add_case("06_func_undo_add", "functional", [
    "ADD u1 kick 0 100",
    "ADD u2 snare 4 80",
    "ADD u3 hat 8 60",
    "ADD u4 tom 12 40",
    "STATS",
    "UNDO",
    "UNDO",
    "QUERY * 0 63",
    "STATS",
    "UNDO",
    "UNDO",
    "UNDO",
    "RANK 2",
], "Reverse four ADD transitions and then exhaust the undo stack.")

add_case("07_func_undo_set_del", "functional", [
    "ADD z1 kick 0 100",
    "SET z1 step 8",
    "SET z1 vel 120",
    "SET z1 sound snare",
    "QUERY * 0 63",
    "DEL z1",
    "STATS",
    "UNDO",
    "QUERY * 0 63",
    "UNDO",
    "QUERY * 0 63",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
], "Undo DEL and a chain of field updates, restoring old snapshots.")

add_case("08_func_config_recalc", "functional", [
    "ADD c1 kick 0 100",
    "ADD c2 kick 3 100",
    "ADD c3 snare 7 100",
    "ADD c4 hat 15 100",
    "STATS",
    "RANK 4",
    "CONFIG 60 0 16",
    "RANK 4",
    "CONFIG 300 100 1",
    "RANK 4",
    "QUERY * 0 63",
    "STATS",
], "Transport changes alter ranking scores but not stored hits or stats.")

add_case("09_func_cross_state", "functional", [
    "ADD x1 kick 0 100",
    "ADD x2 snare 4 90",
    "SET x1 sound clap",
    "DEL x2",
    "ADD x2 tom 12 70",
    "QUERY * 0 63",
    "UNDO",
    "UNDO",
    "UNDO",
    "QUERY * 0 63",
    "SET x1 step 5",
    "ADD x3 hat 5 100",
    "DEL x1",
    "ADD x1 kick 1 111",
    "QUERY * 0 63",
    "STATS",
], "Id reuse, re-add after delete and cross-command state transitions.")

add_case("10_func_lifo_mixed", "functional", [
    "ADD m1 kick 0 100",
    "SET m1 vel 110",
    "ADD m2 snare 4 90",
    "DEL m1",
    "UNDO",
    "UNDO",
    "QUERY * 0 63",
    "SET m2 step 9",
    "UNDO",
    "DEL m2",
    "UNDO",
    "ADD m3 hat 2 66",
    "UNDO",
    "STATS",
    "UNDO",
    "QUERY * 0 63",
], "Strict LIFO replay across ADD, SET, DEL and repeated ids.")

add_case("11_edge_empty", "boundary", "\n   \n\t\nQUIT\n", "Empty and whitespace-only input with an explicit exit.")

add_case("12_edge_thresholds", "boundary", [
    "CONFIG 40 0 1",
    "ADD e1 kick 0 1",
    "ADD e2 snare 63 127",
    "QUERY e1 0 0",
    "QUERY e2 63 63",
    "SET e1 vel 127",
    "SET e2 step 0",
    "RANK 2",
    "STATS",
    "CONFIG 39 0 1",
    "CONFIG 300 101 1",
    "CONFIG 300 100 16",
    "ADD e3 hat 0 0",
    "ADD e4 hat 64 127",
], "Exact minimum and maximum boundaries plus just-outside errors.")

add_case("13_edge_zero_neg_extremes", "boundary", [
    "STATS",
    "RANK 0",
    "RANK 100",
    "UNDO",
    "ADD v1 kick -1 100",
    "ADD v2 kick 0 0",
    "ADD v3 kick 64 127",
    "QUERY * 5 2",
    "QUERY * -1 63",
    "CONFIG 120 50 4",
    "STATS",
], "Empty statistics, zero/negative values and extreme range violations.")

add_case("14_edge_single_and_ties", "boundary", [
    "ADD one kick 0 100",
    "STATS",
    "RANK 1",
    "ADD two kick 2 100",
    "ADD three snare 3 100",
    "ADD four hat 8 100",
    "QUERY * 0 63",
    "STATS",
    "RANK 4",
    "SET one vel 1",
    "STATS",
], "Single hit, equal ranking scores and odd/even median behavior.")

add_case("15_cf_early_exits", "control_flow", [
    "BOGUS one two",
    "ADD bad id with space",
    "",
    "CONFIG 200 1 2",
    "ADD keep kick 4 77",
    "STATS",
    "QUIT",
    "ADD ignored snare 8 99",
    "STATS",
    "RANK 1",
], "Early QUIT stops the loop; later commands must never execute.")

add_case("16_cf_loop_continue_break", "control_flow", [
    "QUERY * 0 63",
    "RANK 2",
    "STATS",
    "ADD q1 kick 0 90",
    "UNKNOWN extra args",
    "ADD q2 snare 4 80",
    "SET missing vel 99",
    "ADD q3 hat 8 70",
    "QUERY * 0 8",
    "CONFIG 175 25 3",
    "RANK 3",
    "DEL q2",
    "UNDO",
    "STATS",
    "QUERY * 0 2",
    "RANK 0",
    "ADD q4 tom 12 60",
    "QUERY * 12 12",
], "Errors interleaved with valid commands, exercising continue/break flows.")

add_case("17_err_syntax_args", "error_handling", [
    "CONFIG",
    "CONFIG 120 50 4 extra",
    "ADD only_id",
    "ADD a1 kick x 90",
    "SET a1",
    "SET a1 tone 99",
    "QUERY * 0",
    "RANK",
    "STATS extra",
    "NOPE",
    "CONFIG 120 50 4",
    "ADD good kick 0 100",
    "SET good vel 101",
    "QUERY * 0 63",
    "STATS",
], "Malformed arity, numeric syntax, field names and unknown commands, then recovery.")

add_case("18_err_domain_recovery", "error_handling", [
    "ADD d1 kick 0 100",
    "ADD d1 kick 1 90",
    "DEL missing",
    "SET missing step 4",
    "CONFIG 301 50 4",
    "ADD d2 kick 63 128",
    "ADD d3 KICK 0 100",
    "ADD bad-id kick 0 100",
    "QUERY loud 0 63",
    "UNDO",
    "QUERY * 0 63",
    "SET d1 step 5",
    "ADD d2 snare 6 80",
    "STATS",
], "Domain errors are non-fatal and valid recovery keeps state consistent.")

def stress_lines(seed, count):
    rng = random.Random(seed)
    ids = [f"s{i}" for i in range(1, 41)]
    sounds = ["kick", "snare", "hat", "clap", "tom"]
    out = ["CONFIG 120 50 4"]
    for i in range(1, 21):
        out.append(f"ADD s{i} {sounds[i % len(sounds)]} {(i * 3) % 64} {40 + (i * 4) % 80}")
    while len(out) < count:
        op = rng.randrange(100)
        if op < 25:
            ident = rng.choice(ids)
            out.append(f"ADD {ident} {rng.choice(sounds)} {rng.randrange(64)} {rng.randrange(1, 128)}")
        elif op < 42:
            ident = rng.choice(ids)
            field = rng.choice(["sound", "step", "vel"])
            value = rng.choice(sounds) if field == "sound" else (
                str(rng.randrange(64)) if field == "step" else str(rng.randrange(1, 128)))
            out.append(f"SET {ident} {field} {value}")
        elif op < 54:
            out.append(f"DEL {rng.choice(ids)}")
        elif op < 66:
            out.append("UNDO")
        elif op < 79:
            sound = rng.choice(sounds + ["*"])
            low = rng.randrange(64)
            high = rng.randrange(low, 64)
            out.append(f"QUERY {sound} {low} {high}")
        elif op < 91:
            out.append(f"RANK {rng.randrange(1, 101)}")
        elif op < 97:
            out.append("STATS")
        else:
            out.append(f"CONFIG {rng.randrange(40, 301)} {rng.randrange(101)} {rng.randrange(1, 17)}")
    out.append("STATS")
    out.append("QUIT")
    return out[:count] + ["STATS", "QUIT"]


add_case("19_stress_scale", "stress", stress_lines(2027, 700),
        "Seven hundred deterministic mixed operations over a saturated id pool.")

churn = ["CONFIG 144 70 6"]
for i in range(1, 25):
    churn.append(f"ADD k{i} {['kick', 'snare', 'hat'][i % 3]} {i % 64} {30 + i * 3}")
for step in range(1, 621):
    if step % 11 == 0:
        churn.append(f"UNDO")
    elif step % 7 == 0:
        churn.append(f"DEL k{(step % 24) + 1}")
    elif step % 5 == 0:
        churn.append(f"ADD k{(step % 24) + 1} tom {step % 64} {20 + (step * 5) % 100}")
    elif step % 3 == 0:
        churn.append(f"QUERY {['kick', 'snare', 'hat', '*'][step % 4]} {step % 20} {20 + step % 40}")
    else:
        churn.append(f"SET k{(step % 24) + 1} vel {1 + (step * 7) % 127}")
churn.extend(["RANK 20", "STATS", "UNKNOWN churn", "QUIT"])
add_case("20_stress_adversarial_churn", "stress", churn,
        "Six hundred-plus interleaved add/update/delete/undo/query transitions.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p292_music_beatmaker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(records)} cases")
