import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
RNG = random.Random(2026)
CASES = []


def add_case(case_id, tag, description, lines):
    body = "\n".join(lines)
    if body:
        body += "\n"
    os.makedirs(CASES_DIR, exist_ok=True)
    in_name = case_id + ".in"
    with open(os.path.join(CASES_DIR, in_name), "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + in_name,
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add_case("01_smoke_basic", "smoke", "Initialize, add prospects, query, rank, sign, and inspect stats.", [
    "INIT 50000 4",
    "ADD a1 Ava guard 70 85 1200",
    "ADD b2 Ben forward 65 90 900",
    "ADD c3 Cy center 80 80 1500",
    "QUERY * 60 2000",
    "RANK 3",
    "SIGN a1",
    "SIGN b2",
    "STATS",
])

add_case("02_smoke_workflow", "smoke", "Complete scouting workflow with signing, training, release, and undo.", [
    "INIT 10000 3",
    "ADD p1 Piper guard 50 80 1000",
    "ADD p2 Quinn forward 72 90 1300",
    "ADD p3 Rae center 61 75 700",
    "SIGN p1",
    "TRAIN p1 5",
    "QUERY * 0 9999",
    "RELEASE p1",
    "UNDO",
    "UNDO",
    "STATS",
])

add_case("03_func_add_query", "functional", "Role filters, wildcard queries, and deterministic id ordering.", [
    "INIT 5000 3",
    "ADD g1 Gina guard 55 70 400",
    "ADD f1 Finn forward 70 85 900",
    "ADD c1 Cleo center 80 90 1200",
    "QUERY guard 0 1000",
    "QUERY * 70 1000",
    "QUERY * 0 9999",
    "STATS",
])

add_case("04_func_sign_budget", "functional", "Signing validates budget, roster cap, duplicates, and missing ids.", [
    "INIT 1000 2",
    "ADD a A guard 40 60 600",
    "ADD b B guard 50 70 500",
    "SIGN a",
    "SIGN b",
    "SIGN z",
    "ADD c C guard 55 65 100",
    "SIGN c",
    "SIGN a",
    "STATS",
])

add_case("05_func_release_refund", "functional", "Odd and even release refunds, then LIFO restoration.", [
    "INIT 2000 3",
    "ADD odd O guard 50 60 333",
    "ADD even E guard 60 70 400",
    "SIGN odd",
    "SIGN even",
    "RELEASE odd",
    "RELEASE even",
    "UNDO",
    "UNDO",
    "STATS",
])

add_case("06_func_train_cap", "functional", "Training costs, potential ceiling, and undo of skill gain.", [
    "INIT 5000 2",
    "ADD t T guard 60 64 100",
    "SIGN t",
    "TRAIN t 10",
    "TRAIN t 4",
    "TRAIN t 1",
    "UNDO",
    "TRAIN t 2",
    "STATS",
])

add_case("07_func_undo_chain", "functional", "Five nested state transitions are replayed backwards.", [
    "INIT 1000 2",
    "ADD a A guard 50 60 200",
    "ADD b B forward 60 70 300",
    "SIGN a",
    "TRAIN a 5",
    "RELEASE a",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
])

add_case("08_func_rank_ties", "functional", "Value ties break by skill, potential, and ascending id; k is capped.", [
    "INIT 10000 5",
    "ADD c C center 50 80 40",
    "ADD d D forward 60 90 90",
    "ADD a A guard 60 80 100",
    "ADD f F guard 70 70 110",
    "ADD g G guard 70 70 110",
    "RANK 10",
    "RANK 2",
])

add_case("09_func_stats_roles", "functional", "Integer averages, signed cost aggregation, and role tie-break.", [
    "INIT 10000 5",
    "ADD g1 G guard 10 20 100",
    "ADD f1 F forward 20 30 100",
    "ADD c1 C center 30 40 100",
    "ADD g2 G2 guard 40 50 100",
    "SIGN g1",
    "STATS",
    "ADD tie T guard 40 50 100",
    "QUERY guard 0 9999",
])

add_case("10_func_cross_state", "functional", "Queries and rankings exclude signed players across undo transitions.", [
    "INIT 8000 3",
    "ADD a A guard 60 80 500",
    "ADD b B forward 75 85 1100",
    "ADD c C center 65 70 300",
    "SIGN b",
    "QUERY * 0 9999",
    "RANK 2",
    "TRAIN b 3",
    "RELEASE b",
    "UNDO",
    "QUERY * 70 9999",
    "STATS",
])

add_case("11_edge_empty", "boundary", "Empty and whitespace-only stdin must produce no output.", ["", "   ", "\t"])

add_case("12_edge_thresholds", "boundary", "Exact zero, hundred, zero budget, and potential boundaries.", [
    "INIT 0 1",
    "ADD zero Z guard 0 0 0",
    "QUERY * 0 0",
    "SIGN zero",
    "TRAIN zero 1",
    "RELEASE zero",
    "ADD full F forward 100 100 100",
    "QUERY * 100 100",
    "RANK 1",
    "STATS",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Negative and out-of-range integers are rejected without crashes.", [
    "INIT 100 2",
    "ADD neg N guard -1 50 0",
    "ADD huge H guard 1 2 1000000001",
    "ADD high P guard 101 101 1",
    "ADD ok O guard 0 100 1000000000",
    "SIGN ok",
    "QUERY * 0 1000000000",
    "RANK 1",
    "STATS",
])

add_case("14_edge_single_and_ties", "boundary", "Single/tied records, oversized rank request, and no-match query.", [
    "INIT 5000 5",
    "ADD x X guard 50 60 100",
    "ADD y Y guard 50 60 100",
    "ADD z Z center 50 60 100",
    "RANK 10",
    "QUERY guard 50 100",
    "SIGN x",
    "QUERY * 0 50",
    "STATS",
])

add_case("15_cf_early_exits", "control_flow", "QUIT terminates immediately and ignores later valid commands.", [
    "INIT 500 1",
    "ADD a1 A guard 50 60 100",
    "QUIT",
    "ADD late B guard 40 50 20",
    "SIGN a1",
    "STATS",
])

add_case("16_cf_loop_continue_break", "control_flow", "Repeated failures alternate with successful actions before EOF.", [
    "INIT 1000 3",
    "ADD a A guard 50 60 200",
    "ADD a Dup guard 50 60 200",
    "ADD b B forward 60 70 300",
    "QUERY * 0 500",
    "SIGN a",
    "SIGN a",
    "TRAIN a 10",
    "TRAIN a 2",
    "RELEASE a",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "UNDO",
    "STATS",
    "EOF",
    "STATS",
])

add_case("17_err_syntax_args", "error_handling", "Wrong arity, non-numeric tokens, unknown commands, and pre-init guards.", [
    "ADD a A guard 1 2 3",
    "INIT 100 2 extra",
    "INIT abc 2",
    "INIT 100 -2",
    "INIT 100 2",
    "ADD a A guard 1 2",
    "ADD b B guard x 2 3",
    "ADD c C guard 1 2 3",
    "SIGN",
    "RELEASE",
    "TRAIN c",
    "UNDO extra",
    "STATS extra",
    "RANK zero",
    "QUERY * 0",
    "NOPE",
    "stats",
])

add_case("18_err_domain_recovery", "error_handling", "Duplicate, range, missing, cap, and budget errors followed by recovery.", [
    "INIT 1000 1",
    "ADD a A guard 50 60 300",
    "ADD a Dup guard 50 60 300",
    "ADD b B guard 70 60 100",
    "ADD c C guard 80 90 2000",
    "SIGN a",
    "SIGN a",
    "SIGN c",
    "SIGN z",
    "TRAIN a 20",
    "TRAIN a 11",
    "TRAIN a 10",
    "RELEASE a",
    "UNDO",
    "UNDO",
    "QUERY * 0 1000",
    "STATS",
])

add_case("21_func_role_filter", "functional", "Exact role filtering, signed exclusion, and release visibility.", [
    "INIT 9000 3",
    "ADD ga GA guard 45 50 200",
    "ADD gb GB guard 75 80 600",
    "ADD fa FA forward 65 70 300",
    "ADD ca CA center 55 60 100",
    "QUERY guard 50 9999",
    "QUERY guard 0 300",
    "QUERY * 60 700",
    "SIGN gb",
    "QUERY guard 0 9999",
    "RELEASE gb",
    "QUERY * 0 9999",
    "STATS",
])

add_case("22_edge_undo_empty", "boundary", "Undo before/after INIT and after a reset must report NO_HISTORY.", [
    "INIT 100 1",
    "UNDO",
    "ADD a A guard 20 30 10",
    "SIGN a",
    "INIT 500 2",
    "UNDO",
    "QUERY * 0 999",
    "STATS",
])

lines = ["INIT 100000 120"]
ids = []
roles = ["guard", "forward", "center"]
for index in range(220):
    pid = "p%03d" % index
    skill = RNG.randint(25, 90)
    potential = min(100, skill + RNG.randint(0, 20))
    cost = RNG.randint(0, 2000)
    lines.append("ADD %s N%s %s %d %d %d" % (
        pid, pid, roles[index % 3], skill, potential, cost))
    ids.append(pid)
available = ids[:]
signed = []
for step in range(280):
    pick = RNG.randrange(7)
    if pick == 0 and available:
        index = RNG.randrange(len(available))
        pid = available.pop(index)
        signed.append(pid)
        lines.append("SIGN " + pid)
    elif pick == 1 and signed:
        pid = signed[RNG.randrange(len(signed))]
        lines.append("TRAIN " + pid + " " + str(RNG.randint(1, 10)))
    elif pick == 2 and signed:
        index = RNG.randrange(len(signed))
        pid = signed.pop(index)
        lines.append("RELEASE " + pid)
    elif pick == 3:
        role = roles[RNG.randrange(3)]
        lines.append("QUERY %s %d %d" % (role, RNG.randint(0, 70), RNG.randint(200, 1800)))
    elif pick == 4:
        lines.append("RANK " + str(RNG.randint(1, 30)))
    elif pick == 5:
        lines.append("STATS")
    else:
        lines.append("UNDO")
add_case("19_stress_scale", "stress", "Five hundred deterministic mixed operations over a large prospect pool.", lines)

lines = ["INIT 50000 100"]
known = []
for index in range(50):
    pid = "c%03d" % index
    skill = RNG.randint(20, 80)
    potential = min(100, skill + RNG.randint(0, 25))
    cost = RNG.randint(50, 1500)
    lines.append("ADD %s N%s %s %d %d %d" % (
        pid, pid, roles[index % 3], skill, potential, cost))
    known.append(pid)
available = known[:]
signed = []
for step in range(450):
    pick = RNG.randrange(8)
    if pick == 0:
        pid = "n%03d" % step
        skill = RNG.randint(0, 100)
        potential = min(100, skill + RNG.randint(0, 30))
        lines.append("ADD %s N%s %s %d %d %d" % (
            pid, pid, roles[step % 3], skill, potential, RNG.randint(0, 3000)))
        known.append(pid)
        available.append(pid)
    elif pick == 1 and available:
        index = RNG.randrange(len(available))
        pid = available.pop(index)
        signed.append(pid)
        lines.append("SIGN " + pid)
    elif pick == 2 and signed:
        pid = signed[RNG.randrange(len(signed))]
        lines.append("TRAIN " + pid + " " + str(RNG.randint(1, 10)))
    elif pick == 3 and signed:
        index = RNG.randrange(len(signed))
        pid = signed.pop(index)
        lines.append("RELEASE " + pid)
    elif pick == 4:
        lines.append("UNDO")
    elif pick == 5:
        lines.append("QUERY %s %d %d" % (roles[RNG.randrange(3)], RNG.randint(0, 80), RNG.randint(0, 2500)))
    elif pick == 6:
        lines.append("RANK " + str(RNG.randint(1, 25)))
    else:
        if RNG.random() < 0.5:
            lines.append("STATS")
        else:
            lines.append("SIGN ghost%d" % step)
add_case("20_stress_adversarial_churn", "stress", "Five hundred interleaved additions, signings, releases, undos, and queries.", lines)

manifest = {
    "schema_version": "2.0",
    "task_id": "p068_teamrecruiter",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASES,
}
with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated", len(CASES), "cases")
