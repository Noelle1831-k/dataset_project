#!/usr/bin/env python3
"""Deterministic Model-B case generator for p139_graphics_editor."""
import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(7777)
FILTERS = ["NONE", "GRAY", "SEPIA", "BLUR", "SHARPEN"]
SHAPES = ["RECT", "CIRCLE", "TRIANGLE", "LINE"]
MANIFEST_CASES = []


def add_case(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST_CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Create, inspect, tone edit, search and rollup.",
         ["NEW hero 320 240 128", "INSPECT hero", "EDIT hero BRIGHT 25",
          "EDIT hero CONTRAST -10", "INSPECT hero", "FIND w>=320",
          "INSPECT STATS", "EXIT"])

add_case("02_smoke_workflow", "smoke", "Two-image workflow with remove and undo.",
         ["NEW a 100 100 0", "NEW b 200 150 255", "EDIT a RESIZE 120 80",
          "EDIT b FILTER GRAY", "EDIT b TEXT 10 20 8", "REMOVE a", "FIND",
          "UNDO a", "RANK w 2", "INSPECT STATS", "QUIT"])

add_case("03_func_new_inspect", "functional", "Creation defaults and canonical inspect rows.",
         ["NEW alpha 64 48 0", "NEW Beta 128 96 255", "NEW gamma_2 17 9 77",
          "INSPECT alpha", "INSPECT Beta", "INSPECT gamma_2", "FIND sort=id:asc"])

add_case("04_func_edit_geometry", "functional", "Crop, resize, relative rotation and swapped axes.",
         ["NEW geo 200 120 9", "EDIT geo CROP 160 90", "INSPECT geo",
          "EDIT geo ROTATE 90", "INSPECT geo", "EDIT geo RESIZE 300 400",
          "EDIT geo CROP 250 350", "EDIT geo ROTATE 270", "INSPECT geo",
          "EDIT geo ROTATE 180", "INSPECT geo"])

add_case("05_func_edit_tone_filters", "functional", "Brightness and contrast accumulation plus all filters.",
         ["NEW tone 80 60 0", "EDIT tone BRIGHT 40", "EDIT tone BRIGHT -15",
          "EDIT tone CONTRAST 35", "EDIT tone CONTRAST -50",
          "EDIT tone FILTER GRAY",
          "EDIT tone FILTER SEPIA", "EDIT tone FILTER BLUR", "EDIT tone FILTER SHARPEN",
          "EDIT tone FILTER NONE", "INSPECT tone"])

add_case("06_func_annotations", "functional", "Text and shape annotations update ink and area.",
         ["NEW art 300 200 12", "EDIT art TEXT 10 20 12", "EDIT art TEXT 250 150 5",
          "EDIT art SHAPE RECT 30", "EDIT art SHAPE CIRCLE 20",
          "EDIT art SHAPE TRIANGLE 40", "EDIT art SHAPE LINE 50", "INSPECT art",
          "FIND ink>=1000 sort=ink:desc", "RANK ink 1"])

add_case("07_func_find_exact", "functional", "Exact id, filter and state predicates over active/removed docs.",
         ["NEW k1 50 40 0", "NEW k2 70 60 255", "NEW k3 90 80 7",
          "EDIT k1 FILTER GRAY", "EDIT k2 FILTER SEPIA", "EDIT k2 BRIGHT 10",
          "EDIT k3 FILTER GRAY", "REMOVE k1", "FIND filter=GRAY",
          "FIND state=removed", "FIND id=k2", "FIND id=k1", "FIND filter=BLUR"])

add_case("08_func_find_range_sort", "functional", "All range operators, sort directions and limit.",
         ["NEW r1 20 30 0", "NEW r2 40 20 1", "NEW r3 60 10 2", "NEW r4 80 40 3",
          "NEW r5 100 50 4", "EDIT r3 TEXT 1 1 20", "EDIT r4 SHAPE RECT 40",
          "FIND w>=40 sort=w:desc limit=3", "FIND h<30 sort=id:desc",
          "FIND w<=60 sort=h:asc", "FIND rev>0 sort=ink:desc",
          "FIND bg=3 sort=ink:desc limit=2", "FIND limit=1"])

add_case("09_func_rank_ties", "functional", "Leaderboard tie-break by ascending id for every metric.",
         ["NEW t1 50 20 0", "NEW t2 50 30 1", "NEW t3 50 20 2", "NEW t4 50 20 3",
          "EDIT t1 CONTRAST 5", "EDIT t3 CONTRAST 15", "RANK w 4", "RANK h 4",
          "RANK rev 3", "RANK ink 2"])

