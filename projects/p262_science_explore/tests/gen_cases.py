"""Generate the deterministic semantic-preservation corpus for Science Explore."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = {"schema_version": "2.0", "task_id": "p262_science_explore",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def emit(case_id, tag, description, text):
    """Persist one input file and its manifest descriptor."""
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id, "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0, "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "Add, rank and query a small lab.",
     "ADD A PHYS 10 80\nADD B CHEM 20 90\nSTATS\nRANK ALL 2\nQUERY ALL 70 100\nQUIT")
emit("02_smoke_workflow", "smoke", "Create, simulate, update, delete and undo.",
     "ADD X BIO 5 70\nRUN X 20\nSET X 7 75\nQUERY ALL 0 100\nDEL X\nUNDO\nSTATS")

emit("03_func_add_update", "functional", "Update budgets and quality in place.",
     "ADD A PHYS 100 50\nADD B CHEM 200 60\nSET A 80 90\nSET B 0 100\n"
     "QUERY CHEM 0 100000\nSTATS")
emit("04_func_delete_undo", "functional", "Restore deleted records through undo.",
     "ADD A PHYS 10 40\nRUN A 3\nDEL A\nUNDO\nDEL A\nUNDO\nSTATS")
emit("05_func_run_math", "functional", "Exercise integer simulation outputs.",
     "ADD A PHYS 0 0\nADD B CHEM 90 80\nADD C BIO 100000 100\n"
     "RUN A 1\nRUN B 1000\nRUN C 7\nRUN B 2\nSTATS")
emit("06_func_query_filters", "functional", "Filter by field, quality and cost boundaries.",
     "ADD z BIO 40 65\nADD a PHYS 10 65\nADD m CHEM 20 90\n"
     "QUERY ALL 65 40\nQUERY PHYS 0 100000\nQUERY BIO 66 100\nQUERY ALL 101 0")
emit("07_func_rank_ties", "functional", "Multi-key tie breaking by cost then id.",
     "ADD c PHYS 120 90\nADD b CHEM 100 90\nADD a BIO 100 90\n"
     "ADD d PHYS 300 92\nRANK ALL 3\nRANK PHYS 5")
emit("08_func_stats", "functional", "Counters, floor mean and leading record.",
     "ADD k1 PHYS 5 71\nADD k2 CHEM 8 70\nADD k3 BIO 2 71\nRUN k1 9\nRUN k2 4\nSTATS")
emit("09_func_undo_chain", "functional", "Several inverse transitions in sequence.",
     "ADD A PHYS 10 50\nSET A 20 60\nRUN A 5\nDEL A\nUNDO\nUNDO\nUNDO\n"
     "QUERY ALL 0 100000\nSTATS")
emit("10_func_cross_state", "functional", "State shared across all command families.",
     "ADD q1 BIO 33 77\nADD q2 BIO 44 77\nRUN q2 12\nRANK BIO 2\nQUERY BIO 70 40\n"
     "SET q1 35 79\nSTATS\nDEL q2\nUNDO\nRANK ALL 3")

emit("11_edge_empty", "boundary", "Empty and whitespace-only input.",
     "\n   \n\t\n\n")
emit("12_edge_thresholds", "boundary", "Exact accepted and rejected thresholds.",
     "ADD lo PHYS 0 0\nADD hi CHEM 100000 100\nADD q0 BIO 0 0\n"
     "QUERY ALL 0 0\nQUERY ALL 100 100000\nRANK ALL 1\n"
     "RUN lo 1\nRUN hi 1000\nSTATS")
emit("13_edge_zero_neg_extremes", "boundary", "Zero costs, zero quality and negative scores.",
     "ADD z0 PHYS 0 0\nADD z1 PHYS 100000 0\nADD z2 CHEM 0 1\n"
     "RANK ALL 10\nRUN z0 1000\nRUN z1 1\nRUN z2 1\nSTATS")
emit("14_edge_single_and_ties", "boundary", "One survivor after deletions and exact ties.",
     "ADD t1 BIO 10 80\nADD t2 BIO 10 80\nADD t3 BIO 10 80\nDEL t2\n"
     "RANK BIO 9\nQUERY BIO 80 10\nSTATS")

emit("15_cf_early_exits", "control_flow", "QUIT stops while later lines remain.",
     "ADD a PHYS 1 1\nQUIT\nADD b CHEM 2 2\nSTATS")
emit("16_cf_loop_continue_break", "control_flow", "Repeated filters, empty matches and recovery.",
     "ADD a PHYS 1 10\nADD b PHYS 2 20\nADD c CHEM 3 30\nADD d BIO 4 40\n"
     "QUERY PHYS 11 100\nQUERY ALL 0 1\nQUERY ALL 99 100\n"
     "RANK PHYS 1\nRANK CHEM 3\nSTATS")

emit("17_err_syntax_args", "error_handling", "Malformed arity and command spellings.",
     "ADD\nADD a PHYS 1\nRUN a\nRUN a 2 extra\nUNDO now\nQUIT extra\nNOPE\n"
     "STATS")
emit("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery.",
     "ADD a UNKNOWN 1 2\nADD a PHYS -1 2\nADD a PHYS 1 101\n"
     "ADD a PHYS 1 50\nADD a PHYS 2 51\nSET missing 1 2\nDEL missing\nUNDO\n"
     "ADD b BIO 0 0\nQUERY BIO 0 0\nSTATS")

rng = random.Random(2026)
scale = []
next_id = 0
pool = ["S%03d" % i for i in range(70)]
for step in range(650):
    pick = rng.randrange(100)
    if next_id < len(pool) and (step < 70 or pick < 10):
        scale.append("ADD %s %s %d %d" % (pool[next_id],
                     ("PHYS", "CHEM", "BIO")[next_id % 3],
                     rng.randrange(0, 5000), rng.randrange(0, 101)))
        next_id += 1
    elif pick < 26:
        scale.append("SET %s %d %d" % (rng.choice(pool), rng.randrange(0, 5000),
                     rng.randrange(0, 101)))
    elif pick < 35:
        scale.append("DEL " + rng.choice(pool))
    elif pick < 55:
        scale.append("RUN %s %d" % (rng.choice(pool), rng.randrange(1, 1001)))
    elif pick < 62:
        scale.append("UNDO")
    elif pick < 80:
        scale.append("QUERY %s %d %d" % (rng.choice(("ALL", "PHYS", "CHEM", "BIO")),
                     rng.randrange(0, 101), rng.randrange(0, 5000)))
    elif pick < 94:
        scale.append("RANK %s %d" % (rng.choice(("ALL", "PHYS", "CHEM", "BIO")),
                     rng.randrange(1, 20)))
    else:
        scale.append("STATS")
emit("19_stress_scale", "stress", "650 deterministic mixed operations.", "\n".join(scale))

churn = []
next_c = 0
cpool = ["C%03d" % i for i in range(30)]
for step in range(500):
    pick = rng.randrange(100)
    if next_c < len(cpool) and (step < 30 or pick < 9):
        churn.append("ADD %s %s %d %d" % (cpool[next_c],
                      ("BIO", "PHYS", "CHEM")[next_c % 3],
                      rng.randrange(0, 500), rng.randrange(0, 101)))
        next_c += 1
    elif pick < 28:
        churn.append("RUN %s %d" % (rng.choice(cpool), rng.randrange(1, 1001)))
    elif pick < 42:
        churn.append("DEL " + rng.choice(cpool))
    elif pick < 58:
        churn.append("UNDO")
    elif pick < 76:
        churn.append("SET %s %d %d" % (rng.choice(cpool), rng.randrange(0, 500),
                     rng.randrange(0, 101)))
    elif pick < 92:
        churn.append("RANK ALL %d" % rng.randrange(1, 12))
    else:
        churn.append("QUERY ALL 40 400")
emit("20_stress_adversarial_churn", "stress", "500 churn operations with undo and scans.",
     "\n".join(churn))

(ROOT / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST["cases"]), "cases")
