#!/usr/bin/env python3
"""Deterministic generator for the FunMatch semantic-preservation suite."""

import json
import random
import sys
from pathlib import Path

TESTS = Path(__file__).resolve().parent
sys.path.insert(0, str(TESTS.parent / "py" / "src"))
import store  # noqa: E402

CASES = []
EOF = "QUIT"


def deck_of(gid, theme, rows, cols):
    return store.create_game(gid, theme, rows, cols)["cards"]


def pairs_of(cards):
    groups = {}
    for index, symbol in enumerate(cards):
        groups.setdefault(symbol, []).append(index)
    ordered = []
    for symbol in sorted(groups):
        ordered.append(tuple(groups[symbol]))
    return ordered


def play(gid, cards, pairs):
    lines = []
    for left, right in pairs:
        lines.append("FLIP %s %d" % (gid, left))
        lines.append("FLIP %s %d" % (gid, right))
    return lines


def add(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "description": desc, "lines": list(lines)})


# ---------------------------------------------------------------- smoke
add(
    "01_smoke_basic",
    "smoke",
    "Create one board and read its state through stats, list and rank.",
    [
        "",
        "CREATE g1 animals 2 2",
        "STATS g1",
        "LIST",
        "RANK animals 2",
        "STATS ALL",
        EOF,
    ],
)

add(
    "02_smoke_workflow",
    "smoke",
    "Reveal, inspect, roll back and delete a theme board.",
    [
        "CREATE g2 space 2 3",
        "FLIP g2 0",
        "STATS g2",
        "UNDO g2",
        "REMOVE g2",
        "LIST",
        EOF,
    ],
)

# ------------------------------------------------------------ functional
cards = deck_of("f1", "animals", 2, 2)
pairs = pairs_of(cards)
add(
    "03_func_match_and_win",
    "functional",
    "Every pair matched in order, producing REVEAL/MATCH/WIN and accuracy.",
    ["CREATE f1 animals 2 2"] + play("f1", cards, pairs)
    + ["STATS f1", "RANK animals 3", "STATS ALL", EOF],
)

cards = deck_of("f2", "sports", 2, 3)
pairs = pairs_of(cards)
add(
    "04_func_mismatch_penalty",
    "functional",
    "Repeated mismatches floor the score at zero, reset streak, then a match scores.",
    ["CREATE f2 sports 2 3"]
    + ["FLIP f2 %d" % pairs[0][0], "FLIP f2 %d" % pairs[1][0]] * 3
    + ["STATS f2"]
    + ["FLIP f2 %d" % pairs[0][0], "FLIP f2 %d" % pairs[0][1]]
    + ["STATS f2", EOF],
)

cards = deck_of("f3", "emojis", 3, 4)
pairs = pairs_of(cards)
add(
    "05_func_undo_restore",
    "functional",
    "Undo peels a completed match back to face-up then hidden, then reports empty history.",
    ["CREATE f3 emojis 3 4"]
    + ["FLIP f3 %d" % pairs[0][0], "FLIP f3 %d" % pairs[0][1]]
    + ["UNDO f3", "STATS f3", "UNDO f3", "STATS f3", "UNDO f3", "STATS f3", EOF],
)

cards = deck_of("g4", "space", 2, 2)
pairs4 = pairs_of(cards)
add(
    "06_func_list_filters",
    "functional",
    "Theme and status filters compose across four stored boards.",
    [
        "CREATE g1 animals 2 2",
        "CREATE g2 animals 1 2",
        "CREATE g3 sports 2 2",
        "CREATE g4 emojis 2 2",
        "FLIP g1 %d" % pairs_of(deck_of("g1", "animals", 2, 2))[0][0],
        "FLIP g2 0",
        "FLIP g2 1",
        "LIST",
        "LIST animals",
        "LIST animals won",
        "LIST all playing",
        "LIST sports all",
        "LIST zombies",
        EOF,
    ],
)

add(
    "07_func_rank_tiebreak",
    "functional",
    "Equal scores fall back to matches, moves and ascending identifiers.",
    [
        "CREATE a4 animals 1 2",
        "CREATE a2 animals 1 2",
        "CREATE a1 animals 1 2",
        "CREATE a3 animals 1 2",
        "FLIP a1 0",
        "FLIP a1 1",
        "FLIP a3 0",
        "FLIP a3 1",
        "RANK animals 10",
        "RANK animals 2",
        "LIST animals",
        EOF,
    ],
)

cards = deck_of("f6", "animals", 3, 4)
pairs = pairs_of(cards)
add(
    "08_func_stats_accuracy",
    "functional",
    "Two matches plus one miss yield moves 3, matches 2 and 6666 basis points.",
    ["CREATE f6 animals 3 4"]
    + ["FLIP f6 %d" % pairs[0][0], "FLIP f6 %d" % pairs[0][1]]
    + ["FLIP f6 %d" % pairs[1][0], "FLIP f6 %d" % pairs[1][1]]
    + ["FLIP f6 %d" % pairs[2][0], "FLIP f6 %d" % pairs[3][0]]
    + ["STATS f6", "STATS ALL", EOF],
)

