"""Generate deterministic semantic-preservation cases for GraphicOrganizer."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(2026)

CASES_TO_WRITE = []


def add_case(ident, tag, text, description):
    CASES_TO_WRITE.append({
        "id": ident,
        "tag": tag,
        "text": text,
        "description": description,
    })


def make_control_case():
    lines = []
    for i in range(18):
        x = (i % 6) * 7 - 10
        y = (i % 3) * 5
        layer = i % 4
        lines.append("ADD c%d %d %d %d %d %d lbl%d"
                     % (i, x, y, 4 + (i % 3), 3 + (i % 2), layer, i))
    for i in range(0, 18, 3):
        lines.append("UPDATE c%d %d %d 6 5 %d up%d"
                     % (i, i - 5, i % 9, (i + 1) % 4, i))
    lines.extend(["LIST *", "LIST 2", "TOP 6", "OVERLAP", "STATS"])
    lines.extend(["DELETE c0", "DELETE c6", "UNDO", "LIST", "TOP 3",
                  "UNDO", "STATS"])
    return "\n".join(lines) + "\n"


def make_stress_scale():
    commands = []
    ids = []
    for i in range(100):
        ident = "e%d" % i
        ids.append(ident)
        x = RNG.randint(-200, 400)
        y = RNG.randint(-150, 300)
        w = RNG.randint(1, 50)
        h = RNG.randint(1, 40)
        layer = RNG.randint(0, 12)
        commands.append("ADD %s %d %d %d %d %d tag%d"
                        % (ident, x, y, w, h, layer, i))
    for i in range(120):
        ident = ids[i % len(ids)]
        commands.append("UPDATE %s %d %d %d %d %d tag%d"
                        % (ident, i - 40, (i * 3) % 90, 1 + (i % 25),
                           1 + (i % 17), i % 13, i))
    for i in range(40):
        commands.append("DELETE %s" % ids[(i * 7) % len(ids)])
    for _ in range(80):
        commands.append("UNDO")
    query_pool = ["LIST", "LIST *", "LIST 0", "LIST 7", "TOP 5", "TOP 20",
                  "OVERLAP", "STATS"]
    for i in range(310):
        commands.append(query_pool[i % len(query_pool)])
    return "\n".join(commands) + "\n"


def make_stress_churn():
    commands = []
    live = []
    next_id = 0
    for step in range(350):
        choice = RNG.randint(0, 9)
        if choice <= 2:
            ident = "r%d" % next_id
            next_id += 1
            live.append(ident)
            commands.append("ADD %s %d %d %d %d %d churn"
                            % (ident, RNG.randint(-60, 80), RNG.randint(-40, 60),
                               RNG.randint(1, 18), RNG.randint(1, 14),
                               RNG.randint(0, 5)))
        elif choice <= 4:
            if live and RNG.randint(0, 4) > 0:
                ident = live[RNG.randint(0, len(live) - 1)]
                commands.append("UPDATE %s %d %d %d %d %d churn"
                                % (ident, RNG.randint(-60, 80),
                                   RNG.randint(-40, 60), RNG.randint(1, 18),
                                   RNG.randint(1, 14), RNG.randint(0, 5)))
            else:
                commands.append("UPDATE ghost %d %d 3 3 1 churn"
                                % (step, step % 11))
        elif choice == 5:
            if live and RNG.randint(0, 3) > 0:
                pos = RNG.randint(0, len(live) - 1)
                ident = live.pop(pos)
                commands.append("DELETE " + ident)
            else:
                commands.append("DELETE phantom")
        elif choice == 6:
            commands.append("UNDO")
        elif choice == 7:
            commands.append("LIST %d" % RNG.randint(0, 5))
        elif choice == 8:
            commands.append("TOP %d" % RNG.randint(1, 9))
        else:
            commands.append(RNG.choice(["OVERLAP", "STATS", "LIST *"]))
    return "\n".join(commands) + "\n"


add_case("01_smoke_basic", "smoke", """\
ADD a 0 0 10 5 0 hero
ADD b 4 2 6 6 1 icon
LIST
TOP 2
STATS
QUIT
""", "Add two elements, list, rank, and summarize.")

add_case("02_smoke_workflow", "smoke", """\
ADD canvas 0 0 12 8 0 base
ADD card 2 2 5 3 1 note
UPDATE card 6 -1 4 4 1 moved
DELETE canvas
UNDO
LIST
OVERLAP
""", "CRUD followed by rollback and a pairwise scan.")

add_case("03_func_add_list", "functional", """\
ADD z9 3 4 2 2 9 last
ADD a1 -2 0 3 1 0 first
ADD m5 7 1 1 4 5 middle
ADD q2 1 8 4 2 2 lower
LIST
LIST 0
LIST *
TOP 4
""", "Layer/id ordering across all elements and wildcard filtering.")

add_case("04_func_update", "functional", """\
ADD a 1 1 3 2 0 old
UPDATE a -4 5 8 3 2 new
LIST 2
TOP 1
STATS
UPDATE a 10 10 1 1 2 tiny
LIST
""", "Repeated updates alter geometry, layer, and derived metrics.")

add_case("05_func_delete", "functional", """\
ADD a 0 0 4 4 1 x
ADD b 1 1 2 2 1 y
ADD c 5 5 3 3 2 z
DELETE b
LIST
DELETE a
DELETE c
STATS
LIST *
""", "Deletion from the middle and emptying the workspace.")

add_case("06_func_undo", "functional", """\
ADD a 0 0 2 2 0 one
UPDATE a 5 5 7 3 2 two
ADD b 3 3 4 1 1 three
DELETE a
UNDO
UNDO
UNDO
LIST
UNDO
STATS
""", "LIFO replay of delete, add, and update inverse actions.")

add_case("07_func_filter", "functional", """\
ADD a 0 0 5 5 0 red
ADD b 2 2 3 3 6 blue
ADD c 9 1 1 1 6 green
ADD d -3 -2 2 7 2 gold
LIST 6
LIST 2
LIST 9
LIST *
""", "Filtering by occupied and empty layers, including wildcard.")

add_case("08_func_ranking", "functional", """\
ADD aa 0 0 4 4 1 alpha
ADD bb 3 0 4 4 1 beta
ADD cc 0 2 4 4 1 gamma
ADD dd 3 2 2 8 0 delta
ADD ee -1 2 4 4 1 epsilon
ADD ff 8 8 2 8 2 zeta
TOP 6
TOP 2
TOP 99
""", "Area ranking with position and id tie-breakers and clamping.")

add_case("09_func_overlap", "functional", """\
ADD a 0 0 6 4 0 aa
ADD b 2 1 5 5 1 bb
ADD c 7 0 3 4 2 cc
ADD d 3 3 2 2 0 dd
ADD e 100 100 3 3 3 ee
ADD f 0 -2 2 2 4 ff
OVERLAP
STATS
DELETE b
OVERLAP
""", "Edge-touching, nesting, chains, and an isolated element.")

add_case("10_func_stats", "functional", """\
ADD a -5 -3 4 2 0 x
ADD b 2 1 3 7 0 y
ADD c -10 4 6 1 5 z
ADD d 8 -8 2 2 2 w
STATS
UPDATE a -5 -3 1 20 1 tall
STATS
DELETE c
STATS
""", "Bounding box, floor mean, and layer counts after mutations.")

add_case("11_func_cross_state", "functional", """\
ADD a 0 0 6 4 1 base
ADD b 4 2 5 5 2 top
ADD c -2 1 2 9 1 side
UPDATE b 1 1 3 3 0 small
LIST 1
TOP 3
OVERLAP
DELETE a
UNDO
UPDATE c -2 1 2 9 4 moved
STATS
""", "Interleaved state changes observed through several query commands.")

add_case("12_edge_empty", "boundary", "   \n\t\n\n", "Whitespace-only input exits with no output.")

add_case("13_edge_thresholds", "boundary", """\
ADD lo -10000 -10000 1 1 0 low
ADD hi 10000 10000 1 1 999 high
ADD full -10000 -10000 10000 10000 500 big
LIST 0
LIST 999
TOP 1
TOP 3
OVERLAP
STATS
""", "Exact coordinate, layer, and TOP count boundaries.")

add_case("14_edge_zero_neg_extremes", "boundary", """\
ADD zero 0 0 1 1 0 z
ADD neg -7 -9 8 10 0 n
ADD deep -10000 6000 3 4 999 d
UPDATE zero -1 -1 2 2 0 z
LIST
TOP 3
OVERLAP
STATS
""", "Zero origins, negative positions, and extreme translated rectangles.")

add_case("15_edge_single_and_ties", "boundary", """\
ADD solo 0 0 3 3 7 only
TOP 1
TOP 8
OVERLAP
STATS
ADD a 0 0 2 2 0 aa
ADD b 5 0 2 2 0 bb
ADD c 0 5 2 2 0 cc
ADD d 5 5 2 2 0 dd
TOP 4
LIST
""", "Single-element behavior and equal-area ranking ties.")

add_case("16_edge_layer_filter", "boundary", """\
ADD a 0 0 2 2 0 low
ADD b 1 1 2 2 999 high
ADD c 2 2 2 2 42 mid
ADD d 3 3 2 2 0 low2
LIST 0
LIST 42
LIST 999
LIST 1
LIST *
""", "Lowest, highest, interior, and absent layer filters.")

add_case("17_cf_early_exits", "control_flow", """\
UNDO
LIST 99
TOP 1
ADD a 0 0 4 2 0 base
TOP 5
DELETE a
LIST
ADD b 1 0 2 2 1 x
UPDATE b 1 0 2 2 1 y
UNDO
UNDO
STATS
""", "Empty and short guards followed by successful recovery paths.")

add_case("18_cf_loop_continue_break", "control_flow", make_control_case(),
         "Many layer scans and tie loops with interleaved exits.")

add_case("19_err_syntax_args", "error_handling", """\
ADD
ADD a 0 0 1 1 0
ADD a 0 0 1 1 0 x extra
ADD a 0 0 0 1 0 bad
ADD a -20000 0 1 1 0 bad
ADD a 0 0 1 1 1000 bad
ADD a 0 0 1 1 -1 bad
ADD bad! 0 0 1 1 0 bad
UPDATE missing 0 0 1 1 0 bad
LIST xx
LIST 1 2
TOP
TOP 0
TOP -3
OVERLAP x
STATS 1
NOPE
ADD ok 0 0 2 2 0 good
LIST
""", "Malformed arity, integer ranges, identifiers, and extra arguments.")

add_case("20_err_domain_recovery", "error_handling", """\
ADD a 0 0 4 4 0 first
ADD a 1 1 2 2 1 duplicate
UNDO
UNDO
ADD b 2 2 3 3 0 bee
UPDATE b 7 7 1 1 2 changed
DELETE b
UNDO
UNDO
UNDO
STATS
ADD a 5 0 2 2 0 again
DELETE ghost
UNDO
LIST
""", "Duplicate and missing-id errors followed by exact rollback recovery.")

add_case("21_stress_scale", "stress", make_stress_scale(),
         "Six hundred fifty commands over a large evolving workspace.")

add_case("22_stress_adversarial_churn", "stress", make_stress_churn(),
         "Interleaved add/update/delete/undo/query churn with ghost targets.")


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p190_graphicorganizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in CASES_TO_WRITE:
        ident = entry["id"]
        input_path = CASES / (ident + ".in")
        input_path.write_text(entry["text"], encoding="utf-8")
        manifest["cases"].append({
            "id": ident,
            "tag": entry["tag"],
            "in_file": "cases/" + ident + ".in",
            "out_file": "cases/" + ident + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": entry["description"],
        })
    manifest_path = HERE / "manifest.json"
    manifest_path.write_text(json.dumps(manifest, indent=2) + "\n",
                             encoding="utf-8")
    print("generated %d cases" % len(CASES_TO_WRITE))


if __name__ == "__main__":
    main()
