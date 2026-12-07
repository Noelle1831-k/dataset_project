"""Generate deterministic semantic-preservation cases and the test manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 2026


def write_case(cid, tag, description, lines):
    text = ""
    if lines:
        text = "\n".join(lines) + "\n"
    (CASES / (cid + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale(rng):
    lines = ["SEED 777"]
    for index in range(6):
        classes = ("ulds", "uld", "ld", "uds", "ul", "ds")[index]
        lines.append("ADD p%d %d %s %d" % (index, 8 + index, classes, index % 2))
    passwords = ["Ab3!xy", "Z9_q", "aB12", "QwErTy", "mN0p", "X7!z"]
    while len(lines) < 610:
        choice = rng.randrange(10)
        name = "p%d" % rng.randrange(6)
        if choice == 0:
            lines.append("ADD p%d %d ulds %d" % (rng.randrange(6), rng.randrange(4, 20), rng.randrange(2)))
        elif choice == 1:
            lines.append("UPDATE %s %d uld %d" % (name, rng.randrange(4, 25), rng.randrange(2)))
        elif choice == 2:
            lines.append("GEN %s %d" % (name, rng.randrange(1, 4)))
        elif choice == 3:
            lines.append("CHECK " + passwords[rng.randrange(len(passwords))])
        elif choice == 4:
            lines.append("LIST " + ("all", "u", "l", "d", "s", "clean")[rng.randrange(6)])
        elif choice == 5:
            lines.append("RANK %d" % rng.randrange(1, 7))
        elif choice == 6:
            lines.append("DEL " + name)
        elif choice == 7:
            lines.append("UNDO")
        elif choice == 8:
            lines.append("SEED %d" % rng.randrange(1000, 999999))
        else:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("QUIT")
    return lines


def churn():
    lines = ["SEED 99"]
    for index in range(55):
        name = "ch%d" % (index % 10)
        lines.append("ADD %s %d ulds %d" % (name, 6 + (index % 9), index % 2))
        lines.append("UPDATE %s %d uld %d" % (name, 10 + (index % 7), index % 2))
        lines.append("GEN %s 2" % name)
        lines.append("LIST u")
        lines.append("RANK 3")
        lines.append("DEL " + name)
        lines.append("UNDO")
        lines.append("UNDO")
        lines.append("GEN %s 1" % name)
        lines.append("STATS")
    lines.append("LIST clean")
    lines.append("QUIT")
    return lines


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    rng = random.Random(SEED)
    entries = []

    entries.append(write_case(
        "01_smoke_basic", "smoke", "Seed, add a profile, generate twice and inspect stats.",
        [
            "SEED 12345",
            "ADD basic 12 uld 0",
            "GEN basic 2",
            "CHECK Ab3!xY9",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "02_smoke_workflow", "smoke", "Create, update, list, rank and undo one transition.",
        [
            "ADD alpha 10 uld 1",
            "UPDATE alpha 16 ulds 0",
            "LIST",
            "GEN alpha 1",
            "RANK 2",
            "UNDO",
            "LIST",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "03_func_add_list", "functional", "Three profiles and every basic list filter.",
        [
            "ADD zeta 8 ld 0",
            "ADD alpha 10 uds 1",
            "ADD Mike_7 12 ul 1",
            "LIST",
            "LIST l",
            "LIST u",
            "LIST clean",
            "LIST s",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "04_func_generation", "functional", "Reset seed reproduces the same generated stream.",
        [
            "SEED 42",
            "ADD mix 10 ulds 0",
            "GEN mix 4",
            "SEED 42",
            "ADD copy 10 ulds 0",
            "GEN copy 4",
            "CHECK A1!bC2?",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "05_func_update_delete", "functional", "Update, regenerate, delete and observe missing generation.",
        [
            "ADD temp 8 ul 0",
            "UPDATE temp 20 ds 1",
            "GEN temp 1",
            "DEL temp",
            "LIST",
            "GEN temp 1",
            "UNDO",
            "LIST",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "06_func_check", "functional", "Strength analyzer across class, ambiguity and repetition cases.",
        [
            "CHECK a",
            "CHECK ABC",
            "CHECK Ab3",
            "CHECK Ab3!",
            "CHECK Aa1!Bb2?",
            "CHECK IIIIII",
            "CHECK 000000",
            "CHECK Il1O0o",
            "CHECK Aa1!Aa1!",
            "CHECK Zz9_",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "07_func_rank", "functional", "Ranking orders capacity descending and names ascending on ties.",
        [
            "ADD n1 8 ld 0",
            "ADD n2 8 ul 0",
            "ADD n3 12 d 0",
            "ADD n4 6 ulds 0",
            "ADD n5 16 s 1",
            "RANK 5",
            "RANK 2",
            "UPDATE n2 20 ulds 0",
            "RANK 3",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "08_func_stats", "functional", "Generated lengths drive mean, lower median, min and max scores.",
        [
            "ADD tiny 4 d 0",
            "ADD large 30 ulds 0",
            "GEN tiny 3",
            "GEN large 2",
            "STATS",
            "GEN large 1",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "09_func_undo", "functional", "Undo restores delete, update and create in reverse order.",
        [
            "ADD red 9 ul 0",
            "ADD blue 11 ds 1",
            "UPDATE red 18 ulds 0",
            "DEL blue",
            "UNDO",
            "LIST",
            "UNDO",
            "LIST",
            "UNDO",
            "LIST",
            "UNDO",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "10_func_cross_state", "functional", "Cross-command profile changes affect later generation and ranking.",
        [
            "SEED 314159",
            "ADD p 7 ul 0",
            "GEN p 3",
            "UPDATE p 24 ulds 1",
            "GEN p 2",
            "RANK 1",
            "UNDO",
            "GEN p 1",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "11_edge_empty", "boundary", "Whitespace-only input reaches EOF without a response.",
        ["", "   ", "\t", ""],
    ))
    entries.append(write_case(
        "12_edge_thresholds", "boundary", "Length, count, flag and rank boundaries on both sides.",
        [
            "SEED 1",
            "ADD len3 3 ul 0",
            "ADD len4 4 ul 0",
            "ADD len128 128 ulds 0",
            "ADD len129 129 ul 0",
            "ADD flagx 9 ul 2",
            "GEN len4 0",
            "GEN len4 1",
            "GEN len4 50",
            "GEN len4 51",
            "RANK 0",
            "RANK 1",
            "RANK 64",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "13_edge_zero_neg_extremes", "boundary", "Zero and negative numeric domains recover without crashing.",
        [
            "SEED 0",
            "SEED -5",
            "SEED 2147483647",
            "ADD z 0 ul 0",
            "ADD z -4 ul 0",
            "ADD z 999 ul 0",
            "GEN z -2",
            "GEN z 100",
            "RANK -1",
            "RANK 999",
            "DEL z",
            "UNDO",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "14_edge_single_and_ties", "boundary", "A single profile and three equal capacities exercise tie order.",
        [
            "ADD a 8 ul 0",
            "ADD b 8 ul 0",
            "ADD c 8 ul 0",
            "GEN a 1",
            "GEN b 1",
            "GEN c 1",
            "RANK 3",
            "CHECK aB3",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "15_cf_early_exits", "control_flow", "Early validation guards, duplicate checks and missing lookups.",
        [
            "ADD 9bad 10 ul 0",
            "ADD 10good 10 ul 0",
            "ADD ok 10 ul 0",
            "ADD ok 1 xx 0",
            "UPDATE absent 10 ul 0",
            "DEL ghost",
            "GEN ok",
            "GEN ok 0",
            "CHECK Ab3!",
            "UNDO",
            "UNDO",
            "LIST",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "16_cf_loop_continue_break", "control_flow", "Repeated generation and filters exercise loop exits and shuffles.",
        [
            "SEED 2718",
            "ADD loop 9 uld 1",
            "GEN loop 3",
            "CHECK pL9!mN4",
            "GEN loop 5",
            "LIST d",
            "LIST clean",
            "RANK 9",
            "UPDATE loop 5 d 0",
            "GEN loop 4",
            "CHECK 13579",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "17_err_syntax_args", "error_handling", "Wrong arity and malformed tokens produce specific errors.",
        [
            "ADD",
            "ADD one",
            "ADD one 10",
            "ADD one 10 ul",
            "UPDATE",
            "DEL",
            "GEN",
            "GEN one",
            "CHECK",
            "LIST all extra",
            "RANK",
            "STATS extra",
            "SEED",
            "FROBNICATE",
            "ADD good 10 ul 0",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "18_err_domain_recovery", "error_handling", "Invalid names and values are followed by successful recovery.",
        [
            "SEED 8080",
            "ADD 10bad 10 ul 0",
            "ADD bad-name 10 ul 0",
            "ADD bad.name 10 ul 0",
            "ADD good 10 q 0",
            "ADD good 10 uu 0",
            "ADD good 10 ul 7",
            "ADD good 2 ul 0",
            "ADD good 10 ul 0",
            "ADD good 10 ul 0",
            "GEN good 1",
            "CHECK has space",
            "UPDATE good 14 ds 1",
            "GEN good 2",
            "DEL nope",
            "LIST clean",
            "STATS",
            "QUIT",
        ],
    ))
    entries.append(write_case(
        "19_stress_scale", "stress", "Over 600 deterministic commands across all routers.",
        stress_scale(rng),
    ))
    entries.append(write_case(
        "20_stress_adversarial_churn", "stress", "Interleaved add/update/generate/delete/undo/query churn.",
        churn(),
    ))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p277_random_password_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
