"""Generate the deterministic 20-case Empire Builder acceptance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ENTRIES = []

def add(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines) + "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    (CASES / (case_id + ".out")).write_text("", encoding="utf-8")
    ENTRIES.append({
        "id": case_id, "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })

add("01_smoke_basic", "smoke", "Initialization and baseline reports.",
    ["INIT gold=1000 food=500 army=100", "REPORT mode=state",
     "REPORT mode=stats", "EXIT", "REPORT mode=state"])
add("02_smoke_workflow", "smoke", "Build, recruit, step, and ranked report.",
    ["INIT gold=1600 food=900 army=100", "BUILD id=f1 type=farm",
     "BUILD id=m1 type=mine", "RECRUIT n=20", "STEP turns=2",
     "REPORT mode=stats", "REPORT mode=rank top=2",
     "REPORT mode=filter min_level=1", "EXIT"])
add("03_func_build", "functional", "All building types and two upgrade levels.",
    ["INIT gold=3000 food=2500 army=50", "BUILD id=f1 type=farm",
     "BUILD id=m1 type=mine", "BUILD id=b1 type=barracks",
     "BUILD id=f1 type=farm", "BUILD id=b1 type=barracks",
     "REPORT mode=state", "REPORT mode=stats", "EXIT"])
add("04_func_recruit", "functional", "Barracks bonus recruitment and army growth.",
    ["INIT gold=2200 food=1400 army=100", "BUILD id=b1 type=barracks",
     "BUILD id=b2 type=barracks", "RECRUIT n=20", "RECRUIT n=40",
     "REPORT mode=stats", "REPORT mode=state", "EXIT"])
add("05_func_raid_win", "functional", "Two deterministic winning raids with loot.",
    ["INIT gold=1800 food=1200 army=200", "BUILD id=b1 type=barracks",
     "RECRUIT n=100", "RAID target=a units=100", "RAID target=aa units=150",
     "REPORT mode=state", "REPORT mode=stats", "EXIT"])
add("06_func_raid_loss", "functional", "Defense-dominant raids inflict casualties.",
    ["INIT gold=1000 food=500 army=50", "RAID target=zzzz units=10",
     "RAID target=x units=1", "REPORT mode=state", "REPORT mode=stats", "EXIT"])
add("07_func_step_economy", "functional", "Farm/mine yield and a famine alert.",
    ["INIT gold=1000 food=500 army=2000", "BUILD id=f1 type=farm",
     "BUILD id=f2 type=farm", "BUILD id=m1 type=mine", "STEP turns=10",
     "REPORT mode=state", "REPORT mode=stats", "EXIT"])
add("08_func_rollback_chain", "functional", "Nested rollback restores older snapshots.",
    ["INIT gold=1600 food=900 army=100", "BUILD id=f1 type=farm",
     "BUILD id=m1 type=mine", "RECRUIT n=10", "STEP turns=2",
     "ROLLBACK n=1", "REPORT mode=state", "ROLLBACK n=2",
     "REPORT mode=state", "ROLLBACK n=1", "REPORT mode=state", "EXIT"])
add("09_func_filter", "functional", "Predicate and range filtering branches.",
    ["INIT gold=4000 food=3000 army=100", "BUILD id=fA type=farm",
     "BUILD id=fB type=farm", "BUILD id=mA type=mine",
     "BUILD id=bA type=barracks", "BUILD id=fA type=farm",
     "BUILD id=fA type=farm", "REPORT mode=filter type=farm min_level=2",
     "REPORT mode=filter type=barracks", "REPORT mode=filter min_level=3", "EXIT"])
add("10_func_rank_ties", "functional", "Ranking with score and id tie-breaks.",
    ["INIT gold=2400 food=1800 army=80", "BUILD id=z1 type=farm",
     "BUILD id=a1 type=farm", "BUILD id=m1 type=mine",
     "BUILD id=b1 type=barracks", "REPORT mode=rank top=3",
     "REPORT mode=rank top=10", "REPORT mode=stats", "EXIT"])
add("11_edge_empty", "boundary", "Zero resources, empty tables, empty journal.",
    ["INIT gold=0 food=0 army=0", "REPORT mode=state", "REPORT mode=stats",
     "REPORT mode=rank top=3", "REPORT mode=filter type=farm", "ROLLBACK n=1", "EXIT"])
add("12_edge_thresholds", "boundary", "Exact power/defense tie, bounds, and rollback.",
    ["INIT gold=1000 food=500 army=100", "RAID target=q units=9",
     "RAID target=q units=10", "STEP turns=1", "STEP turns=11",
     "RECRUIT n=0", "ROLLBACK n=1", "ROLLBACK n=1", "REPORT mode=state", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Resource maxima and rejected negatives.",
    ["INIT gold=1000000000 food=1000000000 army=500000", "STEP turns=10",
     "INIT gold=1000000001 food=0 army=0", "INIT gold=1 food=2 army=-1",
     "INIT gold=+5 food=+5 army=+5", "REPORT mode=stats", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single entity, upgrades, conflicts, limit.",
    ["INIT gold=4000 food=3000 army=100", "BUILD id=solo type=farm",
     "REPORT mode=rank top=1", "BUILD id=solo type=farm",
     "REPORT mode=rank top=1", "BUILD id=solo type=farm",
     "BUILD id=solo type=farm", "BUILD id=solo type=mine",
     "BUILD id=other type=farm", "REPORT mode=filter min_level=3", "EXIT"])
add("15_cf_early_exits", "control_flow", "Blank lines and immediate EXIT short-circuit.",
    ["", "   ", "REPORT mode=stats", "INIT gold=800 food=400 army=50",
     "EXIT", "BUILD id=late type=farm", "REPORT mode=state", "QUIT"])
add("16_cf_loop_continue_break", "control_flow", "Alternating loops, filters, and turn accumulation.",
    ["INIT gold=2200 food=1500 army=100", "", "BUILD id=f type=farm",
     "BUILD id=m type=mine", "BUILD id=b type=barracks",
     "BUILD id=f type=farm", "REPORT mode=filter type=farm min_level=1",
     "REPORT mode=filter type=mine", "STEP turns=3", "STEP turns=3",
     "STEP turns=4", " RECRUIT n=30 ", "REPORT mode=rank top=10", "EXIT"])
add("17_err_syntax_args", "error_handling", "Unknown, malformed, duplicate, and bad numeric syntax.",
    ["BOGUS x=1", "INIT", "BUILD id=bad$type=farm", "BUILD id=f type=farm extra=1",
     "BUILD id=f", "INIT gold=1.5 food=1 army=1", "INIT gold=1 food=2 army=3",
     "STEP turns=abc", "RECRUIT n=-3", "REPORT mode=wat", "REPORT mode=state", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.",
    ["BUILD id=f type=farm", "INIT gold=1000 food=500 army=100", "ROLLBACK n=1",
     "BUILD id=f type=castle", "BUILD id=f type=farm",
     "BUILD id=f type=mine", "ROLLBACK n=1", "STEP turns=11",
     "RAID target=bad! units=10", "RAID target=a units=99999",
     "RECRUIT n=1500", "BUILD id=g type=farm", "REPORT mode=state",
     "REPORT mode=stats", "EXIT"])

scale = ["INIT gold=500000 food=200000 army=10000"]
kinds = ["farm", "mine", "barracks"]
for index in range(240):
    bid = "b%d" % (index % 30)
    scale.append("BUILD id=%s type=%s" % (bid, kinds[(index % 30) % 3]))
for _ in range(180):
    scale.append("RECRUIT n=%d" % RNG.randint(1, 20))
targets = ["a", "q", "x", "zz", "moon", "river", "iron", "vale"]
for _ in range(100):
    scale.append("RAID target=%s units=%d" % (RNG.choice(targets), RNG.randint(5, 60)))
for _ in range(80):
    scale.append("STEP turns=%d" % RNG.randint(1, 3))
scale.append("REPORT mode=stats")
scale.append("REPORT mode=rank top=5")
scale.append("EXIT")
add("19_stress_scale", "stress", "600 mixed build, recruit, raid, and step commands.",
    scale)

churn = ["INIT gold=800000 food=400000 army=2000"]
targets = ["one", "two", "red", "blue", "hill", "fort"]
for cycle in range(60):
    bid = "c%d" % (cycle % 25)
    churn.append("BUILD id=%s type=%s" % (bid, kinds[cycle % 3]))
    churn.append("RECRUIT n=%d" % RNG.randint(1, 8))
    churn.append("RAID target=%s units=%d" % (RNG.choice(targets), RNG.randint(2, 15)))
    churn.append("STEP turns=1")
    churn.append("ROLLBACK n=1")
    churn.append("REPORT mode=rank top=3")
    churn.append("REPORT mode=filter type=%s" % kinds[cycle % 3])
    churn.append("REPORT mode=state")
    churn.append("REPORT mode=stats")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved mutation, raid, rollback, and reporting cycles.",
    churn)

manifest = {"schema_version": "2.0", "task_id": "p022_empire_builder",
            "default_timeout_ms": 2000, "float_tol": None, "cases": ENTRIES}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(json.dumps({"generated": len(ENTRIES), "seed": 7777}))
