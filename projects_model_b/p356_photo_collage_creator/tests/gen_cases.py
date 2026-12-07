"""Deterministic test corpus generator for the collage CLI (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777


def stress_scale():
    """Build 600 sequential commands with many valid placements."""
    rng = random.Random(SEED)
    lines = []
    for index in range(3):
        lines.append("CREATE SCALE%d 1000 800 %d" % (index, 100000 + index))
    indexed = []
    for canvas in range(3):
        for slot in range(150):
            width = rng.randint(10, 90)
            height = rng.randint(10, 90)
            x = rng.randint(0, 1000 - width)
            y = rng.randint(0, 800 - height)
            image = "IMG_%d_%d" % (canvas, slot)
            lines.append("PLACE SCALE%d %s %d %d %d %d" %
                         (canvas, image, x, y, width, height))
            indexed.append((canvas, image))
    for step in range(100):
        canvas, image = indexed[(step * 37) % len(indexed)]
        if step % 2 == 0:
            lines.append("ADJUST SCALE%d %s border %d" % (canvas, image, (step * 7) % 65))
        else:
            lines.append("ADJUST SCALE%d %s rotation %d" % (canvas, image, (step % 4) * 90))
    query_count = 0
    while len(lines) < 600:
        canvas = query_count % 3
        if query_count % 4 == 0:
            lines.append("FILTER SCALE%d sort=area limit=%d" % (canvas, 10 + query_count % 20))
        elif query_count % 4 == 1:
            lines.append("FILTER SCALE%d sort=x border_min=%d" % (canvas, query_count % 8))
        elif query_count % 4 == 2:
            lines.append("REPORT SCALE%d" % canvas)
        else:
            lines.append("FILTER SCALE%d min_w=20 max_w=80 rot=%d" %
                         (canvas, (query_count % 4) * 90))
        query_count += 1
    lines.append("EXIT")
    return "\n".join(lines) + "\n"


def stress_churn():
    """Build 540 interleaved create/place/adjust/remove/rollback/query cycles."""
    rng = random.Random(SEED + 1)
    lines = []
    for cycle in range(27):
        canvas = "CHURN%02d" % cycle
        lines.append("CREATE %s 300 300 %d" % (canvas, cycle * 19))
        images = []
        for slot in range(6):
            width = 20 + rng.randint(0, 25)
            height = 20 + rng.randint(0, 25)
            x = rng.randint(0, 300 - width)
            y = rng.randint(0, 300 - height)
            image = "P%02d_%02d" % (cycle, slot)
            images.append(image)
            lines.append("PLACE %s %s %d %d %d %d" % (canvas, image, x, y, width, height))
        for slot, image in enumerate(images):
            if slot % 2 == 0:
                lines.append("ADJUST %s %s border %d" % (canvas, image, slot + 1))
            else:
                lines.append("ADJUST %s %s rotation %d" % (canvas, image, ((slot + 1) % 4) * 90))
        lines.append("FILTER %s sort=area" % canvas)
        lines.append("REPORT %s" % canvas)
        lines.append("ROLLBACK %s 2" % canvas)
        lines.append("REMOVE %s %s" % (canvas, images[2]))
        lines.append("PLACE %s NEW%02d 0 0 15 15" % (canvas, cycle))
        lines.append("ROLLBACK %s 1" % canvas)
        lines.append("FILTER %s sort=id limit=3" % canvas)
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


BASE_CASES = [
    ("01_smoke_basic", "smoke", """CREATE SPRING 120 90 16777215
PLACE SPRING one 0 0 40 30
PLACE SPRING two 60 20 30 30
ADJUST SPRING one border 3
FILTER SPRING sort=x
REPORT SPRING
EXIT
"""),
    ("02_smoke_workflow", "smoke", """CREATE TRIP 200 120 0
