"""Deterministic case generator for the board-game challenge CLI (seed 7777)."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(ROOT, "cases")
os.makedirs(CASE_DIR, exist_ok=True)

BOARDS = ["ISLAND", "DUNGEON", "TRADE", "SIEGE", "RACE"]
KINDS = ["SURVIVE", "COLLECT", "CONQUER", "ESCORT", "DEFEND"]
TAGS = {"smoke", "functional", "boundary", "control_flow", "error_handling", "stress"}

MANIFEST = []


def cr(cid, board, players, difficulty, resources):
    return "CREATE id=%s board=%s players=%d difficulty=%d resources=%d" % (
        cid, board, players, difficulty, resources)


def cf(cid, key, value):
    return "CONFIG id=%s key=%s value=%s" % (cid, key, value)


def mi(cid, name, target, kind="CONQUER"):
    return "MISSION id=%s name=%s target=%d type=%s" % (cid, name, target, kind)


def emit(cid, tag, description, lines):
    assert tag in TAGS, tag
    with open(os.path.join(CASE_DIR, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip("\n") + "\n")
    MANIFEST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "Three creates, a score, a board filter and exit short-circuit.",
     ["", cr("alpha", "ISLAND", 4, 3, 250),
      cr("beta", "DUNGEON", 2, 5, 100),
      cr("gamma", "RACE", 6, 1, 900),
      "SCORE id=alpha", "", "FILTER board=ISLAND sort=score limit=5",
      "LEADERBOARD k=4", "EXIT", cr("ghost", "TRADE", 3, 2, 50)])

emit("02_smoke_workflow", "smoke", "Create, configure, add missions, score, rollback and rank.",
     [cr("harbor", "TRADE", 4, 3, 200), cf("harbor", "resources", 400),
      mi("harbor", "deliver", 30, "COLLECT"), mi("harbor", "escort", 25, "ESCORT"),
      "SCORE id=harbor", "FILTER field=missions op=gte value=2 sort=score limit=3",
      "ROLLBACK n=2", "SCORE id=harbor", "LEADERBOARD k=3", "EXIT"])

emit("03_func_create_config", "functional", "Every board type plus each mutable config field.",
     [cr("b1", "ISLAND", 2, 1, 0), cr("b2", "DUNGEON", 3, 2, 50),
      cr("b3", "TRADE", 4, 3, 150), cr("b4", "SIEGE", 5, 4, 400),
      cr("b5", "RACE", 6, 5, 9999),
      cf("b2", "board", "SIEGE"), cf("b2", "players", 5), cf("b2", "difficulty", 5),
      cf("b2", "resources", 250), "SCORE id=b2",
      "FILTER field=players op=eq value=5 sort=id limit=10",
      cf("b3", "resources", 0), "SCORE id=b3", "LEADERBOARD k=10 board=RACE", "EXIT"])

emit("04_func_mission_objectives", "functional", "Mission capacity, duplicate guards and target sum.",
     [cr("quest", "DUNGEON", 4, 4, 300),
      mi("quest", "m1", 10, "SURVIVE"), mi("quest", "m2", 20, "COLLECT"),
      mi("quest", "m3", 30, "CONQUER"), mi("quest", "m4", 40, "ESCORT"),
      mi("quest", "m5", 50, "DEFEND"), mi("quest", "m6", 60, "SURVIVE"),
      mi("quest", "m7", 70, "COLLECT"), mi("quest", "m8", 80, "CONQUER"),
      mi("quest", "m9", 99, "DEFEND"), mi("quest", "m1", 5, "SURVIVE"),
      "SCORE id=quest", "FILTER field=targets op=gte value=360 sort=targets limit=1",
      "ROLLBACK n=1", "SCORE id=quest", "EXIT"])

emit("05_func_score_tiers", "functional", "All five tiers are produced by canonical scenarios.",
     [cr("elite", "ISLAND", 4, 5, 200), mi("elite", "a", 99), mi("elite", "b", 66),
      "SCORE id=elite",
      cr("strong", "SIEGE", 4, 3, 200), mi("strong", "a", 99), mi("strong", "b", 16),
      "SCORE id=strong",
      cr("balanced", "TRADE", 3, 2, 150), mi("balanced", "a", 25), mi("balanced", "b", 25),
      "SCORE id=balanced",
      cr("fragile", "RACE", 2, 1, 50), mi("fragile", "a", 10), "SCORE id=fragile",
      cr("broken", "DUNGEON", 2, 1, 0), "SCORE id=broken",
      "LEADERBOARD k=5", "EXIT"])

emit("06_func_filter_ops", "functional", "Every predicate and filterable projection is swept.",
     [cr("f1", "ISLAND", 2, 1, 100), cr("f2", "DUNGEON", 4, 3, 200),
      cr("f3", "TRADE", 6, 5, 300), cr("f4", "SIEGE", 3, 2, 0), cr("f5", "RACE", 5, 4, 500),
      mi("f3", "goal", 50), "FILTER field=players op=gte value=4 sort=players limit=10",
      "FILTER field=difficulty op=lte value=2 sort=difficulty limit=10",
      "FILTER field=resources op=lt value=100 sort=resources limit=10",
      "FILTER field=missions op=gt value=0 sort=missions limit=10",
      "FILTER field=targets op=eq value=50 board=TRADE limit=5",
      "FILTER field=score op=gte value=300 sort=score limit=10", "EXIT"])

emit("07_func_filter_sort_limit", "functional", "Ordering by each sort key plus limit boundaries.",
     [cr("s1", "ISLAND", 2, 2, 120), cr("s2", "RACE", 5, 1, 800),
      cr("s3", "TRADE", 4, 4, 40), cr("s4", "SIEGE", 6, 3, 260),
      mi("s4", "hold", 70), mi("s1", "rush", 10),
      "FILTER field=players op=gte value=2 sort=id limit=50",
      "FILTER field=players op=gte value=2 sort=players limit=2",
      "FILTER field=players op=gte value=2 sort=resources limit=2",
      "FILTER field=players op=gte value=2 sort=missions limit=2",
      "FILTER field=players op=gte value=2 sort=targets limit=2",
      "FILTER field=players op=gte value=2 sort=score limit=2",
      "FILTER field=score op=gte value=0 limit=0",
      "FILTER field=score op=gte value=0 limit=51", "EXIT"])

emit("08_func_leaderboard_ties", "functional", "Score, mission-count and id tie-breaks are exact.",
     [cr("aaa", "ISLAND", 4, 3, 200), cr("bbb", "ISLAND", 4, 3, 200),
      cr("ccc", "ISLAND", 4, 3, 200),
      mi("aaa", "one", 20), mi("bbb", "x", 10), mi("bbb", "y", 10),
      "LEADERBOARD k=3", cr("ddd", "RACE", 4, 3, 200),
      "LEADERBOARD k=10", "FILTER field=score op=eq value=290 sort=id limit=10", "EXIT"])

emit("09_func_rollback_chain", "functional", "Chained rollback restores incremental snapshots.",
     [cr("r1", "ISLAND", 3, 2, 100), cr("r2", "DUNGEON", 4, 3, 200),
      cf("r1", "resources", 700), mi("r2", "boss", 45),
      "SCORE id=r1", "SCORE id=r2", "ROLLBACK n=1", "SCORE id=r2",
      "ROLLBACK n=2", "SCORE id=r1", "FILTER field=score op=gte value=0 limit=10",
      "ROLLBACK n=1", cr("r3", "TRADE", 2, 1, 0), "ROLLBACK n=1",
      "FILTER field=score op=gte value=0 limit=10", "EXIT"])

emit("10_func_cross_command", "functional", "Missions, configs and rollback feed one another.",
     [cr("chain", "SIEGE", 4, 4, 180), "SCORE id=chain",
      mi("chain", "breach", 55), "SCORE id=chain",
      cf("chain", "resources", 20), "SCORE id=chain",
      "FILTER field=score op=lte value=200 sort=score limit=5",
      "ROLLBACK n=2", "SCORE id=chain",
      cf("chain", "difficulty", 5), "SCORE id=chain",
      "LEADERBOARD k=2", "EXIT"])

emit("11_edge_empty", "boundary", "Empty registry queries, zero history and blank lines.",
     ["", "   ", "FILTER field=score op=gte value=0", "LEADERBOARD k=3",
      "LEADERBOARD k=1 board=RACE", "ROLLBACK n=1", "ROLLBACK n=200",
      "SCORE id=missing", "", "EXIT", ""])

emit("12_edge_thresholds", "boundary", "Exact tier, alert and comparison boundaries.",
     [cr("t480", "ISLAND", 4, 5, 200), mi("t480", "a", 99), mi("t480", "b", 66),
      cr("t380", "SIEGE", 4, 3, 200), mi("t380", "a", 99), mi("t380", "b", 16),
      cr("t280", "TRADE", 3, 2, 150), mi("t280", "a", 25), mi("t280", "b", 25),
      cr("t180", "RACE", 2, 1, 50), mi("t180", "a", 10),
      cr("t179", "RACE", 2, 1, 50), mi("t179", "a", 9),
      "SCORE id=t480", "SCORE id=t380", "SCORE id=t280", "SCORE id=t180", "SCORE id=t179",
      "FILTER field=score op=gte value=480 limit=10",
      "FILTER field=score op=gte value=479 limit=10",
      "FILTER field=score op=lt value=180 limit=10",
      cr("crowd", "DUNGEON", 6, 5, 299), mi("crowd", "a", 5), mi("crowd", "b", 5),
      mi("crowd", "c", 5), "SCORE id=crowd",
      cf("crowd", "resources", 300), "SCORE id=crowd",
      "LEADERBOARD k=10", "EXIT"])

emit("13_edge_zero_neg_extremes", "boundary", "Zero resources, negative inputs and max bounds.",
     [cr("zero", "ISLAND", 2, 1, 0), "SCORE id=zero",
      cf("zero", "resources", 9999), cf("zero", "resources", -1),
      cf("zero", "players", 1), cf("zero", "players", 7),
      cf("zero", "difficulty", 0), cf("zero", "difficulty", 6),
      mi("zero", "big", 99), mi("zero", "small", 1), "SCORE id=zero",
      "FILTER field=score op=gt value=-500 sort=score limit=50",
      "LEADERBOARD k=0", "LEADERBOARD k=11", "ROLLBACK n=0", "ROLLBACK n=201",
      "ROLLBACK n=-1", "SCORE id=zero", "EXIT"])

emit("14_edge_single_and_ties", "boundary", "One entity, generous limits and id-ordered ties.",
     [cr("only", "TRADE", 4, 3, 250), mi("only", "solo", 35),
      "SCORE id=only", "LEADERBOARD k=10", "LEADERBOARD k=1",
      "FILTER field=score op=eq value=290 sort=id limit=50",
      cr("zed", "ISLAND", 4, 3, 250), cr("abe", "ISLAND", 4, 3, 250),
      mi("zed", "solo", 35), mi("abe", "solo", 35),
      "LEADERBOARD k=10", "FILTER field=score op=eq value=290 sort=id limit=10", "EXIT"])

emit("15_cf_early_exits", "control_flow", "EXIT short-circuits the loop; trailing commands die.",
     [cr("before", "ISLAND", 4, 3, 200), "SCORE id=before", "LEADERBOARD k=1", "EXIT",
      cr("after", "RACE", 2, 1, 0), "SCORE id=after", "ROLLBACK n=1",
      "FILTER field=score op=gte value=0", "LEADERBOARD k=10"])

emit("16_cf_loop_continue_break", "control_flow", "Blank-line skips, invalid-line continues, QUIT break.",
     ["", "CREATE id=loop board=ISLAND players=4 difficulty=2 resources=100",
      "", "BOGUS", "", "SCORE id=loop", "CREATE id=loop board=RACE players=2 difficulty=1 resources=0",
      "SCORE id=loop", "", "FILTER field=score op=gte value=0", "QUIT",
      "CREATE id=late board=RACE players=2 difficulty=1 resources=0"])

emit("17_err_syntax_args", "error_handling", "Syntax, duplicate-key, missing and mistyped argument errors.",
     ["create id=bad board=ISLAND players=2 difficulty=1 resources=0",
      "CREATE id=BadName board=ISLAND players=2 difficulty=1 resources=0",
      "CREATE id=x id=y board=ISLAND players=2 difficulty=1 resources=0",
      "CREATE id=x board=ISLAND players=four difficulty=1 resources=0",
      "CREATE id=x board=ISLAND",
      "CREATE id=x board=ISLAND players=4 difficulty=3 resources=1 extra=2",
      "MISSION id=x name=ok target=1 junk=2",
      "SCORE", "FILTER field=score op=gte", "FILTER field=bogus op=gte value=1",
      "FILTER field=score op=near value=1", "LEADERBOARD k=abc", "ROLLBACK n=1.5",
      "CREATE id=ok board=ISLAND players=4 difficulty=2 resources=100", "SCORE id=ok", "EXIT"])

emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery paths.",
     [cr("keep", "ISLAND", 4, 3, 200), "SCORE id=ghost",
      "CONFIG id=ghost key=players value=3", cr("keep", "RACE", 2, 1, 0),
      "MISSION id=ghost name=x target=10", mi("keep", "a", 1), mi("keep", "a", 2),
      mi("keep", "b", 2), mi("keep", "c", 3), mi("keep", "d", 4), mi("keep", "e", 5),
      mi("keep", "f", 6), mi("keep", "g", 7), mi("keep", "h", 8), mi("keep", "i", 9),
      "SCORE id=keep", "ROLLBACK n=2", "SCORE id=keep",
      "CONFIG id=keep key=board value=RACE", "SCORE id=keep", "EXIT"])

rng = random.Random(7777)
lines = []
for i in range(1, 161):
    lines.append(cr("s%03d" % i, rng.choice(BOARDS), rng.randint(2, 6),
                    rng.randint(1, 5), rng.randint(0, 9999)))
for _ in range(100):
    cid = "s%03d" % rng.randint(1, 160)
    key = rng.choice(["players", "difficulty", "resources", "board"])
    if key == "board":
        lines.append(cf(cid, key, rng.choice(BOARDS)))
    elif key == "players":
        lines.append(cf(cid, key, rng.randint(2, 6)))
    elif key == "difficulty":
        lines.append(cf(cid, key, rng.randint(1, 5)))
    else:
        lines.append(cf(cid, key, rng.randint(0, 9999)))
for _ in range(100):
    lines.append(mi("s%03d" % rng.randint(1, 160), rng.choice(["m1", "m2", "m3", "m4", "m5"]),
                    rng.randint(1, 99), rng.choice(KINDS)))
for _ in range(80):
    lines.append("SCORE id=s%03d" % rng.randint(1, 160))
for _ in range(60):
    lines.append("FILTER field=%s op=%s value=%d sort=%s limit=%d" % (
        rng.choice(["players", "difficulty", "resources", "missions", "targets", "score"]),
        rng.choice(["lt", "lte", "gt", "gte", "eq"]), rng.randint(-50, 700),
        rng.choice(["id", "score", "players", "resources"]), rng.randint(1, 20)))
for _ in range(40):
    lines.append("LEADERBOARD k=%d%s" % (rng.randint(1, 10),
                 rng.choice(["", " board=ISLAND", " board=RACE", " board=TRADE"])))
for _ in range(40):
    lines.append("ROLLBACK n=%d" % rng.randint(1, 3))
for _ in range(20):
    lines.append(["CREATE id=Z board=RACE players=0 difficulty=9 resources=-5",
                  "FILTER field=score op=gte value=oops", "LEADERBOARD",
                  "MISSION id=s001 name=ok target=0", "CONFIG id=none key=players value=4",
                  "ROLLBACK n=0"][rng.randint(0, 5)])
lines.append("LEADERBOARD k=10")
lines.append("EXIT")
emit("19_stress_scale", "stress", "600 deterministic mixed commands over a 160-challenge pool.", lines)

lines = []
for cycle in range(65):
    cid = "k%02d" % cycle
    lines.append(cr(cid, BOARDS[cycle % len(BOARDS)], rng.randint(2, 6),
                    rng.randint(1, 5), rng.randint(0, 9999)))
    lines.append(cf(cid, "players", rng.randint(2, 6)))
    lines.append(mi(cid, "goal%d" % (cycle % 3), rng.randint(1, 99),
                    rng.choice(KINDS)))
    lines.append("SCORE id=" + cid)
    lines.append("FILTER field=score op=gte value=%d limit=5" % rng.randint(150, 500))
    lines.append("ROLLBACK n=1")
    lines.append("LEADERBOARD k=5")
    lines.append(cf(cid, "difficulty", rng.randint(1, 5)))
for _ in range(30):
    lines.append(["ROLLBACK n=2", "CONFIG id=k00 key=board value=NOPE",
                  "MISSION id=k01 name=zz target=100", "SCORE id=none",
                  "FILTER field=players op=gte",
                  "CREATE id=k00 board=RACE players=6 difficulty=5 resources=0"][rng.randint(0, 5)])
lines.append("FILTER field=score op=gte value=0 sort=score limit=20")
lines.append("LEADERBOARD k=10")
lines.append("EXIT")
emit("20_stress_adversarial_churn", "stress", "550 interleaved churn cycles with rollback and rescoring.", lines)

emit("21_cf_short_circuit", "control_flow", "Guard clauses and short-circuit style predicate branches.",
     [cr("guarded", "ISLAND", 4, 4, 120), mi("guarded", "a", 30),
      "FILTER field=score op=gte value=999 limit=1",
      "FILTER field=score op=gte value=999 board=RACE limit=1",
      "FILTER field=resources op=eq value=120 board=ISLAND sort=id limit=5",
      "FILTER field=difficulty op=lte value=0 limit=5",
      "LEADERBOARD k=10 board=SIEGE",
      "SCORE id=guarded", cf("guarded", "difficulty", 1), cf("guarded", "resources", 0),
      "SCORE id=guarded", "FILTER field=score op=lt value=0 limit=5", "EXIT"])

emit("22_err_recovery_chain", "error_handling", "Repeated error storms with validated recovery.",
     [cr("base", "TRADE", 5, 4, 600), mi("base", "trade", 60),
      "SCORE id=base", "ROLLBACK n=5", "ROLLBACK n=1", "ROLLBACK n=1",
      "CONFIG id=base key=players value=1", "CONFIG id=base key=players value=6",
      "SCORE id=base", "LEADERBOARD k=1", "FILTER field=missions op=gte value=0 limit=3",
      "MISSION id=base name=trade target=10", "SCORE id=base",
      "ROLLBACK n=1", "SCORE id=base", "EXIT"])

assert 20 <= len(MANIFEST) <= 24, len(MANIFEST)
manifest = {
    "schema_version": "2.0",
    "task_id": "p440_board_game_challenge_creator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(MANIFEST), "cases")
