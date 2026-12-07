"""Deterministic case generator for the Monster Encyclopedia suite."""
import json
import random
from pathlib import Path

random.seed(7777)
HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
CASES.mkdir(parents=True, exist_ok=True)
CASES_DATA = []

ELEMENTS = ["fire", "water", "earth", "air", "dark", "light"]


def add(case_id, tag, description, lines):
    """Register one input case and its manifest entry."""
    CASES_DATA.append((case_id, tag, description, lines))


def register(mid, name, element, hp, atk, defense, reward):
    """Build one canonical REGISTER line."""
    return (f"REGISTER id={mid} name={name} element={element} hp={hp} "
            f"atk={atk} def={defense} reward={reward}")


def base_roster():
    """Create a compact, varied set of valid records."""
    return [register(1, "Mossling", "earth", 30, 8, 6, 2),
            register(2, "Emberwing", "fire", 120, 34, 18, 24),
            register(3, "Tidecaller", "water", 210, 28, 32, 49),
            register(4, "Skyfang", "air", 90, 55, 9, 50)]


add("01_smoke_basic", "smoke", "Register, inspect, and report one monster.",
    [register(1, "Mossling", "earth", 30, 8, 6, 2), "INSPECT id=1", "REPORT", "EXIT"])
add("02_smoke_workflow", "smoke", "Small end-to-end workflow with undo.",
    base_roster() + ["UPDATE id=1 field=hp value=44", "DEFEAT id=2",
                     "FILTER field=element value=fire", "ROLLBACK n=2",
                     "INSPECT id=1", "REPORT", "EXIT"])
add("03_func_register_inspect", "functional", "Batch registration and inspection.",
    [register(i, f"Beast{i}", ELEMENTS[i % 6], 20 + i * 7, i * 3, i * 2, i * 4)
     for i in range(1, 8)] + ["INSPECT id=3", "INSPECT id=7", "EXIT"])
add("04_func_update_fields", "functional", "Every mutable field and numeric bound.",
    [register(1, "Oldname", "water", 10, 3, 2, 1),
     "UPDATE id=1 field=name value=Newname",
     "UPDATE id=1 field=element value=dark",
     "UPDATE id=1 field=hp value=9999",
     "UPDATE id=1 field=atk value=999",
     "UPDATE id=1 field=def value=0",
     "UPDATE id=1 field=reward value=50",
     "INSPECT id=1", "REPORT", "EXIT"])
add("05_func_defeat_state", "functional", "Defeat transitions and filtered status query.",
    base_roster() + ["DEFEAT id=1", "DEFEAT id=3", "FILTER field=defeated value=1 sort=reward",
                     "FILTER field=defeated value=0", "REPORT", "EXIT"])
add("06_func_filter_element", "functional", "Element filters with lexical tie order.",
    base_roster() + ["REGISTER id=5 name=Cinder element=fire hp=75 atk=20 def=11 reward=12",
                     "FILTER field=element value=fire sort=name",
                     "FILTER field=element value=light", "EXIT"])
add("07_func_sort_ties", "functional", "Equal primary keys fall back to ascending id.",
    [register(9, "Nine", "air", 50, 5, 5, 9), register(4, "Four", "air", 50, 5, 5, 9),
     register(7, "Seven", "air", 50, 5, 5, 9), "FILTER sort=hp order=desc",
     "FILTER sort=reward order=asc", "FILTER sort=name order=desc topk=2", "EXIT"])
add("08_func_rollback_chain", "functional", "Nested snapshots restored across mutations.",
    base_roster() + ["UPDATE id=1 field=hp value=333", "DEFEAT id=2",
                     "ROLLBACK n=1", "INSPECT id=2", "ROLLBACK n=2", "INSPECT id=1",
                     "REPORT", "ROLLBACK n=3", "EXIT"])
