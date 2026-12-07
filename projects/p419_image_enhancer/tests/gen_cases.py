import json
import random
from pathlib import Path

TASK_ID = "p419_image_enhancer"
TESTS = Path(__file__).resolve().parent
CASES = TESTS / "cases"
CASES.mkdir(parents=True, exist_ok=True)

cases = []


def add(cid, tag, description, lines):
    CASES.joinpath(cid + ".in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Create, edit, inspect and undo a small image.", [
    "CREATE sky 4 3 20 40 60",
    "SET sky 1 1 200 100 50",
    "QUERY sky STAT",
    "QUERY ALL LIST",
    "UNDO 1",
    "QUERY sky STAT",
    "QUIT",
])

add("02_smoke_workflow", "smoke", "Adjust, filter, rank and roll back a two-image workflow.", [
    "CREATE warm 3 2 220 120 40",
    "CREATE cool 2 3 30 90 210",
    "SET warm 0 0 250 240 20",
    "ADJUST cool 15 12000 11000",
    "FILTER warm sepia",
    "QUERY ALL TOP 2 luma",
    "QUERY cool HIST",
    "UNDO 2",
    "QUERY ALL LIST",
    "QUIT",
])

add("03_func_crud", "functional", "Create, set, delete and restore entities.", [
    "CREATE a 2 2 10 20 30",
    "CREATE b 3 1 100 110 120",
    "CREATE c 1 3 200 150 90",
    "SET a 1 1 250 5 30",
    "SET b 2 0 0 255 128",
    "QUERY ALL LIST",
    "QUERY a STAT",
    "TRANSFORM b DELETE",
    "QUERY ALL LIST",
    "UNDO 1",
    "QUERY b STAT",
    "QUIT",
])

add("04_func_adjust", "functional", "Brightness, contrast and saturation integer sweeps.", [
    "CREATE p 3 2 40 80 120",
    "SET p 1 0 200 30 90",
    "SET p 2 1 10 220 60",
    "ADJUST p 40 10000 10000",
    "QUERY p STAT",
    "ADJUST p -20 0 10000",
    "QUERY p STAT",
    "ADJUST p 0 20000 0",
    "QUERY p STAT",
    "ADJUST p 0 10000 20000",
    "QUERY p STAT",
    "QUIT",
])

add("05_func_filters", "functional", "Invert, grayscale, sepia and threshold filters.", [
    "CREATE art 3 2 15 75 180",
    "SET art 0 1 240 30 40",
    "SET art 2 0 40 210 80",
    "FILTER art invert",
    "QUERY art STAT",
    "FILTER art gray",
    "QUERY art HIST",
    "FILTER art sepia",
    "QUERY art STAT",
    "FILTER art threshold 128",
    "QUERY art STAT",
    "UNDO 3",
    "QUERY art STAT",
    "QUIT",
])

add("06_func_geometry", "functional", "Crop and nearest-neighbor resize preserve reversible state.", [
    "CREATE grid 4 4 5 5 5",
    "SET grid 1 1 40 90 30",
    "SET grid 2 1 200 10 50",
    "SET grid 1 2 30 40 210",
    "SET grid 2 2 220 230 20",
    "TRANSFORM grid CROP 1 1 2 2",
    "QUERY grid STAT",
    "TRANSFORM grid RESIZE 3 2",
    "QUERY grid STAT",
    "UNDO 2",
    "QUERY grid STAT",
    "TRANSFORM grid DELETE",
    "QUERY ALL LIST",
    "UNDO 2",
    "QUERY ALL LIST",
    "QUIT",
])

add("07_func_stats_values", "functional", "Even-sized median, histogram bins and checksum.", [
    "CREATE even 3 2 10 20 30",
    "SET even 0 1 255 255 255",
    "SET even 1 1 0 0 0",
    "SET even 2 0 120 120 120",
    "QUERY even STAT",
    "QUERY even HIST",
    "TRANSFORM even CROP 1 0 2 2",
    "QUERY even STAT",
    "QUERY even HIST",
    "QUIT",
])

add("08_func_ranking_ties", "functional", "Deterministic descending metric order with ID tie-breaks.", [
    "CREATE z 2 1 100 100 100",
    "CREATE a 2 1 100 100 100",
    "CREATE m 2 1 100 100 100",
    "QUERY ALL TOP 3 luma",
    "SET m 0 0 255 0 0",
    "QUERY ALL TOP 2 color",
    "FILTER z invert",
    "QUERY ALL TOP 3 contrast",
    "QUERY ALL TOP 5 luma",
    "QUIT",
])

