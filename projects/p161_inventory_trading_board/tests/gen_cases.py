"""Generate deterministic semantic-preservation cases for the trading board."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"


def text(lines):
    return "\n".join(lines) + "\n"


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 1000000"]
    active = []
    for i in range(15):
        item = "s%03d" % i
        owner = "p%d" % (i % 8)
        lines.append("ADD %s %s Item%03d %d %d Cat%d" % (
            item, owner, i, 5 + i, 2 + (i % 5), i % 4))
        active.append(item)
    for step in range(585):
        roll = rng.randint(0, 99)
        if roll < 28:
            item = "s%03d" % (100 + step)
            owner = "p%d" % rng.randint(0, 9)
            price = rng.randint(1, 300)
            qty = rng.randint(1, 12)
            lines.append("ADD %s %s Stack%03d %d %d Type%d" % (
                item, owner, step, price, qty, step % 5))
            active.append(item)
        elif roll < 45 and active:
            item = active[rng.randint(0, len(active) - 1)]
            lines.append("UPDATE %s %d %d" % (
                item, rng.randint(0, 350), rng.randint(0, 15)))
        elif roll < 67 and active:
            item = active[rng.randint(0, len(active) - 1)]
            buyer = "p%d" % rng.randint(0, 11)
            lines.append("BUY %s %s %d" % (
                item, buyer, rng.randint(1, 8)))
        elif roll < 76 and active:
            item = active[rng.randint(0, len(active) - 1)]
            lines.append("DEL " + item)
            active.remove(item)
        elif roll < 84:
            lines.append("SEARCH %s %d" % (
                rng.choice(["stack", "item", "type", "zzz"]),
                rng.randint(0, 400)))
        elif roll < 91:
            lines.append("UNDO %d" % rng.randint(0, 4))
        elif roll < 95:
            lines.append("RATE p%d %d" % (rng.randint(0, 9), rng.randint(1, 5)))
        elif roll < 98:
            lines.append("RANK %d" % rng.randint(0, 6))
        else:
            lines.append("STATS")
    lines.append("STATS")
    return text(lines)


def stress_churn():
    rng = random.Random(2027)
    lines = ["INIT 700"]
    active = []
    for i in range(8):
        item = "c%03d" % i
        lines.append("ADD %s seller%d Churn%d %d %d Mix%d" % (
            item, i % 3, i, 10 + i * 3, 3, i % 2))
        active.append(item)
    for step in range(320):
        roll = rng.randint(0, 99)
        if roll < 25:
            item = "c%03d" % (100 + step)
            lines.append("ADD %s seller%d Fresh%d %d %d Mix%d" % (
                item, rng.randint(0, 4), step, rng.randint(0, 150),
                rng.randint(1, 9), step % 3))
            active.append(item)
        elif roll < 40 and active:
            item = active[rng.randint(0, len(active) - 1)]
            lines.append("UPDATE %s %d %d" % (
                item, rng.randint(0, 160), rng.randint(0, 9)))
        elif roll < 55 and active:
            item = active[rng.randint(0, len(active) - 1)]
            lines.append("BUY %s buyer%d %d" % (
                item, rng.randint(0, 7), rng.randint(1, 5)))
        elif roll < 63 and active:
            item = active[rng.randint(0, len(active) - 1)]
            lines.append("DEL " + item)
            active.remove(item)
        elif roll < 73:
            lines.append("UNDO %d" % rng.randint(0, 3))
        elif roll < 81:
            lines.append("SEARCH %s %d" % (
                rng.choice(["fresh", "churn", "mix"]), rng.randint(0, 250)))
        elif roll < 89:
            lines.append("RATE seller%d %d" % (
                rng.randint(0, 4), rng.randint(1, 5)))
        elif roll < 96:
            lines.append("RANK %d" % rng.randint(0, 5))
        else:
            lines.append("STATS")
    lines.append("UNDO 2")
    lines.append("STATS")
    return text(lines)


def control_loop():
    lines = ["INIT 1000"]
    for i in range(40):
        lines.append("ADD q%02d owner%d Loop%02d %d %d Tag%d" % (
            i, i % 4, i, 10 + i, 1 + (i % 3), i % 2))
    for i in range(40):
        lines.append("SEARCH tag%d 100" % (i % 2))
    for i in range(20):
        lines.append("UPDATE q%02d %d %d" % (i, 20 + i, i % 4))
    lines.append("UNDO 10")
    lines.append("STATS")
    lines.append("RANK 3")
    return text(lines)


BASE_CASES = [
    ("01_smoke_basic", "smoke", text([
        "INIT 500",
        "ADD sword alice IronSword 100 2 Weapon",
        "SEARCH sword 200",
        "STATS",
    ]), "Basic initialization, listing, search, and stats."),
    ("02_smoke_workflow", "smoke", text([
        "INIT 800",
        "ADD potion bob RedPotion 40 5 Consumable",
        "ADD shield carol OakShield 150 1 Armor",
        "BUY potion dave 2",
        "RATE bob 5",
        "RATE bob 4",
        "RANK 5",
        "STATS",
        "UNDO 1",
        "STATS",
    ]), "End-to-end listing, purchase, rating, ranking, and undo."),
    ("03_func_add_update_search", "functional", text([
        "INIT 1000",
        "ADD a1 alice Sword 120 2 Weapon",
        "ADD a2 bob Potion 30 10 Consumable",
        "ADD a3 carol Boots 60 4 Armor",
        "UPDATE a2 25 8",
        "SEARCH pot 100",
        "SEARCH armor 100",
        "SEARCH o 100",
        "STATS",
    ]), "Create, update, and filtered search across categories."),
    ("04_func_buy_and_rank", "functional", text([
        "INIT 500",
        "ADD a alice Sword 100 3 Weapon",
        "ADD b bob Shield 50 2 Armor",
        "BUY a carol 2",
        "BUY b dave 1",
        "BUY a erin 1",
        "RATE alice 5",
        "RATE bob 3",
        "RANK 5",
        "STATS",
    ]), "Gold transfers and revenue-based seller ranking."),
    ("05_func_undo_lifecycle", "functional", text([
        "INIT 1000",
        "ADD x1 alice Gem 200 2 Treasure",
        "UPDATE x1 150 3",
        "BUY x1 bob 1",
        "DEL x1",
        "UNDO 2",
        "STATS",
        "UNDO 2",
        "STATS",
    ]), "Multi-step rollback restores listings and trade counters."),
    ("06_func_rate_and_stats", "functional", text([
        "INIT 300",
        "ADD i1 alice Item 10 5 Misc",
        "RATE alice 2",
        "RATE alice 5",
        "RATE alice 3",
        "RATE ghost 4",
        "ADD i2 bob Thing 90 2 Misc",
        "RATE bob 5",
        "BUY i1 carol 2",
        "STATS",
        "RANK 3",
    ]), "Integer rating averages, missing-player error, and stats."),
    ("07_func_ratings_tiebreak", "functional", text([
        "INIT 500",
        "ADD a alice A 100 1 One",
        "ADD b bob B 50 2 Two",
        "ADD c carol C 100 1 Three",
        "BUY a x 1",
        "BUY b y 2",
        "BUY c z 1",
        "RATE alice 5",
        "RATE bob 4",
        "RATE carol 4",
        "RANK 5",
    ]), "Revenue ties resolved by rating, trades, and player id."),
    ("08_func_delete_undo", "functional", text([
        "INIT 1000",
        "ADD a alice A 40 3 One",
        "ADD b bob B 70 2 Two",
        "DEL a",
        "SEARCH a 100",
        "UNDO 1",
        "SEARCH a 100",
        "DEL b",
        "UNDO 1",
        "UPDATE a 55 0",
        "STATS",
        "UNDO 1",
        "STATS",
    ]), "Deletion, restoration, and zero-quantity delisting."),
    ("09_func_search_case", "functional", text([
        "INIT 1000",
        "ADD sw alice Excalibur 300 1 SWORD",
        "ADD po bob HealingPotion 20 5 POTION",
        "ADD sh carol TowerShield 80 2 ARMOR",
        "SEARCH sword 300",
        "SEARCH POTION 100",
        "SEARCH p 20",
        "SEARCH z 1000",
    ]), "ASCII case-insensitive matching in names and categories."),
    ("10_func_bulk_state", "functional", text([
        "INIT 2000",
        "ADD k0 p0 Crate0 10 10 Box",
        "ADD k1 p1 Crate1 20 9 Box",
        "ADD k2 p2 Crate2 30 8 Box",
        "ADD k3 p3 Crate3 40 7 Box",
        "ADD k4 p0 Crate4 50 6 Box",
        "ADD k5 p1 Crate5 60 5 Box",
        "ADD k6 p2 Crate6 70 4 Box",
        "ADD k7 p3 Crate7 80 3 Box",
        "BUY k0 b0 3",
        "BUY k1 b1 4",
        "BUY k2 b0 2",
        "BUY k3 b1 1",
        "BUY k4 b2 5",
        "SEARCH box 100",
        "RANK 8",
        "STATS",
    ]), "Multiple sellers, buyers, and partial purchases."),
    ("11_edge_empty", "boundary", "\n   \n\t\n\n", "Whitespace-only stdin produces no output."),
    ("12_edge_thresholds", "boundary", text([
        "INIT 5",
        "ADD z alice Zero 0 2 Free",
        "SEARCH free 0",
        "SEARCH free -1",
        "BUY z bob 2",
        "RATE alice 5",
        "UPDATE z 0 0",
        "STATS",
        "UNDO 2",
        "STATS",
        "UNDO 3",
    ]), "Exact zero-price, quantity, and undo-depth boundaries."),
    ("13_edge_zero_neg_extremes", "boundary", text([
        "INIT -1",
        "INIT 0",
        "ADD x alice X -5 1 Bad",
        "ADD x alice X 5 -1 Bad",
        "ADD x alice X 5 0 Bad",
        "ADD x alice X 0 1000000001 Bad",
        "ADD x alice X 0 1 Good",
        "UPDATE x -1 1",
        "UPDATE x 0 0",
        "SEARCH x 0",
        "STATS",
        "UNDO 1",
        "STATS",
    ]), "Negative values, zero quantities, and upper-domain rejection."),
    ("14_edge_single_and_ties", "boundary", text([
        "INIT 100",
        "ADD z alice Zed 50 2 Tie",
        "ADD a bob Aye 50 2 Tie",
        "ADD m carol Em 50 1 Tie",
        "SEARCH tie 50",
        "RANK 2",
        "STATS",
    ]), "Price ties, single-unit stack, and empty leaderboard behavior."),
    ("15_cf_early_exits", "control_flow", text([
        "INIT 100",
        "",
        "ADD a alice A 10 1",
        "STATS extra",
        "SEARCH a 10",
        "QUIT",
        "ADD b bob B 20 1",
        "SEARCH b 20",
    ]), "Blank lines, invalid arity, and QUIT early exit."),
    ("16_cf_loop_continue_break", "control_flow", control_loop(),
     "Many filtered scans, updates, and batch rollback."),
    ("17_err_syntax_args", "error_handling", text([
        "INIT",
        "ADD a alice",
        "ADD a alice A x 1 c",
        "ADD a alice A 10 x c",
        "ADD a alice A 10 1",
        "BOGUS",
        "STATS 1",
        "RANK",
        "UNDO x",
        "SEARCH q",
        "RATE alice 6",
    ]), "Malformed arity, integer, and command syntax."),
    ("18_err_domain_recovery", "error_handling", text([
        "INIT 5",
        "ADD dup alice Ten 10 1 X",
        "ADD dup bob Other 20 1 X",
        "UPDATE missing 1 1",
        "DEL missing",
        "BUY dup alice 1",
        "BUY dup bob 2",
        "BUY dup bob 1",
        "RATE ghost 5",
        "UNDO 2",
        "SEARCH dup 10",
        "RATE alice 5",
        "RANK 0",
        "STATS",
    ]), "Domain errors followed by valid recovery commands."),
]


def build_manifest(entries):
    cases = []
    for case_id, tag, body, description in entries:
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    return {
        "schema_version": "2.0",
        "task_id": "p161_inventory_trading_board",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    entries = list(BASE_CASES)
    entries.append(("19_stress_scale", "stress", stress_scale(),
                    "601 deterministic mixed marketplace operations."))
    entries.append(("20_stress_adversarial_churn", "stress", stress_churn(),
                    "Interleaved add, update, buy, delete, undo, and queries."))
    for case_id, tag, body, description in entries:
        path = CASES / (case_id + ".in")
        path.write_text(body, encoding="utf-8")
    manifest = build_manifest(entries)
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(entries), "cases")


if __name__ == "__main__":
    main()
