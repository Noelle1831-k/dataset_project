"""Deterministic case generator for the ThreatHunter CLI (22 cases, 6 tags)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
TASK_ID = "p085_threathunter"
CATS = ["malware", "phishing", "exfil", "lateral", "recon", "c2"]
HOSTS = ["web01", "web02", "db01", "db02", "edge-1", "proxy_3"]


def add(eid, host, cat, score, ts):
    return "ADD %d %s %s %d %d" % (eid, host, cat, score, ts)


def cases():
    out = []

    # 01 smoke basic
    out.append(("01_smoke_basic", "smoke",
                "Five adds, one update, a range scan and summary stats.",
                [
                    add(1, "web01", "malware", 900, 1000),
                    add(2, "db01", "exfil", 700, 1005),
                    add(3, "web02", "phishing", 320, 1010),
                    "UPDATE 3 score 640",
                    "FIND ALL 600 1000",
                    "RANK 2 ALL",
                    "STATS",
                ]))

    # 02 smoke workflow
    out.append(("02_smoke_workflow", "smoke",
                "Full workflow: add, update, delete, undo, hunt and rank.",
                [
                    add(10, "edge-1", "c2", 510, 200),
                    add(11, "edge-1", "c2", 780, 205),
                    add(12, "proxy_3", "recon", 140, 900),
                    "UPDATE 12 cat lateral",
                    "DEL 10",
                    "UNDO",
                    "HUNT 10 2",
                    "RANK 3 ALL",
                    "STATS",
                ]))

    # 03 functional update fields
    out.append(("03_func_update_fields", "functional",
                "Every UPDATE field plus the reject paths for unknown fields.",
                [
                    add(1, "web01", "malware", 200, 100),
                    "UPDATE 1 score 950",
                    "UPDATE 1 host db02",
                    "UPDATE 1 cat exfil",
                    "UPDATE 1 ts 999999999",
                    "UPDATE 1 weight 5",
                    "UPDATE 1 cat bogus",
                    "UPDATE 1 score 5000",
                    "FIND ALL 0 1000",
                    "STATS",
                ]))

    # 04 functional delete + undo
    out.append(("04_func_del_undo", "functional",
                "Delete restores through UNDO then delete again wins.",
                [
                    add(4, "db01", "lateral", 640, 40),
                    add(5, "db02", "c2", 610, 45),
                    "DEL 4",
                    "FIND db01 0 1000",
                    "UNDO",
                    "FIND db01 0 1000",
                    "DEL 4",
                    "DEL 4",
                    "UNDO",
                    "UNDO",
                    "STATS",
                ]))

    # 05 functional find ranges
    out.append(("05_func_find_ranges", "functional",
                "Category filters, inclusive score bands and empty scans.",
                [
                    add(1, "web01", "malware", 0, 10),
                    add(2, "web01", "malware", 500, 20),
                    add(3, "db01", "exfil", 500, 30),
                    add(4, "db02", "exfil", 1000, 40),
                    add(5, "edge-1", "recon", 999, 50),
                    "FIND ALL 500 500",
                    "FIND exfil 0 1000",
                    "FIND malware 1 499",
                    "FIND recon 1000 1000",
                    "FIND bogus 0 1000",
                    "FIND ALL 900 100",
                ]))

    # 06 functional rank ties
    out.append(("06_func_rank_ties", "functional",
                "Weighted risk ordering with host then id tie-breaks and k clamp.",
                [
                    add(7, "web02", "malware", 300, 100),
                    add(3, "web01", "malware", 300, 90),
                    add(9, "web01", "malware", 300, 110),
                    add(2, "db01", "exfil", 400, 80),
                    add(5, "db02", "recon", 1000, 70),
                    "RANK 3 ALL",
                    "RANK 10 ALL",
                    "RANK 1 malware",
                    "RANK 2 exfil",
                    "RANK 0 ALL",
                ]))

    # 07 functional hunt window
    out.append(("07_func_hunt_window", "functional",
                "Sliding windows with exact-span boundaries and host ordering.",
                [
                    add(1, "h1", "malware", 100, 100),
                    add(2, "h1", "malware", 200, 105),
                    add(3, "h1", "malware", 300, 110),
                    add(4, "h1", "malware", 400, 200),
                    add(5, "h2", "c2", 500, 10),
                    add(6, "h2", "c2", 600, 20),
                    add(7, "h2", "c2", 700, 21),
                    add(8, "h2", "c2", 800, 22),
                    add(9, "h2", "c2", 900, 23),
                    add(10, "h3", "recon", 150, 50),
                    add(11, "h3", "recon", 250, 60),
                    "HUNT 5 2",
                    "HUNT 3 3",
                    "HUNT 1 2",
                    "HUNT 0 2",
                    "HUNT 10 1",
                ]))

    # 08 functional stats median
    out.append(("08_func_stats_median", "functional",
                "Floor average and median for odd then even populations.",
                [
                    add(1, "web01", "malware", 400, 1),
                    add(2, "web01", "malware", 900, 2),
                    add(3, "db01", "exfil", 1000, 3),
                    "STATS",
                    add(4, "db02", "c2", 101, 4),
                    "STATS",
                    "DEL 2",
                    "STATS",
                ]))

    # 09 functional multi undo
    out.append(("09_func_multi_undo", "functional",
                "Several inverse steps replayed in reverse order.",
                [
                    add(1, "web01", "malware", 700, 10),
                    "UPDATE 1 score 100",
                    "UPDATE 1 host db01",
                    add(2, "db02", "c2", 250, 20),
                    "DEL 2",
                    "UNDO",
                    "UNDO",
                    "STATS",
                    "UNDO",
                    "STATS",
                    "UNDO",
                    "UNDO",
                    "STATS",
                ]))

    # 10 functional cross state
    out.append(("10_func_cross_state", "functional",
                "Id reuse after delete and latest-write-wins updates.",
                [
                    add(8, "web02", "phishing", 300, 500),
                    "DEL 8",
                    add(8, "db01", "c2", 880, 520),
                    "UPDATE 8 score 120",
                    "FIND ALL 0 1000",
                    "UNDO",
                    "FIND ALL 0 1000",
                    "RANK 1 ALL",
                ]))

    # 11 edge empty
    out.append(("11_edge_empty", "boundary",
                "Empty and whitespace-only input produces no output.",
                ["", "   ", "\t\t", ""]))

    # 12 edge thresholds
    out.append(("12_edge_thresholds", "boundary",
                "Exact 0/1000/1001 scores, lo==hi bands and window edges.",
                [
                    add(1, "web01", "malware", 0, 0),
                    add(2, "web01", "malware", 1000, 1),
                    add(3, "web01", "malware", 1001, 2),
                    "FIND ALL 0 0",
                    "FIND ALL 1000 1000",
                    "FIND ALL 1000 999",
                    "RANK 1 ALL",
                    "HUNT 1 2",
                    "HUNT 2 2",
                    "HUNT 9999999 2",
                ]))

    # 13 edge zero negative extremes
    out.append(("13_edge_zero_neg_extremes", "boundary",
                "Signed zero, negatives and oversized integers are rejected.",
                [
                    "ADD 0 h1 malware 10 10",
                    "ADD -3 h1 malware 10 10",
                    add(1, "h1", "malware", -1, 10),
                    add(2, "h1", "malware", 0, -5),
                    add(3, "h1", "malware", 0, 0),
                    "UPDATE 3 score -0",
                    "UPDATE 3 ts +7",
                    "FIND ALL -1 100",
                    "RANK -1 ALL",
                    add(4, "h1", "malware", 1, 1000000001),
                    "ADD 999999999999 h1 malware 1 1",
                    "STATS",
                ]))

    # 14 edge single and ties
    out.append(("14_edge_single_and_ties", "boundary",
                "Single-event store plus identical score/host ties.",
                [
                    add(42, "solo", "recon", 42, 42),
                    "STATS",
                    "RANK 5 ALL",
                    "FIND ALL 42 42",
                    "HUNT 1 2",
                    "UNDO",
                    "STATS",
                ]))

    # 15 control flow early exits
    out.append(("15_cf_early_exits", "control_flow",
                "QUIT stops the stream, blank lines are skipped silently.",
                [
                    add(1, "web01", "malware", 800, 100),
                    "",
                    "BOGUS 1 2",
                    "   ",
                    "RANK 1 ALL",
                    "quit",
                    "DEL 1",
                    "STATS",
                ]))

    # 16 control flow loops
    out.append(("16_cf_loop_continue_break", "control_flow",
                "Scans that skip rows, exhaust windows and drain history.",
                [
                    add(1, "web01", "malware", 100, 1000),
                    add(2, "web01", "malware", 200, 1001),
                    add(3, "db01", "exfil", 300, 1002),
                    add(4, "db01", "exfil", 400, 1003),
                    add(5, "db02", "c2", 500, 1004),
                    "FIND malware 0 1000",
                    "FIND exfil 250 350",
                    "HUNT 2 2",
                    "RANK 5 ALL",
                    "UNDO",
                    "UNDO",
                    "UNDO",
                    "UNDO",
                    "UNDO",
                    "STATS",
                ]))

    # 17 error syntax and args
    out.append(("17_err_syntax_args", "error_handling",
                "Wrong arity, unknown verbs and mixed-case commands.",
                [
                    "ADD 1 h1 malware 10",
                    "ADD 1 h1 malware 10 10 extra",
                    "UPDATE 1 score",
                    "DEL",
                    "UNDO 1",
                    "FIND ALL 0",
                    "RANK",
                    "HUNT 5",
                    "STATS 1",
                    "add 1 h1 malware 10 10",
                    "STATS",
                ]))

    # 18 error domain recovery
    out.append(("18_err_domain_recovery", "error_handling",
                "Domain errors followed by valid recovery commands.",
                [
                    add(1, "web01", "malware", 300, 100),
                    "ADD 1 web02 c2 500 200",
                    "ADD 2 web*2 c2 500 200",
                    "ADD 3 web02 nope 500 200",
                    add(4, "web02", "c2", 2000, 200),
                    add(5, "web02", "c2", 500, 2000000000),
                    "UPDATE 9 score 100",
                    "UPDATE 1 network 7",
                    "UPDATE 1 cat malwarex",
                    "DEL 77",
                    "FIND ALL 500 100",
                    "HUNT 100 11",
                    "ADD 6 web02 c2 500 300",
                    "FIND ALL 0 1000",
                    "STATS",
                ]))

    # 19 stress scale
    rng = random.Random(2026)
    lines = []
    for i in range(1, 241):
        host = HOSTS[i % len(HOSTS)]
        cat = CATS[(i * 3) % len(CATS)]
        lines.append(add(i, host, cat, (i * 37) % 1001, i * 7 % 5000))
    for i in range(1, 241, 5):
        lines.append("UPDATE %d score %d" % (i, (i * 91) % 1001))
    for i in range(2, 240, 37):
        lines.append("DEL %d" % i)
    for j in range(6):
        lines.append("FIND %s %d %d" % (CATS[j % len(CATS)], j * 150, 400 + j * 100))
        lines.append("RANK %d %s" % (5 + j, CATS[(j + 2) % len(CATS)]))
    lines.append("HUNT 200 3")
    lines.append("HUNT 50 4")
    lines.append("STATS")
    for j in range(20):
        lines.append("UNDO")
    lines.append("FIND ALL 0 1000")
    lines.append("STATS")
    lines.append("RANK 8 ALL")
    out.append(("19_stress_scale", "stress",
                "Deterministic scale run: 240 adds, updates, deletes, scans, undos.",
                lines))

    # 20 stress adversarial churn
    rng2 = random.Random(2026)
    lines = []
    live = []
    next_id = 1000
    for step in range(360):
        pick = rng2.randint(1, 100)
        if pick <= 42:
            next_id += 1
            host = HOSTS[rng2.randrange(len(HOSTS))]
            cat = CATS[rng2.randrange(len(CATS))]
            lines.append(add(next_id, host, cat, rng2.randint(0, 1000), rng2.randint(0, 900)))
            live.append(next_id)
        elif pick <= 68 and live:
            eid = live[rng2.randrange(len(live))]
            lines.append("UPDATE %d score %d" % (eid, rng2.randint(0, 1000)))
        elif pick <= 84 and live:
            eid = live.pop(rng2.randrange(len(live)))
            lines.append("DEL %d" % eid)
        elif pick <= 94:
            lines.append("UNDO")
        else:
            lines.append("FIND ALL %d %d" % (rng2.randint(0, 400), 500 + rng2.randint(0, 500)))
        if step % 23 == 0:
            lines.append("RANK %d ALL" % (1 + step % 7))
        if step % 31 == 0:
            lines.append("HUNT %d 2" % (20 + step % 60))
        if step % 47 == 0:
            lines.append("STATS")
    lines.append("STATS")
    lines.append("RANK 6 ALL")
    out.append(("20_stress_adversarial_churn", "stress",
                "Interleaved add/update/delete/undo churn with periodic queries.",
                lines))

    # 21 boundary history cap
    lines = []
    for i in range(1, 71):
        lines.append(add(i, "web01", "recon", i * 13 % 1001, i))
    for i in range(70):
        lines.append("UNDO")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("FIND ALL 0 1000")
    out.append(("21_boundary_history_cap", "boundary",
                "Journal keeps 64 inverses: 70 undos leave six events, then E_EMPTY.",
                lines))

    # 22 functional empty results
    out.append(("22_func_empty_results", "functional",
                "Empty-store FIND, RANK, HUNT and STATS payloads.",
                [
                    "FIND ALL 0 1000",
                    "RANK 5 ALL",
                    "RANK 1 malware",
                    "HUNT 100 2",
                    "STATS",
                    "DEL 1",
                    "UNDO",
                ]))

    return out


def build():
    if not os.path.isdir(CASE_DIR):
        os.makedirs(CASE_DIR)
    records = []
    for cid, tag, desc, lines in cases():
        body = "".join(line + "\n" for line in lines)
        name = cid + ".in"
        path = os.path.join(CASE_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(body)
        records.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return records


if __name__ == "__main__":
    entries = build()
    print("generated %d cases" % len(entries))
