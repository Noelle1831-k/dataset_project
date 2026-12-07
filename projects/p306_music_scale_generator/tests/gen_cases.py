"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

MAJOR = "0,2,4,5,7,9,11"
MINOR = "0,2,3,5,7,8,10"
PENTA = "0,2,4,7,9"
BLUES = "0,3,5,6,7,10"
DORIAN = "0,2,3,5,7,9,10"
WHOLE = "0,2,4,6,8,10"
HARM = "0,2,3,5,7,8,11"
CHROM = "0,1,2,3,4,5,6,7,8,9,10,11"

SPECS = []


def case(cid, tag, desc, lines):
    text = ""
    if lines:
        text = "\n".join(lines) + "\n"
    SPECS.append({"id": cid, "tag": tag, "desc": desc, "text": text})


def stress_scale(total=600):
    rng = random.Random(2026)
    lines = []
    alive = []
    roots = [0, 2, 4, 5, 7, 9, 11]
    pool = [MAJOR, MINOR, PENTA, BLUES, DORIAN, WHOLE, HARM, CHROM]
    counter = 0
    while len(lines) < total:
        roll = rng.randrange(100)
        if roll < 50 or not alive:
            cid = "s" + str(counter)
            counter += 1
            lines.append("DEFINE " + cid + " " + str(rng.choice(roots)) + " " + rng.choice(pool))
            alive.append(cid)
            continue
        if roll < 60:
            cid = rng.choice(alive)
            lines.append("UPDATE " + cid + " " + str(rng.choice(roots)) + " " + rng.choice(pool))
        elif roll < 68:
            cid = rng.choice(alive)
            lines.append("DELETE " + cid)
            alive.remove(cid)
        elif roll < 78:
            lines.append("UNDO " + str(rng.randint(1, 4)))
        elif roll < 92:
            cid = rng.choice(alive)
            lines.append("NOTES " + cid + " " + str(rng.randint(1, 3)))
        elif roll < 96:
            lines.append("RANK " + str(rng.randint(1, 12)))
        elif roll < 99:
            lines.append("STATS")
        else:
            lines.append("DEFINE " + rng.choice(alive) + " " + str(rng.choice(roots)) + " " + rng.choice(pool))
    return lines


def stress_churn(total=600):
    rng = random.Random(77)
    lines = []
    ids = ["a" + str(index) for index in range(8)]
    pool = [MAJOR, MINOR, PENTA, BLUES, DORIAN, WHOLE, HARM, CHROM]
    while len(lines) < total:
        roll = rng.randrange(100)
        cid = rng.choice(ids)
        if roll < 40:
            lines.append("DEFINE " + cid + " " + str(rng.randrange(12)) + " " + rng.choice(pool))
        elif roll < 62:
            lines.append("UPDATE " + cid + " " + str(rng.randrange(12)) + " " + rng.choice(pool))
        elif roll < 76:
            lines.append("DELETE " + cid)
        elif roll < 88:
            lines.append("UNDO " + str(rng.randint(1, 3)))
        elif roll < 96:
            lines.append("NOTES " + cid + " " + str(rng.randint(1, 2)))
        else:
            lines.append("STATS")
    return lines


case("01_smoke_basic", "smoke", "define two scales and read stats", [
    "DEFINE c_major 0 " + MAJOR,
    "DEFINE a_minor 9 " + MINOR,
    "STATS",
    "NOTES c_major 1",
    "RANK 2",
])

case("02_smoke_workflow", "smoke", "create, update, delete, undo, query", [
    "DEFINE penta 2 " + PENTA,
    "NOTES penta 2",
    "UPDATE penta 7 " + PENTA,
    "NOTES penta 1",
    "DELETE penta",
    "STATS",
    "UNDO 1",
    "STATS",
    "RANK 3",
])

case("03_func_def_notes", "functional", "note spelling across octave and C boundary", [
    "DEFINE b_scale 11 " + MAJOR,
    "DEFINE f_sharp 6 " + PENTA,
    "DEFINE c_scale 0 " + CHROM,
    "NOTES b_scale 3",
    "NOTES f_sharp 2",
    "NOTES c_scale 1",
    "STATS",
])