add(
    "09_func_remove_lifecycle",
    "functional",
    "Removal clears every query path while the identifier stays reusable.",
    [
        "CREATE r1 animals 2 2",
        "REMOVE r1",
        "STATS r1",
        "LIST",
        "RANK animals 2",
        "STATS ALL",
        "CREATE r1 animals 1 2",
        "FLIP r1 0",
        "FLIP r1 1",
        "STATS r1",
        "REMOVE r1",
        "STATS r1",
        EOF,
    ],
)

cards = deck_of("h1", "space", 2, 8)
left, right = 0, 1
for index in range(len(cards)):
    if cards[index] != cards[0]:
        right = index
        break
add(
    "10_func_history_cap",
    "functional",
    "Forty flips overflow the 32-deep undo stack; the thirty-third undo fails.",
    ["CREATE h1 space 2 8"]
    + ["FLIP h1 %d" % left, "FLIP h1 %d" % right] * 20
    + ["STATS h1"] + ["UNDO h1"] * 33
    + ["STATS h1", EOF],
)

add(
    "11_func_cross_state",
    "functional",
    "Global totals and median shift after wins and a deletion.",
    [
        "CREATE c1 animals 1 2",
        "FLIP c1 0",
        "FLIP c1 1",
        "CREATE c2 animals 2 2",
        "FLIP c2 %d" % pairs_of(deck_of("c2", "animals", 2, 2))[0][0],
        "FLIP c2 %d" % pairs_of(deck_of("c2", "animals", 2, 2))[0][1],
        "FLIP c2 %d" % pairs_of(deck_of("c2", "animals", 2, 2))[1][0],
        "FLIP c2 %d" % pairs_of(deck_of("c2", "animals", 2, 2))[1][1],
        "CREATE c3 sports 2 4",
        "STATS ALL",
        "REMOVE c2",
        "STATS ALL",
        "RANK animals 3",
        "LIST",
        EOF,
    ],
)

# -------------------------------------------------------------- boundary
add("12_edge_empty", "boundary", "Empty and whitespace-only stdin produce no output.", ["", "   ", "\t", ""])

add(
    "13_edge_thresholds",
    "boundary",
    "Grid area, parity and rank-width boundaries are swept in both directions.",
    [
        "CREATE a animals 1 2",
        "CREATE b animals 8 8",
        "CREATE c animals 1 1",
        "CREATE d animals 2 3",
        "CREATE e animals 9 2",
        "CREATE f animals 0 4",
        "CREATE g animals 3 3",
        "CREATE h animals 8 8",
        "CREATE b animals 2 2",
        "RANK animals 1",
        "RANK animals 100",
        "RANK animals 101",
        "RANK animals 0",
        "RANK animals -3",
        "STATS h",
        EOF,
    ],
)

add(
    "14_edge_zero_neg_extremes",
    "boundary",
    "Signed zero, negative indices, oversized integers and card-state guards.",
    [
        "CREATE g animals 2 2",
        "FLIP g -1",
        "FLIP g 100",
        "FLIP g +0",
        "FLIP g 0",
        "FLIP g abc",
        "FLIP g 3",
        "REMOVE missing",
        "UNDO g",
        "STATS ALL",
        "RANK animals 1000001",
        EOF,
    ],
)

add(
    "15_edge_single_and_ties",
    "boundary",
    "The smallest board wins with score 125 and ties resolve by identifier.",
    [
        "CREATE g1 animals 1 2",
        "CREATE g2 animals 1 2",
        "CREATE g3 animals 1 2",
        "FLIP g1 0",
        "FLIP g1 1",
        "FLIP g2 0",
        "FLIP g2 1",
        "FLIP g3 0",
        "FLIP g3 1",
        "RANK animals 3",
        "LIST animals won",
        "STATS g2",
        "FLIP g1 0",
        EOF,
    ],
)

# ----------------------------------------------------------- control flow
add(
    "16_cf_early_exits",
    "control_flow",
    "Guard clauses reject malformed verbs before any state mutation occurs.",
    [
        "CREATE",
        "CREATE g1",
        "JUMP g1",
        "FLIP",
        "CREATE g1 aliens 2 2",
        "CREATE g1 animals 2 2",
        "STATS g1",
        "FLIP g1 0",
        "FLIP g1 0",
        "FLIP g1 1",
        "STATS g1",
        "UNDO g1",
        "STATS ALL",
        EOF,
    ],
)

