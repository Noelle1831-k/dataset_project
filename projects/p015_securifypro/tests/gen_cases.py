import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
CATEGORIES = ["MALWARE", "PHISH", "FIREWALL", "INTRUSION"]
SOURCES = ["host-a", "host-b", "edge.1", "mail_2", "vpn-7"]
CASE_LIST = []


def add_case(case_id, tag, description, lines, final=True):
    body = "\n".join(lines)
    if final:
        body += "\nQUIT"
    body += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASE_LIST.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def build_static_cases():
    add_case("01_smoke_basic", "smoke", "Add two threats, scan and rank them.", [
        "ADD 101 50 MALWARE web-01",
        "ADD 102 20 PHISH mail-02",
        "LIST ALL 0 100",
        "TOP 2",
        "STATS",
    ])
    add_case("02_smoke_workflow", "smoke", "CRUD, undo, filtered scan and response plan.", [
        "ADD 201 90 INTRUSION vpn-1",
        "ADD 202 35 FIREWALL edge-2",
        "UPDATE 202 65 MALWARE edge-2",
        "DELETE 201",
        "UNDO",
        "UNDO",
        "LIST ALL 20 100",
        "PLAN 12",
        "STATS",
    ])
    add_case("03_func_add_update", "functional", "Add/update validation and state replacement.", [
        "ADD 301 44 PHISH login-1",
        "ADD 301 10 MALWARE dup-1",
        "UPDATE 301 77 FIREWALL login-1",
        "UPDATE 399 20 PHISH missing-1",
        "LIST ALL 0 100",
        "STATS",
    ])
    add_case("04_func_delete_undo", "functional", "Delete restores through the undo stack.", [
        "ADD 401 10 FIREWALL alpha",
        "ADD 402 60 MALWARE beta",
        "DELETE 401",
        "LIST ALL 0 100",
        "UNDO",
        "LIST ALL 0 100",
        "DELETE 402",
        "DELETE 401",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS",
    ])
    add_case("05_func_list_filter", "functional", "Category, inclusive severity and ordering filters.", [
        "ADD 501 100 MALWARE core-1",
        "ADD 502 100 PHISH core-2",
        "ADD 503 75 INTRUSION core-1",
        "ADD 504 40 FIREWALL core-3",
        "ADD 505 1 MALWARE core-4",
        "LIST ALL 40 100",
        "LIST PHISH 0 100",
        "LIST MALWARE 0 39",
        "LIST INTRUSION 75 75",
    ])
    add_case("06_func_top_rank", "functional", "Weighted ranking, source repetition and tie breaks.", [
        "ADD 601 50 MALWARE same-host",
        "ADD 602 50 PHISH same-host",
        "ADD 603 50 FIREWALL same-host",
        "ADD 604 50 INTRUSION same-host",
        "ADD 605 100 MALWARE other",
        "TOP 3",
        "TOP 10",
        "DELETE 605",
        "TOP 2",
    ])
    add_case("07_func_plan_knapsack", "functional", "Zero-one knapsack selection and capacity changes.", [
        "ADD 701 9 MALWARE p1",
        "ADD 702 10 PHISH p2",
        "ADD 703 35 FIREWALL p3",
        "ADD 704 51 INTRUSION p4",
        "ADD 705 99 MALWARE p5",
        "PLAN 0",
        "PLAN 2",
        "PLAN 6",
        "PLAN 10",
        "PLAN 500",
        "DELETE 705",
        "PLAN 10",
    ])
    add_case("08_func_stats", "functional", "Integer mean, median, extrema and category totals.", [
        "STATS",
        "ADD 801 10 PHISH s1",
        "STATS",
        "ADD 802 20 PHISH s2",
        "ADD 803 31 FIREWALL s1",
        "ADD 804 40 MALWARE s3",
        "STATS",
        "UPDATE 802 99 INTRUSION s3",
        "STATS",
    ])
    add_case("09_func_cross_state", "functional", "Undo interleaved with later mutations.", [
        "ADD 901 15 MALWARE a",
        "ADD 902 25 PHISH b",
        "ADD 903 35 FIREWALL c",
        "DELETE 902",
        "ADD 904 45 INTRUSION d",
        "UNDO",
        "UPDATE 901 80 PHISH a",
        "UNDO",
        "UNDO",
        "LIST ALL 0 100",
        "TOP 4",
        "STATS",
    ])
    add_case("10_func_plan_churn", "functional", "Plan after updates, deletes and undo replay.", [
        "ADD 1001 19 MALWARE q1",
        "ADD 1002 20 PHISH q2",
        "ADD 1003 21 FIREWALL q1",
        "ADD 1004 99 INTRUSION q3",
        "UPDATE 1004 1 INTRUSION q4",
        "DELETE 1002",
        "PLAN 5",
        "UNDO",
        "PLAN 5",
        "UNDO",
        "PLAN 5",
    ])
    add_case("11_edge_empty", "boundary", "Whitespace-only stdin ends at EOF.", ["", "   ", "\t", ""], final=False)
    add_case("12_edge_thresholds", "boundary", "Exact lower, upper and equal range thresholds.", [
        "ADD 1201 1 MALWARE low",
        "ADD 1202 2 MALWARE low2",
        "ADD 1203 99 PHISH high",
        "ADD 1204 100 PHISH high2",
        "LIST ALL 1 1",
        "LIST ALL 100 100",
        "LIST ALL 2 99",
        "LIST ALL 0 100",
        "UPDATE 1201 100 MALWARE low",
        "LIST MALWARE 100 100",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "Illegal zero/negative fields and numeric limits.", [
        "ADD 0 50 MALWARE zero",
        "ADD -1 50 MALWARE neg",
        "ADD 1301 0 MALWARE zero",
        "ADD 1302 -5 MALWARE neg",
        "ADD 1303 101 MALWARE high",
        "ADD 1304 50 MALWARE ok",
        "TOP 0",
        "TOP -2",
        "TOP 1000",
        "PLAN 501",
        "PLAN 500",
        "LIST ALL -1 100",
    ])
    add_case("14_edge_single_and_ties", "boundary", "Single record plus exact risk ties.", [
        "ADD 1401 33 FIREWALL same",
        "STATS",
        "TOP 1",
        "PLAN 4",
        "ADD 1406 33 FIREWALL same",
        "ADD 1411 33 FIREWALL same",
        "TOP 3",
        "LIST ALL 33 33",
    ])
    add_case("15_cf_early_exits", "control_flow", "Guard clauses recover before valid work.", [
        "BOGUS 1 2 3",
        "ADD 1501",
        "ADD 1501 x MALWARE src",
        "ADD 1501 20 BAD src",
        "ADD 1501 20 MALWARE !bad",
        "ADD 1501 20 MALWARE good",
        "DELETE",
        "UPDATE 1501 21 PHISH good",
        "TOP 1",
        "STATS",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "Blank lines, bad rows and alternating valid rows.", [
        "",
        "ADD 1601 5 MALWARE loop-a",
        "   ",
        "ADD 1601 5 MALWARE duplicate",
        "\t",
        "ADD 1602 50 PHISH loop-b",
        "PLAN 1",
        "UNDO",
        "ADD 1603 100 FIREWALL loop-c",
        "DELETE 1602",
        "LIST ALL 0 100",
        "",
        "UNDO",
        "TOP 2",
        "STATS",
    ])
    add_case("17_err_syntax_args", "error_handling", "Arity, type, category and source failures.", [
        "ADD",
        "ADD 1701 10",
        "ADD 1701 10 MALWARE",
        "ADD 1701 10 MALWARE src extra",
        "ADD abc 10 MALWARE src",
        "ADD 1701 x1 MALWARE src",
        "ADD 1701 10 UNKNOWN src",
        "ADD 1701 10 MALWARE bad!src",
        "UPDATE 1701 10 MALWARE src extra",
        "DELETE 1701 extra",
        "LIST ALL 0",
        "TOP",
        "PLAN",
        "STATS extra",
        "UNDO extra",
    ])
    add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", [
        "DELETE 1801",
        "UNDO",
        "ADD 1801 40 PHISH recover",
        "ADD 1801 41 PHISH duplicate",
        "UPDATE 1802 20 FIREWALL missing",
        "DELETE 1802",
        "UPDATE 1801 90 INTRUSION recover",
        "LIST ALL 89 100",
        "UNDO",
        "UNDO",
        "TOP 1",
        "PLAN 4",
    ])


