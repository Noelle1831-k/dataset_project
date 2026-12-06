"""Generate the deterministic 22-case semantic-preservation suite."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
CASES = []


def add(case_id, tag, description, content):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "content": content,
        }
    )


add(
    "01_smoke_basic",
    "smoke",
    "Add two traditions, list them, rank, and report statistics.",
    "\n".join(
        [
            "ADD e1 japan music taiko 12 80",
            "ADD e2 india dance bollywood 8 75",
            "LIST",
            "RANK * 2",
            "STATS",
            "QUIT",
        ]
    )
    + "\n",
)
add(
    "02_smoke_workflow",
    "smoke",
    "Update, filter, undo, rank, and summarize a working catalogue.",
    "\n".join(
        [
            "ADD w1 westafrica music djembe 15 88",
            "UPDATE w1 rating 92",
            "LIST culture=westafrica",
            "UNDO",
            "LIST culture=westafrica",
            "RANK music 3",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "03_func_add_update",
    "functional",
    "Exercise textual and numeric updates followed by listing and stats.",
    "\n".join(
        [
            "ADD a1 peru music charango 9 70",
            "ADD a2 greece dance sirtaki 14 66",
            "ADD a3 morocco story hakawati 25 91",
            "UPDATE a1 rating 78",
            "UPDATE a2 title zeibekiko",
            "UPDATE a3 duration 31",
            "LIST",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "04_func_list_filters",
    "functional",
    "Combine every LIST predicate and verify range boundaries.",
    "\n".join(
        [
            "ADD b1 japan art ikebana 5 93",
            "ADD b2 japan music koto 18 88",
            "ADD b3 nigeria dance bata 7 77",
            "ADD b4 bolivia story folktale 30 88",
            "LIST form=music",
            "LIST maxdur=10",
            "LIST minrating=88",
            "LIST culture=japan form=art",
            "LIST maxdur=600 minrating=0",
        ]
    )
    + "\n",
)
add(
    "05_func_rank_ties",
    "functional",
    "Resolve equal ratings by duration and equal durations by identifier.",
    "\n".join(
        [
            "ADD c1 alpha music a 10 90",
            "ADD c2 beta music b 5 90",
            "ADD c3 gamma music c 20 90",
            "ADD c4 delta dance d 1 99",
            "ADD c5 epsilon music e 5 90",
            "RANK music 4",
            "RANK * 2",
        ]
    )
    + "\n",
)
add(
    "06_func_remove_undo",
    "functional",
    "Remove a record, verify absence, restore it, and re-rank.",
    "\n".join(
        [
            "ADD r1 yoruba story ijapa 22 84",
            "ADD r2 maori dance haka 6 96",
            "REMOVE r1",
            "LIST",
            "STATS",
            "UNDO",
            "LIST culture=yoruba",
            "RANK * 2",
        ]
    )
    + "\n",
)
add(
    "07_func_multi_undo",
    "functional",
    "Undo add, update, and remove operations in strict LIFO order.",
    "\n".join(
        [
            "ADD u1 inuit story quliaq 11 72",
            "ADD u2 scotland music piobaireachd 19 81",
            "UPDATE u1 rating 99",
            "REMOVE u2",
            "UNDO",
            "LIST",
            "UNDO",
            "UNDO",
            "LIST",
            "UNDO",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "08_func_stats",
    "functional",
    "Check totals, lower median, distinct cultures, and top-form tie break.",
    "\n".join(
        [
            "ADD g1 ghana music fontomfrom 20 60",
            "ADD g2 ghana dance adowa 10 70",
            "ADD g3 tibet art thangka 30 80",
            "ADD g4 tibet story gesar 40 90",
            "ADD g5 sami story yoik 50 100",
            "STATS",
            "UPDATE g5 duration 15",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "09_func_cross_state",
    "functional",
    "Interleave update, remove, ranking, undo, listing, and aggregation.",
    "\n".join(
        [
            "ADD x1 fiji music meke 17 76",
            "ADD x2 fiji dance fan 13 82",
            "UPDATE x1 duration 25",
            "REMOVE x2",
            "RANK * 3",
            "UNDO",
            "LIST",
            "UNDO",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "10_func_rank_order",
    "functional",
    "Rank beyond the match count and across all forms.",
    "\n".join(
        [
            "ADD p1 persia art miniature 40 91",
            "ADD p2 persia music radif 32 91",
            "ADD p3 persia story shahnameh 55 85",
            "ADD p4 korea dance mask 18 95",
            "ADD p5 korea music pansori 28 85",
            "ADD p6 korea art bojagi 9 70",
            "RANK art 2",
            "RANK story 5",
            "RANK * 200",
        ]
    )
    + "\n",
)
add("11_edge_empty", "boundary", "Whitespace-only input produces no output.", "\n   \n\t\n")
add(
    "12_edge_thresholds",
    "boundary",
    "Sweep exact duration and rating thresholds at zero, one, and maxima.",
    "\n".join(
        [
            "ADD t1 a music one 1 0",
            "ADD t2 b art two 600 100",
            "LIST maxdur=1",
            "LIST maxdur=0",
            "LIST minrating=100",
            "LIST form=music maxdur=1 minrating=0",
            "UPDATE t1 duration 600",
            "UPDATE t1 rating 100",
            "UPDATE t2 duration 1",
            "UPDATE t2 rating 0",
            "STATS",
            "RANK * 1",
        ]
    )
    + "\n",
)
add(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Reject zero/negative numeric extremes, then recover at valid minima.",
    "\n".join(
        [
            "STATS",
            "ADD z1 global art mural 0 0",
            "ADD z1 global art mural 1 -1",
            "ADD z1 global art mural 1 0",
            "LIST minrating=0 maxdur=600",
            "UPDATE z1 rating 100",
            "UPDATE z1 duration 600",
            "STATS",
            "RANK * 0",
        ]
    )
    + "\n",
)
add(
    "14_edge_single_and_ties",
    "boundary",
    "One record plus three exact ties exercise stable ordering.",
    "\n".join(
        [
            "ADD s1 solo story one 10 50",
            "ADD d3 c music three 10 70",
            "ADD d1 a music one 10 70",
            "ADD d2 b music two 10 70",
            "LIST",
            "RANK music 3",
            "RANK * 200",
            "STATS",
            "UPDATE s1 rating 50",
            "UNDO",
            "STATS",
        ]
    )
    + "\n",
)
capacity_lines = ["ADD q001 cap art piece 1 0"]
for number in range(2, 201):
    capacity_lines.append(
        f"ADD q{number:03d} cap art piece {(number % 600) + 1} {number % 101}"
    )
capacity_lines.extend(
    [
        "STATS",
        "ADD q201 cap art overflow 10 50",
        "LIST culture=cap form=art maxdur=0",
        "STATS",
    ]
)
add(
    "15_edge_capacity",
    "boundary",
    "Fill the 200-record store, reject overflow, and confirm state is intact.",
    "\n".join(capacity_lines) + "\n",
)
add(
    "16_cf_early_exits",
    "control_flow",
    "Early validation guards reject bad requests before later recovery.",
    "\n".join(
        [
            "ADD e1 japan music taiko 12 80",
            "ADD e1 japan music taiko 12 80",
            "UPDATE missing rating 50",
            "UPDATE e1 bad 50",
            "LIST bad=1",
            "RANK music 0",
            "ADD e2 japan dance odori 9 80",
            "UPDATE e2 rating 75",
            "LIST form=music",
            "STATS",
            "QUIT extra",
            "UNDO",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "17_cf_loop_continue_break",
    "control_flow",
    "Long filter and rank scans with nonmatching records skipped.",
    "\n".join(
        [
            "ADD l1 a music m1 10 10",
            "ADD l2 b dance d1 20 20",
            "ADD l3 c art a1 30 30",
            "ADD l4 d story s1 40 40",
            "ADD l5 e music m2 50 50",
            "ADD l6 f dance d2 60 60",
            "LIST form=music minrating=10",
            "LIST form=dance maxdur=30",
            "LIST culture=f",
            "RANK dance 2",
            "REMOVE l2",
            "LIST form=dance",
            "UNDO",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "18_cf_alternating",
    "control_flow",
    "Alternate mutations and queries while guards choose distinct branches.",
    "\n".join(
        [
            "ADD n1 nubia music tar 11 40",
            "LIST form=art",
            "UPDATE n1 form art",
            "LIST form=art",
            "UPDATE n1 culture nile",
            "LIST culture=nile",
            "RANK art 1",
            "REMOVE n1",
            "LIST",
            "UNDO",
            "LIST",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "19_err_syntax_args",
    "error_handling",
    "Malformed arity, command, filter, and quit forms stay recoverable.",
    "\n".join(
        [
            "ADD",
            "ADD a",
            "ADD a b",
            "ADD a b music t 10",
            "ADD a b music t 10 50 extra",
            "UPDATE",
            "UPDATE a rating",
            "REMOVE",
            "STATS extra",
            "UNDO extra",
            "LIST stray",
            "BOGUS",
            "QUIT extra",
            "STATS",
        ]
    )
    + "\n",
)
add(
    "20_err_domain_recovery",
    "error_handling",
    "Recover from bad tokens, ranges, duplicates, and missing records.",
    "\n".join(
        [
            "ADD bad! tokyo art ukiyo 10 50",
            "ADD good tokyo animation ukiyo 10 50",
            "ADD good tokyo art ukiyo 601 50",
            "ADD good tokyo art ukiyo 10 101",
            "ADD good tokyo art ukiyo 10 50",
            "ADD good tokyo art ukiyo 10 50",
            "UPDATE good rating -5",
            "UPDATE good duration 0",
            "UPDATE good title x!",
            "UPDATE good title fine",
            "REMOVE absent",
            "LIST culture=!",
            "RANK story 201",
            "LIST",
            "STATS",
            "UNDO",
        ]
    )
    + "\n",
)
rng = random.Random(2026)
culture_names = ["andes", "sahel", "levant", "balkan", "polynesia"]
form_names = ["music", "dance", "art", "story"]
stress_lines = []
current = []
for number in range(1, 31):
    ident = f"base{number:02d}"
    current.append(ident)
    stress_lines.append(
        f"ADD {ident} {rng.choice(culture_names)} {rng.choice(form_names)} "
        f"t{number} {rng.randint(1, 600)} {rng.randint(0, 100)}"
    )
for step in range(700):
    action = rng.randrange(8)
    if action < 2 and len(current) < 180:
        ident = f"new{step:03d}"
        current.append(ident)
        stress_lines.append(
            f"ADD {ident} {rng.choice(culture_names)} {rng.choice(form_names)} "
            f"e{step} {rng.randint(1, 600)} {rng.randint(0, 100)}"
        )
    elif action == 2 and current:
        ident = rng.choice(current)
        field = rng.choice(["rating", "duration", "title"])
        if field == "rating":
            value = str(rng.randint(0, 100))
        elif field == "duration":
            value = str(rng.randint(1, 600))
        else:
            value = f"r{step}"
        stress_lines.append(f"UPDATE {ident} {field} {value}")
    elif action == 3 and current and len(current) > 10:
        ident = rng.choice(current)
        current.remove(ident)
        stress_lines.append(f"REMOVE {ident}")
    elif action == 4:
        stress_lines.append(
            f"LIST form={rng.choice(form_names)} maxdur={rng.randint(0, 600)}"
        )
    elif action == 5:
        stress_lines.append(f"RANK {rng.choice(form_names + ['*'])} {rng.randint(1, 20)}")
    elif action == 6:
        stress_lines.append("STATS")
    else:
        stress_lines.append(
            f"LIST minrating={rng.randint(0, 100)} culture={rng.choice(culture_names)}"
        )
add(
    "21_stress_scale",
    "stress",
    "Seven hundred deterministic mixed mutations, scans, ranks, and stats.",
    "\n".join(stress_lines) + "\n",
)
churn_lines = []
for number in range(1, 81):
    ident = f"z{number:03d}"
    churn_lines.extend(
        [
            f"ADD {ident} churn music c{number} {number} {number % 101}",
            f"UPDATE {ident} rating {(number * 7) % 101}",
            f"LIST form=music maxdur={number}",
            f"REMOVE {ident}",
            "UNDO",
            "UNDO",
            "STATS",
            "RANK * 3",
        ]
    )
add(
    "22_stress_adversarial_churn",
    "stress",
    "Six hundred forty interleaved add/update/remove/undo/query operations.",
    "\n".join(churn_lines) + "\n",
)

CASES_DIR.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for case in CASES:
    in_name = case["id"] + ".in"
    out_name = case["id"] + ".out"
    (CASES_DIR / in_name).write_text(case["content"], encoding="utf-8")
    manifest_cases.append(
        {
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        }
    )
manifest = {
    "schema_version": "2.0",
    "task_id": "p467_culture_expressions",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES), "cases")
