"""Generate the deterministic 20-case semantic preservation suite."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
CASES.mkdir(parents=True, exist_ok=True)

CASES_LIST = []


def normalize_text_layers(lines):
    fixed = []
    for line in lines:
        parts = line.split()
        if (len(parts) == 8 and parts[0] == "ADD" and parts[2] == "text"
                and not parts[7].startswith("#")):
            parts.insert(7, "#FFFFFF")
            line = " ".join(parts)
        fixed.append(line)
    return fixed


def add_case(case_id, tag, description, lines):
    lines = normalize_text_layers(lines)
    body = "\n".join(lines)
    if body:
        body += "\n"
    (CASES / (case_id + ".in")).write_text(body, encoding="utf-8")
    CASES_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def size_commands(prefix, dimensions, bg="112233"):
    lines = []
    for index, (width, height) in enumerate(dimensions):
        lines.append("CREATE {}{} {} {} #{}".format(prefix, index, width, height, bg))
    return lines


def populate(prefix, count, width=64, height=36):
    lines = []
    for index in range(count):
        asset = "{}{}".format(prefix, index)
        lines.append("CREATE {} {} {} #{}".format(asset, width, height, ["203040", "402010", "104020"][index % 3]))
        lines.append("ADD {} shape 4 4 {} {} #FFCC44".format(asset, width // 3, height // 3))
        if index % 2 == 0:
            lines.append("ADD {} text 8 8 {} 10 L{}".format(asset, width // 2, index))
    return lines


add_case("01_smoke_basic", "smoke",
         "Create one thumbnail, add text and shape, rank, export and undo.",
         ["CREATE hero 128 72 #123456",
          "ADD hero text 10 10 50 16 #FFFFFF TITLE",
          "ADD hero shape 80 30 36 20 #FFCC00",
          "QUERY rank 3",
          "EXPORT hero webp",
          "QUERY stats",
          "UNDO 1",
          "QUERY stats"])

add_case("02_smoke_workflow", "smoke",
         "Two-asset workflow with list, filtered rank, removal and restore.",
         ["CREATE intro 100 56 #204060",
          "CREATE outro 80 45 #601020",
          "ADD intro text 5 5 30 10 HELLO",
          "ADD intro shape 60 20 20 20 #00FF88",
          "ADD outro text 4 4 40 12 OUTRO",
          "FILTER intro cool",
          "EXPORT intro png",
          "EXPORT outro jpg",
          "QUERY list",
          "QUERY rank 2 png",
          "QUERY stats",
          "REMOVE outro",
          "QUERY stats",
          "UNDO 1",
          "QUERY list"])

add_case("03_func_create_add", "functional",
         "Create and update paths with both layer kinds and all query modes.",
         ["CREATE alpha 160 90 #0A141E",
          "ADD alpha text 7 9 70 18 HEADLINE",
          "ADD alpha shape 96 42 40 28 #E8A020",
          "ADD alpha text 10 60 44 12 SUBLINE",
          "QUERY list",
          "QUERY rank 5",
          "EXPORT alpha png",
          "QUERY rank 1 png",
          "QUERY stats",
          "UNDO 1",
          "QUERY list"])

add_case("04_func_filters", "functional",
         "Exercise all six tonal filters and their persistent effects.",
         ["CREATE f0 72 40 #305070",
          "CREATE f1 72 40 #704030",
          "CREATE f2 72 40 #207040",
          "CREATE f3 64 64 #808080",
          "ADD f0 shape 8 8 30 16 #FFFFFF",
          "ADD f1 shape 8 8 30 16 #FFFFFF",
          "ADD f2 shape 8 8 30 16 #FFFFFF",
          "ADD f3 text 4 4 40 12 FILTER",
          "FILTER f0 grayscale",
          "FILTER f1 warm",
          "FILTER f2 cool",
          "FILTER f3 bright",
          "FILTER f1 contrast",
          "FILTER f2 vintage",
          "EXPORT f0 png",
          "EXPORT f1 jpg",
          "EXPORT f2 webp",
          "EXPORT f3 png",
          "QUERY stats",
          "QUERY rank 4",
          "UNDO 2",
          "QUERY list"])

add_case("05_func_remove_layer", "functional",
         "Remove middle layers, shift indexes and restore by undo.",
         ["CREATE card 120 68 #151515",
          "ADD card text 4 4 50 14 ONE",
          "ADD card shape 10 24 30 20 #AA2200",
          "ADD card text 48 24 60 14 TWO",
          "ADD card shape 50 46 40 16 #22AA55",
          "REMOVE card 1",
          "QUERY list",
          "REMOVE card 0",
          "REMOVE card 5",
          "QUERY rank 3",
          "UNDO 2",
          "QUERY list",
          "UNDO 3",
          "QUERY rank 3"])

add_case("06_func_remove_asset", "functional",
         "Delete assets, preserve order, and rebuild them through undo.",
         ["CREATE g0 40 30 #111111",
          "CREATE g1 50 30 #222222",
          "CREATE g2 60 30 #333333",
          "CREATE g3 70 30 #444444",
          "ADD g1 text 2 2 20 8 A",
          "ADD g2 shape 5 5 20 10 #FFFFFF",
          "REMOVE g0",
          "REMOVE g2",
          "QUERY list",
          "QUERY rank 4",
          "QUERY stats",
          "UNDO 1",
          "QUERY list",
          "UNDO 1",
          "QUERY rank 4"])

add_case("07_func_export_formats", "functional",
         "Export all formats, verify per-format counters and filtered ranking.",
         ["CREATE e0 96 54 #0F2027",
          "CREATE e1 96 54 #203A43",
          "CREATE e2 96 54 #2C5364",
          "ADD e0 text 5 5 50 14 PNG",
          "ADD e1 shape 30 20 40 20 #FFAA00",
          "ADD e2 text 8 8 45 12 WEBP",
          "FILTER e0 contrast",
          "EXPORT e0 png",
          "EXPORT e1 jpg",
          "EXPORT e2 webp",
          "EXPORT e1 png",
          "QUERY rank 12",
          "QUERY rank 12 png",
          "QUERY rank 12 jpg",
          "QUERY rank 12 webp",
          "QUERY stats",
          "UNDO 1",
          "QUERY rank 12 png"])

tie_lines = ["CREATE t2 64 36 #202020",
             "CREATE t0 64 36 #202020",
             "CREATE t1 64 36 #202020",
             "ADD t2 shape 8 8 20 12 #CCCCCC",
             "ADD t0 shape 8 8 20 12 #CCCCCC",
             "ADD t1 shape 8 8 20 12 #CCCCCC",
             "ADD t2 text 0 20 40 10 SAME",
             "ADD t0 text 0 20 40 10 SAME",
             "ADD t1 text 0 20 40 10 SAME",
             "CREATE wide 80 36 #101010",
             "ADD wide shape 10 8 30 12 #CCCCCC"]
add_case("08_func_rank_ties", "functional",
         "Lexicographic ID tie-breaks and secondary area ordering.",
         tie_lines + ["QUERY rank 6",
                      "EXPORT t1 jpg",
                      "QUERY rank 3 jpg",
                      "QUERY list",
                      "REMOVE wide",
                      "QUERY rank 5"])

add_case("09_func_stats_median", "functional",
         "Aggregate totals, integer mean, upper median and best-ID selection.",
         ["CREATE s0 10 10 #101010",
          "CREATE s1 20 20 #202020",
          "CREATE s2 30 30 #303030",
          "CREATE s3 40 40 #404040",
          "CREATE s4 50 50 #505050",
          "ADD s0 text 0 0 8 5 A",
          "ADD s1 shape 2 2 10 10 #FFFFFF",
          "ADD s2 text 3 3 20 8 MEDIAN",
          "ADD s3 shape 4 4 20 20 #00FF00",
          "ADD s4 text 5 5 30 10 LARGE",
          "FILTER s2 warm",
          "FILTER s3 contrast",
          "EXPORT s1 png",
          "EXPORT s4 webp",
          "QUERY stats",
          "REMOVE s0",
          "QUERY stats"])

add_case("10_func_undo_restore", "functional",
         "Nested undo of deletion, filter and export state transitions.",
         ["CREATE a 60 40 #123123",
          "CREATE b 50 50 #321321",
          "ADD a text 2 2 30 10 A",
          "ADD b shape 4 4 20 20 #FFFFFF",
          "FILTER a grayscale",
          "EXPORT b png",
          "REMOVE a",
          "QUERY stats",
          "UNDO 2",
          "QUERY stats",
          "UNDO 3",
          "QUERY stats",
          "UNDO 20",
          "QUERY stats",
          "UNDO 1"])

add_case("11_edge_empty", "boundary",
         "Empty and whitespace-only stdin must produce no output.",
         ["   ", "", "\t", "  \t  "])

add_case("12_edge_thresholds", "boundary",
         "Exact dimension, coordinate, color and index boundaries.",
         ["CREATE one 1 1 #000000",
          "ADD one shape 0 0 1 1 #FFFFFF",
          "EXPORT one png",
          "CREATE max 256 256 #FFFFFF",
          "ADD max text 0 0 256 256 #000000 X",
          "ADD max shape 255 255 1 1 #123456",
          "ADD max shape 256 0 1 1 #123456",
          "QUERY rank 12",
          "QUERY stats",
          "REMOVE max 0",
          "REMOVE max 0",
          "REMOVE max 0",
          "UNDO 2",
          "QUERY list"])

add_case("13_edge_zero_neg_extremes", "boundary",
         "Zero, negative, over-limit and malformed numeric inputs, then recovery.",
         ["CREATE z 0 10 #000000",
          "CREATE z 10 -2 #000000",
          "CREATE z 10 10 #GG0000",
          "CREATE z 10 10 #000000",
          "ADD z shape -1 0 2 2 #FFFFFF",
          "ADD z shape 10 0 1 1 #FFFFFF",
          "ADD z text 0 0 5 5 #FFFFFF",
          "ADD z shape 0 0 5 5 #FFFFFF EXTRA",
          "EXPORT z bmp",
          "QUERY rank 0",
          "QUERY rank 99",
          "QUERY list bmp",
          "UNDO 0",
          "REMOVE z 9",
          "REMOVE z 7",
          "ADD z shape 0 0 5 5 #FFFFFF",
          "QUERY rank 1",
          "UNDO 1",
          "UNDO 1"])

add_case("14_edge_single_and_ties", "boundary",
         "Single asset, equal-score IDs and export-filtered ties.",
         ["CREATE solo 32 18 #334455",
          "ADD solo text 1 1 20 8 SOLO",
          "QUERY rank 5",
          "CREATE a 48 27 #111111",
          "CREATE b 48 27 #111111",
          "CREATE c 48 27 #111111",
          "ADD a shape 4 4 16 10 #FFFFFF",
          "ADD b shape 4 4 16 10 #FFFFFF",
          "ADD c shape 4 4 16 10 #FFFFFF",
          "EXPORT b png",
          "QUERY rank 8",
          "QUERY rank 8 png",
          "QUERY stats",
          "REMOVE a",
          "UNDO 1",
          "QUERY rank 8"])

add_case("15_cf_early_exits", "control_flow",
         "Blank lines, QUIT argument guard and immediate QUIT termination.",
         ["", "CREATE e 20 20 #123456",
          "ADD e shape 1 1 8 8 #FFFFFF",
          "QUERY rank 2",
          "QUIT extra",
          "QUERY stats",
          "QUIT",
          "CREATE ignored 10 10 #FFFFFF",
          "ADD ignored shape 0 0 1 1 #000000"])

add_case("16_cf_loop_continue_break", "control_flow",
         "Repeated layer/filter loops with index shifts and empty-format filters.",
         ["CREATE loop0 80 45 #102030",
          "CREATE loop1 80 45 #301020",
          "CREATE loop2 80 45 #203010"]
         + ["ADD loop{} text {} 4 30 8 L{}".format(i % 3, 2 + i, i) for i in range(8)]
         + ["REMOVE loop0 0", "REMOVE loop0 0", "REMOVE loop0 0"]
         + ["FILTER loop{} {}".format(i % 3, ["warm", "cool", "contrast", "grayscale"][i % 4])
            for i in range(8)]
         + ["EXPORT loop0 png", "EXPORT loop1 jpg", "QUERY rank 3 webp",
            "QUERY list", "QUERY stats", "UNDO 4", "QUERY list",
            "QUERY rank 2 png", "QUERY rank 2 jpg"])

add_case("17_err_syntax_args", "error_handling",
         "Malformed arity and unknown commands followed by a valid recovery.",
         ["CREATE", "CREATE a", "CREATE a 1", "CREATE a 1 1",
          "CREATE a 1 1 #000000 EXTRA",
          "ADD", "ADD a", "ADD a text 0 0 1 1",
          "FILTER", "FILTER a", "FILTER a warm extra",
          "REMOVE", "REMOVE a 0 extra",
          "EXPORT", "EXPORT a", "EXPORT a png extra",
          "QUERY", "QUERY nope", "QUERY rank", "QUERY rank 1 png extra",
          "QUERY list png extra", "QUERY stats extra",
          "UNDO", "UNDO 1 2", "BOGUS alpha beta",
          "QUIT now",
          "CREATE good 24 16 #445566",
          "ADD good shape 2 2 8 8 #FFFFFF",
          "QUERY stats",
          "QUIT"])

add_case("18_err_domain_recovery", "error_handling",
         "Capacity, duplicate, layer-limit, bounds, format and empty-undo failures.",
         size_commands("c", [(64, 48)] * 12)
         + ["CREATE c0 10 10 #000000", "CREATE overflow 10 10 #000000"]
         + ["ADD c0 shape 0 0 8 8 #FFFFFF" for _ in range(8)]
         + ["ADD c0 shape 0 0 8 8 #FFFFFF",
            "ADD c1 shape 60 0 10 10 #FFFFFF",
            "REMOVE ghost",
            "REMOVE c1 3",
            "EXPORT c1 gif",
            "QUERY rank 12 bogus",
            "UNDO 3", "QUERY stats", "UNDO 1000", "QUERY stats",
            "UNDO 1",
            "CREATE recover 40 30 #FFFFFF",
            "ADD recover text 2 2 30 10 FIX",
            "FILTER recover cool",
            "EXPORT recover webp",
            "QUERY rank 4",
            "QUERY stats"])


def stress_scale():
    lines = size_commands("s", [(48, 27), (64, 36), (96, 54), (128, 72),
                               (80, 45), (72, 40), (160, 90), (100, 56)])
    dims = [(48, 27), (64, 36), (96, 54), (128, 72),
            (80, 45), (72, 40), (160, 90), (100, 56)]
    for index in range(600):
        asset = "s" + str(index % 8)
        width, height = dims[index % 8]
        if index % 11 == 0:
            lines.append("REMOVE {} 0".format(asset))
        elif index % 7 == 0:
            x = (index * 3) % max(1, width - 20)
            y = (index * 5) % max(1, height - 12)
            lines.append("ADD {} shape {} {} 16 9 #{}".format(
                asset, x, y, ["FF8800", "44CCFF", "AA44FF"][index % 3]))
        elif index % 13 == 0:
            lines.append("ADD {} text 2 2 32 10 L{}".format(asset, index % 10))
        elif index % 9 == 0:
            lines.append("QUERY stats")
        elif index % 5 == 0:
            lines.append("QUERY rank 4")
        elif index % 17 == 0:
            lines.append("QUERY rank 3 {}".format(["png", "jpg", "webp"][index % 3]))
        elif index % 4 == 0:
            lines.append("FILTER {} {}".format(
                asset, ["warm", "cool", "bright", "contrast", "grayscale", "vintage"][index % 6]))
        elif index % 6 == 0:
            lines.append("EXPORT {} {}".format(
                asset, ["png", "jpg", "webp"][index % 3]))
        elif index % 19 == 0:
            lines.append("UNDO 2")
        elif index % 23 == 0:
            lines.append("QUERY list")
        else:
            lines.append("REMOVE {} 0".format(asset))
    lines.append("QUERY stats")
    return lines


add_case("19_stress_scale", "stress",
         "Six hundred mixed mutations, filters, exports and queries at scale.",
         stress_scale())


def stress_churn():
    lines = []
    live = []
    counter = 0
    for index in range(620):
        action = index % 9
        if action == 0 or (not live and action < 5):
            ident = "x{}".format(counter)
            counter += 1
            lines.append("CREATE {} {} {} #{}".format(
                ident, 40 + (counter % 5) * 8, 24 + (counter % 3) * 6,
                ["112233", "445566", "778899", "AABBCC"][counter % 4]))
            live.append(ident)
        elif action == 1 and live:
            ident = live[(index // 3) % len(live)]
            lines.append("ADD {} {} {} {} 12 8 #{}".format(
                ident, "text" if index % 2 == 0 else "shape",
                index % 8, index % 6,
                ["FFFFFF", "FFAA00", "00CCAA"][index % 3]))
        elif action == 2 and live:
            ident = live[(index // 5) % len(live)]
            lines.append("FILTER {} {}".format(
                ident, ["warm", "cool", "contrast", "bright"][index % 4]))
        elif action == 3 and live:
            ident = live[(index // 7) % len(live)]
            lines.append("EXPORT {} {}".format(ident, ["png", "jpg", "webp"][index % 3]))
        elif action == 4 and live:
            ident = live[(index // 4) % len(live)]
            lines.append("QUERY rank {} {}".format(1 + index % 5, ["png", "jpg", "webp"][index % 3]))
        elif action == 5 and live:
            if index % 3 == 0:
                ident = live.pop((index // 2) % len(live))
                lines.append("REMOVE {}".format(ident))
            else:
                ident = live[(index // 6) % len(live)]
                lines.append("REMOVE {} {}".format(ident, index % 3))
        elif action == 6:
            lines.append("UNDO {}".format(1 + index % 4))
        elif action == 7:
            lines.append("QUERY stats")
        else:
            lines.append("QUERY list")
    lines.extend(["QUERY stats", "QUERY list", "QUERY rank 6"])
    return lines


add_case("20_stress_adversarial_churn", "stress",
         "Interleaved create, update, delete, undo, export and query churn.",
         stress_churn())

manifest = {
    "schema_version": "2.0",
    "task_id": "p407_thumbnail_maker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES_LIST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES_LIST), "cases")
