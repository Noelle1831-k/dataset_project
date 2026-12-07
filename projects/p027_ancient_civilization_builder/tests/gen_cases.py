import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(2026)

SPECS = []


def add(cid, tag, desc, text):
    SPECS.append((cid, tag, desc, text))


def build_house(n=1, workers=2):
    return "\n".join("BUILD HOUSE %d" % workers for _ in range(n))


add("01_smoke_basic", "smoke", "initialize, build three kinds, list and stats",
    "INIT 200 100 40\nBUILD HOUSE 3\nBUILD TEMPLE 2\nBUILD MARKET 5\nLIST\nSTATS\nQUIT\n")

add("02_smoke_workflow", "smoke", "build, advance ticks, upgrade, rank",
    "INIT 300 120 60\nBUILD HOUSE 4\nBUILD MARKET 6\nBUILD TEMPLE 1\nSTEP 3\n"
    "UPGRADE 2\nRANK 3\nSTATS\nQUIT\n")

add("03_func_build_costs", "functional", "cost deduction and resource rejection per kind",
    "INIT 60 40 5\nBUILD TEMPLE 1\nBUILD HOUSE 2\nBUILD MARKET 1\nLIST ALL\n"
    "BUILD TEMPLE 1\nBUILD HOUSE 0\nLIST ALL\nSTATS\nQUIT\n")

add("04_func_upgrade_chain", "functional", "upgrade costs scale with level up to five",
    "INIT 400 50 0\nBUILD MARKET 2\nUPGRADE 1\nUPGRADE 1\nUPGRADE 1\nUPGRADE 1\n"
    "UPGRADE 1\nLIST\nSTATS\nQUIT\n")

add("05_func_raze_semantics", "functional", "razed structures stop producing and filtering",
    "INIT 250 100 30\nBUILD HOUSE 5\nBUILD HOUSE 1\nBUILD TEMPLE 4\nRAZE 1\n"
    "LIST\nLIST ALL\nSTEP 4\nSTATS\nUPGRADE 1\nRANK 5\nQUIT\n")

add("06_func_step_income", "functional", "per-kind income and food consumption",
    "INIT 200 100 20\nBUILD HOUSE 10\nBUILD MARKET 4\nBUILD TEMPLE 3\nSTEP 1\n"
    "STEP 2\nSTATS\nSTEP 7\nSTATS\nQUIT\n")

add("07_func_golden_age", "functional", "faith doubles on every fifth tick",
    "INIT 300 200 10\nBUILD TEMPLE 6\nSTEP 5\nSTATS\nSTEP 5\nSTATS\nSTEP 5\nSTATS\nQUIT\n")

add("08_func_undo_stack", "functional", "undo replays build upgrade raze and step",
    "INIT 300 150 40\nBUILD HOUSE 2\nUPGRADE 1\nBUILD TEMPLE 3\nSTEP 6\nRAZE 1\n"
    "STATS\nUNDO\nSTATS\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\nUNDO\nSTATS\nQUIT\n")

add("09_func_rank_ties", "functional", "ranking ties break by ascending id",
    "INIT 400 100 40\nBUILD HOUSE 2\nBUILD HOUSE 2\nBUILD HOUSE 2\nBUILD MARKET 4\n"
    "BUILD TEMPLE 1\nSTEP 1\nRANK 10\nRANK 2\nSTATS\nQUIT\n")

add("10_func_list_order", "functional", "list ordering and id monotonicity after raze",
    "INIT 300 100 30\nBUILD HOUSE 1\nBUILD TEMPLE 1\nBUILD MARKET 1\nRAZE 2\n"
    "BUILD HOUSE 3\nLIST\nLIST ALL\nRANK 6\nSTATS\nQUIT\n")

add("11_edge_empty", "boundary", "blank lines and whitespace are ignored",
    "\n   \n\t\n\n   \n\n")

add("12_edge_thresholds", "boundary", "exact step and level boundaries",
    "INIT 200 100 10\nBUILD HOUSE 1\nSTEP 1\nSTEP 100\nSTATS\nRAZE 1\nUNDO\n"
    "STEP 100\nSTATS\nQUIT\n")

