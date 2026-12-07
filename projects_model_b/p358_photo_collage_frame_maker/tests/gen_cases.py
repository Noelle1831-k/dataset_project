"""Generate deterministic collage engine test cases and the manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASE_DIR = ROOT / "cases"
RNG = random.Random(7777)
FRAMES = ["NONE", "OAK", "GOLD", "FILM", "LINEN"]
CASES = []


def add(case_id, tag, description, lines):
    """Write one .in file and remember its manifest entry."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    path = CASE_DIR / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    CASES.append({
        "id": case_id, "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Register one framed photo, place it, query and report.",
    ["REGISTER p1 1200 800 GOLD", "PLACE p1 100 200 10000 1", "FILTER", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Two-photo collage with frame/rotation updates.",
    ["REGISTER alpha 800 600 NONE", "REGISTER beta 1600 900 FILM",
     "PLACE alpha 0 0 5000 0", "PLACE beta 2000 1000 7500 2",
     "UPDATE alpha frame=OAK rotation=90", "FILTER sort=area order=desc", "REPORT", "QUIT"])

for frame in FRAMES:
    add(f"03_func_register_{frame.lower()}", "functional", f"Register and place a {frame} frame.",
        [f"REGISTER f_{frame.lower()} 640 480 {frame}", f"PLACE f_{frame.lower()} 100 100 12500 3",
         "FILTER frame=" + frame, "REPORT", "EXIT"])
add("04_func_update_paths", "functional", "Atomic updates of every mutable field.",
    ["REGISTER u1 1000 700 OAK", "UPDATE u1 frame=GOLD", "PLACE u1 500 500 10000 4",
     "UPDATE u1 scale=17500 layer=1 x=-200 y=300 rotation=270",
     "UPDATE u1 frame=FILM rotation=90", "FILTER id=x", "REPORT", "EXIT"])
add("05_func_filter_ranges", "functional", "Combined range, frame and placement predicates.",
    ["REGISTER a 300 200 OAK", "REGISTER b 400 300 GOLD", "REGISTER c 500 400 NONE",
     "PLACE a 10 10 6000 0", "PLACE b 1200 900 12000 1", "PLACE c 3000 3000 18000 2",
     "UPDATE a frame=LINEN", "FILTER placed=1 min_scale=6000 max_scale=12000",
     "FILTER frame=LINEN min_scale=5000", "FILTER placed=0", "EXIT"])
add("06_func_sort_ties", "functional", "Stable ties, descending primary keys and limit.",
    ["REGISTER z 1000 1000 NONE", "REGISTER a 500 500 NONE", "REGISTER m 500 500 NONE",
     "PLACE z 0 0 10000 2", "PLACE a 100 100 10000 2", "PLACE m 200 200 10000 3",
     "UPDATE z frame=GOLD", "FILTER sort=area order=desc", "FILTER sort=layer order=desc limit=2",
     "FILTER sort=scale order=desc limit=1", "EXIT"])
add("07_func_report_metrics", "functional", "Mean, median, p90, outliers and top area.",
    ["REGISTER a 2000 1000 NONE", "REGISTER b 1000 1000 OAK", "REGISTER c 400 400 GOLD",
     "REGISTER d 3000 2000 LINEN", "PLACE a 0 0 4000 0", "PLACE b 1000 0 10000 1",
     "PLACE c 3000 1000 16000 2", "PLACE d 6000 4000 20000 3", "FILTER sort=area order=desc",
     "REPORT", "EXIT"])
add("08_func_rollback_chain", "functional", "Nested rollback lengths and continuation.",
    ["REGISTER a 100 100 OAK", "PLACE a 0 0 10000 0", "UPDATE a frame=GOLD",
     "REGISTER b 200 200 FILM", "ROLLBACK 2", "FILTER", "PLACE a 100 100 15000 1",
     "ROLLBACK 1", "ROLLBACK 1", "FILTER", "REPORT", "EXIT"])
add("09_func_remove_recovery", "functional", "Removal, re-registration and missing id recovery.",
    ["REGISTER r1 900 600 OAK", "REGISTER r2 300 300 GOLD", "PLACE r1 0 0 10000 1",
     "REMOVE r2", "FILTER", "REMOVE r1", "REGISTER r1 500 500 NONE", "PLACE r1 50 50 8000 0",
     "REPORT", "EXIT"])
add("10_func_cross_state", "functional", "Interleaved registers, placements, updates, filters and rollback.",
    ["REGISTER n1 700 500 GOLD", "REGISTER n2 1200 900 NONE", "PLACE n1 -100 -100 9000 1",
     "PLACE n2 5000 5000 15000 2", "UPDATE n1 rotation=180", "UPDATE n2 frame=LINEN",
     "FILTER sort=id", "ROLLBACK 3", "FILTER placed=0", "REPORT", "EXIT"])

add("11_edge_empty", "boundary", "Empty command stream plus empty-state queries.",
    ["", "   ", "REPORT", "FILTER", "ROLLBACK 1", "EXIT", ""])
