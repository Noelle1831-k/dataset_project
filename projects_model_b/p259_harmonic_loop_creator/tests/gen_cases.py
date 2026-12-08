"""Generate the deterministic 20-case Model-B protocol suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
QUALITIES = ("maj", "min", "dim", "aug", "sus")
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
ENTRIES = []


def add(case_id, tag, description, lines):
    """Persist one input file and append its manifest descriptor."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(text, encoding="utf-8")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + path.name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", "Create, write, report, scan, and exit cleanly.", [
    "CREATE l1 120 0", "SET l1 0 0 maj 4", "SET l1 1 5 min 8",
    "REPORT l1", "FILTER maj 4 4", "EXIT",
])
add("02_smoke_workflow", "smoke", "Two loops, ranking, removal, and report.", [
    "CREATE alpha 90 2", "SET alpha 0 2 sus 3", "SET alpha 1 7 min 5",
    "CREATE beta 140 9", "SET beta 4 9 aug 6", "LEADERBOARD 3",
    "REMOVE alpha 1", "REPORT alpha", "QUIT",
])
add("03_func_create_report", "functional", "Create tonal metadata and report dense policy.", [
    "CREATE c1 200 11", "SET c1 0 11 maj 8", "SET c1 2 0 dim 9",
    "SET c1 4 4 aug 10", "SET c1 6 7 aug 2", "REPORT c1",
    "CREATE c2 60 5", "SET c2 31 10 sus 16", "REPORT c2", "LEADERBOARD 2",
])
add("04_func_set_update", "functional", "SET replaces an existing slot without losing history.", [
    "CREATE u1 100 3", "SET u1 0 3 maj 4", "REPORT u1",
    "SET u1 0 3 dim 2", "SET u1 1 7 aug 2", "REPORT u1",
    "ROLLBACK u1 1", "REPORT u1", "LEADERBOARD 1",
])
add("05_func_remove", "functional", "Remove populated and absent slots, then recover.", [
    "CREATE r1 80 1", "SET r1 0 0 maj 4", "SET r1 1 4 min 4",
    "REMOVE r1 0", "REMOVE r1 0", "REPORT r1", "FILTER min 4 4", "EXIT",
])
add("06_func_filter_ranges", "functional", "Inclusive scans across quality and beat ranges.", [
    "CREATE f1 120 2", "SET f1 0 0 maj 1", "SET f1 1 3 min 2",
    "SET f1 2 6 dim 4", "CREATE f2 150 8", "SET f2 0 9 aug 4",
    "SET f2 1 10 sus 7", "FILTER maj 0 16", "FILTER dim 4 4",
    "FILTER aug 3 4", "FILTER sus 0 6", "FILTER min 2 2",
])
add("07_func_rollback_single", "functional", "One-step rollback and exhaustion path.", [
    "CREATE b1 110 4", "SET b1 0 0 maj 4", "SET b1 1 5 min 6",
    "SET b1 2 10 sus 3", "ROLLBACK b1 1", "REPORT b1",
    "ROLLBACK b1 2", "REPORT b1", "ROLLBACK b1 1", "REPORT b1",
])
add("08_func_rollback_chain", "functional", "Multi-step replay reaches an older snapshot.", [
    "CREATE b2 95 7", "SET b2 0 7 maj 4", "SET b2 1 2 min 4",
    "REMOVE b2 0", "ROLLBACK b2 2", "REPORT b2",
    "ROLLBACK b2 1", "REPORT b2", "FILTER min 4 4", "LEADERBOARD 2",
])
add("09_func_leaderboard_ties", "functional", "Equal scores sort by loop identifier, then rank.", [
    "CREATE tie_b 100 4", "CREATE tie_a 100 4", "CREATE top 120 9",
    "SET tie_b 0 0 maj 4", "SET tie_a 0 0 maj 4",
    "SET top 0 9 min 5", "SET top 1 10 sus 3",
    "LEADERBOARD 5", "LEADERBOARD 2", "REPORT tie_a",
])
add("10_func_cross_state", "functional", "Interleaved writes, scans, ranking, and reports.", [
    "CREATE g1 130 0", "CREATE g2 70 6", "SET g1 0 0 maj 3",
    "SET g2 7 6 min 9", "REPORT g2", "SET g1 1 1 aug 5",
    "FILTER aug 0 16", "LEADERBOARD 2", "REMOVE g2 7",
    "REPORT g2", "ROLLBACK g1 1", "REPORT g1",
])
add("11_edge_empty", "boundary", "Empty registry queries and blank lines stay valid.", [
    "", "   ", "FILTER maj 0 16", "LEADERBOARD 5", "REPORT ghost",
    "", "LEADERBOARD 1", "FILTER dim 16 16", "",
])
add("12_edge_thresholds", "boundary", "Inclusive beat bounds and density threshold sweep.", [
    "CREATE t32 20 0", "SET t32 0 0 maj 10", "SET t32 1 0 min 10",
    "SET t32 2 0 sus 12", "REPORT t32", "CREATE t33 20 0",
    "SET t33 0 0 maj 11", "SET t33 1 0 min 11",
    "SET t33 2 0 sus 11", "REPORT t33", "CREATE aug2 90 1",
    "SET aug2 0 1 aug 1", "REPORT aug2", "SET aug2 1 2 aug 1",
    "REPORT aug2", "FILTER maj 1 1", "FILTER sus 16 16",
    "FILTER maj 10 12", "FILTER maj 13 16",
])
add("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and upper-bound rejection sweeps.", [
    "CREATE z 19 0", "CREATE z 301 12", "CREATE z 20 0", "CREATE z 300 11",
    "SET z -1 0 maj 4", "SET z 32 0 maj 4", "SET z 0 -1 maj 4",
    "SET z 0 12 maj 4", "SET z 0 0 bad 4", "SET z 0 0 maj 0",
    "SET z 0 0 maj 17", "ROLLBACK z 0", "ROLLBACK z 65", "LEADERBOARD 0",
    "FILTER maj -1 16", "FILTER maj 0 17", "FILTER maj 9 3",
    "SET z 31 11 aug 16", "REPORT z", "FILTER aug 16 16",
])
add("14_edge_single_and_ties", "boundary", "Single-event median, percentile, and score tie.", [
    "CREATE s1 100 2", "CREATE s2 100 2", "SET s1 0 0 sus 7",
    "SET s2 0 0 sus 7", "REPORT s1", "REPORT s2", "LEADERBOARD 3",
    "SET s1 1 1 maj 1", "REPORT s1", "FILTER sus 7 7",
])
add("15_cf_early_exits", "control_flow", "Blank-line continue and QUIT short-circuits trailing input.", [
    "", "CREATE q1 100 0", "", "SET q1 0 0 maj 4", "   ",
    "REPORT q1", "", "QUIT", "CREATE never 90 0", "SET never 0 0 maj 4",
])
add("16_cf_loop_continue_break", "control_flow", "Error recovery, guard branches, and filter NONE path.", [
    "BOGUS", "CREATE loop 100 0", "SET loop 0 0 maj 0", "",
    "SET loop 0 0 maj 4", "SET loop 1 1 min 2", "FILTER dim 0 16",
    "REPORT loop", "REMOVE loop 9", "REMOVE loop 0", "REPORT loop",
    "FILTER min 0 16", "EXIT",
])
add("17_err_syntax_args", "error_handling", "Syntax, arity, type, identifier, and range rejects.", [
    "CREATE", "CREATE x 100", "CREATE x 100 0 extra", "CREATE Bad 100 0",
    "CREATE 9x 100 0", "CREATE x nope 0", "SET x 0 0 maj",
    "SET x a 0 maj 4", "SET x 0 z maj 4", "SET x 0 0 major 4",
    "SET x 0 0 maj 4x", "REMOVE x", "ROLLBACK x", "FILTER maj 0",
    "LEADERBOARD", "REPORT", "UNKNOWN 1 2", "EXIT extra",
])
add("18_err_domain_recovery", "error_handling", "Domain failures followed by successful recovery.", [
    "CREATE d1 100 0", "CREATE d1 120 1", "SET missing 0 0 maj 4",
    "REMOVE missing 0", "ROLLBACK missing 1", "REPORT d1",
    "ROLLBACK d1 1", "REMOVE d1 0", "SET d1 0 0 maj 4",
    "REMOVE d1 0", "ROLLBACK d1 1", "REPORT d1", "FILTER maj 4 4",
    "LEADERBOARD 3", "CREATE d2 80 2", "SET d2 4 4 min 6",
    "ROLLBACK d2 3", "REPORT d2", "FILTER min 6 6",
])
scale = [
    "CREATE s1 100 0", "CREATE s2 120 1", "CREATE s3 140 2",
    "CREATE s4 160 3", "CREATE s5 180 4", "CREATE s6 200 5",
]
stress = []
for index in range(600):
    loop_id = "s{}".format(index % 6 + 1)
    slot = (index * 7) % 16
    degree = (index * 5) % 12
    quality = QUALITIES[(index * 3) % len(QUALITIES)]
    beats = index % 16 + 1
    stress.append("SET {} {} {} {} {}".format(loop_id, slot, degree, quality, beats))
    if index % 100 == 99:
        stress.append("REPORT {}".format(loop_id))
