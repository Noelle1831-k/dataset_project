import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, description, lines):
    if isinstance(lines, str):
        content = lines
    else:
        content = "\n".join(lines) + "\n"
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "content": content,
    })


add("01_smoke_basic", "smoke", "Create, inspect, step, and undo a single body",
    ["ENV CREATE lab 100 100 0 0",
     "BODY ADD lab b1 2 10 20 3 4",
     "QUERY BODY lab b1",
     "STATS lab",
     "STEP lab 2",
     "QUERY BODY lab b1",
     "UNDO lab 1",
     "QUERY BODY lab b1",
     "QUIT"])

add("02_smoke_workflow", "smoke", "Two bodies, gravity, ranking, rollback, and delete",
    ["ENV CREATE main 200 120 -2 500",
     "BODY ADD main a 3 0 0 10 0",
     "BODY ADD main b 1 50 90 0 -10",
     "STEP main 3",
     "QUERY LIST main energy 5",
     "RANK main speed 2",
     "STATS main",
     "UNDO main 1",
     "ENV SHOW main",
     "BODY SET main a 4 20 30 0 0",
     "STEP main 5",
     "STEP main 2",
     "QUERY BODY main b",
     "ENV DELETE main"])

add("03_func_env_crud", "functional", "Environment lifecycle and duplicate guards",
    ["ENV CREATE e1 10 20 -3 40",
     "ENV SHOW e1",
     "ENV CREATE e1 11 21 0 0",
     "ENV SHOW e1",
     "ENV DELETE e1",
     "ENV SHOW e1",
     "ENV DELETE e1",
     "ENV CREATE e1 5 5 0 0",
     "STATS e1"])

add("04_func_body_crud", "functional", "Body add, update, lookup, list, delete and recovery",
    ["ENV CREATE crud 50 50 0 0",
     "BODY ADD crud alpha 2 1 2 3 4",
     "BODY ADD crud beta 3 8 9 -5 6",
     "BODY SET crud alpha 7 10 11 0 1",
     "QUERY BODY crud alpha",
     "QUERY LIST crud id 9",
     "BODY DEL crud beta",
     "QUERY BODY crud beta",
     "BODY ADD crud beta 4 2 3 0 0",
     "QUERY LIST crud x 1"])

add("05_func_step_gravity", "functional", "Gravity and friction integration over multiple ticks",
    ["ENV CREATE w1 1000 1000 7 2500",
     "BODY ADD w1 p 5 100 100 40 0",
     "STEP w1 10",
     "QUERY BODY w1 p",
     "STEP w1 20",
     "QUERY BODY w1 p",
     "STATS w1",
     "UNDO w1 1",
     "QUERY BODY w1 p"])

add("06_func_wall_bounce", "functional", "Repeated box reflection with sign changes",
    ["ENV CREATE box 10 10 0 0",
     "BODY ADD box p 1 5 5 37 0",
     "STEP box 1",
     "QUERY BODY box p",
     "BODY SET box p 1 5 5 0 -44",
     "STEP box 1",
     "QUERY BODY box p",
     "UNDO box 1",
     "QUERY BODY box p"])

add("07_func_sort_keys", "functional", "Every deterministic list ordering and limit",
    ["ENV CREATE sort 100 100 1 100",
     "BODY ADD sort z 1 30 5 1 3",
     "BODY ADD sort a 4 10 20 -2 0",
     "BODY ADD sort m 2 20 10 5 -5",
     "QUERY LIST sort id 2",
     "QUERY LIST sort x 3",
     "QUERY LIST sort y 3",
     "QUERY LIST sort speed 3",
     "QUERY LIST sort energy 2",
     "RANK sort energy 3"])

add("08_func_ranking_ties", "functional", "Descending metrics with lexicographic tie breaking",
    ["ENV CREATE ties 100 100 0 0",
     "BODY ADD ties c 2 10 10 3 0",
     "BODY ADD ties a 2 10 10 -3 0",
     "BODY ADD ties b 2 10 10 0 3",
     "RANK ties energy 9",
     "RANK ties speed 9",
     "RANK ties mass 2",
     "BODY SET ties c 2 10 10 0 9",
     "RANK ties speed 9"])

add("09_func_range_filter", "functional", "Inclusive x-band filtering and invalid interval",
    ["ENV CREATE scan 100 100 -1 0",
     "BODY ADD scan b0 1 0 0 0 0",
     "BODY ADD scan b5 2 5 5 2 2",
     "BODY ADD scan b10 3 10 10 0 0",
     "BODY ADD scan b15 4 15 15 -2 1",
     "STEP scan 2",
     "QUERY RANGE scan 5 10",
     "QUERY RANGE scan 0 100",
     "QUERY RANGE scan 80 20",
     "QUERY RANGE scan -5 1"])