add("12_edge_thresholds", "boundary", "Exact scale, coordinate, layer and outlier boundaries.",
    ["REGISTER t0 100 100 NONE", "REGISTER t5 100 100 OAK", "REGISTER t15 100 100 GOLD",
     "REGISTER t16 100 100 FILM", "REGISTER t20 100 100 LINEN",
     "PLACE t0 0 0 1000 0", "PLACE t5 -100 -100 5000 9", "PLACE t15 12000 12000 15000 1",
     "PLACE t16 100 100 15001 2", "PLACE t20 -12000 12000 20000 3",
     "FILTER min_scale=5000 max_scale=15000 sort=scale",
     "FILTER placed=0", "REPORT", "EXIT"])
add("13_edge_extremes", "boundary", "Negative origins, clipping, 4000px sources and rotations.",
    ["REGISTER x1 4000 4000 OAK", "REGISTER x2 1 1 NONE", "REGISTER x3 4000 1 GOLD",
     "PLACE x1 -12000 -12000 20000 0", "PLACE x2 12000 12000 1000 9",
     "PLACE x3 -12000 12000 20000 5", "UPDATE x1 rotation=90", "UPDATE x2 rotation=270",
     "FILTER sort=area order=desc", "REPORT", "EXIT"])
add("14_edge_single_ties", "boundary", "Single-object persistence and duplicate sort keys.",
    ["REGISTER solo 1 1 NONE", "PLACE solo 0 0 1000 0", "UPDATE solo frame=LINEN",
     "FILTER", "REPORT", "FILTER limit=1 sort=area", "REPORT", "EXIT"])

add("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining commands and errors.",
    ["REGISTER e1 10 10 NONE", "BOGUS", "FILTER", "REPORT", "EXIT",
     "REGISTER ignored 10 10 GOLD", "REMOVE e1"])
add("16_cf_loop_continue", "control_flow", "Blank-line continues, guard clauses and QUIT break.",
    ["", "REGISTER q1 123 45 FILM", "", "UPDATE q1 frame=OAK", "", "FILTER sort=id",
     "FILTER min_scale=20000", "ROLLBACK 0", "REPORT", "QUIT", "REPORT"])

add("17_err_syntax_args", "error_handling", "Malformed arity, integer, frame, field and command tokens.",
    ["REGISTER", "REGISTER a 0 10 NONE", "REGISTER a 10 -1 OAK", "REGISTER a 10 10 WOOD",
     "PLACE a 1 2 x 0", "PLACE a 1 2 1000 10", "FILTER sort=banana",
     "FILTER min_scale=9000 max_scale=5000", "UPDATE a scale=abc",
     "UPDATE a frame=GOLD frame=OAK", "REPORT extra", "NOT_A_COMMAND", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery commands.",
    ["REGISTER good 300 200 GOLD", "REGISTER good 400 400 NONE", "PLACE missing 0 0 1000 0",
     "UPDATE good scale=10000", "ROLLBACK 1", "REGISTER good2 500 300 FILM",
     "PLACE good2 100 200 9000 2", "UPDATE good2 rotation=450",
     "UPDATE good2 x=25 y=35", "ROLLBACK 1", "FILTER", "REPORT", "EXIT"])

lines = []
for i in range(50):
    lines.append(f"REGISTER s{i:02d} {RNG.randint(120, 900)} {RNG.randint(120, 900)} {RNG.choice(FRAMES)}")
for i in range(50):
    lines.append(f"PLACE s{i:02d} {RNG.randint(-500, 6000)} {RNG.randint(-500, 6000)} "
                 f"{RNG.randint(1000, 20000)} {RNG.randint(0, 9)}")
for i in range(50):
    lines.append(f"UPDATE s{i:02d} frame={RNG.choice(FRAMES)} rotation={RNG.choice([0, 90, 180, 270])}")
for i in range(40):
    lines.append(f"FILTER sort={RNG.choice(['id', 'area', 'scale', 'layer'])} "
                 f"order={RNG.choice(['asc', 'desc'])} limit={RNG.randint(5, 40)}")
for _ in range(20):
    lines.append("REPORT")
lines.extend(["REGISTER s50 400 400 NONE", "PLACE s50 600 600 12000 4"])
while len(lines) < 599:
    lines.append(f"FILTER placed=1 sort=scale order=desc limit={RNG.randint(8, 35)}")
lines.append("EXIT")
add("19_stress_scale", "stress", "600 deterministic commands over registered and placed items.", lines)

lines = []
for i in range(40):
    ident = f"c{i:02d}"
    lines.extend([
        f"REGISTER {ident} {RNG.randint(100, 800)} {RNG.randint(100, 800)} {RNG.choice(FRAMES)}",
        f"PLACE {ident} {RNG.randint(-100, 5000)} {RNG.randint(-100, 5000)} "
        f"{RNG.randint(1000, 20000)} {RNG.randint(0, 9)}",
        f"UPDATE {ident} frame={RNG.choice(FRAMES)}",
        f"FILTER frame={RNG.choice(FRAMES)} sort=area order=desc",
        "ROLLBACK 1",
        f"UPDATE {ident} rotation={RNG.choice([0, 90, 180, 270])}",
        f"REMOVE {ident}",
    ])
    if i % 4 == 0:
        lines.append("REPORT")
lines.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Create/place/update/filter/rollback/remove churn cycles.", lines)

manifest = {"schema_version": "2.0", "task_id": "p358_photo_collage_frame_maker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASES}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