case("04_func_update", "functional", "update changes root, pattern and span", [
    "DEFINE mix 4 " + PENTA,
    "NOTES mix 2",
    "UPDATE mix 9 " + MINOR,
    "NOTES mix 2",
    "UPDATE mix 0 " + CHROM,
    "RANK 5",
    "STATS",
])

case("05_func_delete_undo", "functional", "delete removes entity, undo restores it", [
    "DEFINE keep 0 " + MAJOR,
    "DEFINE gone 7 " + DORIAN,
    "DELETE gone",
    "NOTES gone 1",
    "STATS",
    "UNDO 1",
    "NOTES gone 1",
    "STATS",
])

case("06_func_undo_deep", "functional", "multi-step undo across create, update and delete", [
    "DEFINE one 0 " + MAJOR,
    "DEFINE two 2 " + MINOR,
    "UPDATE one 5 " + PENTA,
    "DEFINE three 9 " + BLUES,
    "DELETE two",
    "UPDATE three 0 " + WHOLE,
    "UNDO 4",
    "STATS",
    "RANK 4",
    "UNDO 2",
    "STATS",
])

case("07_func_rank_ties", "functional", "equal scores fall back to span then id", [
    "DEFINE zz 1 " + "0,2,4,7,9",
    "DEFINE aa 3 " + "0,2,5,7,9",
    "DEFINE mm 5 " + "0,4,6,8,10",
    "DEFINE nn 7 " + "0,1,3,5,7,9,11",
    "RANK 4",
    "RANK 9",
    "RANK 1",
])

case("08_func_stats_median", "functional", "median flips between odd and even counts", [
    "DEFINE s1 0 " + MAJOR,
    "DEFINE s2 1 " + PENTA,
    "DEFINE s3 2 " + WHOLE,
    "STATS",
    "DEFINE s4 3 " + "0,5",
    "STATS",
    "DELETE s4",
    "STATS",
])

case("09_func_rank_filter", "functional", "root filtered ranking and empty candidate set", [
    "DEFINE a 2 " + MAJOR,
    "DEFINE b 2 " + PENTA,
    "DEFINE c 2 " + BLUES,
    "DEFINE d 5 " + MINOR,
    "RANK 4 2",
    "RANK 2 5",
    "RANK 3 1",
    "RANK 2 12",
])

case("10_func_full_cycle", "functional", "cross command state after mixed transitions", [
    "DEFINE x1 0 " + MAJOR,
    "DEFINE x2 4 " + DORIAN,
    "DEFINE x3 7 " + PENTA,
    "DEFINE x4 9 " + HARM,
    "DEFINE x5 11 " + WHOLE,
    "UPDATE x2 0 " + MINOR,
    "DELETE x5",
    "NOTES x2 2",
    "UNDO 1",
    "UPDATE x1 2 " + BLUES,
    "RANK 6",
    "STATS",
    "NOTES x1 2",
    "STATS",
])

case("11_edge_empty", "boundary", "blank and whitespace only input", [
    "",
    "   ",
    "\t\t",
    "",
])

case("12_edge_thresholds", "boundary", "exact range boundaries for root, pattern, octaves, k, undo", [
    "DEFINE lo 0 " + "0",
    "DEFINE hi 11 " + CHROM,
    "DEFINE bad_root_hi 12 " + MAJOR,
    "DEFINE bad_root_lo -1 " + MAJOR,
    "NOTES lo 1",
    "NOTES lo 6",
    "NOTES hi 6",
    "NOTES hi 0",
    "NOTES hi 7",
    "DEFINE wide 3 0,1,2,3,4,5,6,7,8,9,10,11,12",
    "DEFINE off12 3 0,12",
    "RANK 1",
    "RANK 64",
    "RANK 65",
    "RANK 0",
    "UNDO 5",
    "STATS",
])

case("13_edge_zero_neg_extremes", "boundary", "zero values, negatives, integer magnitude cap", [
    "DEFINE zer 0 0",
    "NOTES zer 2",
    "DEFINE neg_root -0 " + PENTA,
    "DEFINE neg_pat 4 0,-1",
    "DEFINE neg_lead 4 -3,-2",
    "DEFINE big 4 999999999",
    "DEFINE bigger 4 1000000000",
    "DEFINE mid 5 " + "0,2,4",
    "NOTES mid 1",
    "STATS",
    "RANK 2 0",
])

