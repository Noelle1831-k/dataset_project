"""Generate deterministic semantic-preservation cases and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(2026)
CASES = []


def add_case(case_id, tag, text, description):
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    input_path = CASES_DIR / (case_id + ".in")
    input_path.write_text(text, encoding="utf-8")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


add_case(
    "01_smoke_basic",
    "smoke",
    """INIT 5 4
TILE ADD a room 0 0 10
TILE ADD b corridor 1 0 4
LINK a b
SCORE
STATS
QUIT
""",
    "Initialize a map, add two connected tiles, and query score/statistics.",
)

add_case(
    "02_smoke_workflow",
    "smoke",
    """INIT 6 6
TILE ADD t1 treasure 2 2 50
TILE ADD q1 trap 3 2 9
LINK t1 q1
TOP 3
SCORE
TILE EDIT t1 4 4 70
UNDO
STATS
QUIT
""",
    "Treasure/trap workflow with ranking, edit, undo, and stats.",
)

add_case(
    "03_func_add_edit_delete",
    "functional",
    """INIT 6 5
TILE ADD room1 room 0 0 12
TILE ADD room2 room 1 0 4
TILE ADD hall corridor 2 0 8
TILE ADD chest treasure 3 0 20
TILE ADD spike trap 4 0 6
TOP 6
TILE EDIT room2 1 1 30
SCORE
TILE DEL hall
STATS
TOP 2
QUIT
""",
    "Exercise all tile CRUD branches and post-delete state.",
)

add_case(
    "04_func_link_topology",
    "functional",
    """INIT 8 8
TILE ADD a room 0 0 1
TILE ADD b room 1 0 2
TILE ADD c corridor 2 0 3
TILE ADD d treasure 3 0 4
LINK a b
LINK b c
LINK c d
SCORE
STATS
TILE DEL b
SCORE
STATS
QUIT
""",
    "Build a four-node chain, then remove a hub and recheck connectivity.",
)

add_case(
    "05_func_top_ranking_ties",
    "functional",
    """INIT 10 10
TILE ADD c1 corridor 0 0 10
TILE ADD c2 corridor 1 0 10
TILE ADD r1 room 2 0 5
TILE ADD r2 room 3 0 5
TILE ADD t1 trap 4 0 0
TILE ADD z1 treasure 5 0 0
TOP 10
TOP 3 room
TOP 2 corridor
TOP 4
TOP 64 trap
QUIT
""",
    "Verify point formulas, tie-breaking by ID, and kind-filtered ranking.",
)

add_case(
    "06_func_stats_aggregates",
    "functional",
    """INIT 12 9
TILE ADD r1 room 0 0 10
TILE ADD r2 room 1 0 0
TILE ADD c1 corridor 2 0 7
TILE ADD t1 trap 3 0 9
TILE ADD z1 treasure 4 0 11
LINK r1 r2
LINK r2 c1
LINK z1 t1
STATS
SCORE
TOP 64
QUIT
""",
    "Check aggregate sums, floor mean, maxima, kind counts, and links.",
)

add_case(
    "07_func_undo_chain",
    "functional",
    """INIT 7 7
TILE ADD a room 0 0 1
TILE ADD b room 1 0 2
TILE EDIT a 2 2 20
LINK a b
UNDO
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
UNDO
STATS
QUIT
""",
    "Repeated rollback restores each prior map snapshot in reverse order.",
)

add_case(
    "08_func_cross_state",
    "functional",
    """INIT 5 5
TILE ADD a room 0 0 8
TILE ADD b corridor 1 0 8
TILE EDIT a 3 3 5
UNDO
TILE DEL b
UNDO
TILE ADD c treasure 4 4 99
LINK a c
UNDO
SCORE
TOP 3
STATS
QUIT
""",
    "Mutate after undo and ensure later snapshots remain coherent.",
)

add_case(
    "09_func_kind_filters",
    "functional",
    """INIT 9 9
TILE ADD r9 room 0 0 0
TILE ADD r1 room 1 0 1
TILE ADD c3 corridor 2 0 3
TILE ADD c1 corridor 3 0 1
TILE ADD t2 trap 4 0 2
TILE ADD z2 treasure 5 0 2
LINK r1 c1
TOP 9 room
TOP 9 corridor
TOP 9 trap
TOP 9 treasure
TOP 9
QUIT
""",
    "All kind filters preserve ID ordering when points are equal.",
)

add_case(
    "10_func_full_workflow",
    "functional",
    """INIT 3 3
TILE ADD old room 0 0 1
INIT 8 8
TILE ADD a room 1 1 40
TILE ADD b corridor 2 1 9
TILE ADD c trap 3 1 4
LINK a b
LINK b c
SCORE
TILE EDIT c 7 7 15
TOP 3
UNDO
UNDO
TOP 3
STATS
SCORE
QUIT
""",
    "Reinitialize mid-session and perform a complete map workflow.",
)

add_case(
    "11_edge_empty",
    "boundary",
    "\n   \n\t\n \r\n",
    "Empty and whitespace-only input terminates cleanly at EOF.",
)

add_case(
    "12_edge_thresholds",
    "boundary",
    """INIT 2 1
TILE ADD low room 0 0 0
TILE ADD high room 1 0 999
TILE ADD extra room 0 0 1
TILE ADD bad room 1 0 1000
TOP 2
TOP 0
TOP 65
STATS
SCORE
QUIT
""",
    "Sweep value, coordinate, duplicate-position, and TOP limits.",
)

add_case(
    "13_edge_zero_neg_extremes",
    "boundary",
    """INIT 3 2
