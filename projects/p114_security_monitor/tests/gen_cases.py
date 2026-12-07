import json
import random
from pathlib import Path

TASK_ID = "p114_security_monitor"
TEST_DIR = Path(__file__).resolve().parent
CASES_DIR = TEST_DIR / "cases"
RNG = random.Random(2026)
CASES = []


def text_of(lines):
    if not lines:
        return ""
    return "\n".join(lines) + "\n"


def add_case(case_id, tag, description, lines):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "content": text_of(lines),
    })


add_case("01_smoke_basic", "smoke", "One event, one rule, scan, list and stats.",
[
    "EVENT e1 10.1.1.1 10.2.2.2 443 1200 allow",
    "",
    "RULE r1 * 4 1000",
    "SCAN",
    "LIST events 0 2000 *",
    "STATS",
    "QUIT",
])

add_case("02_smoke_workflow", "smoke", "End-to-end ingest, detection, ack, rank and stats.",
[
    "RULE web * 3 500",
    "EVENT e1 10.0.0.5 192.168.1.9 443 900 allow",
    "EVENT e2 10.0.0.7 192.168.1.9 22 400 deny",
    "RULE ssh 10.0.0.7 5 300",
    "SCAN",
    "LIST alerts all",
    "ACK A1",
    "LIST alerts pending",
    "RANK 3",
    "STATS",
])

add_case("03_func_event_upsert", "functional", "Event upsert replaces fields without changing position.",
[
    "EVENT e1 10.0.0.1 10.0.0.2 443 2000 allow",
    "EVENT e2 10.0.0.3 10.0.0.4 80 700 deny",
    "RULE r1 10.0.0 4 1500",
    "EVENT e1 10.0.0.1 10.0.0.9 8443 2600 deny",
    "RULE r2 * 2 600",
    "SCAN",
    "LIST events 0 1000000000 *",
    "LIST alerts pending",
    "RANK 5",
    "STATS",
])

add_case("04_func_rule_matching", "functional", "Substring rules, wildcard rules and threshold equality.",
[
    "EVENT a 10.4.0.1 10.5.0.1 443 99 allow",
    "EVENT b 10.4.0.2 10.5.0.2 443 100 allow",
    "EVENT c 10.6.0.3 10.5.0.3 22 501 deny",
    "RULE exact 10.4 3 100",
    "RULE wild * 2 500",
    "RULE rare 10.6.0.3 5 501",
    "SCAN",
    "LIST alerts all",
    "RANK 4",
    "UNDO",
    "LIST alerts all",
])

add_case("05_func_acknowledge", "functional", "Alert acknowledgement and pending filtering.",
[
    "RULE r1 * 4 100",
    "EVENT e1 10.8.0.1 10.8.1.1 443 400 allow",
    "EVENT e2 10.8.0.2 10.8.1.1 443 500 deny",
    "SCAN",
    "LIST alerts all",
    "ACK A1",
    "ACK A1",
    "ACK A99",
    "LIST alerts pending",
    "RANK 2",
    "STATS",
])

add_case("06_func_filter_ranges", "functional", "Range and action filters over insertion order.",
[
    "EVENT e1 172.16.0.1 10.0.0.1 53 0 allow",
    "EVENT e2 172.16.0.2 10.0.0.1 53 100 allow",
    "EVENT e3 172.16.0.3 10.0.0.1 22 500 deny",
    "EVENT e4 172.16.0.4 10.0.0.1 443 1200 deny",
    "EVENT e5 172.16.0.5 10.0.0.1 8080 1200 allow",
    "LIST events 100 1200 allow",
    "LIST events 100 1200 deny",
    "LIST events 0 1000000000 *",
    "LIST events 900 800 *",
])

add_case("07_func_rank_ties", "functional", "Risk calculation and deterministic ranking ties.",
[
    "EVENT a1 alpha 10.0.0.1 443 10000 allow",
    "EVENT a2 alpha 10.0.0.1 443 10000 allow",
    "EVENT b1 beta 10.0.0.1 443 20000 allow",
    "EVENT d1 delta 10.0.0.1 22 1000 deny",
    "EVENT d2 delta 10.0.0.1 22 1000 deny",
    "RULE r1 * 3 5000",
    "RULE r2 delta 5 500",
    "SCAN",
    "RANK 2",
    "ACK A3",
    "RANK 10",
    "STATS",
])

add_case("08_func_stats_median", "functional", "Integer average and lower-median statistics.",
[
    "EVENT e1 s1 d1 1 100 allow",
    "EVENT e2 s2 d1 2 200 deny",
    "EVENT e3 s3 d1 3 300 allow",
    "EVENT e4 s4 d1 4 400 deny",
    "STATS",
    "EVENT e5 s5 d1 5 1500 deny",
    "RULE r * 2 250",
    "SCAN",
    "STATS",
])