add("10_func_undo_chain", "functional", "Layered snapshot rollback and restored ordering",
    ["ENV CREATE chain 100 100 0 0",
     "BODY ADD chain a 1 1 1 1 0",
     "BODY ADD chain b 2 20 20 0 2",
     "BODY ADD chain c 3 30 30 -1 0",
     "STEP chain 2",
     "BODY DEL chain c",
     "BODY SET chain a 9 90 90 0 0",
     "UNDO chain 2",
     "QUERY LIST chain id 5",
     "UNDO chain 2",
     "QUERY LIST chain id 5",
     "UNDO chain 1",
     "STATS chain"])

add("11_func_stats_aggregates", "functional", "Aggregate totals, floor average, extrema and empty stats",
    ["ENV CREATE agg 100 100 0 0",
     "STATS agg",
     "BODY ADD agg a 2 10 20 3 4",
     "BODY ADD agg b 3 70 80 -5 -6",
     "STATS agg",
     "BODY SET agg a 4 90 10 7 1",
     "STATS agg",
     "UNDO agg 1",
     "STATS agg"])

add("12_func_cross_state", "functional", "Interleaved environments keep independent state and history",
    ["ENV CREATE left 40 40 1 100",
     "ENV CREATE right 80 80 -3 7000",
     "BODY ADD left x 2 5 5 10 0",
     "BODY ADD right y 3 60 20 -8 0",
     "STEP left 4",
     "STEP right 2",
     "UNDO left 1",
     "QUERY BODY left x",
     "QUERY BODY right y",
     "STEP left 2",
     "STATS right",
     "BODY DEL left x",
     "QUERY LIST right id 4"])

add("13_edge_empty", "boundary", "Blank and whitespace-only input exits cleanly",
    "   \n\n\t\n  \nQUIT\n")

add("14_edge_thresholds", "boundary", "Exact inclusive limits and just-outside errors",
    ["ENV CREATE lim 1 1 -1000 10000",
     "BODY ADD lim one 1 0 1 1 -1",
     "BODY ADD lim heavy 1000 1 0 0 0",
     "STEP lim 1000",
     "QUERY BODY lim one",
     "STATS lim",
     "ENV CREATE bad 0 1 0 0",
     "ENV CREATE bad2 1000001 1 0 0",
     "BODY ADD lim low 0 0 0 0 0",
     "BODY ADD lim fast 1 0 0 100001 0",
     "STEP lim 1001"])

add("15_edge_zero_neg_extremes", "boundary", "Zero coordinates, negative gravity and extreme signed velocities",
    ["ENV CREATE neg 7 9 -1000 0",
     "BODY ADD neg n0 1 0 0 -100000 -100000",
     "BODY ADD neg n1 1000 7 9 100000 100000",
     "STEP neg 1",
     "QUERY BODY neg n0",
     "QUERY BODY neg n1",
     "STEP neg 3",
     "STATS neg"])

add("16_edge_single_and_ties", "boundary", "Single-body limits, empty ranking and equal identifiers prefix order",
    ["ENV CREATE tiny 100 100 0 0",
     "RANK tiny energy 20",
     "QUERY LIST tiny id 20",
     "BODY ADD tiny aa 1 1 1 0 0",
     "QUERY BODY tiny aa",
     "RANK tiny mass 20",
     "BODY ADD tiny ab 1 1 1 0 0",
     "BODY ADD tiny a 1 1 1 0 0",
     "QUERY LIST tiny id 20",
     "STATS tiny"])

add("17_cf_early_exits", "control_flow", "Guard clauses, unknown verbs and successful recovery",
    ["BODY ADD ghost x 1 1 1 0 0",
     "ENV SHOW ghost",
     "QUERY BODY ghost x",
     "RANK ghost energy 4",
     "STEP ghost 2",
     "UNDO ghost 1",
     "WARP ghost",
     "ENV CREATE flow 20 20 0 0",
     "BODY ADD flow q 1 2 2 0 0",
     "QUERY NOPE flow",
     "QUERY BODY flow q"])

add("18_cf_loop_continue_break", "control_flow", "Long friction loops, limited scans and empty filters",
    ["ENV CREATE loops 100 100 0 10000",
     "BODY ADD loops a 1 10 10 99999 -99999",
     "BODY ADD loops b 2 20 20 0 0",
     "STEP loops 50",
     "QUERY BODY loops a",
     "QUERY LIST loops speed 1",
     "QUERY RANGE loops 90 99",
     "STEP loops 25",
     "STATS loops",
     "UNDO loops 2",
     "QUERY LIST loops energy 2"])

