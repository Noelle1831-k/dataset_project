"""Deterministic semantic-preservation case generator (seed 2026)."""

import json
import random
import pathlib

HERE = pathlib.Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(2026)


def add_case(entries, name, tag, desc, body):
    CASES.mkdir(parents=True, exist_ok=True)
    text = body if body.endswith("\n") else body + "\n"
    (CASES / (name + ".in")).write_text(text, encoding="utf-8")
    entries.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/%s.in" % name,
        "out_file": "cases/%s.out" % name,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def scale_case():
    lines = ["INIT 40"]
    roster = [1, 2, 3, 4, 5, 6]
    for hero in roster[1:]:
        lines.append("SPAWN %d %d %d %d" % (
            hero, RNG.randint(3, 12), RNG.randint(1, 8), RNG.randint(20, 90)))
    for _ in range(620):
        roll = RNG.random()
        target = RNG.choice(roster)
        if roll < 0.40:
            lines.append("MOVE %d %d" % (target, RNG.choice([-4, -3, -2, -1, 1, 2, 3, 4, 5])))
        elif roll < 0.68:
            lines.append("FIGHT %d" % target)
        elif roll < 0.80:
            lines.append("USE %d %s" % (target, RNG.choice(["HEAL", "BLADE", "WARD"])))
        elif roll < 0.88:
            lines.append("RANK %d" % RNG.randint(1, 8))
        elif roll < 0.95:
            lines.append("STATS")
        else:
            lines.append("UNDO %d" % RNG.randint(1, 4))
    return "\n".join(lines)