add_case("10_func_undo_chain", "functional", "Multi-step undo, journal exhaustion and remove restoration.",
         ["NEW trail 100 80 5", "EDIT trail BRIGHT 20", "EDIT trail FILTER GRAY",
          "EDIT trail TEXT 5 5 9", "EDIT trail SHAPE RECT 7", "INSPECT trail",
          "UNDO trail 3", "INSPECT trail", "UNDO trail 2", "INSPECT trail",
          "REMOVE trail", "UNDO trail", "INSPECT trail"])

add_case("11_func_cross_state", "functional", "Queries, mutation, removal, rollback and globals stay consistent.",
         ["NEW x1 120 90 0", "NEW x2 200 70 3", "EDIT x1 FILTER SHARPEN",
          "EDIT x2 TEXT 10 10 30", "FIND sort=ink:desc", "RANK h 2",
          "REMOVE x2", "FIND", "FIND state=removed", "UNDO x2 1",
          "EDIT x1 BRIGHT -25", "INSPECT x1", "UNDO x1 2", "INSPECT STATS"])

add_case("12_edge_empty", "boundary", "Empty registry and blank lines produce safe zero rollups.",
         ["", "   ", "FIND", "FIND state=removed", "INSPECT STATS", "RANK ink 5",
          "UNDO missing", "INSPECT missing", "", "EXIT"])

add_case("13_edge_thresholds", "boundary", "Inclusive dimensions, clamped deltas and text extrema.",
         ["NEW edge 64 32 0", "EDIT edge CROP 64 32", "EDIT edge CROP 1 1",
          "EDIT edge RESIZE 4096 4096", "EDIT edge BRIGHT -100",
          "EDIT edge BRIGHT -100", "EDIT edge BRIGHT 100", "EDIT edge CONTRAST 100",
          "EDIT edge CONTRAST -100", "EDIT edge TEXT 4095 4095 64",
          "EDIT edge TEXT 0 0 1", "EDIT edge SHAPE RECT 512", "INSPECT edge"])

add_case("14_edge_zero_neg_extremes", "boundary", "Zero, negative, one-past and wrong-type edge arguments.",
         ["NEW m 10 10 0", "NEW z0 0 10 0", "NEW z1 10 -5 0", "NEW z2 10 10 256",
          "EDIT m BRIGHT -101", "EDIT m CONTRAST 101", "EDIT m TEXT -1 0 5",
          "EDIT m TEXT 10 0 5", "EDIT m TEXT 0 0 0", "EDIT m SHAPE RECT 0",
          "EDIT m SHAPE RECT 513", "EDIT m ROTATE 45", "EDIT m CROP 11 10",
          "EDIT m FILTER INK", "NEW bad-id 10 10 0", "INSPECT m", "FIND w=0"])

add_case("15_edge_single_ties", "boundary", "Single record plus identical sort keys with id tie-breaks.",
         ["NEW s1 40 40 0", "NEW s2 40 40 0", "NEW s3 40 40 0", "NEW s4 40 40 0",
          "RANK w 4", "RANK h 3", "FIND sort=w:desc limit=3",
          "FIND sort=id:desc limit=4", "FIND limit=1"])

add_case("16_edge_caps", "boundary", "Maximum canvas, text, shape, history and undo limits.",
         ["NEW cap 4096 4096 255", "EDIT cap TEXT 4095 4095 64",
          "EDIT cap TEXT 0 0 64", "EDIT cap SHAPE LINE 512",
          "EDIT cap SHAPE CIRCLE 512", "INSPECT cap", "EDIT cap RESIZE 1 1",
          "EDIT cap CROP 1 1", "UNDO cap", "UNDO cap 2", "INSPECT cap",
          "NEW low 1 1 0", "UNDO low 2", "RANK ink 50"])

add_case("17_cf_early_exits", "control_flow", "EXIT short-circuits all later commands.",
         ["NEW live 10 10 5", "EDIT live FILTER BLUR", "INSPECT live", "EXIT",
          "EDIT live BRIGHT 50", "NEW ghost 1 1 0", "INSPECT ghost"])

add_case("18_cf_guard_loops", "control_flow", "Guard clauses after invalid branches followed by repairs.",
         ["NEW flow 20 10 0", "EDIT flow CROP 21 10", "EDIT flow RESIZE 30 20",
          "EDIT flow TEXT 30 0 4", "EDIT flow TEXT 29 19 2", "REMOVE flow",
          "EDIT flow BRIGHT 1", "UNDO flow", "RANK x 3", "RANK w 0",
          "FIND nope=3", "FIND w>=20 sort=w:desc", "INSPECT flow"])

add_case("19_err_syntax_args", "error_handling", "Bad command arity, types and unknown keywords recover cleanly.",
         ["BOGUS", "NEW", "NEW a 10", "NEW a ten 10 0", "NEW bad!id 10 10 0",
          "EDIT", "EDIT a", "EDIT a CROP", "EDIT a TEXT 1 2", "UNDO",
          "INSPECT", "RANK", "RANK w", "FIND =", "FIND w=x", "NEW ok 10 10 0",
          "EDIT ok ZOOM 2", "FIND sort=oops:desc", "INSPECT ok"])