stress += ["FILTER aug 4 12", "LEADERBOARD 3", "EXIT"]
stress = scale + stress
add("19_stress_scale", "stress", "Deterministic 600-write workload.", stress)

churn = ["CREATE c{} 100 0".format(i) for i in range(1, 9)]
for index in range(700):
    loop_id = "c{}".format(RNG.randint(1, 8))
    action = RNG.randrange(10)
    if action <= 3:
        churn.append("SET {} {} {} {} {}".format(
            loop_id, RNG.randrange(0, 16), RNG.randrange(0, 12),
            RNG.choice(QUALITIES), RNG.randrange(1, 17)))
    elif action == 4:
        churn.append("REMOVE {} {}".format(loop_id, RNG.randrange(0, 16)))
    elif action == 5:
        churn.append("ROLLBACK {} {}".format(loop_id, RNG.randrange(1, 5)))
    elif action == 6:
        churn.append("REPORT {}".format(loop_id))
    elif action == 7:
        churn.append("FILTER {} {} {}".format(
            RNG.choice(QUALITIES), RNG.randrange(0, 8), RNG.randrange(8, 17)))
    elif action == 8:
        churn.append("LEADERBOARD {}".format(RNG.randrange(1, 9)))
    else:
        churn.append("CREATE {} {} {}".format(
            loop_id, RNG.randrange(20, 301), RNG.randrange(0, 12)))
churn.append("LEADERBOARD 8")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", "Interleaved churn workload.", churn)


def rewrite_stress_entries():
    """Keep generated descriptions concise and deterministic after row counts."""
    for entry in ENTRIES:
        if entry["id"] == "19_stress_scale":
            entry["description"] = "Deterministic 600-write workload with periodic reports and scans."
        if entry["id"] == "20_stress_adversarial_churn":
            entry["description"] = "Seven-hundred-row interleaved create, write, rollback, and query churn."


rewrite_stress_entries()
manifest = {
    "schema_version": "2.0",
    "task_id": "p259_harmonic_loop_creator",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(ENTRIES)))
