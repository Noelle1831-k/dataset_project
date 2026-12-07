"""Deterministic generator for the caption engine semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(2026)


def words(count, length, prefix="w"):
    """Build count distinct-ish words of an exact length."""
    out = []
    for i in range(count):
        stem = prefix + str(i)
        if len(stem) >= length:
            out.append(stem[:length])
        else:
            out.append(stem + "x" * (length - len(stem)))
    return out


def add_case(cases, cid, tag, description, lines):
    text = "\n".join(lines)
    if text:
        text += "\n"
    cases.append(
        {"id": cid, "tag": tag, "description": description, "input": text}
    )


def build_cases():
    cases = []

    add_case(
        cases, "01_smoke_basic", "smoke",
        "single asset add, segment, generate, list, top, stats, undo, delete",
        [
            "ADD v1 5000 en 9500",
            "SEG v1 0 1000 hello world from the caption engine",
            "SEG v1 1200 2400 this is a second caption cue",
            "GEN v1",
            "LIST * 0",
            "TOP 5",
            "STATS",
            "UNDO",
            "DEL v1",
            "UNDO",
            "QUIT",
        ],
    )

    add_case(
        cases, "02_smoke_workflow", "smoke",
        "three languages, generation, filtered listing and undo rollback",
        [
            "ADD a1 10000 en 8000",
            "ADD b2 8000 fr 6000",
            "ADD c3 12000 de 10000",
            "SEG a1 0 2000 the quick brown fox jumps over the lazy dog",
            "SEG a1 2500 4000 deterministic captions are generated locally",
            "SEG b2 0 1500 bonjour le monde",
            "SEG c3 0 3000 ein kurzer satz fuer die untertitel",
            "GEN a1",
            "GEN b2",
            "LIST en 0",
            "LIST fr 1000",
            "TOP 3",
            "STATS",
            "UNDO",
            "STATS",
        ],
    )

    add_case(
        cases, "03_func_seg_order", "functional",
        "segments inserted out of order are sorted and adjacent spans allowed",
        [
            "ADD s1 9000 en 7000",
            "SEG s1 3000 4000 third cue",
            "SEG s1 0 1000 first cue",
            "SEG s1 1500 2500 middle cue",
            "SEG s1 1000 1500 adjacent after first",
            "LIST * 0",
            "GEN s1",
            "STATS",
            "UNDO",
            "SEG s1 4100 5000 inserted after undo",
            "GEN s1",
        ],
    )

    add_case(
        cases, "04_func_gen_wrap", "functional",
        "greedy wrapping, single overlong word, fit penalty and confidence",
        [
            "ADD w1 10000 en 10000",
            "SEG w1 0 500 alpha beta gamma delta epsilon zeta",
            "SEG w1 600 1200 short",
            "SEG w1 1300 1400 supercalifragilistic",
            "SEG w1 1500 3300 abcdefghijklmnopqrstuvwx",
            "GEN w1",
            "LIST * 10000",
            "LIST * 5000",
            "TOP 4",
            "STATS",
        ],
    )

    add_case(
        cases, "05_func_undo_chain", "functional",
        "multi-step undo stack drains to empty and rejects afterwards",
        [
            "ADD u1 4000 en 5000",
            "ADD u2 4000 fr 7000",
            "SEG u1 0 1000 one",
            "UNDO",
            "UNDO",
            "STATS",
            "UNDO",
            "UNDO",
            "UNDO",
            "GEN u1",
            "STATS",
        ],
    )

    add_case(
        cases, "06_func_list_filter", "functional",
        "language selector and minimum score predicate across generated states",
        [
            "ADD l1 2000 en 0",
            "ADD l2 2000 en 10000",
            "ADD l3 2000 fr 5000",
            "SEG l1 0 500 zero clarity cue",
            "GEN l1",
            "SEG l2 0 500 max clarity cue",
            "GEN l2",
            "LIST en 0",
            "LIST en 1",
            "LIST fr 5000",
            "LIST fr 0",
            "LIST * 10000",
            "LIST * 0",
            "TOP 10",
            "UNDO",
            "LIST * 0",
        ],
    )

    add_case(
        cases, "07_func_top_ties", "functional",
        "score ties broken by line count descending then id ascending",
        [
            "ADD t1 3000 en 10000",
            "ADD t2 3000 en 10000",
            "ADD t3 1000 en 10000",
            "ADD t4 3000 en 10000",
            "SEG t1 0 1000 one",
            "SEG t2 0 500 one",
            "SEG t2 600 1000 two",
            "SEG t3 0 100 " + " ".join(words(8, 24, "z")),
            "SEG t4 0 500 one",
            "SEG t4 600 1000 two",
            "GEN t1",
            "GEN t2",
            "GEN t3",
            "GEN t4",
            "TOP 2",
            "TOP 4",
            "STATS",
        ],
    )

    add_case(
        cases, "08_func_del_readd", "functional",
        "delete then re-add resets asset and undo restores prior incarnations",
        [
            "ADD d1 2000 en 100",
            "SEG d1 0 1000 foo",
            "GEN d1",
            "DEL d1",
            "ADD d1 3000 fr 9000",
            "LIST * 0",
            "UNDO",
            "LIST * 0",
            "UNDO",
            "LIST * 0",
            "STATS",
            "TOP 5",
        ],
    )

    add_case(
        cases, "09_func_stats_mixed", "functional",
        "integer mean, lower median for even counts, over budget and word totals",
        [
            "ADD m1 9000 en 6000",
            "ADD m2 7000 fr 10000",
            "SEG m1 0 100 a",
            "SEG m1 100 300 bb",
            "SEG m2 0 500 " + " ".join(words(30, 8, "q")),
            "SEG m2 500 1000 one two three four five six seven eight nine ten",
            "SEG m2 1000 2000 " + " ".join(words(40, 4, "r")),
            "SEG m2 2000 5000 short tail",
            "GEN m1",
            "GEN m2",
            "STATS",
            "LIST * 0",
            "TOP 2",
        ],
    )

    add_case(
        cases, "10_func_cross_state", "functional",
        "generation lock, undo unlock, segment insertion and regeneration",
        [
            "ADD x1 6000 en 8800",
            "SEG x1 0 1000 first part",
            "GEN x1",
            "SEG x1 1000 2000 blocked by lock",
            "GEN x1",
            "UNDO",
            "SEG x1 1000 2000 now accepted",
            "GEN x1",
            "STATS",
            "LIST en 0",
            "UNDO",
            "LIST en 0",
            "TOP 3",
        ],
    )

    add_case(
        cases, "11_edge_empty", "boundary",
        "whitespace and blank lines only, then quit",
        ["", "   ", "\t", "", "QUIT", "ADD never 1000 en 0"],
    )

    boundary_valid = " ".join(words(8, 24, "b"))
    add_case(
        cases, "12_edge_thresholds", "boundary",
        "exact duration, clarity, span, text and capacity comparisons",
        [
            "ADD e1 1000 en 0",
            "ADD e2 999 en 0",
            "ADD e3 36000000 en 10000",
            "ADD e4 36000001 en 0",
            "ADD e5 1000 en -1",
            "ADD e6 1000 en 10001",
            "ADD e7 1000 en 10000",
            "SEG e1 0 99 x",
            "SEG e1 100 200 x",
            "SEG e1 200 300 y",
            "SEG e1 99 199 z",
            "SEG e1 300 1000 " + boundary_valid,
            "SEG e1 300 1000 " + " ".join(words(8, 24, "c") + ["overflow"]),
            "SEG e1 300 1000 " + " ".join(words(41, 2, "d")),
            "SEG e1 300 1000 " + words(1, 24, "e")[0] + "x",
            "SEG e3 0 100000 " + " ".join(words(20, 4, "f")),
            "LIST * 0",
            "TOP 1",
        ],
    )

    add_case(
        cases, "13_edge_zero_neg_extremes", "boundary",
        "signed zero, leading zeros, integer limits, negative spans and id forms",
        [
            "ADD z1 1000 en +0",
            "ADD z2 01000 en 0000",
            "ADD z3 1000 en -0",
            "ADD z4 -1000 en 0",
            "ADD z5 1000000000000 en 0",
            "ADD z6 9999999999999 en 0",
            "ADD z7 1000 en -1000000000000",
            "add z8 1000 en 1",
            "SEG z1 -1 100 x",
            "SEG z1 500 500 x",
            "SEG z1 100 200 +5",
            "ADD _a 1000 en 0",
            "ADD a-b 1000 en 0",
            "ADD a_b 1000 en 0",
            "ADD 1a 1000 en 0",
            "ADD abcdefghijklmnopq 1000 en 0",
            "ADD g1 1000 e 0",
            "ADD g2 1000 eng 0",
            "ADD g3 1000 EN 0",
            "ADD g4 1000 english 0",
            "LIST * 0",
        ],
    )

    add_case(
        cases, "14_edge_single_ties", "boundary",
        "single asset, empty result set, k beyond count and score ties",
        [
            "ADD one 1000 en 10000",
            "SEG one 0 1000 alpha beta",
            "GEN one",
            "TOP 1",
            "TOP 50",
            "LIST fr 0",
            "LIST * 10000",
            "ADD two 1000 en 10000",
            "SEG two 0 500 alpha beta",
            "GEN two",
            "TOP 2",
            "DEL one",
            "TOP 2",
            "LIST * 0",
            "UNDO",
            "TOP 2",
        ],
    )

    add_case(
        cases, "15_cf_early_exits", "control_flow",
        "unknown ids and commands short-circuit before later mutations recover",
        [
            "GEN missing",
            "SEG missing 0 100 hello",
            "DEL missing",
            "FROB a b c",
            "LIST * 0",
            "ADD cf1 4000 en 4000",
            "SEG cf1 0 500 alpha",
            "GEN cf1",
            "GEN cf1",
            "SEG cf1 500 1000 beta",
            "DEL cf1",
            "DEL cf1",
            "UNDO",
            "UNDO",
            "LIST * 0",
            "QUIT",
        ],
    )

    add_case(
        cases, "16_cf_loop_break", "control_flow",
        "many sequential segment scans, deletion, undo replay and repeated queries",
        [
            "ADD loop 12000 en 7777",
            "SEG loop 0 300 a",
            "SEG loop 300 600 b",
            "SEG loop 600 900 c",
            "SEG loop 900 1200 d",
            "SEG loop 1200 1500 e",
            "SEG loop 1500 1800 f",
            "SEG loop 1800 2100 g",
            "SEG loop 2100 2400 h",
            "LIST * 0",
            "STATS",
            "GEN loop",
            "TOP 1",
            "STATS",
            "DEL loop",
            "STATS",
            "UNDO",
            "STATS",
            "LIST * 0",
            "TOP 1",
            "STATS",
            "UNDO",
            "STATS",
            "LIST * 0",
        ],
    )

    add_case(
        cases, "17_err_syntax_args", "error_handling",
        "bad arity, malformed integers, invalid identifiers and recovery",
        [
            "ADD",
            "ADD onlyid 1000",
            "ADD bad! 1000 en 0",
            "ADD ok1 nope en 0",
            "ADD ok2 1000 en nope",
            "ADD ok3 1000 EN 0",
            "SEG ok3 0",
            "SEG ok3 aa 100",
            "SEG ok3 0 100",
            "GEN",
            "GEN a b",
            "DEL",
            "DEL a b",
            "LIST",
            "LIST *",
            "LIST * 0 extra",
            "TOP",
            "TOP 0",
            "TOP 51",
            "TOP two",
            "STATS extra",
            "ADD ok3 1000 en 0",
            "SEG ok3 0 100 hello",
            "GEN ok3",
            "LIST * 0",
            "STATS",
            "TOP 1",
        ],
    )

    add_case(
        cases, "18_err_domain_recovery", "error_handling",
        "overlap, capacity, lock and text violations followed by valid work",
        [
            "ADD cap 10000 en 5000",
            "SEG cap 0 1000 alpha",
            "SEG cap 900 1500 beta",
            "SEG cap 0 1000 gamma",
            "SEG cap 2000 2001 hi",
            "SEG cap 2000 2100 " + words(1, 24, "t")[0] + "x",
            "SEG cap 2000 2100 " + " ".join(words(41, 2, "u")),
            "GEN cap",
            "SEG cap 3000 4000 locked",
            "GEN cap",
            "UNDO",
            "SEG cap 3000 4000 accepted",
            "GEN cap",
        ]
        + ["ADD c" + str(i) + " 1000 en 0" for i in range(70)]
        + [
            "LIST * 0",
            "STATS",
            "TOP 5",
            "DEL c0",
            "ADD c0 1000 en 1",
            "LIST * 0",
            "UNDO",
            "STATS",
        ],
    )

    # Stress case 19: deterministic scale with 600+ interleaved commands.
    stress = []
    for i in range(8):
        stress.append("ADD st" + str(i) + " " + str(12000 + i * 500) + " en " + str(1000 + i * 900))
    for i in range(8):
        stress.append("SEG st" + str(i) + " 0 500 alpha beta gamma")
        stress.append("SEG st" + str(i) + " 600 1200 delta epsilon")
    slots = [1500] * 8
    generated = [False] * 8
    extra = 0
    for step in range(600):
        vid = "st" + str(RNG.randrange(8))
        idx = int(vid[2:])
        op = RNG.randrange(10)
        if op < 5:
            if slots[idx] < 9000 and not generated[idx]:
                start = slots[idx]
                end = start + 250 + (step % 4) * 50
                text = " ".join(words(3 + step % 5, 6 + step % 8, "s" + str(step)))
                stress.append("SEG " + vid + " " + str(start) + " " + str(end) + " " + text)
                slots[idx] = end + 100
            else:
                stress.append("LIST en " + str((step * 7) % 10001))
        elif op < 7:
            stress.append("GEN " + vid)
            generated[idx] = True
        elif op == 7:
            stress.append("LIST " + ("*" if step % 2 == 0 else "en") + " " + str(step % 5000))
        elif op == 8:
            stress.append("TOP " + str(1 + step % 12))
        else:
            if step % 17 == 0:
                stress.append("DEL " + vid)
                generated[idx] = False
                slots[idx] = 1500
            elif step % 23 == 0:
                stress.append("UNDO")
            else:
                stress.append("STATS")
    stress += [
        "STATS",
        "TOP 10",
        "LIST * 0",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
        "QUIT",
    ]
    add_case(
        cases, "19_stress_scale", "stress",
        "600 randomized deterministic segment, generation, ranking and stat commands",
        stress,
    )

    # Stress case 20: adversarial churn between mutations, undo and queries.
    churn = []
    next_id = 0
    for i in range(10):
        churn.append("ADD ch" + str(i) + " 8000 en " + str(i * 700))
        churn.append("SEG ch" + str(i) + " 0 400 base cue " + str(i))
    for step in range(420):
        mode = step % 12
        if mode == 0:
            churn.append("ADD ch" + str(next_id) + " " + str(3000 + step) + " fr " + str(step % 10001))
            next_id = (next_id + 1) % 90
        elif mode == 1:
            churn.append("SEG ch" + str(step % 10) + " " + str(1000 + (step % 5) * 600) + " " + str(1400 + (step % 5) * 600) + " cue " + str(step))
        elif mode == 2:
            churn.append("GEN ch" + str(step % 10))
        elif mode == 3:
            churn.append("DEL ch" + str(step % 10))
        elif mode == 4:
            churn.append("UNDO")
        elif mode == 5:
            churn.append("UNDO")
        elif mode == 6:
            churn.append("LIST * " + str((step * 11) % 10001))
        elif mode == 7:
            churn.append("TOP " + str(1 + step % 9))
        elif mode == 8:
            churn.append("STATS")
        elif mode == 9:
            churn.append("SEG ch" + str(step % 10) + " 9000 9100 late")
        elif mode == 10:
            churn.append("ADD ch" + str(next_id) + " 8000 EN 0")
            next_id = (next_id + 1) % 90
        else:
            churn.append("GEN ch" + str((step * 3) % 10))
    churn += ["STATS", "TOP 10", "LIST * 0", "UNDO", "UNDO", "UNDO", "UNDO", "STATS"]
    add_case(
        cases, "20_stress_adversarial_churn", "stress",
        "interleaved add, segment, generate, delete, undo, list, top and stats",
        churn,
    )
    return cases


def write_outputs(cases):
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p438_video_caption_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in cases:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
            handle.write(item["input"])
        with open(os.path.join(CASES_DIR, out_name), "w", encoding="utf-8") as handle:
            handle.write("")
        manifest["cases"].append(
            {
                "id": item["id"],
                "tag": item["tag"],
                "in_file": "cases/" + in_name,
                "out_file": "cases/" + out_name,
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": item["description"],
            }
        )
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(cases)


if __name__ == "__main__":
    generated = build_cases()
    count = write_outputs(generated)
    print("generated_cases=" + str(count))
