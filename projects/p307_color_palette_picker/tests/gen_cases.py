"""Deterministic generator for the 22 semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
SEED = 2026


def hexc(r, g, b):
    return "#%02x%02x%02x" % (r % 256, g % 256, b % 256)


def palette_line(tag):
    return [tag]


def case_smoke_basic():
    return [
        "PHOTO sky 6 #1e3a8a #1e40af #2563eb #3b82f6 #93c5fd #dbeafe",
        "EXTRACT sky 3",
        "PALETTE sky",
        "MATCH sky #ffffff",
        "STATS",
        "QUIT",
    ]


def case_smoke_workflow():
    return [
        "PHOTO alpha 4 #ff0000 #00ff00 #0000ff #808080",
        "PHOTO beta 3 #010203 #040506 #070809",
        "EXTRACT alpha 2",
        "EXTRACT beta 3",
        "HARMONY alpha triad",
        "PALETTE beta",
        "DROP beta",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_photo_lifecycle():
    return [
        "PHOTO roll 3 #112233 #445566 #778899",
        "PHOTO roll 2 #000000 #ffffff",
        "PHOTO finale 1 #abcdef",
        "DROP finale",
        "DROP ghost",
        "PALETTE ghost",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_extract_ranking():
    rows = []
    rows.append("PHOTO rank 10 #ff0000 #fe0000 #fd0000 #00ff00 #01ff00 "
                "#0000ff #000001 #101010 #000000 #ffffff")
    rows.append("EXTRACT rank 8")
    rows.append("PALETTE rank")
    rows.append("EXTRACT rank 4")
    rows.append("PALETTE rank")
    rows.append("EXTRACT rank 1")
    rows.append("PALETTE rank")
    rows.append("MATCH rank #00ffff")
    return rows


def case_palette_limits():
    return [
        "PHOTO lim 3 #404040 #808080 #b0b0b0",
        "EXTRACT lim 1",
        "PALETTE lim",
        "EXTRACT lim 9",
        "EXTRACT lim 0",
        "EXTRACT lim 3",
        "PALETTE lim",
        "PHOTO lim 1 #123456",
        "PHOTO nothing 1 #123456",
        "EXTRACT nothing 2",
        "UNDO",
        "STATS",
    ]


def case_match_ties():
    return [
        "PHOTO tie 4 #000000 #200000 #004000 #000020",
        "EXTRACT tie 4",
        "PALETTE tie",
        "MATCH tie #100000",
        "MATCH tie #000000",
        "MATCH tie #ffffff",
        "MATCH tie #201000",
        "MATCH tie #zzzzzz",
    ]


def case_harmony_schemes():
    return [
        "PHOTO hue 4 #c81e1e #a01818 #e03030 #801010",
        "EXTRACT hue 2",
        "HARMONY hue comp",
        "HARMONY hue analog",
        "HARMONY hue triad",
        "HARMONY hue COMP",
        "HARMONY hue split",
        "HARMONY ghost comp",
        "PHOTO raw 2 #000000 #ffffff",
        "EXTRACT raw 2",
        "HARMONY raw triad",
        "HARMONY raw analog",
        "PALETTE raw",
    ]


def case_undo_replay():
    return [
        "PHOTO u 2 #0a0a0a #141414",
        "EXTRACT u 1",
        "PHOTO u 4 #ff0000 #00ff00 #0000ff #ffff00",
        "EXTRACT u 2",
        "PALETTE u",
        "UNDO",
        "PALETTE u",
        "UNDO",
        "PALETTE u",
        "UNDO",
        "PALETTE u",
        "UNDO",
        "UNDO",
        "STATS",
    ]


def case_cross_state():
    return [
        "PHOTO c1 3 #ff8800 #ff9900 #ffaa00",
        "EXTRACT c1 2",
        "PHOTO c2 2 #001122 #334455",
        "EXTRACT c2 1",
        "DROP c1",
        "STATS",
        "PALETTE c2",
        "UNDO",
        "PALETTE c1",
        "STATS",
        "EXTRACT c1 2",
        "DROP c2",
        "UNDO",
        "UNDO",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_stats_aggregation():
    return [
        "PHOTO s1 1 #000000",
        "PHOTO s2 1 #ffffff",
        "PHOTO s3 2 #808080 #404040",
        "PHOTO s4 3 #102030 #405060 #708090",
        "STATS",
        "EXTRACT s3 1",
        "STATS",
        "DROP s1",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_edge_empty():
    return ["", "   ", "\t", "", "  \t  ", ""]


def case_edge_thresholds():
    cols = [hexc(i * 4, 255 - i * 4, (i * 7) % 256) for i in range(64)]
    rows = ["PHOTO one 1 #7f7f7f", "EXTRACT one 1", "PALETTE one", "MATCH one #7f7f7f"]
    rows.append("PHOTO max 64 " + " ".join(cols))
    rows.append("EXTRACT max 8")
    rows.append("PALETTE max")
    rows.append("EXTRACT max 9")
    rows.append("EXTRACT one 0")
    rows.append("PHOTO max 64 " + " ".join(cols[:-1]))
    rows.append("STATS")
    return rows


def case_edge_extremes():
    return [
        "PHOTO dark 3 #000000 #000001 #010000",
        "EXTRACT dark 3",
        "PALETTE dark",
        "MATCH dark #000000",
        "PHOTO bright 2 #ffffff #fffffe",
        "EXTRACT bright 2",
        "MATCH bright #ffffff",
        "PHOTO neg -1 #000000",
        "PHOTO neg +2 #000000 #ffffff",
        "EXTRACT neg +2",
        "PALETTE neg",
        "PHOTO neg 1 #GGGGGG",
        "PHOTO neg 1 #fff",
        "STATS",
    ]


def case_edge_single_ties():
    return [
        "PHOTO solo 1 #123456",
        "EXTRACT solo 1",
        "PALETTE solo",
        "MATCH solo #000000",
        "HARMONY solo analog",
        "PHOTO quad 4 #001000 #000010 #100000 #000000",
        "EXTRACT quad 3",
        "PALETTE quad",
        "EXTRACT quad 4",
        "PALETTE quad",
        "STATS",
    ]


def case_early_exits():
    return [
        "STATS",
        "PALETTE missing",
        "DROP missing",
        "MATCH ghost #010203",
        "EXTRACT ghost 1",
        "HARMONY ghost comp",
        "QUIT",
        "PHOTO never 1 #abcdef",
        "STATS",
        "UNDO",
    ]


def case_loop_control():
    return [
        "",
        "stats",
        "  Photo   mix   3   #AA0000   #00BB00   #0000CC  ",
        "\tEXTRACT\tmix\t2",
        "",
        "palette mix",
        "Harmony mix analog",
        "MATCH mix #123456",
        "UNDO",
        "palette mix",
        "   ",
        "hArMoNy miX triad",
        "quit",
        "STATS",
    ]


def case_err_syntax():
    return [
        "PHOTO",
        "PHOTO only",
        "PHOTO x",
        "PHOTO x 2",
        "PHOTO x 2 #000000",
        "PHOTO x two #000000 #ffffff",
        "PHOTO x 3 #000000 #ffffff #123456",
        "PHOTO x -2 #000000 #ffffff",
        "PHOTO x 1 #12345",
        "PHOTO x 1 0x12345",
        "EXTRACT",
        "EXTRACT x",
        "EXTRACT x 1 2",
        "PALETTE",
        "PALETTE x extra",
        "MATCH x",
        "HARMONY x",
        "UNDO extra",
        "STATS extra",
        "BOGUS x 1",
    ]


def case_err_recovery():
    return [
        "UNDO",
        "PALETTE p",
        "EXTRACT p 1",
        "MATCH p #000000",
        "HARMONY p triad",
        "PHOTO p 2 #101010 #202020",
        "PHOTO p 2 #303030 #404040",
        "EXTRACT p 5",
        "PALETTE p",
        "MATCH p #ffffff",
        "HARMONY p comp",
        "DROP p",
        "DROP p",
        "UNDO",
        "PALETTE p",
        "UNDO",
        "EXTRACT p 1",
        "STATS",
    ]


def case_ordering_scale():
    rows = []
    groups = [
        ("2a2a2a", 3), ("4a4a4a", 3), ("6a6a6a", 2), ("8a8a8a", 2),
        ("aa2a2a", 1), ("2aaa2a", 1), ("2a2aaa", 1), ("fafa2a", 1),
    ]
    tokens = []
    for body, count in groups:
        for _ in range(count):
            tokens.append("#" + body)
    rows.append("PHOTO ord " + str(len(tokens)) + " " + " ".join(tokens))
    rows.append("EXTRACT ord 8")
    rows.append("PALETTE ord")
    rows.append("EXTRACT ord 3")
    rows.append("PALETTE ord")
    rows.append("STATS")
    return rows


def case_id_hex_matrix():
    return [
        "PHOTO a 1 #000000",
        "PHOTO A 1 #000000",
        "PHOTO 0 1 #000000",
        "PHOTO _ 1 #000000",
        "PHOTO " + "z" * 16 + " 1 #000000",
        "PHOTO " + "z" * 17 + " 1 #000000",
        "PHOTO bad-id 1 #000000",
        "PHOTO bad.id 1 #000000",
        "PHOTO bad id 1 #000000",
        "PHOTO ok 1 #ABCDEF",
        "EXTRACT ok 1",
        "PALETTE ok",
        "PHOTO ok2 1 #abcdeg",
        "PHOTO ok2 1 #abcde",
        "PHOTO ok2 1 abcdef",
        "EXTRACT ok2 1",
        "PALETTE ok2",
        "STATS",
    ]


def case_stress_scale():
    rng = random.Random(SEED)
    rows = []
    for i in range(100):
        pid = "p%03d" % i
        n = 6 + (i % 5)
        cols = [hexc(rng.randrange(256), rng.randrange(256), rng.randrange(256)) for _ in range(n)]
        rows.append("PHOTO " + pid + " " + str(n) + " " + " ".join(cols))
    for i in range(100):
        pid = "p%03d" % i
        rows.append("EXTRACT " + pid + " " + str(1 + (i % 6)))
        rows.append("PALETTE " + pid)
        rows.append("MATCH " + pid + " " + hexc(rng.randrange(256), rng.randrange(256), rng.randrange(256)))
        rows.append("HARMONY " + pid + " " + ("comp", "analog", "triad")[i % 3])
    for i in range(0, 60, 2):
        rows.append("DROP p%03d" % i)
    for i in range(0, 100, 10):
        rows.append("STATS")
        rows.append("UNDO")
    rows.append("STATS")
    rows.append("QUIT")
    return rows


def case_stress_churn():
    rng = random.Random(SEED + 7)
    rows = []
    for i in range(120):
        pid = "q%02d" % (i % 20)
        n = 3 + (i % 4)
        cols = [hexc(rng.randrange(256), rng.randrange(256), rng.randrange(256)) for _ in range(n)]
        rows.append("PHOTO " + pid + " " + str(n) + " " + " ".join(cols))
        rows.append("EXTRACT " + pid + " " + str(1 + (i % 3)))
        rows.append("PALETTE " + pid)
        rows.append("MATCH " + pid + " " + hexc(255 - (i % 256), i % 256, (i * 3) % 256))
        rows.append("HARMONY " + pid + " " + ("analog", "triad", "comp")[i % 3])
        if i % 3 == 0:
            rows.append("UNDO")
        if i % 6 == 1:
            rows.append("STATS")
        if i % 7 == 2:
            rows.append("DROP " + pid)
        if i % 11 == 4:
            rows.append("UNDO")
    rows.append("STATS")
    rows.append("UNDO")
    rows.append("STATS")
    return rows


CASES = [
    ("01_smoke_basic", "smoke", "Single photo extraction with palette, match and stats.", case_smoke_basic),
    ("02_smoke_workflow", "smoke", "Two photos, extraction, harmony, drop and undo.", case_smoke_workflow),
    ("03_func_photo_lifecycle", "functional", "Create, duplicate, delete, undo across photo records.", case_photo_lifecycle),
    ("04_func_extract_ranking", "functional", "Bucket aggregation ranking at k=8,4,1.", case_extract_ranking),
    ("05_func_palette_limits", "functional", "Palette k bounds, re-extraction and undo chains.", case_palette_limits),
    ("06_func_match_ties", "functional", "Nearest-color matching with lexicographic tie breaks.", case_match_ties),
    ("07_func_harmony_schemes", "functional", "Complementary, analogous and triadic generation.", case_harmony_schemes),
    ("08_func_undo_replay", "functional", "Nested extraction then repeated rollback replay.", case_undo_replay),
    ("09_func_cross_state", "functional", "Undo restores deleted photos together with palettes.", case_cross_state),
    ("10_func_stats_aggregation", "functional", "Mean and median luminance across photo pools.", case_stats_aggregation),
    ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output.", case_edge_empty),
    ("12_edge_thresholds", "boundary", "n=1, n=64 and k=0/8/9 boundary sweeps.", case_edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "Black, white, signed counts and malformed colors.", case_edge_extremes),
    ("14_edge_single_and_ties", "boundary", "Single-color palettes and full count ties.", case_edge_single_ties),
    ("15_cf_early_exits", "control_flow", "Guard-clause errors then QUIT stops the stream.", case_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "Blank lines, casing, tabs and spacing variation.", case_loop_control),
    ("17_err_syntax_args", "error_handling", "Arity and token type violations for every verb.", case_err_syntax),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands.", case_err_recovery),
    ("19_stress_scale", "stress", "540-command scale run over 100 generated photos.", case_stress_scale),
    ("20_stress_adversarial_churn", "stress", "Interleaved create/extract/drop/undo churn.", case_stress_churn),
    ("21_func_palette_ordering", "functional", "Dense count ties exercise full ranking order.", case_ordering_scale),
    ("22_err_id_hex_matrix", "error_handling", "Identifier and hex token validation matrix.", case_id_hex_matrix),
]


def write_case(case_id, tag, description, rows):
    in_path = os.path.join(CASE_DIR, case_id + ".in")
    with open(in_path, "w", encoding="utf-8") as handle:
        for row in rows:
            handle.write(row + "\n")
    entry = {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }
    return entry


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    entries = []
    for case_id, tag, description, builder in CASES:
        rows = builder()
        entries.append(write_case(case_id, tag, description, rows))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p307_color_palette_picker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(entries), "cases")


if __name__ == "__main__":
    main()