add_case("09_func_undo_entities", "functional", "Undo event update, rule insertion and event insertion.",
[
    "EVENT e1 10.1.1.1 10.2.2.2 443 1000 allow",
    "RULE r1 * 2 500",
    "EVENT e1 10.9.9.9 10.2.2.2 8443 9000 deny",
    "LIST events 0 1000000000 *",
    "UNDO",
    "LIST events 0 1000000000 *",
    "UNDO",
    "STATS",
    "UNDO",
    "STATS",
    "UNDO",
])

add_case("10_func_undo_scan_ack", "functional", "Undo acknowledgement then the whole scan batch.",
[
    "RULE r1 * 3 100",
    "EVENT e1 10.3.0.1 10.3.1.1 443 800 allow",
    "EVENT e2 10.3.0.2 10.3.1.1 443 900 deny",
    "SCAN",
    "ACK A1",
    "LIST alerts pending",
    "UNDO",
    "LIST alerts pending",
    "UNDO",
    "LIST alerts all",
    "STATS",
    "UNDO",
    "UNDO",
    "UNDO",
])

add_case("11_edge_empty", "boundary", "Empty and whitespace-only input is ignored.",
[
    "   ",
    "\t",
    "",
])

add_case("12_edge_thresholds", "boundary", "Boundary ports, byte thresholds and inclusive ranges.",
[
    "EVENT a 10.9.0.1 10.9.1.1 0 999 allow",
    "EVENT b 10.9.0.2 10.9.1.1 65535 1000 allow",
    "EVENT c 10.9.0.3 10.9.1.1 1 1001 deny",
    "RULE low * 1 1000",
    "RULE high 10.9 5 1001",
    "SCAN",
    "LIST events 1000 1000 *",
    "LIST events 999 1001 deny",
    "LIST events 0 0 *",
    "RANK 5",
    "STATS",
])

add_case("13_edge_zero_neg_extremes", "boundary", "Zero-valued fields, extreme values and invalid negatives.",
[
    "EVENT z 0.0.0.0 1.1.1.1 0 1 allow",
    "EVENT y 0.0.0.0 1.1.1.1 65535 2 deny",
    "RULE r * 1 1",
    "SCAN",
    "LIST events 0 0 allow",
    "RANK 2",
    "STATS",
    "LIST events -1 10 *",
    "EVENT bad 1.1.1.1 2.2.2.2 -1 10 allow",
    "RANK 0",
    "RULE zero * 0 10",
    "STATS",
])

add_case("14_edge_single_and_ties", "boundary", "Single source with multiple alerts and equal-source ties.",
[
    "EVENT only 10.7.0.1 10.7.1.1 443 1500 allow",
    "RULE r1 * 2 1000",
    "RULE r2 10.7.0.1 4 1000",
    "SCAN",
    "RANK 1",
    "ACK A1",
    "RANK 1",
    "LIST alerts all",
    "UNDO",
    "RANK 3",
])

add_case("15_cf_early_exits", "control_flow", "Guard clauses, malformed QUIT and a final early exit.",
[
    "EVENT e1 10.0.0.1 10.0.0.2 443 400 allow",
    "RULE r1 * 2 300",
    "SCAN",
    "QUIT now",
    "LIST events 0 1000000000 *",
    "ACK A1",
    "LIST alerts pending",
    "QUIT",
    "EVENT ignored 10.0.0.3 10.0.0.4 80 9999 deny",
])

add_case("16_cf_loop_continue_break", "control_flow", "Loop filtering, scan deduplication and undo across many commands.",
[
    "RULE any * 1 200",
    "RULE deny10 10.1 4 100",
    "EVENT e01 10.1.0.1 d 1 199 allow",
    "EVENT e02 10.1.0.2 d 1 200 allow",
    "EVENT e03 10.1.0.3 d 1 201 deny",
    "EVENT e04 10.2.0.4 d 1 700 deny",
    "EVENT e05 10.2.0.5 d 1 800 allow",
    "SCAN",
    "LIST events 200 700 allow",
    "RANK 2",
    "LIST alerts pending",
    "SCAN",
    "ACK A2",
    "ACK A4",
    "LIST alerts pending",
    "UNDO",
    "UNDO",
    "LIST alerts all",
    "STATS",
])