TILE ADD z trap 0 0 0
TILE ADD n trap 2 1 999
SCORE
TOP 2
TILE ADD neg room -1 0 1
TILE ADD negv room 1 0 -1
TILE ADD high room 1 0 1000
TILE ADD plus room +1 0 +5
TILE ADD big room 1 0 1000001
TILE EDIT z 0 1 0
SCORE
STATS
QUIT
""",
    "Check zero/negative values, signed tokens, and extreme rejection.",
)

add_case(
    "14_edge_single_and_ties",
    "boundary",
    """INIT 1 1
TILE ADD solo treasure 0 0 0
LINK solo solo
TOP 1
TOP 64
STATS
SCORE
UNDO
STATS
QUIT
""",
    "Single-cell map, self-link rejection, and one-tile undo.",
)

add_case(
    "15_cf_early_exits",
    "control_flow",
    """QUIT
INIT 5 5
TILE ADD ignored room 0 0 1
SCORE

\t
QUIT now
INIT 2 2
TILE ADD live room 0 0 2
QUIT
""",
    "Early QUIT exits before trailing commands; malformed QUIT resumes.",
)

add_case(
    "16_cf_loop_continue_break",
    "control_flow",
    """BOGUS
INIT
INIT 4 4
TILE ADD a room 0 0 1
TILE ADD b room 1 0 2

TILE EDIT missing 0 0 1
TILE EDIT a 2 2 7
LINK a b
LINK a b
UNDO
UNDO
UNDO
UNDO
TOP 2
STATS
TILE DEL b
TILE ADD b room 1 0 3
SCORE
QUIT
""",
    "Error recovery continues the loop across malformed and duplicate commands.",
)

add_case(
    "17_err_syntax_args",
    "error_handling",
    """TILE ADD a room 0 0 1
HELLO
INIT 3
INIT 3 3 extra
TILE ADD
TILE ADD a room 0 0
TILE ADD a wizard 0 0 1
LINK a
TOP
TOP x
STATS extra
QUIT now
INIT 4 4
TILE ADD ok room 0 0 1
TOP 1
QUIT
""",
    "Bad arity, unknown commands, and wrong types are followed by recovery.",
)

add_case(
    "18_err_domain_recovery",
    "error_handling",
    """INIT 3 3
TILE ADD A room 0 0 1
TILE ADD a room 3 0 1
LINK a b
TILE ADD a room 0 0 2
TILE ADD b room 0 0 3
TILE ADD b room 0 1 4
TILE EDIT missing 1 1 1
LINK a b
LINK a b
UNDO
UNDO
TILE DEL a
UNDO
TOP 4
STATS
QUIT
""",
    "Domain failures: ID, range, missing entities, duplicates, and rollback.",
)

def stress_scale():
    lines = ["INIT 20 20"]
    identifiers = ["t" + str(i).zfill(2) for i in range(64)]
    positions = []
    for x in range(20):
        for y in range(20):
            positions.append((x, y))
    chosen = RNG.sample(positions, 64)
    for index, tile_id in enumerate(identifiers):
        kind = ["room", "corridor", "trap", "treasure"][index % 4]
        x, y = chosen[index]
        value = (index * 17) % 1000
        lines.append("TILE ADD " + tile_id + " " + kind + " " + str(x) + " " + str(y) + " " + str(value))
    for unused in range(120):
        left = RNG.choice(identifiers)
        right = RNG.choice(identifiers)
        lines.append("LINK " + left + " " + right)
    for unused in range(135):
        tile_id = RNG.choice(identifiers)
        x = RNG.randrange(20)
        y = RNG.randrange(20)
        value = RNG.randrange(1000)
        lines.append("TILE EDIT " + tile_id + " " + str(x) + " " + str(y) + " " + str(value))
    kinds = ["room", "corridor", "trap", "treasure"]
    for index in range(120):
        if index % 3 == 0:
            lines.append("TOP " + str(1 + RNG.randrange(20)) + " " + RNG.choice(kinds))
        elif index % 3 == 1:
            lines.append("STATS")
        else:
            lines.append("SCORE")
    for unused in range(60):
        lines.append("UNDO")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


add_case(
    "19_stress_scale",
    "stress",
    stress_scale(),
    "Large deterministic map load with hundreds of ordered commands.",
)


def stress_churn():
    lines = ["INIT 12 12"]
    identifiers = ["u" + str(i).zfill(2) for i in range(24)]
    for step in range(540):
        tile_id = RNG.choice(identifiers)
        mode = RNG.randrange(9)
        if mode == 0:
            kind = ["room", "corridor", "trap", "treasure"][RNG.randrange(4)]
            x = RNG.randrange(12)
            y = RNG.randrange(12)
            value = RNG.randrange(1000)
            lines.append("TILE ADD " + tile_id + " " + kind + " " + str(x) + " " + str(y) + " " + str(value))
        elif mode == 1:
            x = RNG.randrange(12)
            y = RNG.randrange(12)
            value = RNG.randrange(1000)
            lines.append("TILE EDIT " + tile_id + " " + str(x) + " " + str(y) + " " + str(value))
        elif mode == 2:
            lines.append("TILE DEL " + tile_id)
        elif mode == 3:
            other = RNG.choice(identifiers)
            lines.append("LINK " + tile_id + " " + other)
        elif mode == 4:
            lines.append("UNDO")
        elif mode == 5:
            lines.append("TOP " + str(1 + RNG.randrange(8)))
        elif mode == 6:
            lines.append("STATS")
        elif mode == 7:
            lines.append("SCORE")
        else:
            lines.append("TILE ADD " + tile_id + " room " + str(RNG.randrange(12)) + " " + str(RNG.randrange(12)) + " 1")
    lines.append("STATS")
    lines.append("SCORE")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


add_case(
    "20_stress_adversarial_churn",
    "stress",
    stress_churn(),
    "Interleaved add/edit/delete/link/undo/query churn with stale IDs.",
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p253_dungeon_mapper",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