PLACE TRIP cover 0 0 80 60
PLACE TRIP side 90 10 50 40
ADJUST TRIP cover rotation 90
ADJUST TRIP cover x 10
REMOVE TRIP side
FILTER TRIP
ROLLBACK TRIP 2
FILTER TRIP
REPORT TRIP
"""),
    ("03_func_create_place", "functional", """CREATE STUDIO 640 480 2368548
PLACE STUDIO P1 0 0 200 150
PLACE STUDIO P2 220 0 180 120
PLACE STUDIO P3 0 170 120 200
PLACE STUDIO P4 420 300 100 90
FILTER STUDIO sort=x
REPORT STUDIO
"""),
    ("04_func_adjust_fields", "functional", """CREATE BOARD 300 200 11184810
PLACE BOARD ph1 20 20 100 60
ADJUST BOARD ph1 x 0
ADJUST BOARD ph1 y 10
ADJUST BOARD ph1 w 120
ADJUST BOARD ph1 h 80
ADJUST BOARD ph1 rotation 180
ADJUST BOARD ph1 border 7
FILTER BOARD
REPORT BOARD
"""),
    ("05_func_filter_predicates", "functional", """CREATE FILTERC 500 500 0
PLACE FILTERC a 0 0 40 30
PLACE FILTERC b 50 0 80 30
PLACE FILTERC c 100 0 120 20
ADJUST FILTERC a rotation 90
ADJUST FILTERC b border 5
ADJUST FILTERC c rotation 270
FILTER FILTERC min_w=50
FILTER FILTERC max_w=80
FILTER FILTERC rot=270
FILTER FILTERC border_min=1
FILTER FILTERC min_w=50 max_w=120 rot=90
FILTER FILTERC border_min=5 border_max=5
"""),
    ("06_func_filter_sort_ties", "functional", """CREATE TIES 900 900 123
PLACE TIES d 100 100 40 40
PLACE TIES c 100 100 30 50
PLACE TIES b 50 200 40 40
PLACE TIES a 50 50 40 40
FILTER TIES sort=area
FILTER TIES sort=x
FILTER TIES sort=y
FILTER TIES sort=id
FILTER TIES sort=x limit=2
"""),
    ("07_func_rollback_chain", "functional", """CREATE REWIND 400 300 5
PLACE REWIND a 0 0 50 50
PLACE REWIND b 60 0 50 50
ADJUST REWIND a w 80
ADJUST REWIND b border 4
REMOVE REWIND a
FILTER REWIND
ROLLBACK REWIND 2
FILTER REWIND
ROLLBACK REWIND 5
REPORT REWIND
"""),
    ("08_func_remove_recovery", "functional", """CREATE EDIT 250 250 7
PLACE EDIT one 0 0 30 30
PLACE EDIT two 40 0 30 30
PLACE EDIT three 80 0 30 30
REMOVE EDIT two
FILTER EDIT
ROLLBACK EDIT 1
REMOVE EDIT three
FILTER EDIT
ROLLBACK EDIT 1
FILTER EDIT
REPORT EDIT
"""),
    ("09_func_overlap_metrics", "functional", """CREATE OVER 100 100 0
PLACE OVER a 0 0 10 10
PLACE OVER b 5 5 10 10
PLACE OVER c 15 15 10 10
PLACE OVER d 0 20 30 30
FILTER OVER sort=area
REPORT OVER
ROLLBACK OVER 2
REPORT OVER
"""),
    ("10_func_multi_canvas", "functional", """CREATE LEFT 300 200 1
CREATE RIGHT 200 300 2
PLACE LEFT l1 0 0 50 50
PLACE LEFT l2 60 0 80 40
PLACE RIGHT r1 0 0 40 60
PLACE RIGHT r2 50 50 100 100
REMOVE LEFT l1
FILTER LEFT
FILTER RIGHT sort=area
REPORT LEFT
REPORT RIGHT
"""),
    ("11_edge_empty", "boundary", """CREATE EMPTY 1 1 0
