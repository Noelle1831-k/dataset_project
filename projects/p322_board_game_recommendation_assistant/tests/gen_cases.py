"""Deterministic case generator for the recommendation assistant."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

CASES = []
RNG = random.Random(2026)
THEMES = ["strategy", "tile", "economic", "nature", "party", "horror"]


def register(case_id, tag, body, description):
    """Append one case definition, normalising the trailing newline."""
    text = body.strip("\n")
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "text": text + "\n" if text else "",
            "description": description,
        }
    )


def game_line(game_id, name, minp, maxp, dur, cx, rating, theme):
    return "ADD {} {} {} {} {} {} {} {}".format(
        game_id, name, minp, maxp, dur, cx, rating, theme
    )


def catalogue(prefix, count):
    """Generate a deterministic block of catalogue additions."""
    lines = []
    for index in range(count):
        minp = 1 + index % 4
        maxp = minp + (index % 3)
        dur = 20 + (index * 7) % 160
        cx = 1 + index % 5
        rating = (index * 13) % 101
        theme = THEMES[index % len(THEMES)]
        lines.append(
            game_line(
                "{}{}".format(prefix, index),
                "game{}".format(index),
                minp,
                maxp,
                dur,
                cx,
                rating,
                theme,
            )
        )
    return lines


register(
    "01_smoke_basic",
    "smoke",
    "\n".join(
        [
            "ADD azul Azul 2 4 45 2 82 strategy",
            "ADD carc Carcassonne 2 5 60 2 78 tile",
            "PREF 3 50 2 strategy",
            "REC 5",
            "STATS",
        ]
    ),
    "Two additions, one preference update, a recommendation and statistics.",
)

register(
    "02_smoke_workflow",
    "smoke",
    "\n".join(
        [
            "ADD brass Brass 3 4 120 4 88 economic",
            "ADD wings Wingspan 1 5 70 3 84 nature",
            "PREF 4 80 3 any",
            "SEARCH players 4",
            "UPDATE brass rating 92",
            "DEL wings",
            "UNDO",
            "REC 3",
            "STATS",
            "QUIT",
            "ADD ghost Ghost 2 2 30 1 10 horror",
        ]
    ),
    "Full lifecycle then QUIT; the trailing ADD after QUIT must be ignored.",
)

register(
    "03_func_add_stats",
    "functional",
    "\n".join(
        catalogue("a", 6)
        + [
            "PREF 3 60 3 any",
            "STATS",
            "SEARCH ratingmin 70",
            "REC 4",
        ]
    ),
    "Six-game catalogue with capacity-safe insertion and aggregate output.",
)

register(
    "04_func_pref_rec",
    "functional",
    "\n".join(
        catalogue("b", 8)
        + [
            "PREF 2 40 2 party",
            "REC 3",
            "PREF 5 120 5 strategy",
            "REC 10",
            "PREF 1 15 1 tile",
            "REC 2",
            "STATS",
        ]
    ),
    "Preference sweeps exercise each scoring branch of the recommender.",
)

register(
    "05_func_update_paths",
    "functional",
    "\n".join(
        [
            "ADD dyn Dynasties 2 4 90 3 70 economic",
            "UPDATE dyn name DynastiesReplay",
            "UPDATE dyn minp 3",
            "UPDATE dyn maxp 6",
            "UPDATE dyn dur 150",
            "UPDATE dyn cx 4",
            "UPDATE dyn rating 95",
            "UPDATE dyn theme strategy",
            "STATS",
            "SEARCH ratingmin 95",
            "PREF 5 150 4 strategy",
            "REC 2",
        ]
    ),
    "Every mutable field is rewritten in sequence before replaying queries.",
)

register(
    "06_func_delete_undo",
    "functional",
    "\n".join(
        [
            game_line("k1", "K1", 1, 3, 30, 1, 40, "party"),
            game_line("k2", "K2", 2, 4, 60, 2, 60, "tile"),
            game_line("k3", "K3", 3, 5, 90, 3, 80, "strategy"),
            "DEL k2",
            "STATS",
            "UNDO",
            "STATS",
            "DEL k1",
            "DEL k3",
            "REC 5",
            "UNDO",
            "UNDO",
            "UNDO",
            "STATS",
            "UNDO",
            "STATS",
        ]
    ),
    "Deletions followed by stacked undo replays restore the exact catalogue.",
)

register(
    "07_func_search_fields",
    "functional",
    "\n".join(
        catalogue("s", 9)
        + [
            "SEARCH theme strategy",
            "SEARCH players 2",
            "SEARCH cxmax 2",
            "SEARCH durmax 60",
            "SEARCH ratingmin 90",
            "PREF 3 60 3 any",
            "SEARCH theme horror",
        ]
    ),
    "All five discovery predicates including empty result sets.",
)

register(
    "08_func_tie_break_ranking",
    "functional",
    "\n".join(
        [
            game_line("zz", "Zulu", 2, 4, 60, 3, 70, "strategy"),
            game_line("aa", "Alpha", 2, 4, 60, 3, 70, "strategy"),
            game_line("mm", "Mike", 2, 4, 60, 3, 70, "strategy"),
            "PREF 3 60 3 strategy",
            "REC 3",
            "REC 2",
            "REC 1",
            "SEARCH ratingmin 70",
        ]
    ),
    "Identical scores and identical ratings force identifier tie-breaks.",
)

register(
    "09_func_undo_pref_and_replay",
    "functional",
    "\n".join(
        catalogue("u", 4)
        + [
            "PREF 4 60 3 any",
            "REC 2",
            "PREF 2 30 1 party",
            "UNDO",
            "REC 2",
            "UNDO",
            "REC 2",
            "UNDO",
            "REC 2",
            "UNDO",
            "REC 2",
        ]
    ),
    "Preference undo replays the default tuple and re-scores candidates.",
)

register(
    "10_func_cross_state_churn",
    "functional",
    "\n".join(
        [
            game_line("c1", "C1", 1, 4, 40, 2, 55, "party"),
            game_line("c2", "C2", 2, 5, 75, 3, 66, "tile"),
            game_line("c3", "C3", 3, 6, 110, 4, 77, "economic"),
            "PREF 3 70 3 tile",
            "REC 5",
            "UPDATE c1 rating 99",
            "UPDATE c2 dur 95",
            "DEL c3",
            "REC 5",
            "UNDO",
            "SEARCH theme economic",
            "PREF 4 100 4 economic",
            "UPDATE c1 theme economic",
            "REC 5",
            "UNDO",
            "UNDO",
            "STATS",
            "SEARCH players 4",
        ]
    ),
    "Cross-command churn: preferences, updates, delete and undo interleaved.",
)

register(
    "11_edge_empty",
    "boundary",
    "   \n\n\t\nSTATS\n\nREC 1\nSEARCH theme strategy\nREC 100\nSTATS\n",
    "Blank and whitespace-only lines are ignored on an empty catalogue.",
)

register(
    "12_edge_thresholds",
    "boundary",
    "\n".join(
        [
            "PREF 4 60 3 any",
            game_line("t15", "T15", 1, 5, 75, 3, 0, "strategy"),
            game_line("t16", "T16", 1, 5, 76, 3, 0, "strategy"),
            game_line("t45", "T45", 1, 5, 105, 3, 0, "strategy"),
            game_line("t46", "T46", 1, 5, 106, 3, 0, "strategy"),
            game_line("t90", "T90", 1, 5, 150, 3, 0, "strategy"),
            game_line("t91", "T91", 1, 5, 151, 3, 0, "strategy"),
            game_line("cx1", "Cx1", 1, 5, 60, 2, 0, "strategy"),
            game_line("cx2", "Cx2", 1, 5, 60, 1, 0, "strategy"),
            game_line("cx0", "Cx0", 1, 5, 60, 3, 0, "strategy"),
            "PREF 1 60 1 any",
            "REC 20",
            "PREF 4 60 4 any",
            "REC 20",
            "SEARCH players 4",
        ]
    ),
    "Exact distance boundaries 15/16, 45/46, 90/91 and complexity gaps.",
)

register(
    "13_edge_zero_neg_extremes",
    "boundary",
    "\n".join(
        [
            "ADD z0 Zero 1 1 5 1 0 party",
            "ADD z1 Max 20 20 600 5 100 party",
            "ADD bad1 Neg -1 4 60 3 50 party",
            "ADD bad2 Negd 1 4 -5 3 50 party",
            "ADD bad3 Big 1 4 601 3 50 party",
            "ADD bad4 Rat 1 4 60 3 101 party",
            "PREF 0 60 3 any",
            "PREF +20 600 5 any",
            "UPDATE z0 dur -5",
            "UPDATE z0 rating +0",
            "UPDATE z1 minp -3",
            "STATS",
            "SEARCH ratingmin -10",
            "PREF 1 5 1 party",
            "REC 5",
        ]
    ),
    "Signed tokens, zero and extreme values with explicit sign handling.",
)

register(
    "14_edge_single_and_ties",
    "boundary",
    "\n".join(
        [
            game_line("only", "Only", 2, 2, 60, 3, 50, "any"),
            "PREF 2 60 3 any",
            "REC 1",
            "REC 100",
            game_line("dupA", "DupA", 2, 2, 60, 3, 50, "any"),
            game_line("dupB", "DupB", 2, 2, 60, 3, 50, "any"),
            "REC 3",
            "SEARCH theme any",
            "DEL only",
            "UNDO",
            "STATS",
        ]
    ),
    "Single-element catalogue, limit saturation and equal-score ties.",
)

register(
    "15_cf_early_exits",
    "control_flow",
    "\n".join(
        [
            "ADD e1 Early 2 4 60 3 70 tile",
            "DEL missing",
            "ADD e1 Late 2 4 60 3 70 tile",
            "REC 0",
            "REC 101",
            "REC 2",
            "STATS",
            "QUIT",
            "ADD e2 After 1 2 20 1 10 party",
            "STATS",
        ]
    ),
    "Guard clauses and duplicated keys precede a mid-stream QUIT.",
)

register(
    "16_cf_loop_continue_break",
    "control_flow",
    "\n".join(
        catalogue("f", 12)
        + [
            "PREF 3 80 3 any",
            "REC 100",
            "SEARCH cxmax 1",
            "SEARCH durmax 40",
            "REC 1",
            "REC 5",
            "SEARCH ratingmin 0",
            "REC 100",
        ]
    ),
    "Long ranking loops with skipped ineligible records and truncated top-K.",
)

register(
    "17_err_syntax_args",
    "error_handling",
    "\n".join(
        [
            "ADD a1 Short 2 4 60 3 70",
            "ADD a1 A1 2 4 60 3 70 tile extra",
            "ADD a@bad A1 2 4 60 3 70 tile",
            "ADD a2 A2 x 4 60 3 70 tile",
            "ADD a3 A3 2 4 60 3 70 tile",
            "ADD",
            "PREF 4 60 3",
            "PREF 4 x 3 any",
            "UPDATE",
            "UPDATE a3 xyz 4",
            "UPDATE a3 cx",
            "DEL",
            "UNDO now",
            "REC",
            "REC x",
            "SEARCH",
            "SEARCH abc 3",
            "STATS now",
            "BOGUS 1 2 3",
            "STATS",
        ]
    ),
    "Malformed arity, identifiers, numerals and fields all degrade gracefully.",
)

register(
    "18_err_domain_recovery",
    "error_handling",
    "\n".join(
        [
            "ADD d1 D1 2 4 60 3 70 tile",
            "ADD d1 D1dupe 2 4 60 3 70 tile",
            "UPDATE nope rating 50",
            "UPDATE d1 minp 9",
            "UPDATE d1 maxp 1",
            "UPDATE d1 cx 0",
            "UPDATE d1 rating 200",
            "UPDATE d1 name Bad Name",
            "PREF 21 60 3 any",
            "PREF 4 60 6 any",
            "ADD d2 D2 2 4 60 3 70 tile",
            "UPDATE d1 rating 90",
            "STATS",
            "REC 2",
        ]
    ),
    "Domain violations then valid recovery commands rebuild working state.",
)

register(
    "21_func_multi_theme_stats",
    "functional",
    "\n".join(
        [
            game_line("h1", "H1", 1, 4, 30, 1, 10, "horror"),
            game_line("h2", "H2", 1, 4, 40, 1, 20, "horror"),
            game_line("h3", "H3", 1, 4, 50, 1, 30, "horror"),
            game_line("p1", "P1", 1, 4, 60, 2, 40, "party"),
            game_line("p2", "P2", 1, 4, 70, 2, 50, "party"),
            game_line("s1", "S1", 1, 4, 80, 3, 60, "strategy"),
            game_line("t1", "T1", 1, 4, 90, 3, 70, "tile"),
            "STATS",
            "SEARCH theme party",
            "UPDATE h3 theme party",
            "STATS",
            "DEL p1",
            "STATS",
        ]
    ),
    "Theme histogram, top-theme tie-break by name and floor means.",
)

register(
    "22_cf_filters",
    "control_flow",
    "\n".join(
        catalogue("q", 10)
        + [
            "PREF 4 90 3 economy",
            "REC 10",
            "SEARCH players 4",
            "SEARCH cxmax 2",
            "UPDATE q3 theme economy",
            "UPDATE q3 dur 90",
            "REC 10",
            "DEL q7",
            "REC 10",
            "UNDO",
            "REC 10",
            "STATS",
        ]
    ),
    "Predicate skipping, alternating updates and delete/undo inside ranking.",
)

stress_one = catalogue("x", 160)
for _ in range(240):
    pick = RNG.choice(["update", "pref", "rec", "search", "undo", "del", "stats"])
    target = "x{}".format(RNG.randrange(160))
    if pick == "update":
        field = RNG.choice(["rating", "cx", "dur", "minp", "maxp", "theme"])
        if field == "theme":
            value = RNG.choice(THEMES)
        elif field == "rating":
            value = str(RNG.randrange(0, 101))
        elif field == "cx":
            value = str(RNG.randrange(1, 6))
        elif field == "dur":
            value = str(RNG.randrange(5, 601))
        else:
            value = str(RNG.randrange(1, 21))
        stress_one.append("UPDATE {} {} {}".format(target, field, value))
    elif pick == "pref":
        stress_one.append(
            "PREF {} {} {} {}".format(
                RNG.randrange(1, 21),
                RNG.randrange(5, 601),
                RNG.randrange(1, 6),
                RNG.choice(THEMES + ["any"]),
            )
        )
    elif pick == "rec":
        stress_one.append("REC {}".format(RNG.randrange(1, 101)))
    elif pick == "search":
        kind = RNG.choice(["theme", "players", "cxmax", "durmax", "ratingmin"])
        if kind == "theme":
            value = RNG.choice(THEMES)
        elif kind == "players":
            value = str(RNG.randrange(1, 21))
        elif kind == "ratingmin":
            value = str(RNG.randrange(0, 101))
        else:
            value = str(RNG.randrange(1, 8))
        stress_one.append("SEARCH {} {}".format(kind, value))
    elif pick == "undo":
        stress_one.append("UNDO")
    elif pick == "del":
        stress_one.append("DEL " + target)
    else:
        stress_one.append("STATS")
stress_one.append("STATS")
register(
    "19_stress_scale",
    "stress",
    "\n".join(stress_one),
    "160 additions plus 240 mixed operations, deterministic pseudo-random order.",
)

churn = [game_line("y0", "Y0", 1, 5, 60, 3, 50, "strategy")]
live = ["y0"]
for index in range(1, 90):
    key = "y{}".format(index)
    if index % 5 == 0 and len(live) > 2:
        victim = live[(index * 3) % len(live)]
        churn.append("DEL " + victim)
        if victim in live:
            live.remove(victim)
    churn.append(game_line(key, "Y{}".format(index), 1 + index % 4, 8, 30 + index % 120, 1 + index % 5, index % 101, THEMES[index % 6]))
    live.append(key)
    churn.append("PREF {} {} {} {}".format(1 + index % 6, 30 + (index * 9) % 200, 1 + index % 5, THEMES[index % 6]))
    churn.append("UPDATE {} rating {}".format(key, (index * 7) % 101))
    churn.append("REC {}".format(1 + index % 12))
    churn.append("SEARCH ratingmin {}".format(index % 60))
    if index % 7 == 0:
        churn.append("UNDO")
    if index % 11 == 0:
        churn.append("DEL " + key)
        if key in live:
            live.remove(key)
churn.append("STATS")
register(
    "20_stress_adversarial_churn",
    "stress",
    "\n".join(churn),
    "Interleaved add/update/delete/undo/query churn with recovering state.",
)

manifest = {
    "schema_version": "2.0",
    "task_id": "p322_board_game_recommendation_assistant",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def write_all():
    os.makedirs(CASES_DIR, exist_ok=True)
    for case in CASES:
        name = case["id"] + ".in"
        with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": "cases/" + name,
                "out_file": "cases/" + case["id"] + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


write_all()