case("14_edge_single_and_ties", "boundary", "single degree scales and identical score pairs", [
    "DEFINE single 0 0",
    "DEFINE single2 7 0",
    "DEFINE pair 2 0,1",
    "DEFINE pair2 4 0,6",
    "RANK 4",
    "NOTES single 3",
    "STATS",
])

case("15_cf_early_exits", "control_flow", "guard clauses, QUIT mid stream and trailing junk", [
    "DEFINE early 0 " + MAJOR,
    "STATS",
    "   ",
    "QUIT",
    "DEFINE late 3 " + PENTA,
    "STATS",
])

case("16_cf_loop_continue_break", "control_flow", "octave expansion skipping out of range notes", [
    "DEFINE top 11 " + CHROM,
    "DEFINE wide 10 " + "0,1,2,3,4,5,6,7,8,9,10,11",
    "NOTES top 6",
    "NOTES wide 6",
    "NOTES wide 5",
    "DEFINE dense 9 " + "0,3,5,7,9,11",
    "NOTES dense 6",
    "RANK 2",
])

case("17_err_syntax_args", "error_handling", "bad verbs, arity and identifiers then recovery", [
    "FOO",
    "DEFINE",
    "DEFINE only_id",
    "DEFINE only_id 3",
    "DEFINE extra 3 " + PENTA + " tail",
    "STATS now",
    "NOTES",
    "RANK",
    "RANK 2 3 4",
    "DEFINE 9abc 0 " + MAJOR,
    "DEFINE Abc 0 " + MAJOR,
    "DEFINE abc-def 0 " + MAJOR,
    "DEFINE abc_def 0 " + MAJOR,
    "DEFINE ok 0 " + MAJOR,
    "NOTES ok 1",
    "STATS",
])

case("18_err_domain_recovery", "error_handling", "domain violations followed by valid commands", [
    "DEFINE dup 0 " + MAJOR,
    "DEFINE dup 1 " + MINOR,
    "UPDATE ghost 0 " + MAJOR,
    "DELETE ghost",
    "DEFINE rev 0 0,4,2",
    "DEFINE nozero 0 2,4,6",
    "DEFINE outr 0 0,12",
    "DEFINE empty 0 ,",
    "DEFINE alpha 0 0,a,4",
    "UNDO 1",
    "UNDO 1",
    "UNDO 2",
    "NOTES ghost 1",
    "RANK 1",
    "DEFINE rec 2 " + DORIAN,
    "UPDATE rec 5 " + HARM,
    "STATS",
    "UNDO 3",
    "STATS",
])

case("19_stress_scale", "stress", "600 command scale run", stress_scale())

case("20_stress_adversarial_churn", "stress", "600 interleaved churn commands", stress_churn())

case("21_edge_id_limits", "boundary", "identifier length and character rules", [
    "DEFINE a 0 " + MAJOR,
    "DEFINE a1_b2 1 " + MINOR,
    "DEFINE abcdefghijkl 2 " + PENTA,
    "DEFINE abcdefghijklm 3 " + MAJOR,
    "DEFINE _lead 0 " + MAJOR,
    "DEFINE upper 0 " + MAJOR,
    "DEFINE Upper 0 " + MAJOR,
    "DEFINE with-dash 0 " + MAJOR,
    "DEFINE good_1 4 " + BLUES,
    "STATS",
    "RANK 64",
])

case("22_cf_case_verbs", "control_flow", "verb case folding with case sensitive identifiers", [
    "define low 0 " + MAJOR,
    "Define low2 2 " + MINOR,
    "dEfInE low3 4 " + PENTA,
    "notes low 2",
    "Notes low2 1",
    "rank 3",
    "stats",
    "StAtS",
    "update low3 7 " + WHOLE,
    "undo",
    "quit",
    "DEFINE never 0 " + MAJOR,
])


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p306_music_scale_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for spec in SPECS:
        name = spec["id"] + ".in"
        path = os.path.join(CASES_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(spec["text"])
        manifest["cases"].append({
            "id": spec["id"],
            "tag": spec["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + spec["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": spec["desc"],
        })
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases written:", len(SPECS))


if __name__ == "__main__":
    main()