add("09_func_topk_leaderboard", "functional", "Reward leaderboard with truncation.",
    base_roster() + ["REGISTER id=5 name=Voidmaw element=dark hp=260 atk=71 def=44 reward=88",
                     "FILTER sort=reward order=desc topk=3",
                     "FILTER sort=atk order=desc topk=2", "EXIT"])
add("10_func_report_stats", "functional", "Odd/even counts, tiers, and integer averages.",
    [register(i, f"M{i}", ELEMENTS[i % 6], 10 * i + 1, i, i + 1, 3 * i)
     for i in range(1, 9)] + ["DEFEAT id=2", "DEFEAT id=7", "REPORT",
                              "DEFEAT id=3", "REPORT", "EXIT"])
add("11_edge_empty", "boundary", "Empty state and blank-line handling.",
    ["", "REPORT", "FILTER", "ROLLBACK n=1", "INSPECT id=1", "FILTER topk=0", "EXIT"])
add("12_edge_thresholds", "boundary", "Tier, hp, and stat boundary sweeps.",
    [register(1, "BelowElite", "fire", 1, 0, 0, 19),
     register(2, "AtElite", "fire", 2, 0, 0, 20),
     register(3, "BelowBoss", "fire", 9999, 999, 999, 49),
     register(4, "AtBoss", "fire", 5, 0, 0, 50),
     "FILTER field=tier value=elite", "FILTER field=tier value=boss sort=reward order=desc",
     "FILTER field=element value=fire sort=hp topk=2", "REPORT", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Invalid extremes followed by a valid recovery.",
    ["REGISTER id=0 name=Zero element=fire hp=1 atk=0 def=0 reward=0",
     "REGISTER id=1 name=Neg element=fire hp=-1 atk=0 def=0 reward=0",
     "REGISTER id=2 name=Low element=fire hp=0 atk=0 def=0 reward=0",
     "REGISTER id=3 name=High element=fire hp=10000 atk=0 def=0 reward=0",
     "REGISTER id=4 name=Hard element=fire hp=4 atk=1000 def=0 reward=0",
     "REGISTER id=5 name=Ward element=fire hp=5 atk=0 def=1000 reward=0",
     "REGISTER id=6 name=Rich element=fire hp=6 atk=0 def=0 reward=1000",
     "REGISTER id=7 name=Edge element=fire hp=1 atk=0 def=0 reward=0",
     "INSPECT id=7", "REPORT", "EXIT"])
add("14_edge_single_and_ties", "boundary", "One record, duplicate keys, and repeated values.",
    ["REGISTER id=1 name=Solo element=water hp=9 atk=4 def=4 reward=4",
     "FILTER topk=1", "FILTER sort=def order=desc", "UPDATE id=1 field=hp value=9",
     "DEFEAT id=1", "INSPECT id=1", "EXIT"])
add("15_cf_early_exits", "control_flow", "EXIT wins and trailing input is not consumed.",
    ["", "REGISTER id=1 name=First element=earth hp=12 atk=2 def=3 reward=1",
     "EXIT", "REGISTER id=2 name=Never element=fire hp=1 atk=0 def=0 reward=0"])
add("16_cf_loop_continue_break", "control_flow", "Invalid clusters interleaved with recovery.",
    ["REGISTER id=1 name=Loop element=water hp=20 atk=4 def=5 reward=6",
     "BOGUS", "FILTER field=tier value=myth", "UPDATE id=1 field=reward value=abc",
     "REPORT", "DEFEAT id=99", "UPDATE id=1 field=hp value=25", "INSPECT id=1",
     "ROLLBACK n=9", "REPORT", "EXIT"])
add("17_err_syntax_args", "error_handling", "Malformed shapes all recover afterwards.",
    ["REGISTER id=1 name=A element=fire hp=1 atk=0 def=0 reward=0 extra=x",
     "REGISTER id=1 name=A id=2 element=fire hp=1 atk=0 def=0 reward=0",
     "REGISTER id=1 name=A element=fire hp=1 atk=0 reward=0",
     "UPDATE id=1 field=hp", "FILTER field=element", "FILTER sort=bogus",
     "FILTER topk=-1", "REPORT extra=1", "ROLLBACK n=x", "INSPECT",
     "REGISTER id=2 name=Good element=water hp=10 atk=2 def=1 reward=3",
     "INSPECT id=2", "REPORT", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain failures never poison later state.",
    base_roster() + ["REGISTER id=1 name=Copy element=fire hp=1 atk=0 def=0 reward=0",
                     "UPDATE id=99 field=hp value=5", "UPDATE id=2 field=tier value=boss",
                     "UPDATE id=2 field=element value=plasma",
                     "UPDATE id=3 field=hp value=0", "DEFEAT id=2", "DEFEAT id=2",
                     "ROLLBACK n=5", "INSPECT id=2", "REGISTER id=8 name=Recover element=light hp=8 atk=1 def=1 reward=2",
                     "FILTER sort=id topk=99", "REPORT", "EXIT"])


def stress_scale():
    """Generate a long but deterministic mutation/query workload."""
    lines = base_roster()
    for i in range(5, 26):
        lines.append(register(i, f"Unit{i}", ELEMENTS[i % 6], 10 + i * 3,
                              2 + i, i, i * 2))
    for _ in range(600):
        roll = random.randrange(100)
        mid = random.randrange(1, 27)
        if roll < 42:
            lines.append(f"UPDATE id={mid} field=hp value={random.randrange(1, 500)}")
        elif roll < 70:
            lines.append(f"DEFEAT id={mid}")
        elif roll < 84:
            field, value = random.choice([("element", random.choice(ELEMENTS)),
                                          ("tier", random.choice(["normal", "elite", "boss"])),
                                          ("defeated", random.choice(["0", "1"]))])
            lines.append(f"FILTER field={field} value={value} sort=hp order=desc topk=5")
        elif roll < 94:
            lines.append("REPORT")
        else:
            lines.append(f"ROLLBACK n={random.randrange(1, 4)}")
    return lines + ["EXIT"]


def stress_churn():
    """Generate interleaved create/update/defeat/rollback/query cycles."""
    lines = []
    next_id = 30
    for i in range(5):
        lines.extend(base_roster())
        next_id += 4
    for cycle in range(70):
        mid = random.randrange(1, 27)
        choice = random.randrange(10)
        if choice == 0:
            lines.append(register(next_id, f"Churn{next_id}", ELEMENTS[next_id % 6],
                                  5 + cycle, cycle % 100, next_id % 60, (next_id * 7) % 90))
            next_id += 1
        elif choice <= 3:
            lines.append(f"UPDATE id={mid} field=atk value={random.randrange(0, 1000)}")
        elif choice <= 5:
            lines.append(f"DEFEAT id={mid}")
        elif choice == 6:
            lines.append(f"ROLLBACK n={random.randrange(1, 6)}")
        elif choice == 7:
            lines.append(f"FILTER field=element value={random.choice(ELEMENTS)} sort=id topk=12")
        elif choice == 8:
            lines.append(f"INSPECT id={random.randrange(1, next_id + 1)}")
        else:
            lines.append(f"UPDATE id={mid} field=name value=Renamed{cycle}")
            lines.append("REPORT")
    return lines + ["FILTER sort=id topk=999", "REPORT", "EXIT"]


add("19_stress_scale", "stress", "600 mixed operations over 25 records.", stress_scale())
add("20_stress_adversarial_churn", "stress", "Interleaved churn and rollback cycles.",
    stress_churn())

manifest = {"schema_version": "2.0", "task_id": "p064_monster_encyclopedia",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}
for case_id, tag, description, lines in CASES_DATA:
    (CASES / (case_id + ".in")).write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest["cases"].append({"id": case_id, "tag": tag,
                              "in_file": f"cases/{case_id}.in",
                              "out_file": f"cases/{case_id}.out",
                              "expected_exit_code": 0, "timeout_ms": 2000,
                              "description": description})
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(CASES_DATA)} cases")
