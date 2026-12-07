"""Deterministic semantic-preservation case generator (seed 2026)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)
MANIFEST = []


def emit(case_id, tag, description, body):
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    text = body.strip("\n")
    path.write_text(text + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def scale_case():
    lines = []
    for i in range(520):
        duration = 15000 + (i * 137) % 240000
        quality = (i * 7) % 101
        cuts = (i * 11) % 301
        lines.append("ADD clip_%03d %d %d %d" % (i, duration, quality, cuts))
    for i in range(0, 80, 2):
        lines.append("EDIT clip_%03d %d %d %d" % (i, i * 3, (i * 17) % 2001, i % 101))
    lines.extend(["RANK 25", "LIST 6500", "STATS"])
    for i in range(0, 20):
        lines.append("UNDO")
    lines.extend(["STATS", "RANK 5", "QUIT"])
    return "\n".join(lines)


def churn_case():
    lines = []
    live = []
    next_id = 0
    for step in range(650):
        roll = RNG.random()
        if roll < 0.38 or len(live) < 18:
            item_id = "churn_%04d" % next_id
            next_id += 1
            duration = 1000 + RNG.randrange(480000)
            quality = RNG.randrange(101)
            cuts = RNG.randrange(1001)
            lines.append("ADD %s %d %d %d" % (item_id, duration, quality, cuts))
            live.append(item_id)
        elif roll < 0.62 and live:
            item_id = live[RNG.randrange(len(live))]
            lines.append("EDIT %s %d %d %d" % (
                item_id, RNG.randrange(120000), RNG.randrange(2001), RNG.randrange(101)))
        elif roll < 0.75 and live:
            index = RNG.randrange(len(live))
            item_id = live.pop(index)
            lines.append("DEL " + item_id)
        elif roll < 0.88:
            lines.append("UNDO")
        else:
            choice = RNG.randrange(3)
            if choice == 0:
                lines.append("LIST %d" % RNG.randrange(10001))
            elif choice == 1:
                lines.append("RANK %d" % (1 + RNG.randrange(40)))
            else:
                lines.append("STATS")
    lines.extend(["STATS", "UNDO", "RANK 20", "LIST 0", "QUIT"])
    return "\n".join(lines)


emit("01_smoke_basic", "smoke", "Create two clips and inspect listing, ranking, and stats.",
     """
ADD beach 120000 82 120
ADD city 90000 74 90
LIST 0
RANK 3
STATS
""")

emit("02_smoke_workflow", "smoke", "Edit followed by undo and aggregate recomputation.",
     """
ADD take 60000 60 60
EDIT take 5000 700 20
LIST 0
RANK 1
STATS
UNDO
STATS
""")

emit("03_func_add_edit", "functional", "Add/edit scores and field visibility.",
     """
ADD alpha 48000 71 48
ADD beta 120000 88 120
EDIT alpha 4000 400 15
LIST 6000
RANK 2
STATS
""")

emit("04_func_delete_undo", "functional", "Delete removes entities; undo restores the exact snapshot.",
     """
ADD d1 30000 40 30
ADD d2 45000 90 45
DEL d1
LIST 0
UNDO
LIST 0
STATS
""")

emit("05_func_list_filter", "functional", "Threshold filtering and ascending identifier order.",
     """
ADD zeta 100000 90 100
ADD alpha 50000 20 20
ADD mid 80000 55 80
LIST 0
LIST 7000
LIST 10000
""")

emit("06_func_rank_ties", "functional", "Primary score descending, secondary identifier ascending.",
     """
ADD beta 70000 60 70
ADD alpha 70000 60 70
ADD gamma 70000 60 70
ADD top 70000 99 70
RANK 4
RANK 2
""")

emit("07_func_stats_aggregate", "functional", "Even and odd score medians with edited count.",
     """
ADD a 30000 20 30
ADD b 60000 40 60
ADD c 90000 60 90
EDIT b 1000 500 10
EDIT c 2000 300 20
STATS
ADD d 120000 80 120
STATS
""")

emit("08_func_undo_chain", "functional", "Layered ADD/EDIT/DEL inverses replay in LIFO order.",
     """
ADD x 50000 50 50
EDIT x 1000 800 12
ADD y 90000 70 90
DEL y
UNDO
UNDO
UNDO
LIST 0
STATS
""")

emit("09_func_edit_bounds", "functional", "Maximum legal trim and transition boundaries.",
     """
