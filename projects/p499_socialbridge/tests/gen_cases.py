"""Generate deterministic SocialBridge semantic-preservation cases."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(2026)
FIELDS = ["ai", "data", "cs", "ee", "fin"]


def add(ident, role, field, score, cap):
    return "PROFILE ADD {} {} {} {} {}".format(ident, role, field, score, cap)


def update(ident, field, score, cap):
    return "PROFILE UPDATE {} {} {} {}".format(ident, field, score, cap)


def request(student, pro):
    return "REQUEST NEW {} {}".format(student, pro)


def respond(rid, action):
    return "REQUEST RESPOND {} {}".format(rid, action)


def message(sender, receiver, text):
    return "MSG SEND {} {} {}".format(sender, receiver, text)


def stress_scale():
    lines = []
    for i in range(40):
        field = FIELDS[i % len(FIELDS)]
        lines.append(add("p{:02d}".format(i), "pro", field, 55 + i % 41, 1 + i % 5))
    for i in range(80):
        role = "student" if i % 2 == 0 else "grad"
        field = FIELDS[i % len(FIELDS)]
        lines.append(add("s{:02d}".format(i), role, field, 40 + i % 61, 0))
    for i in range(80):
        lines.append(request("s{:02d}".format(i), "p{:02d}".format(i % 40)))
        lines.append(request("s{:02d}".format(i), "p{:02d}".format((i + 13) % 40)))
    for i in range(160):
        lines.append(respond("r{}".format(i + 1), "accept" if i % 3 else "decline"))
    for i in range(40):
        lines.append(update("p{:02d}".format(i), FIELDS[(i + 2) % 5], 60 + i, 1 + (i + 2) % 5))
    for i in range(30):
        lines.append(message("s{:02d}".format(i), "p{:02d}".format(i % 40), "scale note {}".format(i)))
    for i in range(20):
        lines.append("UNDO {}".format(1 + i % 3))
    for i in range(20):
        lines.append(add("tmp{:02d}".format(i), "student", "cs", 50 + i, 0))
        lines.append(update("tmp{:02d}".format(i), "data", 70 + i, 0))
        lines.append("PROFILE DEL tmp{:02d}".format(i))
    while len(lines) < 699:
        step = len(lines)
        if step % 7 == 0:
            lines.append("SEARCH * * {}".format(step % 101))
        elif step % 7 == 1:
            lines.append("RANK {}".format(1 + step % 20))
        elif step % 7 == 2:
            lines.append("STATS")
        elif step % 7 == 3:
            lines.append("UNDO 1")
        elif step % 7 == 4:
            lines.append("SEARCH pro * 90")
        elif step % 7 == 5:
            lines.append("MSG INBOX s{:02d}".format(step % 80))
        else:
            lines.append("SEARCH * ai 0")
    lines.append("QUIT")
    return lines[:700]


def adversarial_churn():
    lines = []
    for i in range(5):
        lines.append(add("p{:02d}".format(i), "pro", FIELDS[i], 80 + i, 3))
    for i in range(10):
        lines.append(add("s{:02d}".format(i), "grad" if i % 2 else "student",
                         FIELDS[i % 5], 50 + i * 3, 0))
    rids = []
    seq = 1
    for i in range(10):
        for j in range(4):
            lines.append(request("s{:02d}".format(i), "p{:02d}".format((i + j) % 5)))
            rids.append("r{}".format(seq))
            seq += 1
    for i, rid in enumerate(rids):
        lines.append(respond(rid, "accept" if i % 4 != 0 else "decline"))
    for i in range(12):
        lines.append(message("s{:02d}".format(i % 10), "p{:02d}".format(i % 5),
                             "churn ping {}".format(i)))
    temp = 0
    for step in range(150):
        mode = step % 8
        if mode == 0:
            lines.append(add("x{:02d}".format(temp), "grad", "cs", 60 + temp % 31, 0))
            temp += 1
        elif mode == 1 and temp > 0:
            lines.append(update("x{:02d}".format(temp - 1), FIELDS[temp % 5],
                                75 + temp % 20, 0))
        elif mode == 2 and temp > 0:
            lines.append("PROFILE DEL x{:02d}".format(temp - 1))
        elif mode == 3:
            lines.append("UNDO {}".format(1 + step % 4))
        elif mode == 4:
            lines.append("SEARCH {} {} {}".format("*" if step % 2 else "pro",
                                                   FIELDS[step % 5], step % 41))
        elif mode == 5:
            lines.append("RANK {}".format(1 + step % 10))
        elif mode == 6:
            lines.append("STATS")
        else:
            lines.append("MSG INBOX s{:02d}".format(step % 10))
    while len(lines) < 300:
        lines.append("SEARCH * * {}".format(len(lines) % 101))
    lines.append("QUIT")
    return lines[:301]


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", [
        add("alice", "grad", "cs", 82, 0),
        add("bob", "pro", "ai", 91, 2),
        "SEARCH * * 80",
        "STATS",
        "QUIT",
    ], "Create two profiles, run a search, and inspect empty activity."))
    cases.append(("02_smoke_workflow", "smoke", [
        add("mira", "student", "data", 75, 0),
        add("nora", "grad", "ai", 84, 0),
        add("dev", "pro", "ai", 93, 2),
        request("mira", "dev"),
        respond("r1", "accept"),
        request("nora", "dev"),
        respond("r2", "decline"),
        message("mira", "dev", "thanks for the intro"),
        "MSG INBOX dev",
        "RANK 2",
        "STATS",
        "UNDO 1",
        "STATS",
        "EOF",
    ], "Complete mentor request, message, rank, and undo workflow."))
    cases.append(("03_func_profile_crud", "functional", [
        add("carol", "student", "cs", 61, 0),
        add("dave", "grad", "ee", 72, 0),
        add("priya", "pro", "data", 86, 2),
        update("priya", "ai", 94, 3),
        update("carol", "ai", 79, 0),
        "SEARCH * * 70",
        "PROFILE DEL carol",
        "PROFILE DEL priya",
        "STATS",
        "UNDO 5",
        "STATS",
        "QUIT",
    ], "Profile create, update, delete, and inverse restoration."))
    cases.append(("04_func_search_rank", "functional", [
        add("alice", "grad", "cs", 70, 0),
        add("bob", "student", "ee", 65, 0),
        add("carol", "grad", "math", 80, 0),
        add("p1", "pro", "ai", 90, 2),
        add("p2", "pro", "data", 88, 1),
        add("p3", "pro", "ai", 95, 1),
        request("alice", "p1"),
        respond("r1", "accept"),
        request("bob", "p2"),
        respond("r2", "accept"),
        request("carol", "p3"),
        respond("r3", "decline"),
        "SEARCH pro * 0",
        "SEARCH * * 70",
        "RANK 3",
        "STATS",
        "QUIT",
    ], "Filtered profiles and multi-key professional ranking."))
    cases.append(("05_func_requests_capacity", "functional", [
        add("sam", "student", "cs", 66, 0),
        add("tara", "grad", "data", 78, 0),
        add("jules", "pro", "ai", 90, 1),
        request("sam", "jules"),
        request("tara", "jules"),
        respond("r1", "accept"),
        respond("r2", "accept"),
        update("jules", "ai", 92, 0),
        respond("r2", "decline"),
        "SEARCH * * 0",
        "STATS",
        "UNDO 2",
        "STATS",
        "QUIT",
    ], "Capacity guard, decline recovery, and capacity update rejection."))
    cases.append(("06_func_messaging", "functional", [
        add("ana", "student", "cs", 71, 0),
        add("ben", "grad", "fin", 83, 0),
        add("moss", "pro", "fin", 89, 2),
        request("ana", "moss"),
        respond("r1", "accept"),
        message("ana", "moss", "hello bridge"),
        message("moss", "ana", "welcome mentee"),
        "MSG INBOX ana",
        "MSG INBOX moss",
        message("ben", "moss", "not connected"),
        "MSG INBOX nobody",
        "STATS",
        "UNDO 1",
        "MSG INBOX ana",
        "QUIT",
    ], "Connection-scoped messages, inbox scans, and undo."))
    cases.append(("07_func_undo_chain", "functional", [
        add("u1", "student", "cs", 60, 0),
        add("u2", "pro", "ai", 88, 2),
        update("u2", "data", 92, 3),
        request("u1", "u2"),
        respond("r1", "accept"),
        message("u1", "u2", "first note"),
        "STATS",
        "UNDO 3",
        "STATS",
        "RANK 1",
        "UNDO 4",
        "STATS",
        "QUIT",
    ], "LIFO journal invalidation across mixed mutation types."))
    cases.append(("08_func_stats_aggregate", "functional", [
        add("a1", "student", "cs", 55, 0),
        add("a2", "grad", "cs", 76, 0),
        add("a3", "student", "ai", 91, 0),
        add("a4", "pro", "ai", 84, 2),
        add("a5", "pro", "data", 67, 1),
        request("a1", "a4"),
        respond("r1", "accept"),
        request("a2", "a5"),
        respond("r2", "decline"),
        request("a3", "a4"),
        message("a1", "a4", "aggregate ping"),
        "STATS",
        "SEARCH * * 80",
        "QUIT",
    ], "Integer averages, field tie-break, rates, and capacity fill."))
    cases.append(("09_func_update_ranking", "functional", [
        add("p1", "pro", "ai", 75, 4),
        add("p2", "pro", "cs", 75, 4),
        add("p3", "pro", "data", 75, 4),
        add("s1", "student", "cs", 50, 0),
        add("s2", "grad", "cs", 50, 0),
        request("s1", "p2"),
        request("s2", "p2"),
        respond("r1", "accept"),
        respond("r2", "accept"),
        request("s1", "p1"),
        respond("r3", "accept"),
        "RANK 3",
        update("p3", "ai", 100, 4),
        "RANK 3",
        "UNDO 1",
        "RANK 3",
        "QUIT",
    ], "Accepted-count priority and deterministic id tie-break."))
    cases.append(("10_func_cross_command", "functional", [
        add("solo", "grad", "fin", 95, 0),
        add("zen", "pro", "fin", 95, 2),
        request("solo", "zen"),
        respond("r1", "accept"),
        message("solo", "zen", "career fair plan"),
        "SEARCH grad fin 95",
        "PROFILE DEL solo",
        "PROFILE DEL zen",
        "STATS",
        "UNDO 2",
        "MSG INBOX zen",
        "STATS",
        "QUIT",
    ], "Wildcards, busy deletion guards, and cross-command restoration."))
    cases.append(("11_edge_empty", "boundary", [
        "", "   ", "\t", "", "QUIT",
    ], "Empty and whitespace-only input exits cleanly."))
    cases.append(("12_edge_thresholds", "boundary", [
        add("zero", "student", "cs", 0, 0),
        add("full", "pro", "ai", 100, 10),
        "SEARCH * * 0",
        "SEARCH * * 100",
        "SEARCH pro * 99",
        add("badhi", "grad", "cs", 101, 0),
        add("badcap", "grad", "cs", 50, 1),
        "RANK 20",
        "UNDO 3",
        "STATS",
        "QUIT",
    ], "Inclusive score thresholds, zero, maximum capacity, and rank limit."))
    cases.append(("13_edge_zero_neg_extremes", "boundary", [
        "PROFILE ADD neg grad cs -5 0",
        "PROFILE ADD negcap pro ai 50 -1",
        add("zp", "pro", "ai", 0, 0),
        add("hp", "pro", "ai", 100, 10),
        "SEARCH * * -1",
        "RANK 0",
        "RANK 21",
        "UNDO 0",
        "UNDO 999",
        "STATS",
        "QUIT",
    ], "Negative and zero extremes, invalid limits, and oversized undo."))
    cases.append(("14_edge_single_and_ties", "boundary", [
        add("only", "student", "cs", 40, 0),
        "SEARCH * * 0",
        "RANK 5",
        "MSG INBOX only",
        "STATS",
        add("tie1", "pro", "ai", 50, 1),
        add("tie2", "pro", "ai", 50, 1),
        add("tie3", "pro", "ai", 50, 1),
        "RANK 2",
        "SEARCH pro ai 50",
        "QUIT",
    ], "Single-entity operations and full ordering ties."))
    cases.append(("15_cf_early_exits", "control_flow", [
        "BOGUS",
        "PROFILE",
        "PROFILE ADD short student cs 50 7",
        add("ok", "student", "cs", 50, 0),
        "PROFILE ADD ok grad ee 60 0",
        "REQUEST NEW ok missing",
        "REQUEST NEW ok ok",
        "SEARCH * * 0",
        "EOF",
    ], "Guard clauses and early exits on malformed or duplicate state."))
    cases.append(("16_cf_loop_continue_break", "control_flow", [
        "",
        "PROFILE ADD bad! grad cs 50 0",
        "PROFILE ADD b student cs 70 0",
        "REQUEST RESPOND r99 decline",
        "REQUEST RESPOND r1 maybe",
        "RANK 20",
        "UNDO 999",
        "SEARCH pro * 0",
        "PROFILE ADD c grad ai 90 0",
        "SEARCH * * 50",
        "STATS",
        "QUIT",
    ], "Rejected iterations, continue-style recovery, and bounded scans."))
    cases.append(("17_err_syntax_args", "error_handling", [
        "NOPE",
        "PROFILE ADD",
        "PROFILE ADD x student cs fifty 0",
        "PROFILE ADD y teacher cs 50 0",
        "PROFILE ADD z student CS 50 0",
        "PROFILE UPDATE ghost ai 50 0",
        "REQUEST NEW x y",
        "MSG SEND x z",
        "UNDO x",
        add("recover", "grad", "ee", 70, 0),
        "SEARCH * * 0",
        "STATS",
        "QUIT",
    ], "Syntax, type, identifier, role, and argument errors followed by recovery."))
    cases.append(("18_err_domain_recovery", "error_handling", [
        add("stu", "student", "cs", 60, 0),
        add("pro", "pro", "ai", 90, 1),
        add("stu2", "grad", "data", 80, 0),
        "REQUEST NEW stu pro",
        "REQUEST NEW stu pro",
        "REQUEST RESPOND r1 accept",
        "REQUEST RESPOND r1 accept",
        "REQUEST NEW stu2 nope",
        "MSG SEND stu2 pro hi",
        "PROFILE DEL pro",
        "REQUEST NEW stu2 pro",
        "REQUEST RESPOND r2 decline",
        "STATS",
        "UNDO 2",
        "STATS",
        "QUIT",
    ], "Domain conflicts and busy-state errors with valid recovery commands."))
    cases.append(("19_stress_scale", "stress", stress_scale(),
                  "Seven hundred deterministic commands over many entities."))
    cases.append(("20_stress_adversarial_churn", "stress", adversarial_churn(),
                  "Interleaved creates, updates, deletes, undo, and queries."))
    return cases


def write_manifest(cases):
    entries = []
    for cid, tag, lines, description in cases:
        in_name = cid + ".in"
        out_name = cid + ".out"
        (CASES / in_name).write_text("\n".join(lines) + "\n", encoding="utf-8")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p499_socialbridge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    cases = build_cases()
    write_manifest(cases)
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