add("09_func_undo", "functional", "Undo counts and restored command-side effects.", [
    "CREATE u 2 2 10 40 90",
    "SET u 0 1 200 100 50",
    "ADJUST u 25 13000 15000",
    "FILTER u sepia",
    "TRANSFORM u RESIZE 1 2",
    "QUERY u STAT",
    "UNDO 2",
    "QUERY u STAT",
    "UNDO 2",
    "QUERY u STAT",
    "UNDO 1",
    "QUERY ALL LIST",
    "QUIT",
])

add("10_func_cross_state", "functional", "History spans delete, create and unrelated images.", [
    "CREATE base 2 2 30 80 140",
    "CREATE tmp 1 1 240 10 60",
    "SET tmp 0 0 0 250 90",
    "TRANSFORM base DELETE",
    "TRANSFORM tmp RESIZE 2 3",
    "QUERY ALL TOP 2 luma",
    "UNDO 3",
    "QUERY ALL LIST",
    "QUERY base STAT",
    "QUERY tmp STAT",
    "QUIT",
])

add("11_edge_empty", "boundary", "Empty, whitespace-only and immediate-quit stdin.", [
    "",
    "   ",
    "\t\t",
    "QUIT",
])

add("12_edge_thresholds", "boundary", "Exact threshold, contrast and saturation boundaries.", [
    "CREATE lo 1 1 127 127 127",
    "CREATE mid 1 1 128 128 128",
    "CREATE hi 1 1 129 129 129",
    "FILTER lo threshold 0",
    "FILTER mid threshold 128",
    "FILTER hi threshold 129",
    "QUERY ALL LIST",
    "ADJUST lo 0 0 10000",
    "ADJUST mid 0 10000 0",
    "ADJUST hi 255 20000 20000",
    "QUERY lo STAT",
    "QUERY mid STAT",
    "QUERY hi STAT",
    "QUIT",
])

add("13_edge_zero_neg_extremes", "boundary", "Zero channels, negative brightness, one-pixel crops.", [
    "CREATE neg 1 1 255 0 0",
    "CREATE pos 1 1 0 255 128",
    "CREATE black 1 1 0 0 0",
    "ADJUST neg -255 0 0",
    "ADJUST pos 255 20000 20000",
    "TRANSFORM neg CROP 0 0 1 1",
    "TRANSFORM pos RESIZE 1 3",
    "QUERY neg STAT",
    "QUERY pos STAT",
    "QUERY black STAT",
    "QUERY ALL TOP 3 color",
    "QUIT",
])

add("14_edge_single_and_ties", "boundary", "Single-pixel images and all metric tie cases.", [
    "CREATE b 1 1 80 80 80",
    "CREATE a 1 1 80 80 80",
    "CREATE c 1 1 80 80 80",
    "QUERY ALL TOP 3 luma",
    "QUERY ALL TOP 3 contrast",
    "QUERY ALL TOP 3 color",
    "ADJUST a -5 10000 10000",
    "QUERY ALL TOP 3 luma",
    "UNDO 1",
    "QUERY ALL TOP 1 luma",
    "QUIT",
])

add("15_cf_early_exits", "control_flow", "Guard failures, quit termination and ignored trailing lines.", [
    "CREATE ok 1 1 5 5 5",
    "NOPE now 1",
    "SET missing 0 0 1 2 3",
    "ADJUST absent 1 2",
    "QUERY ok STAT",
    "QUIT",
    "CREATE after_quit 1 1 9 9 9",
    "QUERY after_quit STAT",
])

add("16_cf_loop_continue_break", "control_flow", "Repeated undo/count loops with empty-stack exit.", [
    "UNDO 100",
    "CREATE x 2 2 40 40 40",
    "SET x 0 0 250 0 0",
    "FILTER x invert",
    "ADJUST x 10 12000 9000",
    "TRANSFORM x CROP 0 1 2 1",
    "TRANSFORM x RESIZE 1 2",
    "UNDO 100",
    "QUERY ALL LIST",
    "CREATE y 1 1 10 20 30",
    "TRANSFORM y DELETE",
    "UNDO 1",
    "UNDO 0",
    "QUERY ALL TOP 9 color",
    "QUIT",
])

add("17_err_syntax_args", "error_handling", "Bad arity, identifiers, numbers and filters recover.", [
    "CREATE",
    "CREATE 123bad 1 1 0 0 0",
    "CREATE x 1 1 0 0 0 extra",
    "CREATE x 1 1 0 0 0",
    "SET x 0 0 1 2",
    "SET x 0 zero 1 2 3",
    "ADJUST x + 10000 10000",
    "FILTER x threshold nan",
    "FILTER x blur",
    "TRANSFORM x CROP 0 0 0",
    "TRANSFORM x FLIP",
    "QUERY ALL",
    "QUERY ALL TOP k luma",
    "CREATE good 2 2 9 8 7",
    "QUERY good STAT",
    "QUIT",
])

