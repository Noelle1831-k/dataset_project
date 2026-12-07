"""Generate the fixed 22-case protocol corpus (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = []


def emit(case_id, tag, description, lines):
    """Write one input file and register its manifest entry."""
    name = case_id + ".in"
    (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


emit("01_smoke_basic", "smoke", "register, run, inspect, rollback", [
    "REGISTER alpha physics 2", "RUN alpha 10", "FILTER sort=score limit=3",
    "REPORT", "ROLLBACK alpha", "REPORT", "EXIT"])
emit("02_smoke_workflow", "smoke", "cross-command workflow with removal", [
    "REGISTER bio1 biology 3", "REGISTER ast1 astronomy 2", "RUN bio1 12",
    "RUN ast1 9", "UPDATE ast1 5", "FILTER status=ACTIVE sort=score",
    "REMOVE bio1", "FILTER status=REMOVED", "REPORT", "EXIT"])
emit("03_func_register", "functional", "field-specific registration and lookup", [
    "REGISTER chem1 chemistry 4", "REGISTER geo1 geology 1",
    "REGISTER bio2 biology 5", "RUN chem1 7", "FILTER field=chemistry",
    "FILTER field=geology", "REPORT", "EXIT"])
emit("04_func_run_threshold", "functional", "run score accumulation to verification", [
    "REGISTER exact astronomy 4", "RUN exact 199", "FILTER sort=id",
    "RUN exact 1", "FILTER sort=id", "RUN exact 1", "REPORT", "EXIT"])
emit("05_func_update_remove", "functional", "update no-op, removal, and restoration", [
    "REGISTER mutate physics 1", "UPDATE mutate 3", "UPDATE mutate 3",
    "RUN mutate 10", "REMOVE mutate", "ROLLBACK mutate", "FILTER sort=id",
    "RUN mutate 2", "ROLLBACK mutate", "REPORT", "EXIT"])
emit("06_func_filter_sort", "functional", "filter/sort/limit combinations", [
    "REGISTER s1 physics 3", "REGISTER s2 biology 5", "REGISTER s3 astronomy 2",
    "REGISTER s4 chemistry 1", "RUN s1 8", "RUN s2 15", "RUN s3 7",
    "RUN s4 20", "FILTER sort=score limit=4", "FILTER field=physics sort=id",
    "FILTER min=300 sort=score limit=2", "FILTER status=OPEN", "EXIT"])
emit("07_func_rollback_chain", "functional", "successive rollback snapshots and exhaustion", [
    "REGISTER chain astronomy 1", "RUN chain 10", "UPDATE chain 3",
    "RUN chain 20", "ROLLBACK chain", "FILTER sort=id", "ROLLBACK chain",
    "FILTER sort=id", "ROLLBACK chain", "ROLLBACK chain", "REPORT", "EXIT"])
emit("08_func_report", "functional", "integer mean, median, p90, and outlier rollup", [
    "REGISTER m1 astronomy 5", "REGISTER m2 physics 4", "REGISTER m3 biology 2",
    "REGISTER m4 geology 1", "REGISTER m5 chemistry 3", "RUN m1 20",
    "RUN m2 30", "RUN m3 1", "RUN m4 5", "RUN m5 12", "REPORT",
    "FILTER sort=score", "EXIT"])
emit("09_func_tie_break", "functional", "equal scores resolve by ascending id", [
    "REGISTER z9 biology 2", "REGISTER a1 biology 2", "REGISTER m5 biology 2",
    "RUN z9 10", "RUN a1 10", "RUN m5 10", "FILTER sort=score limit=50",
    "FILTER sort=id", "EXIT"])
emit("10_func_cross_state", "functional", "verified/removed transitions and rollback", [
    "REGISTER c1 physics 2", "RUN c1 40", "UPDATE c1 4", "RUN c1 20",
    "FILTER sort=id", "REMOVE c1", "FILTER status=REMOVED", "ROLLBACK c1",
    "RUN c1 30", "REMOVE c1", "ROLLBACK c1", "REPORT", "EXIT"])
emit("11_func_filter_ranges", "functional", "minimum score, field, status, and limits", [
    "REGISTER f1 physics 1", "REGISTER f2 physics 2", "REGISTER f3 physics 3",
    "REGISTER f4 chemistry 4", "RUN f1 10", "RUN f2 20", "RUN f3 30",
    "RUN f4 40", "FILTER field=physics min=150 sort=score limit=2",
    "FILTER min=250", "FILTER status=OPEN", "FILTER status=ACTIVE field=chemistry",
    "FILTER sort=id limit=3", "EXIT"])
emit("12_edge_empty", "boundary", "empty registry and blank-line handling", [
    "", "FILTER", "", "REPORT", "FILTER field=physics status=VERIFIED", "EXIT"])
emit("13_edge_thresholds", "boundary", "exact 2000 verification and tier endpoints", [
    "REGISTER t1 astronomy 4", "RUN t1 199", "RUN t1 1", "RUN t1 1",
    "REGISTER t2 geology 1", "RUN t2 200", "REGISTER t3 physics 5",
    "RUN t3 200", "REPORT", "EXIT"])
emit("14_edge_zero_neg_extremes", "boundary", "zero, negative, and oversized scalars", [
    "REGISTER z physics 1", "RUN z 0", "RUN z -5", "RUN z 201",
    "UPDATE z 0", "UPDATE z 6", "FILTER min=-1", "FILTER limit=0",
    "FILTER limit=51", "RUN z 1", "REGISTER neg biology 1", "RUN neg 200",
    "RUN neg 200", "RUN neg 200", "RUN neg 200", "RUN neg 200",
    "RUN neg 200", "RUN neg 200", "RUN neg 200", "RUN neg 200", "REPORT", "EXIT"])
emit("15_edge_single_ties", "boundary", "single-element metrics and duplicate scores", [
    "REGISTER solo geology 5", "RUN solo 1", "FILTER sort=score",
    "REGISTER b1 biology 4", "REGISTER b2 biology 4", "RUN b1 3",
    "RUN b2 3", "FILTER sort=score", "FILTER sort=id", "FILTER limit=1", "EXIT"])
emit("16_edge_limit_bounds", "boundary", "limit boundaries and empty range results", [
    "REGISTER k1 geology 1", "REGISTER k2 biology 1", "REGISTER k3 physics 1",
    "REGISTER k4 chemistry 1", "REGISTER k5 astronomy 1", "REGISTER k6 geology 3",
    "REGISTER k7 biology 3", "REGISTER k8 physics 3", "RUN k1 10", "RUN k2 20",
    "RUN k3 30", "RUN k4 40", "RUN k5 50", "RUN k6 60", "RUN k7 70",
    "RUN k8 80", "FILTER limit=1", "FILTER limit=50", "FILTER min=999999",
    "FILTER status=VERIFIED", "EXIT"])
emit("17_cf_early_exits", "control_flow", "EXIT short-circuits trailing commands", [
    "NOPE", "REGISTER q1 physics 1", "EXIT", "REGISTER q2 physics 2", "RUN q1 10"])
emit("18_cf_loop_continue_break", "control_flow", "guard clauses, recovery, and QUIT", [
    "", "FROB", "REGISTER a physics 1", "RUN a x", "FILTER bad=1", "",
    "RUN a 5", "UPDATE a 2", "REMOVE a", "ROLLBACK a", "FILTER sort=id",
    "REPORT", "QUIT"])
emit("19_err_syntax_args", "error_handling", "bad ids, arities, numbers, keys, and command", [
    "REGISTER 9bad physics 1", "REGISTER ok1 physics", "REGISTER ok2 physics 0",
    "REGISTER ok3 physics 6", "REGISTER ok4 wrong 2", "UPDATE ok1",
    "RUN ok1 two", "FILTER duplicate=1", "FILTER sort=score sort=id",
    "FILTER foo=bar", "BOGUS", "REGISTER good physics 2", "EXIT"])
emit("20_err_domain_recovery", "error_handling", "missing, duplicate, state, and empty errors recover", [
    "RUN ghost 5", "REGISTER d1 biology 2", "REGISTER d1 chemistry 2",
    "RUN d1 1", "UPDATE d1 2", "RUN d1 200", "RUN d1 1", "REMOVE d1",
    "REMOVE d1", "ROLLBACK d1", "ROLLBACK d1", "FILTER sort=id", "REPORT", "EXIT"])

FIELDS = ["physics", "chemistry", "biology", "astronomy", "geology"]
STATUSES = ["OPEN", "ACTIVE", "VERIFIED", "REMOVED"]
scale = []
for index in range(50):
    scale.append("REGISTER x%02d %s %d" % (index, FIELDS[index % 5], 1 + index % 5))
for _ in range(430):
    index = RNG.randrange(50)
    scale.append("RUN x%02d %d" % (index, RNG.randint(1, 45)))
for _ in range(30):
    index = RNG.randrange(50)
    scale.append("UPDATE x%02d %d" % (index, RNG.randint(1, 5)))
for _ in range(45):
    parts = ["FILTER"]
    if RNG.random() < 0.5:
        parts.append("field=" + RNG.choice(FIELDS))
    if RNG.random() < 0.4:
        parts.append("status=" + RNG.choice(STATUSES))
    parts.append("sort=" + RNG.choice(["score", "id"]))
    parts.append("limit=" + str(RNG.randint(1, 20)))
    scale.append(" ".join(parts))
for _ in range(20):
    index = RNG.randrange(50)
    scale.append("ROLLBACK x%02d" % index)
for _ in range(15):
    scale.append("REPORT")
scale.append("EXIT")
emit("21_stress_scale", "stress", "500-plus mixed operations across 50 experiments", scale)

churn = []
for index in range(8):
    churn.append("REGISTER c%02d %s %d" % (index, FIELDS[index % 5], 1 + index % 5))
for _ in range(330):
    action = RNG.choices(
        ["RUN", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "REPORT", "REGISTER"],
        weights=[34, 18, 12, 16, 12, 5, 3], k=1)[0]
    index = RNG.randrange(8)
    if action == "RUN":
        churn.append("RUN c%02d %d" % (index, RNG.randint(1, 50)))
    elif action == "UPDATE":
        churn.append("UPDATE c%02d %d" % (index, RNG.randint(1, 5)))
    elif action == "REMOVE":
        churn.append("REMOVE c%02d" % index)
    elif action == "ROLLBACK":
        churn.append("ROLLBACK c%02d" % index)
    elif action == "FILTER":
        churn.append("FILTER field=%s sort=%s limit=%d" % (
            FIELDS[RNG.randrange(5)], RNG.choice(["score", "id"]), RNG.randint(1, 10)))
    elif action == "REPORT":
        churn.append("REPORT")
    else:
        churn.append("REGISTER n%02d %s %d" % (
            RNG.randrange(4), FIELDS[RNG.randrange(5)], RNG.randint(1, 5)))
churn.append("EXIT")
emit("22_stress_adversarial_churn", "stress", "interleaved mutation, rollback, and query churn", churn)

manifest = {
    "schema_version": "2.0",
    "task_id": "p154_science_discovery",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": MANIFEST,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(MANIFEST), "cases")
