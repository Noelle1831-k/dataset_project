"""Deterministic case generator for the Arena Mayhem protocol suite."""

import json
import random
from pathlib import Path

SEED = 7777
RNG = random.Random(SEED)
BASE = Path(__file__).resolve().parent
CASE_DIR = BASE / "cases"
CASES = []


def case(cid, tag, lines, description):
    """Register one case and keep generated inputs in a predictable directory."""
    CASES.append({
        "id": cid,
        "tag": tag,
        "lines": lines,
        "description": description,
    })


def register(pid, name, team, weapon):
    return "REGISTER id={} name={} team={} weapon={}".format(pid, name, team, weapon)


def random_filter(ids):
    """Build a varied read-only query from the deterministic stress roster."""
    mode = RNG.randrange(5)
    if mode == 0:
        return "FILTER team={} limit={}".format(RNG.choice(("red", "blue")), RNG.randint(1, 12))
    if mode == 1:
        return "FILTER weapon={} sort=score limit={}".format(
            RNG.choice(("rifle", "shotgun", "sniper")), RNG.randint(1, 16)
        )
    if mode == 2:
        return "FILTER min_score={} max_score={} sort=id".format(
            RNG.randint(0, 500), RNG.randint(1200, 9000)
        )
    if mode == 3:
        return "FILTER status={} sort=name limit={}".format(
            RNG.choice(("alive", "down")), RNG.randint(1, 20)
        )
    return "FILTER id={}".format(RNG.choice(ids))


