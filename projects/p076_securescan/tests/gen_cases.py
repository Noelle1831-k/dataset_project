import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")


def build_cases():
    rng = random.Random(2026)
    cases = []

    def add(case_id, tag, description, lines):
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "_lines": lines,
        })

    add("01_smoke_basic", "smoke", "Two assets, one threat, one integrity check and summary.", [
        "ADD 101 core.dat FILE 35 12345",
        "ADD 102 mail.app APP 62 90001",
        "SCAN 102 RANSOMWARE 5",
        "VERIFY 101 12345",
        "REPORT TOP 2",
        "REPORT STATS",
    ])

    add("02_smoke_workflow", "smoke", "Full add-scan-verify-update-alert-undo workflow.", [
        "ADD 201 report.pdf FILE 28 77",
        "ADD 202 chat.app APP 55 88",
        "SCAN 201 SUSPICIOUS 4",
        "VERIFY 202 999",
        "UPDATE 201 90",
        "REPORT TOP 3",
        "REPORT ALERTS 3",
        "UNDO",
        "REPORT ALERTS 3",
        "REPORT STATS",
    ])

    add("03_func_add_scan", "functional", "Asset registration and every scan severity branch.", [
        "ADD 301 alpha.exe APP 20 100",
        "ADD 302 beta.dat FILE 45 200",
        "ADD 303 gamma.bin FILE 80 300",
        "ADD 301 duplicate FILE 1 1",
        "SCAN 301 PUP 1",
        "SCAN 302 MALWARE 3",
        "SCAN 303 RANSOMWARE 4",
        "SCAN 302 ROOTKIT 5",
        "SCAN 999 MISSING 2",
        "REPORT TOP 10",
        "REPORT STATS",
    ])

    add("04_func_verify_integrity", "functional", "Integrity comparisons, drift accumulation and recovery.", [
        "ADD 401 kernel.sys FILE 15 0",
        "ADD 402 vault.app APP 70 1000000000",
        "VERIFY 401 0",
        "VERIFY 401 1",
        "VERIFY 401 0",
        "VERIFY 402 1000000000",
        "VERIFY 402 2",
        "REPORT ALERTS 5",
        "REPORT STATS",
        "REPORT RANGE FILE 0 100",
    ])

    add("05_func_update_delete", "functional", "Risk updates, deletion and deletion undo.", [
        "ADD 501 notes.doc FILE 10 11",
        "ADD 502 media.app APP 65 22",
        "UPDATE 501 0",
        "UPDATE 501 100",
        "UPDATE 502 65",
        "DELETE 502",
        "REPORT STATS",
        "REPORT TOP 5",
        "UNDO",
        "REPORT RANGE APP 0 100",
        "REPORT STATS",
    ])

    add("06_func_undo_add_delete", "functional", "Undo of creation and deletion restores snapshots.", [
        "ADD 601 temp.dat FILE 5 1",
        "UNDO",
        "REPORT STATS",
        "ADD 602 keep.dat FILE 25 2",
        "ADD 603 extra.dat FILE 50 3",
        "DELETE 602",
        "UNDO",
        "REPORT TOP 5",
        "UNDO",
        "REPORT STATS",
        "UNDO",
        "REPORT STATS",
    ])

    add("07_func_undo_scan", "functional", "Threat findings and alerts are rolled back together.", [
        "ADD 701 worker.app APP 40 700",
        "SCAN 701 RANSOMWARE 5",
        "REPORT STATS",
        "UNDO",
        "REPORT STATS",
        "SCAN 701 PUP 2",
        "UNDO",
        "SCAN 701 TROJAN 4",
        "REPORT ALERTS 5",
        "REPORT TOP 1",
    ])

    add("08_func_report_top", "functional", "Ranking by computed score with deterministic id ties.", [
        "ADD 801 first FILE 50 1",
        "ADD 802 second FILE 50 2",
        "ADD 803 third APP 80 3",
        "ADD 804 fourth APP 10 4",
        "SCAN 804 CRITICAL 5",
        "SCAN 801 LOW 1",
        "REPORT TOP 0",
        "REPORT TOP 2",
        "REPORT TOP 10",
    ])

    add("09_func_report_range", "functional", "Kind filters and inclusive risk ranges.", [
        "ADD 901 low.file FILE 0 1",
        "ADD 902 mid.file FILE 40 2",
        "ADD 903 high.file FILE 100 3",
        "ADD 904 low.app APP 20 4",
        "ADD 905 mid.app APP 60 5",
        "REPORT RANGE FILE 0 100",
        "REPORT RANGE APP 20 60",
        "REPORT RANGE FILE 40 40",
        "REPORT RANGE APP 61 100",
    ])

    add("10_func_report_stats_alerts", "functional", "Alert ordering and aggregate statistics after mixed mutations.", [
        "ADD 1001 one.app APP 30 1",
        "ADD 1002 two.file FILE 90 2",
        "SCAN 1001 MALWARE 4",
        "SCAN 1001 RANSOMWARE 5",
        "SCAN 1002 PUP 4",
        "VERIFY 1001 99",
        "VERIFY 1001 1",
        "VERIFY 1002 22",
        "REPORT ALERTS 0",
        "REPORT ALERTS 2",
        "REPORT ALERTS 10",
        "REPORT STATS",
    ])

    add("11_edge_empty", "boundary", "Blank and whitespace-only stdin produces no output.", [
        "",
        "   ",
        "\t",
        "  \t  ",
    ])

    add("12_edge_thresholds", "boundary", "Inclusive boundaries for risk, hash, severity and range.", [
        "ADD 1201 zero.file FILE 0 0",
        "ADD 1202 max.app APP 100 1000000000",
        "SCAN 1201 T1 1",
        "SCAN 1202 HIGH 5",
        "VERIFY 1201 0",
        "VERIFY 1202 1000000000",
        "REPORT RANGE FILE 0 0",
        "REPORT RANGE APP 100 100",
        "REPORT RANGE FILE 1 100",
        "UPDATE 1201 100",
        "UPDATE 1202 0",
        "REPORT TOP 1000",
        "REPORT TOP -1",
        "REPORT RANGE APP 51 50",
        "REPORT STATS",
    ])

    add("13_edge_zero_neg_extremes", "boundary", "Negative and overflow arguments are rejected without state damage.", [
        "ADD 0 zero FILE 0 0",
        "ADD -1 neg FILE 1 1",
        "ADD 1301 bad.risk FILE -1 0",
        "ADD 1302 bad.risk FILE 101 0",
        "ADD 1303 bad.hash FILE 0 -1",
        "ADD 1304 bad.hash FILE 0 1000000001",
        "SCAN 1301 LOW 0",
        "SCAN 1301 LOW 6",
        "VERIFY 1301 -1",
        "REPORT TOP -1",
        "REPORT ALERTS 1001",
        "REPORT RANGE FILE -1 100",
        "ADD 1305 tiny.file FILE 0 0",
        "SCAN 1305 ZERO 1",
        "REPORT STATS",
    ])

    add("14_edge_single_and_ties", "boundary", "A single asset and equal-score ties break by ascending id.", [
        "ADD 1401 single.file FILE 33 7",
        "SCAN 1401 LOW 2",
        "VERIFY 1401 8",
        "REPORT TOP 5",
        "UNDO",
        "REPORT TOP 5",
        "ADD 1402 tie.file FILE 33 8",
        "ADD 1403 tie.file FILE 33 9",
        "ADD 1404 tie.file FILE 33 10",
        "REPORT TOP 4",
        "REPORT RANGE FILE 33 33",
    ])

    add("15_cf_early_exits", "control_flow", "Guard clauses, exact token counts and QUIT termination.", [
        "ADD 1501 guard.dat FILE 5 5",
        "SCAN 1501",
        "SCAN 1501 CODE",
        "UPDATE 1501",
        "DELETE",
        "UNDO now",
        "EOF extra",
        "REPORT",
        "REPORT UNKNOWN 1",
        "QUIT",
        "ADD 1502 never.file FILE 1 1",
        "REPORT STATS",
    ])

    add("16_cf_loop_continue_break", "control_flow", "Interleaved invalid lines, alternating branches and chained undo.", [
        "",
        "ADD 1601 loop.app APP 10 1",
        "SCAN 1601 A1 1",
        "SCAN 1601 B2 9",
        "SCAN 1601 C3 4",
        "SCAN 1601 D4 5",
        "REPORT STATS",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "REPORT STATS",
        "REPORT TOP 2",
        "",
        "UPDATE 1601 77",
        "REPORT RANGE APP 77 77",
    ])

    add("17_err_syntax_args", "error_handling", "Syntax, type and arity errors followed by valid recovery.", [
        "PING",
        "add 1701 lower FILE 1 1",
        "ADD + name FILE 1 1",
        "ADD 1701 bad/name FILE 1 1",
        "ADD 1702 valid WRONG 1 1",
        "ADD 1703 valid FILE 1x 1",
        "ADD 1704 valid FILE 1 1 1",
        "SCAN 1702 lowercode 2",
        "SCAN 1702 CODE 0",
        "SCAN 1702 CODE 6",
        "VERIFY 1702 nope",
        "UPDATE 1702 -1",
        "DELETE 1702 extra",
        "REPORT TOP",
        "REPORT RANGE FILE 10 0",
        "REPORT ALERTS -1",
        "REPORT WAT",
        "ADD 1705 recover.file FILE 10 5",
        "SCAN 1705 GOOD 3",
        "REPORT STATS",
    ])

    add("18_err_domain_recovery", "error_handling", "Missing ids, duplicates and empty undo recover to valid work.", [
        "SCAN 1801 MISSING 3",
        "VERIFY 1801 1",
        "UPDATE 1801 20",
        "DELETE 1801",
        "UNDO",
        "ADD 1801 real.file FILE 20 10",
        "ADD 1801 again.file FILE 30 20",
        "SCAN 1801 MALWARE 4",
        "VERIFY 1801 11",
        "UPDATE 1802 50",
        "DELETE 1802",
        "REPORT STATS",
        "SCAN 1801 MALWARE 5",
        "REPORT ALERTS 3",
        "REPORT TOP 3",
    ])

    stress_lines = []
    for number in range(1, 31):
        stress_lines.append("ADD " + str(number) + " asset" + str(number) + (" FILE " if number % 2 else " APP ") + str((number * 7) % 101) + " " + str(number * 13))
    codes = ["MALWARE", "RANSOMWARE", "PUP", "TROJAN", "ROOTKIT", "SUSPICIOUS"]
    for step in range(570):
        target = rng.randint(1, 55)
        choice = rng.randint(0, 9)
        if choice == 0:
            stress_lines.append("ADD " + str(rng.randint(1, 70)) + " bulk" + str(step) + " FILE " + str(rng.randint(0, 100)) + " " + str(rng.randint(0, 1000000000)))
        elif choice == 1 or choice == 2:
            stress_lines.append("SCAN " + str(target) + " " + rng.choice(codes) + " " + str(rng.randint(1, 5)))
        elif choice == 3:
            stress_lines.append("VERIFY " + str(target) + " " + str(rng.randint(0, 1000000000)))
        elif choice == 4:
            stress_lines.append("UPDATE " + str(target) + " " + str(rng.randint(0, 100)))
        elif choice == 5:
            stress_lines.append("DELETE " + str(target))
        elif choice == 6 or choice == 7:
            stress_lines.append("UNDO")
        elif choice == 8:
            stress_lines.append("REPORT TOP " + str(rng.randint(0, 8)))
        else:
            stress_lines.append(rng.choice(["REPORT STATS", "REPORT ALERTS 4", "REPORT RANGE FILE 20 80"]))
    stress_lines.append("REPORT STATS")
    add("19_stress_scale", "stress", "Six hundred deterministic mixed operations over a growing asset pool.", stress_lines)

    churn = []
    for round_number in range(60):
        base = 2000 + round_number * 4
        churn.append("ADD " + str(base) + " churn" + str(round_number) + " APP " + str((round_number * 11) % 101) + " " + str(base))
        churn.append("SCAN " + str(base) + " " + codes[round_number % len(codes)] + " " + str(1 + round_number % 5))
        churn.append("VERIFY " + str(base) + " " + str(base + 1))
        churn.append("UPDATE " + str(base) + " " + str((round_number * 17) % 101))
        churn.append("REPORT TOP 3")
        churn.append("UNDO")
        churn.append("DELETE " + str(base))
        churn.append("REPORT STATS")
        churn.append("UNDO")
    churn.append("REPORT ALERTS 8")
    churn.append("REPORT STATS")
    add("20_stress_adversarial_churn", "stress", "Interleaved add, scan, verify, update, delete, report and undo churn.", churn)
    return cases


def main():
    os.makedirs(CASE_DIR, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for case in cases:
        lines = case.pop("_lines")
        path = os.path.join(CASE_DIR, case["id"] + ".in")
        text = "\n".join(lines)
        if len(text) > 0:
            text += "\n"
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest_cases.append(case)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p076_securescan",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(manifest_cases), "cases")


if __name__ == "__main__":
    main()