def build_stress_cases():
    rng = random.Random(2026)
    lines = []
    for index in range(1, 221):
        severity = 1 + rng.randrange(100)
        category = CATEGORIES[rng.randrange(4)]
        source = SOURCES[rng.randrange(len(SOURCES))]
        lines.append("ADD %d %d %s %s" % (1900 + index, severity, category, source))
    for index in range(1, 221):
        record_id = 1900 + index
        if index % 4 == 0:
            lines.append("UPDATE %d %d %s %s" % (record_id, 1 + rng.randrange(100),
                                                  CATEGORIES[rng.randrange(4)],
                                                  SOURCES[rng.randrange(len(SOURCES))]))
        elif index % 9 == 0:
            lines.append("DELETE %d" % record_id)
        elif index % 13 == 0:
            lines.append("UNDO")
        if index % 20 == 0:
            lines.append("TOP %d" % (5 + rng.randrange(20)))
        if index % 25 == 0:
            lines.append("LIST ALL %d 100" % rng.randrange(60))
        if index % 40 == 0:
            lines.append("PLAN %d" % (10 + rng.randrange(200)))
        if index % 50 == 0:
            lines.append("STATS")
    while len(lines) < 500:
        lines.append("STATS")
    add_case("19_stress_scale", "stress", "Large deterministic ledger with scans and plans.", lines)

    churn = []
    live = []
    for round_index in range(1, 81):
        for offset in range(2):
            record_id = 7000 + round_index * 2 + offset
            line = "ADD %d %d %s %s" % (record_id, 1 + rng.randrange(100),
                                         CATEGORIES[rng.randrange(4)],
                                         SOURCES[rng.randrange(len(SOURCES))])
            churn.append(line)
            live.append(record_id)
        victim = 7000 + 1 + rng.randrange(max(1, round_index * 2))
        churn.append("UPDATE %d %d %s %s" % (victim, 1 + rng.randrange(100),
                                             CATEGORIES[rng.randrange(4)],
                                             SOURCES[rng.randrange(len(SOURCES))]))
        churn.append("DELETE %d" % victim)
        churn.append("UNDO")
        if round_index % 2 == 0:
            churn.append("UNDO")
        churn.append("PLAN %d" % (5 + rng.randrange(40)))
        churn.append("TOP %d" % (3 + rng.randrange(15)))
        if round_index % 5 == 0:
            churn.append("LIST ALL 25 95")
        if round_index % 10 == 0:
            churn.append("STATS")
    add_case("20_stress_adversarial_churn", "stress", "Interleaved add, update, delete, undo and ranking.", churn)


def main():
    os.makedirs(CASES, exist_ok=True)
    build_static_cases()
    build_stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p015_securifypro",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASE_LIST,
    }
    path = os.path.join(ROOT, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASE_LIST))


if __name__ == "__main__":
    main()
