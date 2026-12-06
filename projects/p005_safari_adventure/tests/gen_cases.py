import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
MANIFEST = HERE / "manifest.json"
CASES = []


def add_case(case_id, tag, lines, description):
    text = "\n".join(lines)
    if text:
        text += "\n"
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    (CASES_DIR / f"{case_id}.in").write_text(text, encoding="utf-8")
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", [
    "INIT savanna 100 20",
    "ADD a1 lion savanna 4 100",
    "TRACK a1 10",
    "PHOTO a1 5",
    "QUERY STATE",
    "QUERY STATS",
    "QUIT",
], "Initialize, add, track, photograph, and inspect a single animal.")

add_case("02_smoke_workflow", "smoke", [
    "INIT delta 80 12",
    "ADD a1 lion delta 5 120",
    "ADD a2 zebra savanna 2 50",
    "TRACK a2 20",
    "PHOTO a2 3",
    "QUERY LIST any any",
    "QUERY RANK 2",
    "UNDO",
    "QUERY STATE",
], "Two-animal workflow with ranking and one undo.")

add_case("03_func_init_add", "functional", [
    "INIT highland 40 9",
    "QUERY STATE",
    "ADD h1 eagle highland 5 200",
    "ADD d2 antelope savanna 2 60",
    "ADD h3 bear highland 4 150",
    "QUERY LIST highland any",
    "QUERY STATE",
], "Initialization and additions across habitats.")

add_case("04_func_tracking", "functional", [
    "INIT savanna 300 10",
    "ADD s1 lion savanna 4 100",
    "TRACK s1 10",
    "TRACK s1 40",
    "QUERY LIST any tracked",
    "QUERY STATE",
    "INIT delta 300 10",
    "ADD d1 hippo delta 3 80",
    "TRACK d1 10",
    "QUERY STATE",
], "Tracking accumulations and terrain water multipliers.")

add_case("05_func_photography", "functional", [
    "INIT delta 50 30",
    "ADD p1 lion delta 4 120",
    "PHOTO p1 3",
    "TRACK p1 12",
    "PHOTO p1 8",
    "PHOTO p1 2",
    "QUERY LIST any tracked",
    "QUERY STATS",
    "QUERY STATE",
], "Photography requires tracking and consumes quality-scaled supplies.")

add_case("06_func_remove_undo", "functional", [
    "INIT savanna 90 15",
    "ADD r1 lion savanna 4 100",
    "ADD r2 zebra savanna 2 55",
    "TRACK r1 14",
    "REMOVE r2",
    "QUERY LIST any any",
    "UNDO",
    "QUERY LIST any any",
    "UNDO",
    "QUERY STATE",
], "Removal followed by nested undo restores exact prior states.")

add_case("07_func_rank_ties", "functional", [
    "INIT highland 500 30",
    "ADD z9 lion savanna 3 80",
    "ADD a2 tiger delta 3 80",
    "ADD m5 owl highland 5 80",
    "TRACK z9 20",
    "TRACK a2 20",
    "TRACK m5 20",
    "QUERY RANK 3",
    "QUERY STATS",
], "Ranking resolves equal scores by rarity then ascending identifier.")

add_case("08_func_filters", "functional", [
    "INIT savanna 500 30",
    "ADD f1 lion savanna 5 100",
    "ADD f2 zebra savanna 2 40",
    "ADD f3 bear highland 4 90",
    "ADD f4 owl delta 3 70",
    "TRACK f1 10",
    "TRACK f3 10",
    "QUERY LIST savanna any",
    "QUERY LIST any tracked",
    "QUERY LIST delta untracked",
    "QUERY LIST highland tracked",
], "List filters combine habitat and tracking predicates.")

add_case("09_func_stats", "functional", [
    "INIT delta 500 30",
    "ADD s1 antelope delta 1 10",
    "ADD s2 lion delta 5 100",
    "ADD s3 zebra savanna 2 20",
    "ADD s4 owl highland 4 30",
    "TRACK s1 2",
    "TRACK s2 4",
    "QUERY STATS",
    "REMOVE s2",
    "QUERY STATS",
], "Integer mean, median, rare count, and deterministic common habitat.")