def churn_case():
    lines = ["INIT 20"]
    roster = [1, 2, 3, 4, 5, 6, 7, 8]
    junk = ["MOVE 9 2", "FIGHT 0", "SPAWN 1 5 3 40", "USE 3 FIRE",
            "UNDO -2", "RANK 99", "WARP 3"]
    for step in range(700):
        slot = step % 8
        if slot == 0:
            hero = roster[step % 8]
            lines.append("SPAWN %d %d %d %d" % (
                hero, RNG.randint(1, 20), RNG.randint(0, 12), RNG.randint(1, 120)))
        elif slot == 1:
            lines.append("MOVE %d %d" % (RNG.choice(roster), RNG.randint(-6, 6)))
        elif slot == 2:
            lines.append("FIGHT %d" % RNG.choice(roster))
        elif slot == 3:
            lines.append("UNDO %d" % RNG.randint(1, 5))
        elif slot == 4:
            lines.append("RANK %d" % RNG.randint(1, 8))
        elif slot == 5:
            lines.append("USE %d %s" % (RNG.choice(roster), RNG.choice(["HEAL", "BLADE", "WARD"])))
        elif slot == 6:
            lines.append("STATS")
        else:
            lines.append(junk[(step // 8) % len(junk)])
    return "\n".join(lines)


def main():
    entries = []
    add_case(entries, "01_smoke_basic", "smoke",
             "INIT, one FIGHT and STATS on a three-chamber maze.",
             "INIT 3\nFIGHT 1\nSTATS\nQUIT")
    add_case(entries, "02_smoke_workflow", "smoke",
             "Small end-to-end crawl with spawn, move, fight, use, rank and undo.",
             "\n".join([
                 "INIT 5",
                 "SPAWN 2 6 2 50",
                 "MOVE 1 2",
                 "FIGHT 1",
                 "USE 1 BLADE",
                 "RANK 3",
                 "UNDO 2",
                 "STATS",
                 "QUIT",
                 "STATS",
             ]))
    add_case(entries, "03_func_init_spawn", "functional",
             "Pre-init guard, lowercase INIT, roster spawn and duplicate rejection.",
             "\n".join([
                 "STATS",
                 "init 4",
                 "SPAWN 2 9 3 70",
                 "SPAWN 3 4 8 120",
                 "SPAWN 2 1 1 1",
                 "SPAWN 4 50 0 200",
                 "RANK 4",
                 "STATS",
             ]))
    add_case(entries, "04_func_move_traps", "functional",
             "Trap damage while walking forward then backward through the maze.",
             "\n".join([
                 "INIT 8",
                 "MOVE 1 3",
                 "STATS",
                 "MOVE 1 2",
                 "MOVE 1 -2",
                 "MOVE 1 7",
                 "STATS",
                 "UNDO 2",
                 "STATS",
             ]))
    add_case(entries, "05_func_fight_loot", "functional",
             "Sequential chamber fights accumulating loot, score and items.",
             "\n".join([
                 "INIT 8",
                 "FIGHT 1",
                 "MOVE 1 1",
                 "FIGHT 1",
                 "MOVE 1 1",
                 "FIGHT 1",
                 "RANK 2",
                 "STATS",
             ]))
    add_case(entries, "06_func_use_items", "functional",
             "Collect all three power-ups and consume them in order.",
             "\n".join([
                 "INIT 8",
                 "FIGHT 1",
                 "USE 1 BLADE",
                 "MOVE 1 1",
                 "FIGHT 1",
                 "USE 1 WARD",
                 "MOVE 1 1",
                 "FIGHT 1",
                 "USE 1 HEAL",
                 "STATS",
                 "RANK 1",
             ]))
    add_case(entries, "07_func_undo_replay", "functional",
             "Snapshot rollback of one, several and all recorded mutations.",
             "\n".join([
                 "INIT 7",
                 "SPAWN 2 8 4 50",
                 "MOVE 1 3",
                 "FIGHT 1",
                 "USE 1 HEAL",
                 "UNDO",
                 "RANK 3",
                 "UNDO 2",
                 "STATS",
                 "UNDO 64",
                 "STATS",
                 "UNDO",
             ]))
    add_case(entries, "08_func_rank_tiebreak", "functional",
             "Score/hp/id tie-breaking order across a five-hero roster.",
             "\n".join([
                 "INIT 9",
                 "SPAWN 2 5 3 40",
                 "SPAWN 3 5 3 40",
                 "SPAWN 4 9 2 80",
                 "SPAWN 5 1 9 10",
                 "RANK 8",
                 "FIGHT 5",
                 "FIGHT 1",
                 "RANK 8",
                 "RANK 2",
             ]))
    add_case(entries, "09_func_stats_aggregate", "functional",
             "Integer mean, lower median, loot and hp aggregates.",
             "\n".join([
                 "INIT 9",
                 "FIGHT 1",
                 "MOVE 1 4",
                 "FIGHT 1",
                 "SPAWN 2 7 2 60",
                 "FIGHT 2",
                 "STATS",
                 "RANK 2",
             ]))
    add_case(entries, "10_func_cross_command", "functional",
             "Interleaved mutations and queries sharing one state.",
             "\n".join([
                 "INIT 6",
                 "SPAWN 2 5 5 55",
                 "SPAWN 3 12 1 30",
                 "MOVE 3 5",
                 "FIGHT 3",
                 "FIGHT 3",
                 "MOVE 2 2",
                 "USE 3 HEAL",
                 "UNDO 3",
                 "RANK 4",
                 "MOVE 2 -1",
                 "STATS",
             ]))
    add_case(entries, "11_edge_empty", "boundary",
             "Whitespace-only stdin produces no records.",
             "   \n\n\t\n  ")
    add_case(entries, "12_edge_thresholds", "boundary",
             "Exact legal bounds for chambers, stats, spawn, rank and undo.",
             "\n".join([
                 "INIT 1",
                 "STATS",
                 "MOVE 1 63",
                 "MOVE 1 -63",
                 "SPAWN 8 50 50 200",
                 "SPAWN 2 1 0 1",
                 "RANK 8",
                 "UNDO 64",
                 "UNDO 0",
                 "USE 8 HEAL",
                 "STATS",
                 "QUIT",
             ]))
    add_case(entries, "13_edge_zero_neg_extremes", "boundary",
             "Zero deltas, negatives, overflow-sized integers and bad ranges.",
             "\n".join([
                 "INIT 3",
                 "MOVE 1 0",
                 "MOVE 1 -1",
                 "MOVE 1 -63",
                 "MOVE 1 2147483648",
                 "MOVE 1 -999999999999",
                 "SPAWN 2 0 0 0",
                 "SPAWN 3 51 51 201",
                 "SPAWN 4 abc 1 1",
                 "SPAWN -1 5 5 5",
                 "RANK 0",
                 "RANK -3",
                 "UNDO -1",
                 "STATS",
             ]))
    add_case(entries, "14_edge_single_and_ties", "boundary",
             "Single-chamber maze plus equal score/hp heroes.",
             "\n".join([
                 "INIT 1",
                 "SPAWN 2 5 3 40",
                 "SPAWN 3 5 3 40",
                 "FIGHT 1",
                 "FIGHT 2",
                 "RANK 8",
                 "STATS",
                 "UNDO 2",
                 "RANK 2",
             ]))
    add_case(entries, "15_cf_early_exits", "control_flow",
             "QUIT stops the stream early; guards run before mutations.",
             "\n".join([
                 "INIT 5",
                 "FIGHT 9",
                 "SPAWN 2 4 2 30",
                 "QUIT",
                 "FIGHT 1",
                 "THIS IS TRAILING JUNK",
             ]))
    add_case(entries, "16_cf_loop_continue_break", "control_flow",
             "Crawl loops stop at walls, skip cleared chambers and break on death.",
             "\n".join([
                 "INIT 10",
                 "SPAWN 2 3 0 5",
                 "MOVE 1 9",
                 "MOVE 1 -9",
                 "MOVE 2 9",
                 "FIGHT 2",
                 "MOVE 2 1",
                 "FIGHT 2",
                 "STATS",
                 "UNDO 3",
                 "STATS",
                 "MOVE 1 2",
                 "MOVE 1 -2",
             ]))
    add_case(entries, "17_err_syntax_args", "error_handling",
             "Arity, item-name and unknown-command errors recovered on the next line.",
             "\n".join([
                 "INIT 4",
                 "SPAWN 1 2 3",
                 "SPAWN",
                 "FIGHT",
                 "FIGHT 1 2",
                 "USE 1",
                 "USE 1 FIRE",
                 "UNDO 1 2",
                 "RANK",
                 "STATS extra",
                 "BOGUS 1",
                 "MOVE 1",
                 "STATS",
             ]))
    add_case(entries, "18_err_domain_recovery", "error_handling",
             "Missing heroes, duplicate spawn, empty bag and cleared chamber, then recovery.",
             "\n".join([
                 "INIT 4",
                 "FIGHT 9",
                 "SPAWN 1 5 3 40",
                 "USE 1 HEAL",
                 "UNDO",
                 "MOVE 1 2",
                 "FIGHT 1",
                 "FIGHT 1",
                 "MOVE 1 -1",
                 "FIGHT 1",
                 "STATS",
                 "UNDO 3",
                 "STATS",
                 "RANK 2",
             ]))
    add_case(entries, "19_stress_scale", "stress",
             "626-command deterministic crawl over six heroes and forty chambers.",
             scale_case())
    add_case(entries, "20_stress_adversarial_churn", "stress",
             "700-command interleaved spawn/move/fight/undo/query churn with junk lines.",
             churn_case())
    add_case(entries, "21_func_multihero_route", "functional",
             "Three heroes routed independently then reconciled by rank and undo.",
             "\n".join([
                 "INIT 12",
                 "SPAWN 2 7 2 70",
                 "SPAWN 3 4 6 90",
                 "MOVE 1 4",
                 "MOVE 2 6",
                 "MOVE 3 2",
                 "FIGHT 1",
                 "FIGHT 2",
                 "FIGHT 3",
                 "RANK 3",
                 "STATS",
                 "USE 2 BLADE",
                 "UNDO 2",
                 "RANK 8",
                 "STATS",
             ]))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p164_mystic_maze",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