REPORT EMPTY
FILTER EMPTY
FILTER EMPTY limit=0
FILTER EMPTY min_w=1
ROLLBACK EMPTY 1
REPORT EMPTY
"""),
    ("12_edge_thresholds", "boundary", """CREATE EDGE 10000 10000 16777215
PLACE EDGE corner 9990 9990 10 10
ADJUST EDGE corner border 64
ADJUST EDGE corner rotation 270
PLACE EDGE strip 0 0 10000 1
FILTER EDGE max_w=10 border_min=64
FILTER EDGE min_w=10000
REPORT EDGE
"""),
    ("13_edge_zero_neg_extremes", "boundary", """CREATE ZERO 5 5 0
PLACE ZERO tiny 0 0 1 1
PLACE ZERO max 4 4 1 1
ADJUST ZERO tiny border 0
ADJUST ZERO max border 65
ADJUST ZERO tiny rotation 90
ADJUST ZERO tiny rotation 45
ADJUST ZERO tiny w 0
FILTER ZERO limit=1 sort=area
REPORT ZERO
"""),
    ("14_edge_single_and_ties", "boundary", """CREATE SINGLE 200 200 0
PLACE SINGLE only 10 10 20 20
ADJUST SINGLE only rotation 90
FILTER SINGLE sort=area limit=5
FILTER SINGLE sort=y
REPORT SINGLE
"""),
    ("15_cf_early_exits", "control_flow", """CREATE EXITCASE 50 50 0
PLACE EXITCASE first 0 0 10 10
EXIT
REPORT EXITCASE
PLACE EXITCASE second 10 10 10 10
"""),
    ("16_cf_loop_continue_break", "control_flow", """
CREATE LOOP 100 100 0
PLACE LOOP a 0 0 20 20
BOGUS command
FILTER LOOP
FILTER LOOP min_w=999
FILTER LOOP sort=id
REMOVE LOOP ghost
FILTER LOOP limit=0
QUIT
REPORT LOOP
"""),
    ("17_err_syntax_args", "error_handling", """CREATE
CREATE C 10 10 -5
CREATE C 0 10 0
CREATE C 10 10 16777216
CREATE LOW 10 10 0
PLACE NOPE I 0 0 1 1
PLACE LOW I 0 0 11 10
PLACE LOW I 1 1 2 2
ADJUST LOW I nope 1
ADJUST LOW I w abc
ADJUST LOW I rotation 45
FILTER LOW min_w=abc
FILTER LOW sort=bogus
CREATE LOW 20 20 0
PLACE LOW OK 0 0 5 5
FILTER LOW
REPORT LOW
"""),
    ("18_err_domain_recovery", "error_handling", """CREATE RECOVER 200 200 2
PLACE RECOVER img 0 0 20 20
ADJUST RECOVER img x 500
ADJUST RECOVER img rotation 45
REMOVE RECOVER missing
ROLLBACK RECOVER 99
FILTER RECOVER sort=bogus
FILTER RECOVER min_w=50 max_w=20
FILTER RECOVER border_min=10 border_max=2
CREATE RECOVER 10 10 0
PLACE RECOVER img 0 0 10 10
ADJUST RECOVER img border 9
FILTER RECOVER
REPORT RECOVER
"""),
]


def build_manifest():
    """Write every input file and the exact 20-case manifest."""
    CASES.mkdir(parents=True, exist_ok=True)
    entries = []
    index = 1
    for case_id, tag, text in BASE_CASES:
        path = CASES / (case_id + ".in")
        path.write_text(text, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": "%s coverage for the collage command protocol" % tag,
        })
        index += 1
    generated = [
        ("19_stress_scale", "stress", stress_scale(), "600 deterministic sequential commands"),
        ("20_stress_adversarial_churn", "stress", stress_churn(), "540 churn/rollback cycles"),
    ]
    for case_id, tag, text, description in generated:
        path = CASES / (case_id + ".in")
        path.write_text(text, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p356_photo_collage_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return len(entries)


if __name__ == "__main__":
    count = build_manifest()
    print("generated_cases=%d" % count)