add_case("20_err_domain_recovery", "error_handling", "Domain errors do not mutate state and valid recovery follows.",
         ["NEW d1 60 40 0", "NEW d2 60 40 0", "NEW d1 60 40 0", "EDIT ghost BRIGHT 5",
          "REMOVE d1", "EDIT d1 CONTRAST 5", "INSPECT d1", "REMOVE d1",
          "UNDO d1", "EDIT d1 BRIGHT 15", "EDIT d1 FILTER ROSE",
          "EDIT d1 SHAPE HEX 2", "FIND filter=ROSE", "FIND state=gone",
          "FIND w>=60 sort=w:desc", "INSPECT STATS"])

# 21: deterministic scale case, 600+ commands.
stress = []
stress_ids = []
for index in range(40):
    image_id = "img%02d" % index
    stress_ids.append(image_id)
    width = RNG.randint(40, 300)
    height = RNG.randint(40, 300)
    background = RNG.randint(0, 255)
    stress.append("NEW %s %d %d %d" % (image_id, width, height, background))
for round_index in range(12):
    for offset, image_id in enumerate(stress_ids):
        branch = (round_index + offset) % 8
        if branch == 0:
            stress.append("EDIT %s RESIZE %d %d" % (
                image_id, RNG.randint(40, 300), RNG.randint(40, 300)))
        elif branch == 1:
            stress.append("EDIT %s ROTATE 90" % image_id)
        elif branch == 2:
            stress.append("EDIT %s BRIGHT %d" % (image_id, RNG.randint(-25, 25)))
        elif branch == 3:
            stress.append("EDIT %s CONTRAST %d" % (image_id, RNG.randint(-25, 25)))
        elif branch == 4:
            stress.append("EDIT %s FILTER %s" % (image_id, RNG.choice(FILTERS)))
        elif branch == 5:
            stress.append("EDIT %s TEXT %d %d %d" % (
                image_id, RNG.randint(0, 20), RNG.randint(0, 20), RNG.randint(1, 20)))
        elif branch == 6:
            stress.append("EDIT %s SHAPE %s %d" % (
                image_id, RNG.choice(SHAPES), RNG.randint(1, 60)))
        else:
            stress.append("EDIT %s CROP %d %d" % (
                image_id, RNG.randint(20, 40), RNG.randint(20, 40)))
for image_id in stress_ids:
    stress.append("INSPECT %s" % image_id)
for image_id in stress_ids:
    stress.append("UNDO %s %d" % (image_id, RNG.randint(1, 2)))
for index in range(20):
    if index % 2 == 0:
        stress.append("FIND w>=%d sort=w:desc limit=5" % RNG.randint(40, 180))
    else:
        stress.append("RANK %s %d" % (RNG.choice(["w", "h", "rev", "ink"]),
                                     RNG.randint(1, 5)))
for index in range(5):
    stress.append("REMOVE img%02d" % (index * 3))
    stress.append("UNDO img%02d" % (index * 3))
stress.extend(["INSPECT STATS", "FIND state=removed limit=10", "RANK ink 5", "EXIT"])
add_case("21_stress_scale", "stress", "Forty documents, 480 edits, scans, rollbacks and global metrics.",
         stress)

# 22: adversarial create/edit/remove/undo/query churn, exactly 60 cycles.
churn = []
for index in range(10):
    churn.append("NEW base%d %d %d %d" % (
        index, RNG.randint(30, 120), RNG.randint(30, 120), RNG.randint(0, 255)))
for cycle in range(60):
    image_id = "churn%d" % cycle
    churn.append("NEW %s %d %d %d" % (
        image_id, RNG.randint(20, 90), RNG.randint(20, 90), RNG.randint(0, 255)))
    churn.append("EDIT %s RESIZE %d %d" % (
        image_id, RNG.randint(30, 100), RNG.randint(30, 100)))
    churn.append("EDIT %s FILTER %s" % (image_id, RNG.choice(FILTERS)))
    churn.append("EDIT %s TEXT 5 5 %d" % (image_id, RNG.randint(1, 30)))
    churn.append("REMOVE %s" % image_id)
    churn.append("FIND state=removed limit=5")
    churn.append("UNDO %s" % image_id)
    churn.append("INSPECT %s" % image_id)
churn.extend(["RANK rev 5", "FIND filter=SEPIA limit=5", "INSPECT STATS", "EXIT"])
add_case("22_stress_adversarial_churn", "stress", "Sixty create/edit/remove/undo/query churn cycles.",
         churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p139_graphics_editor",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST_CASES,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(MANIFEST_CASES))