add("18_err_domain_recovery", "error_handling", "Range, duplicate, capacity-like and missing-entity errors then recovery.", [
    "CREATE a 1 1 0 0 0",
    "CREATE a 2 2 1 1 1",
    "SET a 1 0 100 100 100",
    "ADJUST a -300 10000 10000",
    "ADJUST a 0 30000 10000",
    "TRANSFORM a CROP 0 0 2 1",
    "TRANSFORM a RESIZE 0 2",
    "QUERY a TOP 1 luma",
    "QUERY ALL TOP 0 luma",
    "QUERY ALL TOP 2 hue",
    "QUERY ghost STAT",
    "TRANSFORM ghost DELETE",
    "UNDO 0",
    "QUERY a STAT",
    "QUERY ALL TOP 1 luma",
    "QUIT",
])

rng = random.Random(2026)
scale = [
    "CREATE grid 8 6 20 30 40",
    "CREATE red 2 2 200 20 20",
    "CREATE green 3 1 20 180 40",
    "CREATE blue 1 3 30 50 190",
]
for _ in range(520):
    x = rng.randrange(0, 8)
    y = rng.randrange(0, 6)
    r = rng.randrange(0, 256)
    g = rng.randrange(0, 256)
    b = rng.randrange(0, 256)
    scale.append("SET grid %d %d %d %d %d" % (x, y, r, g, b))
for index in range(12):
    part = index % 4
    if part == 0:
        scale.append("ADJUST grid %d %d %d" % (index - 5, 9000 + index * 100, 8000))
    elif part == 1:
        scale.append("FILTER grid %s" % ("sepia" if index % 8 == 1 else "invert"))
    elif part == 2:
        scale.append("TRANSFORM grid RESIZE %d %d" % (6 + index % 3, 4 + index % 3))
    else:
        scale.append("TRANSFORM grid CROP 0 0 %d %d" % (5 + index % 3, 4 + index % 2))
for index in range(15):
    if index % 3 == 0:
        scale.append("QUERY grid STAT")
    elif index % 3 == 1:
        scale.append("QUERY ALL TOP 3 luma")
    else:
        scale.append("QUERY grid HIST")
scale.append("QUIT")
add("19_stress_scale", "stress", "More than 550 deterministic mixed operations at capacity-safe scale.", scale)

churn = []
ids = ["alpha", "beta", "gamma", "delta"]
filters = ["invert", "gray", "sepia", "threshold"]
for index in range(240):
    iid = ids[index % len(ids)]
    op = rng.randrange(0, 9)
    if op == 0:
        churn.append("CREATE %s 3 2 %d %d %d" % (iid, rng.randrange(0, 256), rng.randrange(0, 256), rng.randrange(0, 256)))
    elif op == 1:
        churn.append("SET %s 1 0 %d %d %d" % (iid, rng.randrange(0, 256), rng.randrange(0, 256), rng.randrange(0, 256)))
    elif op == 2:
        churn.append("ADJUST %s %d %d %d" % (iid, rng.randrange(-40, 41), rng.randrange(6000, 15001), rng.randrange(6000, 15001)))
    elif op == 3:
        name = filters[rng.randrange(0, 4)]
        if name == "threshold":
            churn.append("FILTER %s threshold %d" % (iid, rng.randrange(0, 256)))
        else:
            churn.append("FILTER %s %s" % (iid, name))
    elif op == 4:
        churn.append("TRANSFORM %s RESIZE %d %d" % (iid, rng.randrange(1, 5), rng.randrange(1, 5)))
    elif op == 5:
        churn.append("TRANSFORM %s DELETE" % iid)
    elif op == 6:
        churn.append("UNDO %d" % rng.randrange(1, 5))
    elif op == 7:
        churn.append("QUERY %s STAT" % iid)
    else:
        churn.append("QUERY ALL TOP %d %s" % (rng.randrange(1, 5), ["luma", "contrast", "color"][rng.randrange(0, 3)]))
churn.extend(["TRANSFORM gamma DELETE", "UNDO 2", "QUERY ALL LIST", "QUERY ALL TOP 4 luma", "QUIT"])
add("20_stress_adversarial_churn", "stress", "Interleaved create, edit, delete, resize, query and undo churn.", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
TESTS.joinpath("manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(cases))
