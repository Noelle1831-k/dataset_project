"""Generate deterministic semantic-preservation cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SPECIES = ("dragon", "unicorn", "phoenix")
SKILLS = ("fly", "race", "battle")
rng = random.Random(2026)
entries = []


def write_case(case_id, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    entries.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def write_lines(case_id, tag, lines, description):
    body = "\n".join(lines)
    if body:
        body += "\n"
    write_case(case_id, tag, body, description)


write_lines("01_smoke_basic", "smoke", [
    "ADD spark dragon 40 30 20",
    "ADD ember phoenix 20 35 40",
    "TRAIN spark battle 6",
    "CONTEST battle spark ember",
    "QUERY all",
    "STATS all",
    "QUIT",
], "Create two pets, train, battle, list and summarize.")

write_lines("02_smoke_workflow", "smoke", [
    "ADD nova unicorn 25 40 35",
    "ADD frost dragon 45 20 30",
    "TRAIN nova race 8",
    "TRAIN frost fly 3",
    "CONTEST race nova frost",
    "TOURNAMENT dragon",
    "QUERY all",
    "STATS all",
    "UNDO 3",
    "QUERY all",
    "QUIT",
], "Full training, contest, tournament and rollback workflow.")

write_lines("03_func_add_train", "functional", [
    "ADD a dragon 10 20 30",
    "ADD a unicorn 11 22 33",
    "TRAIN a fly 7",
    "TRAIN a race 4",
    "TRAIN a battle 9",
    "TRAIN a fly 100",
    "QUERY all",
    "STATS all",
], "Creation validation, every skill update branch and a range error.")

write_lines("04_func_contest_tiebreak", "functional", [
    "ADD zeta phoenix 30 30 30",
    "ADD alpha phoenix 30 30 30",
    "CONTEST fly zeta alpha",
    "CONTEST race zeta alpha",
    "TRAIN zeta race 2",
    "CONTEST race zeta alpha",
    "QUERY all",
], "Equal contest scores exercise deterministic id tie-breaking.")

write_lines("05_func_tournament", "functional", [
    "ADD red dragon 60 30 20",
    "ADD blue dragon 30 50 40",
    "ADD gold dragon 20 20 80",
    "ADD cyan dragon 40 40 40",
    "TRAIN gold battle 10",
    "TOURNAMENT dragon",
    "QUERY dragon",
    "STATS dragon",
    "UNDO 1",
    "QUERY dragon",
], "Species tournament ranking, awards, losses and one-step rollback.")

write_lines("06_func_query_filter", "functional", [
    "ADD d1 dragon 20 20 20",
    "ADD u1 unicorn 50 50 50",
    "ADD p1 phoenix 10 80 10",
    "ADD d2 dragon 80 10 10",
    "TRAIN d2 fly 5",
    "QUERY all",
    "QUERY dragon",
    "QUERY dragon 110",
    "QUERY phoenix -5",
    "QUERY all 999",
], "All, species-scoped and score-threshold queries.")

write_lines("07_func_stats_aggregate", "functional", [
    "ADD one unicorn 10 10 10",
    "ADD two unicorn 20 20 20",
    "ADD three unicorn 30 30 30",
    "ADD four unicorn 40 40 40",
    "STATS unicorn",
    "TRAIN three fly 7",
    "STATS unicorn",
    "STATS all",
], "Even-count median, average, total and top-id aggregation.")

write_lines("08_func_undo_rollback", "functional", [
    "ADD a dragon 11 22 33",
    "ADD b dragon 44 55 66",
    "TRAIN a battle 3",
    "CONTEST battle a b",
    "UNDO 1",
    "QUERY all",
    "UNDO 2",
    "QUERY all",
    "STATS all",
    "UNDO 9",
], "Single and multi-step rollback plus unavailable history.")

write_lines("09_func_cross_command", "functional", [
    "ADD solo phoenix 15 25 35",
    "TRAIN solo fly 6",
    "TRAIN solo race 6",
    "TRAIN solo battle 6",
    "CONTEST battle solo solo",
    "QUERY phoenix 100",
    "STATS phoenix",
    "UNDO 4",
    "QUERY phoenix",
], "Training state feeds contests, queries, statistics and rollback.")

write_lines("10_func_all_species", "functional", [
    "ADD dra dragon 25 25 25",
    "ADD uni unicorn 35 35 35",
    "ADD phe phoenix 45 45 45",
    "TOURNAMENT dragon",
    "TOURNAMENT unicorn",
    "TOURNAMENT phoenix",
    "QUERY all",
    "STATS all",
], "Every mythical species participates in its own tournament.")

write_lines("21_func_energy_path", "functional", [
    "ADD tired dragon 50 40 30",
    "ADD rival dragon 40 40 40",
    "TRAIN tired fly 20",
    "TRAIN tired race 20",
    "TRAIN tired battle 5",
    "CONTEST fly tired rival",
    "TOURNAMENT dragon",
    "QUERY dragon",
    "UNDO 2",
    "QUERY dragon",
], "Energy consumption gates contests and tournament eligibility.")

write_lines("22_func_median_top", "functional", [
    "ADD a0 dragon 1 1 1",
    "ADD a1 dragon 2 2 2",
    "ADD a2 dragon 3 3 3",
    "ADD a3 dragon 4 4 4",
    "ADD a4 dragon 100 1 1",
    "STATS all",
    "TRAIN a3 battle 1",
    "STATS all",
    "UNDO 1",
    "STATS all",
], "Odd/even medians, maximum score and top-id selection.")

write_case("11_edge_empty", "boundary", "\n   \n\t\n", "Whitespace-only input exits cleanly.")

write_lines("12_edge_thresholds", "boundary", [
    "ADD min dragon 1 1 1",
    "ADD max unicorn 100 100 100",
    "TRAIN max fly 20",
    "QUERY all 700",
    "QUERY all 740",
    "QUERY all 741",
    "STATS all",
    "QUERY all -100000",
    "QUERY all 100000",
    "UNDO 20",
], "Exact score boundaries, stat limits and undo range edge.")

write_lines("13_edge_zero_neg_extremes", "boundary", [
    "ADD edge phoenix 1 100 1",
    "TRAIN edge fly 20",
    "TRAIN edge race -1",
    "ADD bad dragon 0 1 1",
    "ADD bad2 dragon 1 1 101",
    "QUERY all -100000",
    "QUERY all -100001",
    "STATS all",
], "Zero, negative and extreme numeric arguments.")

write_lines("14_edge_single_and_ties", "boundary", [
    "ADD solo unicorn 50 50 50",
    "STATS all",
    "QUERY dragon",
    "ADD twin unicorn 50 50 50",
    "CONTEST fly solo twin",
    "STATS unicorn",
    "QUERY all",
], "Single pet, empty filter and identical-pet tie-breaking.")

write_lines("15_cf_early_exits", "control_flow", [
    "TRAIN ghost fly 3",
    "CONTEST fly ghost phantom",
    "ADD alpha dragon 10 10 10",
    "ADD beta phoenix 10 10 10",
    "TRAIN alpha fly 0",
    "TRAIN alpha fly 21",
    "TRAIN alpha fly 20",
    "TRAIN alpha battle 20",
    "CONTEST dance alpha beta",
    "CONTEST fly alpha beta",
    "QUERY all 200",
    "UNDO 1",
], "Guard clauses reject bad work before valid recovery commands.")

write_lines("16_cf_loop_continue_break", "control_flow", [
    "ADD loop dragon 5 5 5",
    "TRAIN loop fly 1",
    "TRAIN loop race x",
    "TRAIN loop battle 20",
    "TRAIN loop fly 20",
    "TRAIN loop race 20",
    "TRAIN loop fly 99",
    "TRAIN loop battle 1",
    "QUERY dragon",
    "STATS dragon",
    "UNDO 3",
    "QUERY dragon",
], "Alternating success and validation skips across repeated updates.")

write_lines("17_err_syntax_args", "error_handling", [
    "ADD",
    "ADD a",
    "ADD a dragon 10 20",
    "TRAIN a",
    "CONTEST fly",
    "TOURNAMENT",
    "QUERY",
    "STATS",
    "UNDO 1 2",
    "FROB",
    "ADD good dragon 10 20 30",
    "QUERY all",
    "QUIT",
], "Every command's arity and unknown-command syntax failures.")

write_lines("18_err_domain_recovery", "error_handling", [
    "ADD a dragon 10 10 10",
    "ADD a phoenix 10 10 10",
    "TRAIN missing fly 2",
    "TRAIN a swim 2",
    "CONTEST fly a a",
    "ADD b phoenix 100 100 100",
    "TRAIN b fly 20",
    "TRAIN b fly 20",
    "TRAIN b fly 20",
    "TRAIN b fly 20",
    "CONTEST battle a missing",
    "QUERY all",
    "UNDO 2",
    "QUERY all",
], "Domain errors are isolated, then valid mutations and rollback continue.")

lines = []
for i in range(24):
    lines.append("ADD p%d %s %d %d %d" % (
        i, SPECIES[i % 3], rng.randint(1, 100), rng.randint(1, 100),
        rng.randint(1, 100)))
known = ["p%d" % i for i in range(24)]
for step in range(676):
    choice = rng.randint(0, 99)
    if choice < 31:
        pet = rng.choice(known)
        lines.append("TRAIN %s %s %d" % (pet, rng.choice(SKILLS), rng.randint(1, 20)))
    elif choice < 49:
        first, second = rng.sample(known, 2)
        lines.append("CONTEST %s %s %s" % (rng.choice(SKILLS), first, second))
    elif choice < 59:
        lines.append("TOURNAMENT %s" % rng.choice(SPECIES))
    elif choice < 75:
        suffix = "" if rng.randint(0, 2) else " %d" % rng.randint(-50, 300)
        lines.append("QUERY %s%s" % (rng.choice(SPECIES + ("all",)), suffix))
    elif choice < 85:
        lines.append("STATS %s" % rng.choice(SPECIES + ("all",)))
    elif choice < 95:
        lines.append("UNDO %d" % rng.randint(1, 6))
    else:
        pet = "x%d" % (len(known) + 1)
        if len(known) >= 99:
            lines.append("QUERY all")
            continue
        lines.append("ADD %s %s %d %d %d" % (
            pet, rng.choice(SPECIES), rng.randint(1, 100),
            rng.randint(1, 100), rng.randint(1, 100)))
        known.append(pet)
lines.append("QUERY all")
write_lines("19_stress_scale", "stress", lines,
            "Seven hundred deterministic mixed operations at scale.")

lines = []
for i in range(16):
    lines.append("ADD c%d %s %d %d %d" % (
        i, SPECIES[i % 3], 10 + i * 5, 90 - i * 4, 20 + i * 3))
for wave in range(58):
    pet = "c%d" % (wave % 16)
    lines.append("TRAIN %s %s %d" % (pet, SKILLS[wave % 3], 1 + wave % 12))
    lines.append("CONTEST %s c%d c%d" % (SKILLS[(wave + 1) % 3],
                                          wave % 16, (wave + 5) % 16))
    lines.append("UNDO %d" % (1 + wave % 3))
    lines.append("QUERY %s" % SPECIES[wave % 3])
    if wave % 4 == 0:
        lines.append("ADD n%d phoenix %d 20 30" % (wave, 10 + wave))
    if wave % 7 == 0:
        lines.append("TOURNAMENT %s" % SPECIES[(wave + 2) % 3])
    if wave % 5 == 0:
        lines.append("STATS all")
lines.append("STATS all")
lines.append("QUERY all")
write_lines("20_stress_adversarial_churn", "stress", lines,
            "Interleaved add, train, contest, undo and query churn.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p170_fantasy_pet_trainer",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": entries,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(entries))