add_case("10_func_undo_chain", "functional", [
    "INIT savanna 120 20",
    "ADD u1 lion savanna 4 100",
    "ADD u2 zebra savanna 2 50",
    "TRACK u1 10",
    "PHOTO u1 4",
    "REMOVE u2",
    "UNDO",
    "UNDO",
    "QUERY STATE",
    "UNDO",
    "QUERY RANK 5",
    "UNDO",
    "QUERY STATE",
], "A chain of undo operations replays snapshots in reverse order.")

add_case("11_func_cross_state", "functional", [
    "INIT highland 30 8",
    "ADD c1 bear highland 5 200",
    "TRACK c1 20",
    "PHOTO c1 5",
    "ADD c2 eagle highland 4 150",
    "UNDO",
    "ADD c3 owl savanna 3 90",
    "TRACK c3 8",
    "QUERY LIST any any",
    "QUERY STATS",
], "Cross-command state after undo, re-add, and later mutations.")

add_case("12_func_rank_limits", "functional", [
    "INIT savanna 500 20",
    "ADD q1 lion savanna 4 100",
    "ADD q2 zebra savanna 2 40",
    "QUERY RANK 50",
    "QUERY RANK 1",
    "QUERY RANK 2",
    "REMOVE q1",
    "QUERY RANK 2",
], "Top-K ranking clamps to population and follows removals.")

add_case("13_edge_empty", "boundary", [
    "", "   ", "\t", "",
], "Empty and whitespace-only input produces no output and exits cleanly.")

add_case("14_edge_thresholds", "boundary", [
    "INIT delta 30 6",
    "ADD a1 lion delta 5 100",
    "ADD b2 zebra savanna 1 50",
    "TRACK a1 10",
    "TRACK a1 5",
    "TRACK a1 1",
    "QUERY STATE",
    "PHOTO a1 3",
    "UNDO",
    "PHOTO a1 5",
    "PHOTO a1 1",
    "QUERY STATS",
    "UNDO",
    "TRACK b2 500",
    "QUERY STATE",
], "Exact resource thresholds, maximum distance, and quality boundaries.")

add_case("15_edge_zero_neg", "boundary", [
    "INIT highland 0 0",
    "ADD a1 antelope highland 1 1",
    "TRACK a1 5",
    "PHOTO a1 1",
    "QUERY LIST any any",
    "QUERY STATS",
    "QUERY RANK 1",
    "ADD bad -1 highland 2 5",
    "ADD bad2 antelope highland 0 5",
    "TRACK a1 -2",
    "PHOTO a1 0",
    "QUERY STATE",
], "Zero resources and signed extreme values fail without crashing.")

add_case("16_edge_single_ties", "boundary", [
    "INIT savanna 100 10",
    "ADD only lion savanna 3 75",
    "QUERY STATE",
    "QUERY STATS",
    "QUERY RANK 1",
    "ADD b1 tiger savanna 3 75",
    "TRACK only 4",
    "TRACK b1 4",
    "QUERY RANK 2",
    "QUERY LIST any any",
], "A single animal and then an exact score/rarity tie.")

add_case("17_cf_early_exits", "control_flow", [
    "QUERY STATE",
    "ADD x lion savanna 3 10",
    "TRACK x 4",
    "UNDO",
    "BOGUS arg",
    "QUERY RANK nope",
    "INIT savanna 5 5",
    "ADD x lion savanna 3 10",
    "TRACK x 2",
    "QUERY STATE",
    "QUIT",
    "ADD after quit savanna 3 10",
], "Guard clauses before initialization and commands after QUIT.")

add_case("18_cf_loop_continue_break", "control_flow", [
    "INIT savanna 200 30",
    "", "ADD l1 lion savanna 4 100", "   ",
    "TRACK l1 6", "PHOTO l1 2", "UNDO", "PHOTO l1 2",
    "ADD l2 zebra savanna 1 20", "TRACK l2 8", "REMOVE l1",
    "UNDO", "UNDO", "UNDO", "QUERY LIST any any",
    "QUERY STATS", "QUERY RANK 9", "QUIT",
], "Blank-line skipping, alternating branches, and repeated undo draining.")

