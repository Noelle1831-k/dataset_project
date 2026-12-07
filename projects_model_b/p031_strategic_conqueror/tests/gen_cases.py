"""Generate 20 deterministic campaign cases and their manifest for Model-B."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)

items = []


def add(case_id, tag, description, lines):
    """Append one case after normalizing the required trailing newline."""
    items.append((case_id, tag, description, list(lines)))


add("01_smoke_basic", "smoke", "Initialize, recruit, march, report and filter",
    ["INIT regions=5 gold=300 troops=600", "RECRUIT troops=20",
     "MARCH region=2 troops=100", "REPORT", "FILTER terrain=forest top=2", "EXIT"])
add("02_smoke_workflow", "smoke", "Two conquests, recruitment and a two-step rollback",
    ["INIT regions=8 gold=500 troops=1200 capacity=1500", "MARCH region=2 troops=300",
     "MARCH region=3 troops=150", "RECRUIT troops=10", "REPORT", "ROLLBACK steps=2",
     "FILTER owner=empire sort=id", "QUIT"])
add("03_func_init", "functional", "Maximum roster and a minimal reinitialization",
    ["INIT regions=60 gold=1000000000 troops=100000 capacity=100000",
     "INIT regions=1 gold=0 troops=0 capacity=1", "REPORT",
     "FILTER sort=id order=desc", "EXIT"])
add("04_func_march_neutral", "functional", "Repelled and captured neutral provinces",
    ["INIT regions=10 gold=0 troops=1000", "MARCH region=2 troops=1",
     "MARCH region=2 troops=2", "MARCH region=3 troops=1", "MARCH region=4 troops=3",
     "REPORT", "EXIT"])
add("05_func_march_enemy", "functional", "Enemy resolve bonus changes the capture threshold",
    ["INIT regions=12 gold=100 troops=5000", "MARCH region=11 troops=1",
     "MARCH region=11 troops=3", "MARCH region=11 troops=1", "MARCH region=7 troops=400",
     "REPORT", "FILTER owner=enemy", "EXIT"])
add("06_func_recruit", "functional", "Gold and capacity gates around recruitment",
    ["INIT regions=3 gold=30 troops=100 capacity=110", "RECRUIT troops=10",
     "RECRUIT troops=1", "RECRUIT troops=1", "REPORT", "ROLLBACK steps=1", "EXIT"])
add("07_func_filter_sort", "functional", "Every FILTER dimension and ordering branch",
    ["INIT regions=15 gold=0 troops=0", "FILTER",
     "FILTER terrain=mountain owner=neutral sort=defense order=desc top=3",
     "FILTER min_value=150 max_defense=100 sort=value order=asc",
     "FILTER owner=enemy sort=value order=desc", "EXIT"])
add("08_func_report", "functional", "Report aggregates after three captures",
    ["INIT regions=20 gold=500 troops=2000", "MARCH region=2 troops=400",
     "MARCH region=3 troops=50", "MARCH region=11 troops=400", "REPORT", "EXIT"])
add("09_func_rollback", "functional", "Chained rollback, retained history and exhaustion",
    ["INIT regions=9 gold=1000 troops=1000", "MARCH region=2 troops=200",
     "RECRUIT troops=10", "MARCH region=3 troops=100", "ROLLBACK steps=1", "REPORT",
     "ROLLBACK steps=2", "REPORT", "ROLLBACK steps=1", "EXIT"])
add("10_func_cross_state", "functional", "Operations, filtering and rollback share state",
    ["INIT regions=12 gold=300 troops=1000", "MARCH region=2 troops=200",
     "RECRUIT troops=5", "FILTER owner=empire sort=value order=desc top=2",
     "MARCH region=3 troops=300", "RECRUIT troops=100", "REPORT", "ROLLBACK steps=3",
     "FILTER owner=empire sort=id", "EXIT"])
add("11_edge_empty", "boundary", "Blank lines and an immediate exit produce no output",
    ["", "   ", "", "EXIT"])
add("12_edge_thresholds", "boundary", "Strict attack threshold, exact gold and capacity sweeps",
    ["INIT regions=8 gold=3 troops=1 capacity=2", "MARCH region=2 troops=1",
     "RECRUIT troops=1", "RECRUIT troops=1", "MARCH region=3 troops=1",
     "MARCH region=3 troops=1", "FILTER min_value=40 max_defense=49", "EXIT"])
add("13_edge_zero_neg_extremes", "boundary", "Zero army, negative fields and range ceilings",
    ["INIT regions=1 gold=0 troops=0", "REPORT", "FILTER top=60",
     "MARCH region=1 troops=1", "MARCH region=0 troops=1", "MARCH region=99 troops=1",
     "INIT regions=60 gold=-1", "INIT regions=999", "INIT regions=2 troops=0",
     "FILTER top=-1", "EXIT"])
add("14_edge_single_and_ties", "boundary", "Single region, top-K trimming and descending id order",
    ["INIT regions=1 gold=0 troops=0", "FILTER sort=value order=desc top=1",
     "FILTER top=0", "REPORT", "MARCH region=1 troops=1", "EXIT"])
add("15_cf_early_exits", "control_flow", "EXIT short-circuits the remaining stream",
    ["INIT regions=3 gold=0 troops=0", "FILTER top=1", "EXIT",
     "MARCH region=2 troops=1", "REPORT"])
add("16_cf_loop_continue_break", "control_flow", "Blank-line continue, errors, alternating commands, QUIT",
    ["", "INIT regions=6 gold=20 troops=100", "", "NOTACOMMAND", "RECRUIT troops=2",
     "MARCH region=2 troops=10", "FILTER terrain=plain top=1", "", "REPORT", "QUIT",
     "REPORT"])
add("17_err_syntax_args", "error_handling", "Syntax, duplicate, missing, type, enum and command errors",
    ["INIT regions=4 gold=1 troops=1", "FILTER terrain", "FILTER a=b=c",
     "FILTER terrain=plain terrain=hill", "MARCH region=2", "MARCH troops=xxx region=2",
     "FILTER terrain=swamp", "FILTER sort=power", "FILTER top=999",
     "REPORT extra=1", "BOGUS", "EXIT"])
add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery actions",
    ["INIT regions=10 gold=10 troops=50", "MARCH region=999 troops=1",
     "RECRUIT troops=0", "MARCH region=1 troops=1", "ROLLBACK steps=1",
     "MARCH region=2 troops=2", "ROLLBACK steps=1", "REPORT", "RECRUIT troops=3",
     "MARCH region=3 troops=2", "EXIT"])


def stress_commands(count):
    """Mix valid and intentionally clipped commands without external state."""
    lines = ["INIT regions=60 gold=1000000 troops=1000 capacity=100000"]
    terrains = ["plain", "forest", "hill", "mountain"]
    sorts = ["id", "value", "defense"]
    for _ in range(count):
        kind = RNG.randrange(10)
        if kind < 5:
            lines.append(f"MARCH region={RNG.randrange(1, 61)} troops={RNG.randrange(1, 40)}")
        elif kind < 7:
            lines.append(f"RECRUIT troops={RNG.randrange(1, 30)}")
        elif kind == 7:
            lines.append(f"FILTER terrain={RNG.choice(terrains)} sort={RNG.choice(sorts)} top=5")
        elif kind == 8:
            lines.append("REPORT")
        else:
            lines.append(f"ROLLBACK steps={RNG.randrange(1, 4)}")
    lines.append("EXIT")
    return lines


add("19_stress_scale", "stress", "650 deterministic interleaved campaign commands",
    stress_commands(650))
add("20_stress_adversarial_churn", "stress", "700 churn commands with repeated resets and rollbacks",
    stress_commands(700))

assert 20 <= len(items) <= 24
manifest = {"schema_version": "2.0", "task_id": "p031_strategic_conqueror",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}
for case_id, tag, description, lines in items:
    in_name = case_id + ".in"
    out_name = case_id + ".out"
    (CASES / in_name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    manifest["cases"].append({
        "id": case_id, "tag": tag, "in_file": "cases/" + in_name,
        "out_file": "cases/" + out_name, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(items)} cases")