ADD bound 10000 95 10
EDIT bound 9000 0 100
LIST 0
EDIT bound 0 2000 0
STATS
""")

emit("10_func_cross_command", "functional", "Interleaved commands preserve coherent state.",
     """
ADD p 150000 66 150
ADD q 30000 33 30
EDIT p 10000 450 18
RANK 2
DEL q
STATS
ADD r 75000 75 75
EDIT r 5000 550 22
LIST 6000
RANK 3
STATS
""")

emit("11_edge_empty", "boundary", "Blank and whitespace-only lines produce no output.",
     """
${empty}
QUIT
""".replace("${empty}", "   \n\t\n  "))

emit("12_edge_thresholds", "boundary", "Exact score, quality, trim, and filter boundaries.",
     """
ADD t1 10000 100 10
ADD t2 60000 50 60
ADD t3 60000 50 61
LIST 7000
LIST 6999
LIST 10000
EDIT t2 0 900 0
LIST 6600
LIST 6599
RANK 3
""")

emit("13_edge_zero_neg_extremes", "boundary", "Zero/negative rejection plus extreme valid values.",
     """
ADD zero 1000 0 0
ADD badneg -5 50 10
ADD badq 10000 -1 10
ADD big 86400000 100 1000
EDIT zero 0 2000 100
LIST 0
STATS
""")

emit("14_edge_single_and_ties", "boundary", "Single entity then exact score ties.",
     """
ADD solo 10000 50 10
RANK 1
STATS
ADD b 50000 50 50
ADD a 50000 50 50
ADD c 50000 50 50
RANK 100
LIST 0
""")

emit("15_cf_early_exits", "control_flow", "Validation guards short-circuit before state changes.",
     """
ADD x 10000 50 10
ADD x 20000 60 20
ADD bad/id 10000 50 10
EDIT missing 0 500 0
DEL absent
RANK 0
LIST 10001
STATS
UNDO
LIST 0
""")

emit("16_cf_loop_continue_break", "control_flow", "Repeated rollback drains journal; loops stop correctly.",
     """
ADD a 10000 30 10
ADD b 20000 40 20
ADD c 30000 50 30
RANK 3
UNDO
UNDO
UNDO
UNDO
UNDO
STATS
LIST 0
""")

emit("17_err_syntax_args", "error_handling", "Malformed arity, types, ids, and ranges recover cleanly.",
     """
ADD
ADD onlyid
ADD ok 10000 50
ADD ok 10000 50 10 extra
add lower 10000 50 10
ADD floaty 10000 50.5 10
ADD bad$id 10000 50 10
EDIT ok 0 500
LIST
RANK
STATS extra
ADD good 12000 75 12
STATS
""")

emit("18_err_domain_recovery", "error_handling", "Domain errors are followed by successful mutations.",
     """
EDIT ghost 0 500 0
DEL ghost
ADD live 10000 50 10
EDIT live 9500 0 0
ADD live 20000 60 20
EDIT live 1000 2001 0
EDIT live 1000 1000 101
LIST 0
DEL live
UNDO
STATS
""")

emit("19_stress_scale", "stress", "Five hundred twenty mutations plus ranking/statistics load.",
     scale_case())

emit("20_stress_adversarial_churn", "stress", "Interleaved add/edit/delete/undo/query churn.",
     churn_case())

emit("21_cf_guard_shortcircuit", "control_flow", "Compound guards reject bad tokens before lookup.",
     """
ADD guard 25000 40 25
EDIT guard -1 500 0
EDIT guard 0 -1 0
EDIT guard 0 500 -1
EDIT nope -1 500 0
DEL guard extra
UNDO extra
LIST -1
RANK 0
STATS
""")

emit("22_err_repeat_recovery", "error_handling", "Repeated failures do not corrupt undo journal.",
     """
ADD stable 40000 55 40
ADD stable 50000 65 50
EDIT stable 50000 500 0
EDIT stable 39000 500 0
UNDO
EDIT stable 3000 600 9
DEL stable
UNDO
LIST 0
STATS
""")

manifest = {
    "schema_version": "2.0",
    "task_id": "p213_video_editing_assistant",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