add_case("17_err_syntax_args", "error_handling", "Malformed command arity followed by valid recovery.",
[
    "EVENT",
    "EVENT e1 only",
    "EVENT e1 a b 443 100 allow extra",
    "RULE",
    "RULE r1 * 3",
    "RULE r1 * 3 10 extra",
    "ACK",
    "LIST",
    "LIST events 0 10",
    "RANK",
    "STATS extra",
    "UNDO extra",
    "BOGUS command",
    "EVENT good 10.0.0.1 10.0.0.2 443 1000 allow",
    "RULE rg * 3 500",
    "SCAN",
    "STATS",
])

add_case("18_err_domain_recovery", "error_handling", "Domain errors are reported and execution recovers.",
[
    "EVENT e1 10.0.0.1 10.0.0.2 70000 100 allow",
    "EVENT e2 10.0.0.1 10.0.0.2 443 abc allow",
    "EVENT e3 10.0.0.1 10.0.0.2 443 -5 allow",
    "EVENT e4 10.0.0.1 10.0.0.2 443 100 block",
    "RULE r1 * 6 100",
    "RULE r1 * 0 100",
    "RULE r1 * 3 0",
    "RULE ok * 2 100",
    "RULE ok * 2 100",
    "LIST events 10 5 *",
    "LIST events 0 10 maybe",
    "LIST alerts nope",
    "ACK A99",
    "EVENT val 10.0.0.9 10.0.0.8 443 100 deny",
    "SCAN",
    "ACK A1",
    "ACK A1",
    "RANK 3",
    "STATS",
])


def build_stress_scale():
    lines = []
    sources = ["10.40.0." + str(i) for i in range(1, 13)]
    for i in range(300):
        source = sources[i % len(sources)]
        lines.append("EVENT s%03d %s 10.50.0.1 %d %d %s" % (
            i, source, 20 + (i % 4) * 1000,
            100 + RNG.randrange(6000),
            "deny" if i % 5 == 0 else "allow",
        ))
    lines.append("RULE all * 1 250")
    for i in range(7):
        pattern = "*" if i == 0 else "10.40.0." + str(i + 1)
        lines.append("RULE r%d %s %d %d" % (i, pattern, 1 + i % 5, 200 + i * 300))
    for round_no in range(25):
        lines.append("SCAN")
        lines.append("LIST events %d 1000000000 *" % (round_no * 100))
        lines.append("RANK %d" % (3 + round_no % 8))
        lines.append("STATS")
        if round_no % 4 == 0:
            lines.append("UNDO")
    for i in range(60):
        lines.append("EVENT s%03d %s 10.50.0.2 443 %d %s" % (
            i, sources[i % len(sources)], 500 + i * 31,
            "deny" if i % 2 == 0 else "allow",
        ))
    for i in range(60):
        lines.append("ACK A%d" % (i * 7 + 1))
    for i in range(40):
        lines.append("LIST events 0 %d *" % (i * 173))
    return lines


def build_stress_churn():
    lines = [
        "RULE base * 2 1000",
        "RULE alpha 10.60 4 700",
        "RULE beta 10.61 5 1400",
    ]
    for i in range(120):
        source = "10.60.0." + str(i % 9) if i % 3 else "10.61.0." + str(i % 7)
        lines.append("EVENT c%03d %s 10.70.0.1 443 %d %s" % (
            i, source, 200 + RNG.randrange(4000),
            "deny" if i % 4 == 0 else "allow",
        ))
    for i in range(120):
        event_no = RNG.randrange(120)
        lines.append("EVENT c%03d 10.61.0.%d 10.70.0.2 22 %d deny" % (
            event_no, event_no % 8, 300 + event_no * 17,
        ))
    for i in range(60):
        lines.append("SCAN")
        lines.append("RANK %d" % (1 + i % 7))
        lines.append("LIST alerts %s" % ("pending" if i % 2 else "all"))
        if i % 3 == 0:
            lines.append("ACK A%d" % (i + 1))
        if i % 5 == 0:
            lines.append("UNDO")
    for i in range(30):
        lines.append("STATS")
        lines.append("UNDO")
    lines.append("RANK 20")
    return lines


add_case("19_stress_scale", "stress", "Large deterministic workload with scans, queries and updates.",
          build_stress_scale())
add_case("20_stress_adversarial_churn", "stress", "Interleaved upserts, scans, acks, listings and undo.",
          build_stress_churn())

CASES_DIR.mkdir(parents=True, exist_ok=True)
for item in CASES:
    if not item["id"].split("_")[0].isdigit():
        raise ValueError("case id must start with a number")
    (CASES_DIR / (item["id"] + ".in")).write_text(item["content"], encoding="utf-8")

manifest = {
    "schema_version": "2.0",
    "task_id": TASK_ID,
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [
        {
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + item["id"] + ".in",
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        }
        for item in CASES
    ],
}
(TEST_DIR / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
)
print("generated", len(CASES), "cases")