add(
    "17_cf_loops_and_quit",
    "control_flow",
    "Query loops drain whole stores while UNDO loops stop on the empty-history guard.",
    [
        "CREATE k1 animals 2 2",
        "CREATE k2 sports 2 2",
        "CREATE k3 emojis 2 3",
        "CREATE k4 space 2 4",
        "FLIP k1 0",
        "FLIP k1 1",
        "UNDO k1",
        "UNDO k1",
        "UNDO k1",
        "LIST",
        "LIST all won",
        "RANK animals 99",
        "RANK sports 1",
        "STATS ALL",
        EOF,
        "CREATE late animals 1 2",
        "FLIP late 0",
    ],
)

# --------------------------------------------------------- error handling
add(
    "18_err_syntax_args",
    "error_handling",
    "Malformed identifiers, numbers and arities are rejected, then valid work resumes.",
    [
        "CREATE g$1 animals 2 2",
        "CREATE 12345678901234567 animals 2 2",
        "CREATE g2 animals two 2",
        "FLIP g1 1.5",
        "FLIP g1 --1",
        "RANK animals abc",
        "STATS",
        "STATS g1 extra",
        "LIST animals won bogus",
        "CREATE ok1 animals 2 2",
        "FLIP ok1 0",
        "STATS ok1",
        EOF,
    ],
)

add(
    "19_err_domain_recovery",
    "error_handling",
    "Unknown games, duplicate ids and impossible grids leave the store untouched.",
    [
        "FLIP ghost 0",
        "UNDO ghost",
        "REMOVE ghost",
        "STATS ghost",
        "CREATE dup animals 2 2",
        "CREATE dup animals 1 2",
        "CREATE odd animals 3 3",
        "CREATE wide animals 8 9",
        "CREATE tall animals 9 8",
        "CREATE good animals 2 4",
        "FLIP dup 0",
        "FLIP dup 1",
        "REMOVE dup",
        "CREATE dup animals 1 2",
        "FLIP dup +0",
        "STATS dup",
        "LIST",
        EOF,
    ],
)

# ---------------------------------------------------------------- stress
rng = random.Random(2026)
lines = []
games = 0
for step in range(58):
    gid = "s%03d" % step
    theme = rng.choice(["animals", "sports", "emojis", "space"])
    rows, cols = rng.choice([(2, 2), (2, 3), (2, 4), (4, 4)])
    cards = deck_of(gid, theme, rows, cols)
    lines.append("CREATE %s %s %d %d" % (gid, theme, rows, cols))
    lines += play(gid, cards, pairs_of(cards))
    lines.append("STATS %s" % gid)
    if step % 6 == 0:
        lines.append("LIST %s" % theme)
        lines.append("RANK %s 5" % theme)
    if step % 9 == 0 and step > 0:
        lines.append("REMOVE s%03d" % (step - 1))
    if step % 7 == 0:
        lines.append("STATS ALL")
lines.append("RANK animals 100")
lines.append("LIST")
lines.append(EOF)
add("20_stress_scale", "stress", "58 complete boards plus periodic aggregate and ranking sweeps.", lines)

lines = []
for step in range(34):
    gid = "ch%02d" % step
    cards = deck_of(gid, "animals", 2, 2)
    pairs = pairs_of(cards)
    lines.append("CREATE %s animals 2 2" % gid)
    lines.append("FLIP %s %d" % (gid, pairs[0][0]))
    lines.append("FLIP %s %d" % (gid, pairs[0][1]))
    lines.append("UNDO %s" % gid)
    lines.append("STATS %s" % gid)
    lines.append("FLIP %s %d" % (gid, pairs[0][1]))
    lines.append("FLIP %s %d" % (gid, pairs[1][0]))
    lines.append("FLIP %s %d" % (gid, pairs[1][1]))
    lines.append("STATS %s" % gid)
    lines.append("RANK animals 4")
    lines.append("UNDO %s" % gid)
    lines.append("STATS ALL")
    lines.append("REMOVE %s" % gid)
    lines.append("LIST animals")
    if step % 5 == 0:
        lines.append("FLIP %s 7" % gid)
lines.append(EOF)
add("21_stress_adversarial_churn", "stress", "Interleaved create/match/undo/remove churn with repeated rollbacks.", lines)

# ------------------------------------------------------------------ emit
CASE_DIR = TESTS / "cases"
CASE_DIR.mkdir(parents=True, exist_ok=True)
manifest_cases = []
for case in CASES:
    path = CASE_DIR / (case["id"] + ".in")
    path.write_text("\n".join(case["lines"]) + ("\n" if case["lines"] else ""), encoding="utf-8")
    manifest_cases.append(
        {
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        }
    )

manifest = {
    "schema_version": "2.0",
    "task_id": "p465_funmatch",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": manifest_cases,
}
(TESTS / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(manifest_cases))