add("19_err_syntax_args", "error_handling", "Malformed arity, identifiers, integers and enum values",
    ["ENV",
     "ENV CREATE",
     "ENV CREATE bad-id 10 10 0 0",
     "ENV CREATE e 10 10 zero 0",
     "ENV CREATE e 10 10 0",
     "ENV CREATE e 10 10 0 0",
     "BODY ADD e",
     "BODY ADD e b x 1 1 0 0",
     "BODY ADD e b 1 -1 1 0 0",
     "BODY SET e missing 1 1 1 0 0",
     "QUERY LIST e wobble 2",
     "QUERY RANGE e 8 3",
     "RANK e energy zero",
     "STEP e 0",
     "UNDO e 0",
     "STATS e"])

add("20_err_domain_recovery", "error_handling", "Domain errors followed by valid commands and state recovery",
    ["ENV CREATE dom 10 10 0 0",
     "ENV CREATE dom 10 10 0 0",
     "BODY ADD dom b 1 1 1 0 0",
     "BODY ADD dom b 2 2 2 0 0",
     "BODY ADD dom c 1001 1 1 0 0",
     "BODY ADD dom c 1 11 1 0 0",
     "BODY DEL dom z",
     "UNDO dom 99",
     "BODY ADD dom c 2 2 2 1 -1",
     "STEP dom 2",
     "QUERY BODY dom c",
     "STATS dom"])


def build_scale_case():
    rng = random.Random(2026)
    lines = ["ENV CREATE stress 1000 800 -3 1200"]
    for index in range(40):
        mass = 1 + rng.randrange(40)
        x = rng.randrange(0, 901)
        y = rng.randrange(0, 701)
        vx = rng.randrange(-200, 201)
        vy = rng.randrange(-150, 151)
        lines.append("BODY ADD stress p{} {} {} {} {} {}".format(index, mass, x, y, vx, vy))
    for step in range(620):
        pick = rng.randrange(0, 10)
        body = "p" + str(rng.randrange(0, 40))
        if pick < 4:
            lines.append("STEP stress " + str(rng.randrange(1, 6)))
        elif pick == 4:
            lines.append("QUERY LIST stress energy 6")
        elif pick == 5:
            lines.append("RANK stress speed 5")
        elif pick == 6:
            lines.append("STATS stress")
        elif pick == 7:
            lines.append("QUERY BODY stress " + body)
        elif pick == 8:
            lines.append("UNDO stress 1")
        else:
            x = rng.randrange(0, 901)
            y = rng.randrange(0, 701)
            vx = rng.randrange(-300, 301)
            vy = rng.randrange(-300, 301)
            mass = 1 + rng.randrange(50)
            lines.append("BODY SET stress {} {} {} {} {} {}".format(body, mass, x, y, vx, vy))
    lines.append("STATS stress")
    lines.append("QUERY LIST stress energy 8")
    return lines


add("21_stress_scale", "stress", "Deterministic 600-command mixed workload", build_scale_case())


def build_churn_case():
    rng = random.Random(2027)
    lines = ["ENV CREATE churn 500 500 2 2500"]
    for index in range(20):
        lines.append("BODY ADD churn c{} 2 {} {} {} {}".format(
            index, index * 7, index * 5, index - 10, 3 - index))
    for step in range(500):
        pick = rng.randrange(0, 12)
        ident = "c" + str(rng.randrange(0, 25))
        if pick == 0:
            lines.append("BODY ADD churn {} {} {} {} {} {}".format(
                ident, 1 + rng.randrange(20), rng.randrange(0, 500),
                rng.randrange(0, 500), rng.randrange(-50, 51), rng.randrange(-50, 51)))
        elif pick in (1, 2, 3):
            lines.append("BODY SET churn {} {} {} {} {} {}".format(
                ident, 1 + rng.randrange(20), rng.randrange(0, 500),
                rng.randrange(0, 500), rng.randrange(-80, 81), rng.randrange(-80, 81)))
        elif pick == 4:
            lines.append("BODY DEL churn " + ident)
        elif pick in (5, 6, 7):
            lines.append("STEP churn " + str(1 + rng.randrange(4)))
        elif pick == 8:
            lines.append("UNDO churn " + str(1 + rng.randrange(3)))
        elif pick == 9:
            lines.append("QUERY BODY churn " + ident)
        elif pick == 10:
            lines.append("QUERY RANGE churn {} {}".format(
                rng.randrange(0, 400), rng.randrange(400, 501)))
        else:
            lines.append(rng.choice(["RANK churn energy 7", "RANK churn mass 4",
                                     "STATS churn", "QUERY LIST churn speed 5"]))
    lines.append("STATS churn")
    lines.append("UNDO churn 2")
    return lines


add("22_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn", build_churn_case())


def main():
    cases_dir = BASE / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for entry in CASES:
        in_name = entry["id"] + ".in"
        out_name = entry["id"] + ".out"
        (cases_dir / in_name).write_text(entry["content"], encoding="utf-8")
        manifest_cases.append({
            "id": entry["id"],
            "tag": entry["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 5000 if entry["tag"] == "stress" else 2000,
            "description": entry["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p284_physics_simulations",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (BASE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