add_case("19_err_syntax_args", "error_handling", [
    "INIT savanna 50 10",
    "ADD a1 lion savanna x 10",
    "ADD a1 lion savanna 4",
    "TRACK a1 x",
    "PHOTO a1",
    "REMOVE",
    "UNDO extra",
    "QUERY FOO",
    "QUERY RANK x",
    "QUERY RANK 0",
    "NOCOMMAND",
    "QUERY STATE",
    "ADD a1 lion savanna 4 10",
    "TRACK a1 1",
], "Malformed arity, non-integers, unknown commands, then valid recovery.")

add_case("20_err_domain_recovery", "error_handling", [
    "INIT desert 10 10",
    "INIT savanna -1 10",
    "INIT savanna 10",
    "INIT savanna 10 10",
    "ADD !bad lion savanna 2 20",
    "ADD b1 bad! savanna 2 20",
    "ADD b1 lion jungle 2 20",
    "ADD b1 lion savanna 0 20",
    "ADD b1 lion savanna 2 1001",
    "ADD b1 lion savanna 2 20",
    "ADD b1 lion savanna 2 20",
    "TRACK missing 4",
    "TRACK b1 501",
    "TRACK b1 0",
    "PHOTO b1 3",
    "TRACK b1 5",
    "TRACK b1 4",
    "PHOTO b1 10",
    "PHOTO b1 4",
    "REMOVE b1",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "QUERY STATS",
], "Domain errors for terrain, duplicates, ranges, resources, and undo.")

rng = random.Random(2026)
stress = ["INIT savanna 100000 100000"]
for index in range(60):
    habitat = ("savanna", "delta", "highland")[index % 3]
    stress.append(f"ADD s{index:03d} species{index % 7} {habitat} {1 + index % 5} {20 + index}")
for step in range(560):
    animal = f"s{rng.randrange(60):03d}"
    if step % 3 == 0:
        stress.append(f"TRACK {animal} {1 + rng.randrange(15)}")
    elif step % 3 == 1:
        stress.append(f"PHOTO {animal} {1 + rng.randrange(5)}")
    else:
        stress.append(f"QUERY LIST {('any', 'savanna', 'delta', 'highland')[step % 4]} any")
    if step % 70 == 69:
        stress.append("QUERY STATS")
stress.append("QUERY RANK 12")
stress.append("QUERY STATE")
add_case("21_stress_scale", "stress", stress, "Sixty animals and 560 mixed tracking, photo, and list operations.")

churn = ["INIT delta 5000 500"]
active = []
for index in range(30):
    active.append(f"c{index:03d}")
    churn.append(f"ADD c{index:03d} lion delta {1 + index % 5} {30 + index}")
for step in range(560):
    kind = rng.randrange(10)
    if kind <= 2 and active:
        animal = active[rng.randrange(len(active))]
        churn.append(f"TRACK {animal} {1 + rng.randrange(9)}")
    elif kind <= 5 and active:
        animal = active[rng.randrange(len(active))]
        churn.append(f"PHOTO {animal} {1 + rng.randrange(4)}")
    elif kind == 6 and active:
        animal = active[rng.randrange(len(active))]
        churn.append(f"REMOVE {animal}")
        active.remove(animal)
    elif kind == 7:
        churn.append("UNDO")
    elif kind == 8:
        churn.append(f"ADD n{step:04d} owl delta {1 + step % 5} {50 + step % 100}")
        active.append(f"n{step:04d}")
    else:
        mode = ("any", "tracked", "untracked")[step % 3]
        churn.append(f"QUERY LIST any {mode}")
    if step % 80 == 79:
        churn.append("QUERY STATS")
churn.append("QUERY RANK 8")
add_case("22_stress_adversarial_churn", "stress", churn, "Highly interleaved adds, updates, removals, undo, and filter queries.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p005_safari_adventure",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
MANIFEST.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES)} cases")