add("13_edge_zero_neg_extremes", "boundary", "zero resources, negative args, extreme workers",
    "INIT 0 0 0\nBUILD HOUSE 0\nBUILD TEMPLE 1\nSTEP 1\nSTATS\n"
    "BUILD HOUSE -3\nSTEP -1\nINIT 1000000 1000000 1000000\nBUILD HOUSE 99\n"
    "BUILD MARKET 99\nSTEP 100\nSTATS\nQUIT\n")

add("14_edge_single_and_ties", "boundary", "single structure and identical scores",
    "INIT 100 20 0\nBUILD HOUSE 0\nLIST\nRANK 1\nSTATS\nRAZE 1\nLIST\nRANK 3\n"
    "STATS\nUNDO\nRANK 100\nQUIT\n")

add("15_cf_early_exits", "control_flow", "guard clauses reject commands before INIT",
    "STATS\nLIST\nBUILD HOUSE 1\nSTEP 5\nUNDO\nRANK 2\n\nINIT 120 60 20\nBUILD TEMPLE 2\n"
    "QUIT\nBUILD HOUSE 1\n")

add("16_cf_loop_continue_break", "control_flow", "loops skip inactive structures mid-list",
    "INIT 400 200 40\nBUILD HOUSE 2\nBUILD MARKET 2\nBUILD TEMPLE 2\nBUILD HOUSE 2\n"
    "RAZE 2\nRAZE 4\nSTEP 9\nRANK 4\nLIST ALL\nSTEP 1\nSTATS\nQUIT\n")

add("17_err_syntax_args", "error_handling", "bad arity, bad numbers, bad kind then recovery",
    "INIT 100\nINIT 100 50\nINIT x 5 5\nINIT 100 50 20 1\nBUILD\nBUILD HOUSE\n"
    "BUILD CASTLE 2\nBUILD HOUSE two\nUPGRADE\nUPGRADE x\nRAZE\nSTEP\nSTEP 0\n"
    "RANK\nRANK 0\nLIST EXTRA\nSTATS EXTRA\nNOPE\nINIT 100 50 20\nBUILD HOUSE 2\n"
    "LIST\nSTATS\nQUIT\n")

add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
    "INIT 10 10 0\nBUILD HOUSE 1\nUPGRADE 1\nBUILD TEMPLE 1\nSTEP 1\nUPGRADE 9\n"
    "RAZE 9\nUNDO\nUNDO\nUNDO\nINIT 300 100 40\nBUILD HOUSE 2\nUPGRADE 1\n"
    "RAZE 1\nRAZE 1\nUPGRADE 1\nLIST ALL\nSTATS\nQUIT\n")

add("19_stress_scale", "stress", "hundreds of deterministic build step rank cycles",
    "INIT 500000 200000 50000\n" + build_house(40, 5) + "\n" +
    "\n".join("STEP %d" % (i % 17 + 1) for i in range(120)) + "\n" +
    "\n".join("UPGRADE %d" % (i % 40 + 1) for i in range(120)) + "\n" +
    "\n".join("RANK %d" % (i % 9 + 1) for i in range(60)) + "\n" +
    "STATS\nLIST ALL\nQUIT\n")

churn = ["INIT 4000 2000 800"]
ids = []
next_id = 1
for i in range(360):
    action = RNG.randint(0, 9)
    if action <= 2:
        kind = RNG.choice(["HOUSE", "TEMPLE", "MARKET"])
        churn.append("BUILD %s %d" % (kind, RNG.randint(0, 9)))
        ids.append(next_id)
        next_id += 1
    elif action <= 4 and ids:
        churn.append("UPGRADE %d" % RNG.choice(ids))
    elif action <= 6 and ids:
        churn.append("RAZE %d" % RNG.choice(ids))
    elif action <= 8:
        churn.append("STEP %d" % RNG.randint(1, 12))
    else:
        churn.append(RNG.choice(["UNDO", "RANK %d" % RNG.randint(1, 8), "LIST ALL", "STATS"]))
churn.append("STATS")
churn.append("QUIT")
add("20_stress_adversarial_churn", "stress", "interleaved build upgrade raze undo and queries",
    "\n".join(churn) + "\n")


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p027_ancient_civilization_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc, text in SPECS:
        in_path = os.path.join(CASES, cid + ".in")
        with open(in_path, "w") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    with open(os.path.join(HERE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(SPECS))


if __name__ == "__main__":
    main()
