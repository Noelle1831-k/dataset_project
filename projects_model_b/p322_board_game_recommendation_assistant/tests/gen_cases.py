"""Generate the deterministic 20-case protocol suite (seed 7777)."""
import json
import random
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
THEMES = ("strategy", "coop", "party", "family", "trade", "dungeon", "abstract")
CASES.mkdir(parents=True, exist_ok=True)
for old in CASES.glob("*.in"):
    old.unlink()

records = []


def add(case_id, tag, lines, description):
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    records.append({
        "id": case_id, "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


def game_line(index, game_id=None, name=None, **over):
    values = {
        "min_players": 2 + index % 4,
        "max_players": 4 + index % 5,
        "minutes": 20 + index * 7 % 160,
        "complexity": 1 + index % 5,
        "rating": 55 + index * 11 % 46,
        "themes": THEMES[index % 3] + "," + THEMES[(index + 2) % len(THEMES)],
    }
    if values["min_players"] > values["max_players"]:
        values["min_players"] = values["max_players"]
    values.update(over)
    ident = game_id or f"g{index:03d}"
    title = name or f"game{index:03d}"
    keys = ("min_players", "max_players", "minutes", "complexity", "rating", "themes")
    body = " ".join(f"{key}={values[key]}" for key in keys)
    return f"REGISTER id={ident} name={title} {body}"


def manifest():
    payload = {"schema_version": "2.0", "task_id": "p322_board_game_recommendation_assistant",
               "default_timeout_ms": 2000, "float_tol": None, "cases": records}
    (ROOT / "manifest.json").write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")


add("01_smoke_basic", "smoke", [
    "", "REGISTER id=catan name=Catan min_players=3 max_players=4 minutes=60 complexity=2 rating=80 themes=strategy,trade",
    "REGISTER id=azul name=Azul min_players=2 max_players=4 minutes=40 complexity=2 rating=78 themes=abstract",
    "PREF players=4 minutes=75 complexity=2 themes=strategy top=2",
    "RECOMMEND", "", "STATS", "EXIT",
], "Basic register, preference, recommend and stat flow.")

add("02_smoke_workflow", "smoke", [
    "REGISTER id=wings name=Wingspan min_players=1 max_players=5 minutes=70 complexity=3 rating=82 themes=family,strategy",
    "UPDATE id=wings rating=88 themes=family,strategy,coop",
    "PREF players=2 minutes=80 complexity=3 themes=family,coop top=3",
    "RECOMMEND",
    "ROLLBACK steps=1",
    "STATS",
    "REMOVE id=wings",
    "STATS",
    "EXIT",
], "Short end-to-end workflow including rollback and removal.")

lines = [game_line(i) for i in range(6)]
lines += [
    "UPDATE id=g001 minutes=95 rating=99 themes=coop,trade",
    "UPDATE id=g002 min_players=1 max_players=5 name=LongName complexity=4",
    "UPDATE id=g003 themes=party,family,abstract rating=60",
    "UPDATE id=g001 minutes=601",
    "RECOMMEND top=4", "STATS", "EXIT",
]
add("03_func_register_update", "functional", lines, "Registers six games and exercises atomic multi-field updates.")

lines = [game_line(i) for i in range(5)] + [
    "REMOVE id=g000", "REMOVE id=g003", "REMOVE id=g000", "REMOVE id=missing",
    "STATS", "REMOVE id=g004", "STATS", "EXIT",
]
add("04_func_remove_lookup", "functional", lines, "Removal, missing lookup and aggregate counter changes.")

lines = [game_line(i, themes=THEMES[i % len(THEMES)]) for i in range(8)] + [
    "PREF players=3 minutes=90 complexity=2 themes=strategy,coop top=5",
    "RECOMMEND", "RECOMMEND top=2", "RECOMMEND top=50",
    "PREF players=1 minutes=30 complexity=5",
    "RECOMMEND", "EXIT",
]
add("05_func_pref_recommend", "functional", lines, "Preference replacement, theme bonuses and top overrides.")

lines = [
    game_line(1, "alpha", "Same", min_players=2, max_players=4, minutes=50, complexity=3, rating=90, themes="coop"),
    game_line(2, "beta", "Same", min_players=2, max_players=4, minutes=50, complexity=3, rating=90, themes="coop"),
    game_line(3, "gamma", "Same", min_players=2, max_players=4, minutes=50, complexity=3, rating=70, themes="coop"),
    game_line(4, "delta", "Alpha", min_players=2, max_players=4, minutes=50, complexity=3, rating=90, themes="coop"),
    "PREF players=3 minutes=60 complexity=3 themes=coop top=10",
    "RECOMMEND", "PREF players=3 minutes=50 complexity=3 themes=coop top=2", "RECOMMEND", "EXIT",
]
add("06_func_sort_ties", "functional", lines, "Score, rating, name and id tie-breaking order.")

lines = [game_line(i) for i in range(4)] + [
    "PREF players=3 minutes=80 complexity=3 themes=strategy top=3",
    "UPDATE id=g001 rating=100",
    "UPDATE id=g002 minutes=500",
    "ROLLBACK steps=1", "RECOMMEND", "STATS",
    "ROLLBACK steps=2", "STATS", "RECOMMEND",
    "ROLLBACK steps=5", "ROLLBACK steps=1", "STATS", "EXIT",
]
add("07_func_rollback_chain", "functional", lines, "Chained snapshots, replay and over-range protection.")

lines = [
    game_line(10, minutes=30, complexity=2, rating=70, themes="coop"),
    game_line(11, minutes=40, complexity=3, rating=80, themes="coop,strategy"),
    game_line(12, minutes=50, complexity=4, rating=90, themes="strategy,family"),
    game_line(13, minutes=60, complexity=5, rating=60, themes="family,coop,party"),
    "STATS", "REMOVE id=g010", "STATS", "REMOVE id=g012", "STATS", "EXIT",
]
add("08_func_stats", "functional", lines, "Odd/even median, floor means, theme union and extrema.")

lines = [
    game_line(20), "PREF players=3 minutes=90 complexity=2 top=2",
    "RECOMMEND", "ROLlback steps=1", "RECOMMEND",
    "ROLLBACK steps=1", "RECOMMEND", "ROLLBACK steps=1", "REGISTER id=late name=Late min_players=1 max_players=6 minutes=30 complexity=1 rating=50 themes=party",
    "PREF players=6 minutes=30 complexity=1 themes=party top=1", "RECOMMEND", "EXIT",
]
add("09_func_cross_state", "functional", lines, "Rollback across preference and catalog state boundaries.")

lines = [
    game_line(30), game_line(31), "UPDATE id=g031 rating=95",
    "PREF players=4 minutes=120 complexity=2 themes=family top=2",
    "RECOMMEND", "STATS", "REMOVE id=g030", "ROLLBACK steps=2",
    "STATS", "RECOMMEND", "EXIT",
]
add("10_func_all_commands", "functional", lines, "Every catalog command in one cohesive session.")

lines = [
    "", "STATS", "", "RECOMMEND", "RECOMMEND top=2", "ROLLBACK steps=1",
    "PREF players=2 minutes=30 complexity=1", "RECOMMEND", "STATS",
    "REGISTER id=solo name=Solo min_players=1 max_players=1 minutes=5 complexity=1 rating=0 themes=solo",
    "STATS", "EXIT", "",
]
add("11_edge_empty", "boundary", lines, "Empty catalog, absent profile and empty journal behavior.")

lines = [
    "REGISTER id=low name=Low min_players=1 max_players=1 minutes=5 complexity=1 rating=0 themes=solo",
    "REGISTER id=high name=High min_players=12 max_players=12 minutes=600 complexity=5 rating=100 themes=epic",
    "REGISTER id=match name=Match min_players=2 max_players=4 minutes=90 complexity=3 rating=75 themes=strategy,coop",
    "PREF players=1 minutes=5 complexity=1 themes=solo top=1", "RECOMMEND",
    "PREF players=12 minutes=600 complexity=5 themes=epic top=1", "RECOMMEND",
    "PREF players=2 minutes=90 complexity=3 themes=strategy top=2", "RECOMMEND",
    "PREF players=2 minutes=89 complexity=3 themes=strategy top=2", "RECOMMEND",
    "PREF players=4 minutes=90 complexity=3 themes=coop top=2", "RECOMMEND",
    "PREF players=5 minutes=90 complexity=3 themes=coop top=2", "RECOMMEND",
    "REGISTER id=bad0 name=Bad0 min_players=0 max_players=4 minutes=30 complexity=2 rating=50 themes=coop",
    "REGISTER id=bad1 name=Bad1 min_players=1 max_players=13 minutes=30 complexity=2 rating=50 themes=coop",
    "REGISTER id=bad2 name=Bad2 min_players=1 max_players=2 minutes=4 complexity=2 rating=50 themes=coop",
    "REGISTER id=bad3 name=Bad3 min_players=1 max_players=2 minutes=601 complexity=2 rating=50 themes=coop",
    "REGISTER id=bad4 name=Bad4 min_players=1 max_players=2 minutes=30 complexity=0 rating=50 themes=coop",
    "REGISTER id=bad5 name=Bad5 min_players=1 max_players=2 minutes=30 complexity=6 rating=50 themes=coop",
    "REGISTER id=bad6 name=Bad6 min_players=1 max_players=2 minutes=30 complexity=2 rating=-1 themes=coop",
    "REGISTER id=bad7 name=Bad7 min_players=1 max_players=2 minutes=30 complexity=2 rating=101 themes=coop",
    "PREF players=1 minutes=30 complexity=2 top=0", "PREF players=1 minutes=30 complexity=2 top=51",
    "STATS", "EXIT",
]
add("12_edge_thresholds", "boundary", lines, "Exact inclusive boundaries plus every adjacent invalid edge.")

lines = [
    "REGISTER id=zero name=Zero min_players=1 max_players=4 minutes=30 complexity=2 rating=-0 themes=coop",
    "PREF players=-0 minutes=30 complexity=2 top=1", "RECOMMEND",
    "PREF players=-1 minutes=30 complexity=2", "PREF players=1 minutes=-0 complexity=2",
    "REGISTER id=neg name=Neg min_players=-1 max_players=4 minutes=30 complexity=2 rating=10 themes=coop",
    "REGISTER id=huge name=Huge min_players=1 max_players=4 minutes=999999999999 complexity=2 rating=10 themes=coop",
    "REGISTER id=tooBig name=TooBig min_players=1 max_players=4 minutes=1234567890123 complexity=2 rating=10 themes=coop",
    "REGISTER id=plus name=Plus min_players=+1 max_players=4 minutes=30 complexity=2 rating=10 themes=coop",
    "REGISTER id=float name=Float min_players=1 max_players=4 minutes=30.0 complexity=2 rating=10 themes=coop",
    "UPDATE id=zero rating=-1", "UPDATE id=zero rating=-0",
    "UPDATE id=zero minutes=0", "UPDATE id=zero complexity=0",
    "UPDATE id=zero min_players=5 max_players=4",
    "STATS", "EXIT",
]
add("13_edge_zero_neg_extremes", "boundary", lines, "Signed zero, negatives, large integers and malformed numerics.")

lines = [
    game_line(40, "only", "Same", min_players=1, max_players=6, minutes=30, complexity=1, rating=50, themes="party"),
    "PREF players=1 minutes=30 complexity=1 themes=party top=50", "RECOMMEND",
    "REGISTER id=tieA name=Tie min_players=1 max_players=6 minutes=30 complexity=1 rating=50 themes=party",
    "REGISTER id=tieB name=Tie min_players=1 max_players=6 minutes=30 complexity=1 rating=50 themes=party",
    "REGISTER id=tie0 name=Tie min_players=1 max_players=6 minutes=30 complexity=1 rating=60 themes=party",
    "PREF players=2 minutes=60 complexity=1 themes=party,family top=2", "RECOMMEND",
    "RECOMMEND top=50", "EXIT",
]
add("14_edge_single_and_ties", "boundary", lines, "Single result, duplicate titles and exact-score ties.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER id=early name=Early min_players=1 max_players=4 minutes=30 complexity=2 rating=70 themes=coop",
    "EXIT extra=1", "STATS", "PREF players=2 minutes=30 complexity=2", "RECOMMEND",
    "EXIT", "REGISTER id=never name=Never min_players=1 max_players=2 minutes=10 complexity=1 rating=1 themes=solo",
    "STATS",
], "Argument-guarded early exit and ignored post-exit input.")

lines = [
    "STATS", "ROLLBACK", "ROLLBACK steps=0", "REGISTER id=x name=X min_players=1 max_players=2 minutes=10 complexity=1 rating=1 themes=solo",
    "PREF players=1 minutes=10 complexity=1", "RECOMMEND", "UPDATE id=x", "UPDATE id=missing rating=99",
    "REMOVE id=missing", "ROLLBACK steps=2", "STATS", "REGISTER id=y name=Y min_players=1 max_players=2 minutes=10 complexity=1 rating=5 themes=solo",
    "QUIT",
]
add("16_cf_loop_continue_break", "control_flow", lines, "Error recovery continues the loop until QUIT breaks it.")

lines = [
    "REGISTER", "REGISTER id=x name=X min_players=1", "REGISTER id=x id=y name=X min_players=1 max_players=2 minutes=10 complexity=1 rating=1 themes=solo",
    "REGISTER id=x name=Bad! min_players=1 max_players=2 minutes=10 complexity=1 rating=1 themes=solo",
    "PREF players=1 minutes=5 complexity=2 extra=3", "PREF players=1 minutes=5 complexity=2 players=3",
    "PREF players=abc minutes=5 complexity=2", "PREF minutes=5 complexity=2",
    "PREF players=1 minutes=5 complexity=2 junk", "PREF players=1 minutes=5 complexity=2 themes=",
    "WAT id=x", "STATS extra=1", "ROLLBACK", "UPDATE id=x",
    "REGISTER id=ok name=Ok min_players=1 max_players=4 minutes=30 complexity=2 rating=60 themes=coop",
    "PREF players=2 minutes=30 complexity=2 themes=coop top=1", "RECOMMEND", "EXIT",
]
add("17_err_syntax_args", "error_handling", lines, "Malformed tokens, duplicates, missing keys, unknown keys and recovery.")

lines = [
    "ROLLBACK steps=1", "REGISTER id=a name=A min_players=2 max_players=4 minutes=45 complexity=2 rating=70 themes=strategy",
    "REGISTER id=a name=A2 min_players=2 max_players=4 minutes=45 complexity=2 rating=70 themes=strategy",
    "UPDATE id=missing rating=50", "UPDATE id=a rating=101", "REMOVE id=missing",
    "ROLLBACK steps=3", "ROLLBACK steps=-1", "STATS",
    "UPDATE id=a rating=90", "PREF players=3 minutes=60 complexity=2 top=0",
    "PREF players=3 minutes=60 complexity=2 top=2", "RECOMMEND",
    "REGISTER id=b name=B min_players=1 max_players=2 minutes=30 complexity=1 rating=40 themes=family",
    "ROllback steps=2", "RECOMMEND", "ROLLBACK steps=99", "STATS", "EXIT",
]
add("18_err_domain_recovery", "error_handling", lines, "Domain rejects leave state intact and valid commands recover.")

lines = [game_line(i) for i in range(120)]
for _ in range(100):
    index = rng.randrange(120)
    field = rng.choice(("name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"))
    if field == "name":
        value = f"rename{index}"
    elif field == "min_players":
        value = rng.randint(1, 6)
    elif field == "max_players":
        value = rng.randint(6, 12)
    elif field == "minutes":
        value = rng.choice((15, 30, 45, 60, 90, 120, 180, 300, 600))
    elif field == "complexity":
        value = rng.randint(1, 5)
    elif field == "rating":
        value = rng.randint(0, 100)
    else:
        value = ",".join(rng.sample(THEMES, rng.randint(1, 4)))
    lines.append(f"UPDATE id=g{index:03d} {field}={value}")
for _ in range(60):
    players = rng.randint(1, 12)
    minutes = rng.choice((15, 30, 45, 60, 90, 120, 180, 360, 600))
    complexity = rng.randint(1, 5)
    theme = rng.choice(THEMES)
    top = rng.randint(1, 10)
    lines.append(f"PREF players={players} minutes={minutes} complexity={complexity} themes={theme} top={top}")
for _ in range(100):
    lines.append(f"RECOMMEND top={rng.randint(1, 12)}")
for _ in range(80):
    lines.append("STATS")
for _ in range(50):
    lines.append(f"ROLLBACK steps={rng.randint(1, 4)}")
for index in range(40):
    lines.append(f"REMOVE id=g{index:03d}")
for _ in range(20):
    lines.append(rng.choice(("REGISTER id=g000 name=Dup min_players=1 max_players=4 minutes=30 complexity=2 rating=50 themes=coop",
                             "UPDATE id=absent rating=12", "RECOMMEND top=0", "STATS extra=1", "PREF players=7 minutes=90 complexity=3 bad=1")))
for _ in range(30):
    lines.append(f"RECOMMEND top={rng.randint(1, 8)}")
lines.append("EXIT")
add("19_stress_scale", "stress", lines, "600-command deterministic scale mix across the full command set.")

lines = [game_line(i, game_id=f"c{i:03d}") for i in range(40)]
active = [f"c{i:03d}" for i in range(40)]
next_id = 40
for step in range(540):
    action = step % 10
    if action == 0:
        lines.append(game_line(next_id, game_id=f"c{next_id:03d}", name=f"churn{next_id}"))
        active.append(f"c{next_id:03d}")
        next_id += 1
    elif action in (1, 2, 3):
        if active:
            ident = rng.choice(active)
            field = rng.choice(("rating", "minutes", "complexity", "min_players", "max_players", "themes"))
            if field == "rating":
                value = rng.randint(0, 100)
            elif field == "minutes":
                value = rng.choice((15, 30, 45, 60, 90, 120, 240, 600))
            elif field == "complexity":
                value = rng.randint(1, 5)
            elif field == "min_players":
                value = rng.randint(1, 5)
            elif field == "max_players":
                value = rng.randint(5, 12)
            else:
                value = ",".join(rng.sample(THEMES, rng.randint(1, 3)))
            lines.append(f"UPDATE id={ident} {field}={value}")
        else:
            lines.append(game_line(next_id, game_id=f"c{next_id:03d}"))
            next_id += 1
    elif action == 4:
        if active:
            ident = rng.choice(active)
            lines.append(f"REMOVE id={ident}")
            active.remove(ident)
        else:
            lines.append("STATS")
    elif action == 5:
        lines.append(f"ROLLBACK steps={rng.randint(1, 3)}")
    elif action == 6:
        lines.append(f"PREF players={rng.randint(1, 12)} minutes={rng.choice((30, 60, 90, 120, 600))} complexity={rng.randint(1, 5)} themes={rng.choice(THEMES)} top={rng.randint(1, 6)}")
    elif action == 7:
        lines.append(f"RECOMMEND top={rng.randint(1, 10)}")
    elif action == 8:
        lines.append("STATS")
    else:
        lines.append(rng.choice(("REGISTER id=c000 name=Again min_players=1 max_players=4 minutes=30 complexity=2 rating=50 themes=coop",
                                 "ROLLBACK steps=0", "UPDATE id=gone rating=1", "RECOMMEND top=99")))
lines += ["STATS", "RECOMMEND", "EXIT"]
add("20_stress_adversarial_churn", "stress", lines, "Interleaved create/update/remove/rollback/query adversarial cycles.")

manifest()
print(f"generated {len(records)} cases in {CASES}")
