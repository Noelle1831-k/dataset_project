"""Deterministic generator for the 21-case texture-generator suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
CASES_LIST = []


def add(cid, tag, body, desc, timeout=2000):
    CASES_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": desc,
    })
    path = os.path.join(CASES, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)


def join(lines):
    return "\n".join(lines) + "\n"


def smoke_cases():
    add("01_smoke_basic", "smoke", join([
        "LAYER base 4 3 11", "SET base 0 0 200", "", "SET base 3 2 15",
        "STATS base", "HIST base", "RANK 1", "QUIT"]),
        "single layer set, stats, histogram and rank")
    add("02_smoke_workflow", "smoke", join([
        "LAYER a 4 4 5", "LAYER b 4 4 6", "FILL a 0 0 4 4 120",
        "FILL b 1 1 2 2 240", "BLEND a mix b 500", "TILE a",
        "STATS a", "RANK 2", "QUIT"]),
        "two layer blend, tile and ranking workflow")


def functional_cases():
    add("03_func_layer_set", "functional", join([
        "LAYER t 5 4 99", "SET t 0 0 7", "SET t 4 3 255", "SET t 2 2 128",
        "SET t 2 2 64", "STATS t", "LAYER u 2 2 1", "STATS u", "RANK 2",
        "QUIT"]), "pixel writes, overwrite and independent layers")
    add("04_func_fill_clip", "functional", join([
        "LAYER g 6 5 3", "FILL g 0 0 6 5 10", "FILL g 4 3 5 5 77",
        "FILL g 5 0 1 5 200", "STATS g", "HIST g", "QUIT"]),
        "rectangle fill with right and bottom clipping")
    add("05_func_noise", "functional", join([
        "LAYER n1 5 5 4242", "LAYER n2 5 5 4242", "FILL n1 0 0 5 5 90",
        "FILL n2 0 0 5 5 90", "NOISE n1 3 9", "NOISE n2 3 9",
        "STATS n1", "STATS n2", "NOISE n1 3 0", "STATS n1", "QUIT"]),
        "hash noise determinism and zero intensity identity")
    add("06_func_blend_modes", "functional", join([
        "LAYER base 3 2 8", "LAYER top 3 2 9",
        "FILL base 0 0 3 2 100", "FILL top 0 0 3 2 200",
        "BLEND base mix top 500", "STATS base",
        "BLEND base add top 1000", "STATS base",
        "BLEND base sub top 1000", "STATS base",
        "BLEND base mul top 1000", "STATS base",
        "BLEND base mix top 0", "STATS base", "QUIT"]),
        "all four blend modes, full/zero alpha and clamping")
    add("07_func_tile", "functional", join([
        "LAYER p 3 3 71", "SET p 1 1 240", "SET p 0 0 30", "SET p 2 2 250",
        "TILE p", "STATS p", "TILE p", "STATS p", "LAYER q 1 1 5",
        "SET q 0 0 200", "TILE q", "STATS q", "QUIT"]),
        "five point wrap cross-fade, repeated tiling, 1x1 grid")
    add("08_func_undo", "functional", join([
        "LAYER h 4 4 2", "FILL h 0 0 4 4 40", "STATS h",
        "NOISE h 2 5", "STATS h", "UNDO 1", "STATS h",
        "SET h 1 1 255", "UNDO 2", "STATS h", "UNDO 3", "STATS",
        "UNDO 1", "RANK 3", "QUIT"]),
        "snapshot replay across fill, noise, set and layer creation")
    add("09_func_rank", "functional", join([
        "LAYER aa 2 2 1", "FILL aa 0 0 2 2 30",
        "LAYER bb 2 2 1", "FILL bb 0 0 1 2 60",
        "LAYER cc 2 2 1", "FILL cc 0 0 2 1 30",
        "LAYER dd 1 1 1", "SET dd 0 0 120",
        "RANK 10", "RANK 2", "HIST dd", "QUIT"]),
        "sum tie-break, max secondary key and k larger than layer count")
    add("10_func_hist", "functional", join([
        "LAYER buckets 8 1 17", "SET buckets 0 0 0", "SET buckets 1 0 31",
        "SET buckets 2 0 32", "SET buckets 3 0 63", "SET buckets 4 0 64",
        "SET buckets 5 0 127", "SET buckets 6 0 128", "SET buckets 7 0 255",
        "HIST buckets", "STATS buckets", "QUIT"]),
        "histogram bucket boundaries 31/32 and 255 saturation")


def boundary_cases():
    add("11_edge_empty", "boundary", "\n   \n\t\n\n", "blank and whitespace only input")
    add("12_edge_thresholds", "boundary", join([
        "LAYER wide 64 1 0", "FILL wide 0 0 64 1 255", "STATS wide",
        "SET wide 63 0 0", "STATS wide", "LAYER one 1 1 999999",
        "SET one 0 0 255", "TILE one", "STATS one",
        "BLEND one mix one 0", "BLEND one mix one 1000",
        "STATS one", "UNDO 100", "STATS", "QUIT"]),
        "exact dimension, value, alpha and undo bounds")
    add("13_edge_zero_neg_extremes", "boundary", join([
        "LAYER bad 0 4 1", "LAYER neg -3 4 1", "LAYER hi 65 1 1",
        "LAYER seed 2 2 1000000", "SET bad 0 0 -5", "SET bad 0 0 256",
        "NOISE bad 0 1", "NOISE bad 17 65", "BLEND bad mix bad 1001",
        "RANK 0", "UNDO 0", "UNDO 101",
        "LAYER ok 2 2 3", "SET ok 0 0 0", "SET ok 1 1 255",
        "STATS ok", "QUIT"]), "zero, negative and above-maximum arguments then recovery")
    add("14_edge_single_ties", "boundary", join([
        "LAYER m 1 1 1", "SET m 0 0 9", "LAYER k 1 1 1", "SET k 0 0 9",
        "LAYER z 1 1 1", "SET z 0 0 9", "LAYER a 1 1 1", "SET a 0 0 9",
        "RANK 4", "RANK 1", "STATS m", "HIST m", "UNDO 1", "STATS z",
        "QUIT"]), "equal sums ranking by id, single pixel statistics")
    add("15_edge_dims", "boundary", join([
        "LAYER s1 1 1 1", "LAYER s2 2 3 1", "LAYER s3 2 2 1",
        "FILL s1 0 0 1 1 44", "FILL s1 1 0 1 1 44",
        "BLEND s2 mix s3 500", "BLEND s3 add s2 500",
        "TILE s2", "STATS s2", "STATS s1", "QUIT"]),
        "mismatched dimensions and out of bounds fill starts")


def control_cases():
    add("16_cf_early_exits", "control_flow", join([
        "LAYER a 3 3 4", "FILL a 0 0 3 3 50",
        "SET a 9 9 99", "STATS a", "LAYER a 9 9 9", "STATS a",
        "BLEND a zzz b 500", "BLEND a mix a 1000", "STATS a",
        "NOISE a 1 1", "NOISE a 99 1", "STATS a", "quit"]),
        "guarded early returns keep state intact, lowercase quit")
    add("17_cf_loop_continue_break", "control_flow", join([
        "LAYER a 2 2 2", "", "FILL a 0 0 2 2 33", "   ",
        "STATS a", "QUIT", "SET a 0 0 250", "STATS a", "RANK 1",
        "HIST a"]), "blank line skips and QUIT breaking the stdin loop")


def error_cases():
    add("18_err_syntax_args", "error_handling", join([
        "BOGUS x", "LAYER", "LAYER a 2", "LAYER a 2 2 2 extra",
        "LAYER bad*id 2 2 2", "SET a 1 1", "SET a one 1 5",
        "SET a 1 1 5 5", "FILL a 1 2 3", "NOISE a x y",
        "HIST", "RANK", "UNDO", "BLEND a mix", "STATS a b",
        "LAYER good 2 2 3", "SET good 0 1 77", "STATS good", "QUIT"]),
        "malformed arity, identifiers and numeric tokens then recovery")
    add("19_err_domain_recovery", "error_handling", join([
        "SET ghost 0 0 1", "STATS ghost", "HIST ghost", "TILE ghost",
        "UNDO 2", "LAYER ok 2 2 5", "LAYER ok 2 2 6",
        "BLEND ok spin ok 500", "BLEND ok mix ghost 500",
        "LAYER wide 3 3 6", "BLEND ok mix wide 500",
        "FILL ok 3 0 1 1 9", "NOISE ok 2 4",
        "STATS ok", "UNDO 1", "STATS ok", "QUIT"]),
        "missing ids, duplicates, bad mode, dimension and stack errors")


def stress_cases():
    rng = random.Random(2026)
    lines = []
    layers = []
    for i in range(14):
        lid = "S%02d" % i
        width = rng.randint(1, 18)
        height = rng.randint(1, 18)
        lines.append("LAYER %s %d %d %d" % (lid, width, height, rng.randint(0, 999999)))
        layers.append((lid, width, height))
    while len(lines) < 660:
        lid, width, height = layers[rng.randrange(len(layers))]
        op = rng.randrange(10)
        if op == 0:
            lines.append("SET %s %d %d %d" % (lid, rng.randrange(width), rng.randrange(height), rng.randrange(256)))
        elif op == 1:
            lines.append("FILL %s %d %d %d %d %d" % (lid, rng.randrange(width), rng.randrange(height),
                                                      rng.randint(1, 20), rng.randint(1, 20), rng.randrange(256)))
        elif op == 2:
            lines.append("NOISE %s %d %d" % (lid, rng.randint(1, 16), rng.randint(0, 24)))
        elif op == 3:
            other = layers[rng.randrange(len(layers))]
            if other[1] == width and other[2] == height:
                lines.append("BLEND %s %s %s %d" % (lid, ("mix", "add", "sub", "mul")[rng.randrange(4)],
                                                     other[0], rng.randint(0, 1000)))
        elif op == 4:
            lines.append("TILE %s" % lid)
        elif op == 5:
            lines.append("UNDO %d" % rng.choice((1, 1, 1, 2)))
        elif op == 6:
            lines.append("STATS %s" % lid)
        elif op == 7:
            lines.append("HIST %s" % lid)
        elif op == 8:
            lines.append("RANK %d" % rng.randint(1, 14))
        else:
            lines.append("STATS")
    lines.extend(["STATS", "RANK 5", "HIST S00", "UNDO 4", "RANK 14", "QUIT"])
    add("20_stress_scale", "stress", join(lines), "660 deterministic mixed commands", 3000)

    churn = []
    depth = 0
    for step in range(140):
        lid = "C%03d" % step
        width = (step % 7) + 1
        height = (step % 5) + 1
        churn.append("LAYER %s %d %d %d" % (lid, width, height, step * 13 % 1000000))
        depth += 1
        churn.append("FILL %s 0 0 %d %d %d" % (lid, width, height, (step * 37) % 256))
        depth += 1
        churn.append("NOISE %s %d %d" % (lid, (step % 16) + 1, step % 9))
        depth += 1
        undo = (step % 4) + 1
        if undo <= depth:
            churn.append("UNDO %d" % undo)
            depth -= undo
        churn.append("STATS %s" % lid) if undo > depth else churn.append("STATS")
        if step % 11 == 0:
            churn.append("RANK %d" % ((step % 4) + 1))
        if step % 17 == 0:
            churn.append("HIST %s" % lid)
        if step % 23 == 0:
            churn.append("TILE %s" % lid)
            churn.append("BLEND %s mix %s 750" % (lid, lid))
            depth += 2
    churn.extend(["STATS", "RANK 8", "UNDO 6", "STATS", "QUIT"])
    add("21_stress_churn", "stress", join(churn), "interleaved create/edit/undo/query churn", 3000)


def main():
    os.makedirs(CASES, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p267_texture_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES_LIST), "cases")


if __name__ == "__main__":
    main()
