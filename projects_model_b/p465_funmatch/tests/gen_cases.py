#!/usr/bin/env python3
"""Generate deterministic FunMatch semantic-preservation cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Register one input case and append its exact line-oriented payload."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": "\n".join(lines) + "\n",
    })


def register(name, theme, difficulty):
    return f"REGISTER name={name} theme={theme} difficulty={difficulty}"


def play(name, moves, matches, millis):
    return f"PLAY player={name} moves={moves} matches={matches} time_ms={millis}"


add("01_smoke_basic", "smoke", "Register, complete one easy game, inspect aggregates.",
    ["REGISTER name=mia theme=animals difficulty=easy", "",
     play("mia", 18, 6, 4200), "FILTER", "LEADERBOARD top=2", "EXIT"])
add("02_smoke_workflow", "smoke", "Two profiles, update, replay, filtered query, rollback.",
    [register("leo", "sports", "normal"), register("zoe", "emojis", "hard"),
     play("leo", 30, 10, 5500), "UPDATE name=leo difficulty=hard",
     play("leo", 28, 15, 12000), "FILTER theme=sports", "LEADERBOARD top=5",
     "ROLLBACK steps=2", "FILTER", "EXIT"])

add("03_func_register_update", "functional", "Case-insensitive CRUD and profile filters.",
    ["register name=Ada theme=animals difficulty=easy",
     register("ben", "sports", "normal"), register("cy", "emojis", "hard"),
     "UPDATE name=ada theme=emojis", "UPDATE name=ben difficulty=hard",
     "FILTER theme=emojis", "FILTER difficulty=hard", "REMOVE name=cy", "FILTER"])
add("04_func_play_scoring", "functional", "Score floors, completion bonus, and multipliers.",
    [register("ez", "animals", "easy"), register("nm", "sports", "normal"),
     register("hd", "emojis", "hard"), play("ez", 100, 0, 3600000),
     play("ez", 6, 6, 1000), play("nm", 20, 9, 3000),
     play("hd", 20, 15, 5000), "FILTER", "LEADERBOARD top=3"])
add("05_func_remove_recovery", "functional", "Remove a profile, recreate it, and rollback a play.",
    [register("a", "animals", "easy"), register("b", "sports", "normal"),
     play("b", 15, 8, 2000), "REMOVE name=b", "FILTER",
     register("b", "emojis", "hard"), play("b", 20, 10, 5000),
     "ROLLBACK steps=1", "FILTER"])
add("06_func_filter_sort", "functional", "Filtered rows and multi-key score/name ordering.",
    [register("ana", "animals", "easy"), register("bob", "sports", "normal"),
     register("cara", "emojis", "hard"), register("dax", "animals", "easy"),
     play("ana", 6, 6, 1000), play("bob", 10, 10, 2000),
     play("cara", 15, 15, 2000), play("dax", 6, 6, 1000),
     "FILTER", "FILTER min_score=2792", "FILTER theme=animals"])
add("07_func_leaderboard_ties", "functional", "Board ties resolve by games then canonical name.",
    [register("amy", "animals", "easy"), register("bob", "animals", "easy"),
     register("cid", "animals", "easy"), play("amy", 6, 6, 1000),
     play("bob", 6, 6, 1000), play("bob", 6, 6, 1000),
     play("cid", 6, 6, 1000), play("cid", 6, 6, 1000),
     "LEADERBOARD top=3", "LEADERBOARD top=3 min_games=2"])
add("08_func_rollback_chain", "functional", "Three successive journal rollbacks including empty replay.",
    [register("a", "animals", "easy"), register("b", "sports", "normal"),
     play("a", 10, 5, 3000), "UPDATE name=b theme=emojis", "REMOVE name=a",
     "ROLLBACK steps=1", "FILTER", "ROLLBACK steps=2", "FILTER",
     "ROLLBACK steps=2", "FILTER"])
add("09_func_update_policy", "functional", "Difficulty and theme edits preserve existing best scores.",
    [register("pat", "animals", "easy"), play("pat", 6, 6, 1000),
     "UPDATE name=pat difficulty=hard", play("pat", 15, 15, 1000),
     "FILTER", "UPDATE name=pat theme=animals", "FILTER theme=animals",
     "FILTER theme=sports"])
add("10_func_cross_state", "functional", "Cross-command state after rollback and replay.",
    [register("alpha", "sports", "normal"), register("beta", "sports", "normal"),
     play("alpha", 20, 10, 4000), play("beta", 15, 8, 2000),
     "UPDATE name=beta theme=emojis", "FILTER", "LEADERBOARD top=2",
     "ROLLBACK steps=2", "FILTER", play("beta", 30, 10, 7000),
     "LEADERBOARD top=2"])

add("11_edge_empty", "boundary", "Blank input, empty queries, and an empty journal.",
    ["", "FILTER", "LEADERBOARD top=10", "", "ROLLBACK steps=1",
     "FILTER theme=animals", "EXIT"])
add("12_edge_thresholds", "boundary", "Exact min_score, pair target, time, and top boundaries.",
    [register("e", "animals", "easy"), play("e", 6, 5, 999),
     "FILTER min_score=494", "FILTER min_score=495", play("e", 6, 6, 1000),
     "FILTER min_score=998", play("e", 7, 6, 999), play("e", 7, 6, 2000),
     "LEADERBOARD top=1", "LEADERBOARD top=0", "LEADERBOARD top=11"])
add("13_edge_zero_neg_extremes", "boundary", "Zero-scoring extremes and invalid signed bounds.",
    [register("zero", "animals", "easy"), play("zero", 1000, 0, 3600000),
     play("zero", -1, 0, 1), play("zero", 1001, 0, 1),
     play("zero", 6, 16, 1), play("zero", 6, 6, 0),
     play("zero", 6, 6, 3600001), play("zero", 6, 6, 3600000),
     "FILTER min_score=0"])
add("14_edge_single_and_ties", "boundary", "Single-player statistics and repeated equal scores.",
    [register("solo", "animals", "easy"), play("solo", 6, 6, 1000),
     play("solo", 6, 6, 1000), "FILTER", "LEADERBOARD top=1"])
add("15_edge_rollback_bounds", "boundary", "Empty, exact, excessive, and exhausted rollbacks.",
    ["ROLLBACK steps=1", register("a", "animals", "easy"), "ROLLBACK steps=1",
     "ROLLBACK steps=1", register("a", "sports", "normal"),
     play("a", 12, 7, 3000), "UPDATE name=a theme=emojis",
     "ROLLBACK steps=3", "ROLLBACK steps=1", register("b", "emojis", "hard"),
     "ROLLBACK steps=2", "FILTER"])

add("16_cf_early_exits", "control_flow", "QUIT argument error then bare QUIT stops input.",
    [register("q", "animals", "easy"), "QUIT extra=1", "FILTER", "QUIT",
     "REGISTER name=ignored theme=emojis difficulty=hard"])
add("17_cf_loop_continue_break", "control_flow", "Blank/error lines continue; EXIT breaks the loop.",
    ["", register("one", "sports", "normal"), "BOGUS", play("one", 20, 10, 5000),
     "", "FILTER", "EXIT", "FILTER"])
add("18_cf_alternating", "control_flow", "Alternating optional predicates and board eligibility.",
    [register("a", "animals", "easy"), register("b", "animals", "normal"),
     register("c", "sports", "easy"), register("d", "emojis", "hard"),
     play("a", 6, 6, 1000), play("a", 8, 6, 2000), play("b", 10, 10, 2000),
     play("c", 9, 5, 2000), "FILTER theme=animals",
     "FILTER theme=animals difficulty=normal", "FILTER difficulty=easy min_score=500",
     "LEADERBOARD top=2 theme=animals", "LEADERBOARD top=5 min_games=1"])

add("19_err_syntax_args", "error_handling", "Syntax, duplicate keys, missing/unknown args, then recovery.",
    ["BOGUS", register("a", "animals", "easy"),
     "REGISTER name=a theme=animals difficulty=easy extra=1",
     "REGISTER name=a theme animals difficulty=easy",
     "REGISTER name=a name=b theme=animals difficulty=easy",
     "REGISTER name=a theme=space difficulty=easy", "UPDATE name=a", "UPDATE",
     "UPDATE name=a bad=1", "PLAY player=a moves=x matches=0 time_ms=1", "REMOVE",
     "FILTER unknown=1", "LEADERBOARD", "LEADERBOARD top=abc", "ROLLBACK steps=-1",
     register("ok", "animals", "easy"), "FILTER"])
add("20_err_domain_recovery", "error_handling", "Domain errors followed by valid mutation and rollback.",
    [register("dup", "animals", "easy"), register("dup", "sports", "normal"),
     "UPDATE name=ghost theme=emojis", "REGISTER name=dup2 theme=space difficulty=easy",
     "REGISTER name=dup3 theme=animals difficulty=insane",
     "REGISTER name=??? theme=animals difficulty=easy", play("dup", 0, 0, 100),
     play("dup", 10, 7, 100), play("dup", 10, 6, 0), "REMOVE name=ghost",
     "UPDATE name=dup difficulty=hard", play("dup", 20, 15, 3000),
     "ROLLBACK steps=99", "ROLLBACK steps=1", "FILTER"])


def stress_scale():
    """Build a 600-command valid-heavy scale workload with the fixed RNG."""
    names = [f"p{index:03d}" for index in range(30)]
    themes = ["animals", "sports", "emojis"]
    difficulties = ["easy", "normal", "hard"]
    targets = {"easy": 6, "normal": 10, "hard": 15}
    profiles = {}
    lines = []
    for name in names:
        theme = RNG.choice(themes)
        difficulty = RNG.choice(difficulties)
        profiles[name] = (theme, difficulty)
        lines.append(register(name, theme, difficulty))
    for _ in range(570):
        branch = RNG.randrange(100)
        name = RNG.choice(names)
        theme, difficulty = profiles[name]
        if branch < 55:
            target = targets[difficulty]
            matches = RNG.randint(0, target)
            lines.append(play(name, matches + RNG.randint(1, 50), matches,
                              RNG.randint(100, 120000)))
        elif branch < 68:
            difficulty = RNG.choice(difficulties)
            if RNG.randrange(2) == 0:
                theme = RNG.choice(themes)
            profiles[name] = (theme, difficulty)
            lines.append(f"UPDATE name={name} theme={theme} difficulty={difficulty}")
        elif branch < 82:
            if RNG.randrange(2) == 0:
                lines.append(f"FILTER theme={RNG.choice(themes)}")
            else:
                lines.append(f"FILTER min_score={RNG.randint(0, 3000)}")
        elif branch < 94:
            lines.append(f"LEADERBOARD top={RNG.randint(1, 10)} min_games={RNG.randint(0, 3)}")
        else:
            lines.append(f"UPDATE name={name} theme={RNG.choice(themes)}")
    lines.extend(["FILTER", "LEADERBOARD top=10"])
    return lines


def stress_churn():
    """Build interleaved CRUD, rollback, and query churn with bounded randomness."""
    lines = []
    names = [f"c{index:02d}" for index in range(20)]
    themes = ["animals", "sports", "emojis"]
    difficulties = ["easy", "normal", "hard"]
    for index in range(15):
        lines.append(register(names[index], RNG.choice(themes), RNG.choice(difficulties)))
    for _ in range(700):
        branch = RNG.randrange(100)
        name = RNG.choice(names)
        if branch < 18:
            lines.append(register(name, RNG.choice(themes), RNG.choice(difficulties)))
        elif branch < 58:
            lines.append(play(name, RNG.randint(1, 120), RNG.randint(0, 15),
                              RNG.randint(100, 180000)))
        elif branch < 72:
            lines.append(f"UPDATE name={name} difficulty={RNG.choice(difficulties)}")
        elif branch < 82:
            lines.append(f"REMOVE name={name}")
        elif branch < 90:
            lines.append(f"FILTER min_score={RNG.randint(0, 2500)}")
        elif branch < 97:
            lines.append(f"ROLLBACK steps={RNG.randint(1, 3)}")
        else:
            lines.append(f"LEADERBOARD top={RNG.randint(1, 10)}")
    lines.append("FILTER")
    return lines


add("21_stress_scale", "stress", "600 deterministic register/play/update/filter/board commands.",
    stress_scale())
add("22_stress_adversarial_churn", "stress",
    "715 interleaved create/update/remove/play/rollback/query commands.", stress_churn())


def main():
    """Write all .in files and the canonical manifest without running the oracle."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_file = f"cases/{case['id']}.in"
        (CASES_DIR / f"{case['id']}.in").write_text(case["text"], encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": in_file,
            "out_file": f"cases/{case['id']}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p465_funmatch",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(CASES)} cases")


if __name__ == "__main__":
    main()