def stress_scale():
    """Create a 600-command deterministic combat workload plus setup."""
    ids = list(range(1, 25))
    lines = []
    for pid in ids:
        team = "red" if pid % 2 else "blue"
        weapon = ("rifle", "shotgun", "sniper")[pid % 3]
        lines.append(register(pid, "S{:02d}".format(pid), team, weapon))
    for step in range(600):
        roll = RNG.randrange(100)
        if roll < 38:
            lines.append("ACT id={} action=fire target={}".format(RNG.choice(ids), RNG.choice(ids)))
        elif roll < 52:
            lines.append("ACT id={} action=heal amount={}".format(RNG.choice(ids), RNG.randint(1, 30)))
        elif roll < 63:
            lines.append("ACT id={} action=guard amount={}".format(RNG.choice(ids), RNG.randint(1, 10)))
        elif roll < 74:
            lines.append("UPGRADE id={} stat={} amount={}".format(
                RNG.choice(ids), RNG.choice(("atk", "armor")), RNG.randint(1, 5)
            ))
        elif roll < 87:
            lines.append(random_filter(ids))
        elif roll < 92:
            lines.append("LEADERBOARD k={} team={}".format(
                RNG.randint(1, 8), RNG.choice(("red", "blue"))
            ))
        elif roll < 96:
            lines.append("REPORT")
        else:
            lines.append("ROLLBACK steps={}".format(RNG.randint(1, 2)))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Create repeated takedown, upgrade, rollback and query cycles."""
    lines = []
    names = ("Riot", "Hex", "Juno", "Kilo")
    for pid in range(1, 9):
        lines.append(register(pid, "{}{}".format(names[pid % 4], pid), "red" if pid < 5 else "blue",
                              ("rifle", "shotgun", "sniper")[pid % 3]))
    for step in range(380):
        pid = (step % 8) + 1
        target = ((step * 3) % 8) + 1
        kind = step % 12
        if kind in (0, 1, 2, 3):
            lines.append("ACT id={} action=fire target={}".format(pid, target))
        elif kind == 4:
            lines.append("ACT id={} action=guard amount={}".format(pid, (step % 4) + 1))
        elif kind == 5:
            lines.append("ACT id={} action=heal amount={}".format(pid, (step % 20) + 1))
        elif kind == 6:
            lines.append("UPGRADE id={} stat={} amount={}".format(
                pid, "atk" if step % 2 else "armor", (step % 3) + 1
            ))
        elif kind == 7:
            lines.append("FILTER team={} status=alive min_score={}".format(
                "red" if step % 2 else "blue", step * 7
            ))
        elif kind == 8:
            lines.append("LEADERBOARD k={}".format((step % 5) + 1))
        elif kind == 9:
            lines.append("REPORT")
        elif kind == 10:
            lines.append("ROLLBACK steps={}".format((step % 3) + 1))
        else:
            lines.append("ACT id={} action=fire target={}".format(pid, pid))
    lines.append("EXIT")
    return lines


def build_cases():
    """Populate the twenty-case matrix across all six required tags."""
    case("01_smoke_basic", "smoke", [
        register(1, "Ash", "red", "rifle"),
        register(2, "Blaze", "blue", "shotgun"),
        register(3, "Cinder", "red", "sniper"),
        "FILTER", "LEADERBOARD k=2", "REPORT", "EXIT",
    ], "Roster creation and every read-only view.")

    case("02_smoke_workflow", "smoke", [
        register(10, "Nova", "blue", "rifle"),
        register(11, "Ember", "red", "shotgun"),
        "ACT id=10 action=fire target=11",
        "ACT id=11 action=fire target=10",
        "ACT id=10 action=heal amount=10",
        "ACT id=11 action=guard amount=5",
        "UPGRADE id=10 stat=atk amount=2",
        "FILTER team=red", "REPORT", "ROLLBACK steps=2", "FILTER", "REPORT", "EXIT",
    ], "End-to-end mutation, query and two-frame rollback workflow.")

    case("03_func_combat", "functional", [
        register(20, "Rook", "red", "sniper"),
        register(21, "Tank", "blue", "shotgun"),
        register(22, "Wisp", "blue", "rifle"),
        "ACT id=20 action=fire target=21",
        "ACT id=20 action=fire target=21",
        "ACT id=21 action=fire target=20",
        "ACT id=20 action=heal amount=20",
        "ACT id=20 action=guard amount=4",
        "ACT id=22 action=fire target=21",
        "ACT id=20 action=fire target=21",
        "FILTER status=down", "LEADERBOARD", "REPORT", "EXIT",
    ], "Fire damage, healing, guard armor and an elimination trigger.")

    case("04_func_upgrade", "functional", [
        register(30, "Vex", "red", "rifle"),
        register(31, "Onyx", "blue", "sniper"),
        "ACT id=30 action=fire target=31",
        "UPGRADE id=30 stat=atk amount=4",
        "UPGRADE id=30 stat=armor amount=5",
        "ACT id=31 action=fire target=30",
        "UPGRADE id=30 stat=armor amount=2",
        "UPGRADE id=30 stat=atk amount=10",
        "UPGRADE id=30 stat=atk amount=0",
        "FILTER id=30", "REPORT", "EXIT",
    ], "Credit spending, insufficient funds and invalid upgrade amounts.")

    case("05_func_filter", "functional", [
        register(1, "Ash", "red", "rifle"),
        register(2, "Blaze", "blue", "shotgun"),
        register(3, "Cinder", "red", "sniper"),
        register(4, "Dusk", "blue", "rifle"),
        register(5, "Echo", "red", "shotgun"),
        register(6, "Flint", "blue", "sniper"),
        register(7, "Glint", "red", "rifle"),
        "ACT id=1 action=fire target=4",
        "ACT id=3 action=fire target=6",
        "FILTER team=blue", "FILTER weapon=sniper",
        "FILTER status=alive min_score=100 max_score=300 sort=name",
        "FILTER team=red min_score=999", "FILTER sort=id limit=3",
        "FILTER weapon=rifle status=alive sort=score", "LEADERBOARD k=3", "EXIT",
    ], "Exact filters, inclusive score ranges, sort modes and limits.")

    case("06_func_sorting", "functional", [
        register(1, "Zulu", "red", "rifle"),
        register(2, "Alpha", "blue", "rifle"),
        register(3, "Beta", "red", "rifle"),
        register(4, "Gamma", "blue", "rifle"),
        "LEADERBOARD k=10", "FILTER sort=name", "FILTER sort=id",
        "ACT id=1 action=fire target=2",
        "ACT id=3 action=fire target=4",
        "LEADERBOARD k=10", "FILTER sort=score", "REPORT", "EXIT",
    ], "Multi-key tie breaking and deterministic score ordering.")

    case("07_func_leaderboard", "functional", [
        register(1, "Ace", "red", "sniper"),
        register(2, "Bolt", "blue", "rifle"),
        register(3, "Crank", "red", "shotgun"),
        register(4, "Drift", "blue", "sniper"),
        register(5, "Edge", "red", "rifle"),
        register(6, "Fuse", "blue", "shotgun"),
        "ACT id=1 action=fire target=2",
        "ACT id=3 action=fire target=4",
        "ACT id=5 action=fire target=6",
        "ACT id=2 action=fire target=1",
        "LEADERBOARD k=1", "LEADERBOARD k=3 team=red",
        "LEADERBOARD k=4 team=blue", "LEADERBOARD k=20", "EXIT",
    ], "Global and team-scoped top-K leaderboards.")

    case("08_func_rollback", "functional", [
        register(1, "Nyx", "red", "rifle"),
        register(2, "Orb", "blue", "shotgun"),
        "UPGRADE id=1 stat=atk amount=1",
        "ACT id=1 action=fire target=2",
        "ACT id=2 action=guard amount=3",
        "FILTER", "ROLLBACK steps=2", "FILTER", "ROLLBACK steps=1",
        "LEADERBOARD", "ROLLBACK steps=1", "FILTER", "ROLLBACK steps=1",
        "FILTER", "ROLLBACK steps=1", "REPORT", "EXIT",
    ], "Deep rollback chain including empty-history recovery.")

    case("09_func_metrics", "functional", [
        register(1, "Iris", "red", "sniper"),
        register(2, "Jolt", "blue", "rifle"),
        register(3, "Kestrel", "red", "shotgun"),
        register(4, "Lumen", "blue", "rifle"),
        register(5, "Mako", "red", "sniper"),
        register(6, "Nadir", "blue", "shotgun"),
        "ACT id=1 action=fire target=2",
        "ACT id=1 action=fire target=2",
        "ACT id=3 action=fire target=4",
        "ACT id=5 action=fire target=6",
        "ACT id=2 action=heal amount=7",
        "REPORT", "LEADERBOARD k=6",
        "ROLLBACK steps=1", "REPORT", "EXIT",
    ], "Distribution metrics, percentiles, outliers and rollback effect.")

    case("10_func_cross_state", "functional", [
        register(40, "Pike", "red", "sniper"),
        register(41, "Quill", "blue", "shotgun"),
        register(42, "Rune", "red", "rifle"),
        "ACT id=40 action=fire target=41",
        "ACT id=40 action=fire target=41",
        "ACT id=40 action=fire target=41",
        "ACT id=40 action=fire target=41",
        "FILTER status=down", "ACT id=41 action=heal amount=10",
        "ACT id=42 action=fire target=41", "UPGRADE id=41 stat=atk amount=1",
        "FILTER status=alive", "ROLLBACK steps=1", "FILTER status=alive",
        "LEADERBOARD k=2", "REPORT", "EXIT",
    ], "Cross-command state guards after a combatant is downed.")

    case("11_edge_empty", "boundary", [
        "", "   ", "FILTER", "FILTER min_score=1", "LEADERBOARD", "REPORT",
        "ROLLBACK steps=1", "FILTER sort=name", "EXIT",
    ], "Empty arena views and empty-journal rollback.")

    case("12_edge_thresholds", "boundary", [
        register(1, "Striker", "red", "rifle"),
        register(2, "Bulwark", "blue", "shotgun"),
        "ACT id=2 action=guard amount=10",
        "ACT id=2 action=guard amount=10",
        "ACT id=2 action=guard amount=10",
        "ACT id=2 action=guard amount=6",
        "ACT id=2 action=guard amount=1",
        "ACT id=1 action=fire target=2",
        "ACT id=2 action=heal amount=30",
        "ACT id=2 action=heal amount=1",
        "FILTER min_score=0 max_score=0", "FILTER min_score=1",
        "LEADERBOARD k=20", "REPORT", "EXIT",
    ], "Minimum-damage, armor-cap, heal-cap and inclusive score boundaries.")

    case("13_edge_extremes", "boundary", [
        "REGISTER id=0 name=Zero team=red weapon=rifle",
        "REGISTER id=-1 name=Neg team=red weapon=rifle",
        "REGISTER id=1000 name=Big team=red weapon=rifle",
        "REGISTER id=999999 name=Huge team=red weapon=rifle",
        "REGISTER id=1 name=Ghost team=red weapon=railgun",
        register(1, "Ghost", "red", "rifle"),
        "ACT id=0 action=fire target=1",
        "ACT id=1 action=fire target=-1",
        "FILTER min_score=-1", "FILTER min_score=5 max_score=1",
        "LEADERBOARD k=0", "ROLLBACK steps=0", "REGISTER id=1 name=Ghost2 team=red weapon=rifle",
        "REGISTER id=2 name=Ghost team=blue weapon=rifle", "FILTER", "REPORT", "EXIT",
    ], "Zero, negative, oversized and out-of-range scalar arguments.")

    case("14_edge_single_ties", "boundary", [
        register(1, "Solo", "red", "rifle"),
        "LEADERBOARD k=1", "LEADERBOARD k=20", "FILTER", "REPORT",
        register(2, "Twin", "blue", "rifle"),
        "ACT id=2 action=fire target=1",
        "LEADERBOARD k=2", "FILTER sort=score limit=1",
        "FILTER min_score=60 max_score=60", "REPORT", "EXIT",
    ], "Single-player and exact score-tie boundary behavior.")

    case("15_cf_early_exits", "control_flow", [
        register(1, "Astra", "red", "sniper"),
        "FILTER",
        "EXIT extra=1", "NOPE", "REGISTER id=2 name=Beta team=blue weapon=rifle",
        "EXIT", "FILTER", "REPORT", "QUIT",
    ], "Guarded EXIT arguments and terminal EXIT short circuit.")

    case("16_cf_loops", "control_flow", [
        "", "FILTER", "", register(1, "Axiom", "red", "rifle"), "",
        "FILTER min_score=0", "FILTER max_score=0", "",
        "ACT id=1 action=heal amount=1", "FILTER limit=1",
        "UPGRADE id=1 stat=armor amount=1", "FILTER limit=2",
        "LEADERBOARD k=1", "REPORT", "QUIT",
    ], "Blank-line continues and repeated bounded query loops.")

    case("17_err_syntax_args", "error_handling", [
        register(1, "Ready", "red", "rifle"),
        "REGISTER id=2 id=3 name=Dup team=blue weapon=rifle",
        "REGISTER id", "REGISTER =1", "REGISTER id=2 name=Dup team=red weapon=rifle extra=1",
        "ACT id=1 action=fire", "UPGRADE id=1 stat=speed amount=1",
        "FILTER min_score=abc", "LEADERBOARD k=abc", "REPORT x=1",
        "ROLLBACK steps", "ACT id=1 action=dash amount=1",
        "FILTER", "REPORT", "EXIT",
    ], "Syntax, duplicate-key and argument validation with clean recovery.")

    case("18_err_domain_recovery", "error_handling", [
        register(1, "Pierce", "red", "sniper"),
        register(2, "Quarry", "blue", "shotgun"),
        "ACT id=1 action=fire target=2", "ACT id=1 action=fire target=2",
        "ACT id=1 action=fire target=2", "ACT id=1 action=fire target=2",
        "REGISTER id=2 name=Again team=red weapon=rifle",
        "ACT id=2 action=fire target=1", "ACT id=1 action=fire target=2",
        "ACT id=3 action=fire target=1", "UPGRADE id=2 stat=atk amount=1",
        "ROLLBACK steps=9", "ROLLBACK steps=2", "FILTER",
        "ROLLBACK steps=20", "ROLLBACK steps=1", "REPORT", "EXIT",
    ], "Down/not-found/replay errors followed by valid state recovery.")

    case("19_stress_scale", "stress", stress_scale(),
         "625-command deterministic combat, query and rollback workload.")

    case("20_stress_adversarial_churn", "stress", stress_churn(),
         "388-command interleaved takedown, upgrade, rollback and query churn.")


def emit():
    """Write all inputs and the complete schema-2.0 manifest."""
    build_cases()
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for item in CASES:
        name = item["id"]
        path = CASE_DIR / (name + ".in")
        text = "\n".join(item["lines"])
        path.write_text(text + "\n", encoding="utf-8")
        entries.append({
            "id": name,
            "tag": item["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p299_arena_mayhem",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases with seed {}".format(len(entries), SEED))


if __name__ == "__main__":
    emit()
