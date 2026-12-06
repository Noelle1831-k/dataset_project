"""Deterministic generator for the SecurityShield semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
SEED = 2026

ORDER = [
    ("01_smoke_basic", "smoke", "Register two devices and read score, listing and stats."),
    ("02_smoke_workflow", "smoke", "Full lifecycle: enroll, report, patch, access, rank, undo."),
    ("03_func_registry", "functional", "Every device class plus duplicate and malformed enrollment."),
    ("04_func_vuln_triage", "functional", "Many vulnerabilities per device with mixed CVSS values."),
    ("05_func_patch_budget", "functional", "Patch budget drains to zero and rejects further patches."),
    ("06_func_access_threat", "functional", "ALLOW/DENY/BLOCK weights accumulate per device."),
    ("07_func_scan_formula", "functional", "Hand-checkable exposure score arithmetic per class."),
    ("08_func_rank_ties", "functional", "Equal scores fall back to ascending device id."),
    ("09_func_list_open", "functional", "Filtered listing and open-vulnerability ordering."),
    ("10_func_undo_chain", "functional", "Four inverse replays then an exhausted undo stack."),
    ("11_edge_empty", "boundary", "Whitespace-only stdin produces no output."),
    ("12_edge_thresholds", "boundary", "Exact boundary sweeps for crit, sev, cvss and rank k."),
    ("13_edge_zero_neg_extremes", "boundary", "Negative and oversized numeric arguments."),
    ("14_edge_single_and_ties", "boundary", "One device, then a full tie across three devices."),
    ("15_cf_early_exits", "control_flow", "QUIT aborts the remaining stream mid-batch."),
    ("16_cf_loop_continue_break", "control_flow", "Repeated reject/recover cycles across scans."),
    ("17_err_syntax_args", "error_handling", "Arity, token and unknown-command failures."),
    ("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands."),
    ("19_stress_scale", "stress", "Six hundred deterministic mixed commands."),
    ("20_stress_adversarial_churn", "stress", "Interleaved add/update/delete/undo/query churn."),
    ("21_func_median_parity", "functional", "Odd and even fleet sizes exercise floor mean and lower median."),
    ("22_edge_undo_exhaustion", "boundary", "Undo drains exactly to empty and stays empty."),
]


def join(lines):
    return "\n".join(lines) + "\n"


def case_basic():
    return [
        "DEV cam1 front_cam cam 3",
        "DEV sen1 temp_probe sensor 2",
        "SCAN cam1",
        "SCAN sen1",
        "LIST ALL",
        "STATS",
        "QUIT",
    ]


def case_workflow():
    return [
        "DEV gw1 edge_gateway gateway 4",
        "DEV lock1 door_lock lock 5",
        "VULN gw1 v101 4 8500",
        "VULN lock1 v102 2 4100",
        "PATCH v101",
        "ACCESS gw1 BLOCK",
        "ACCESS gw1 DENY",
        "ACCESS lock1 ALLOW",
        "SCAN gw1",
        "SCAN lock1",
        "RANK 2",
        "STATS",
        "UNDO",
        "STATS",
        "QUIT",
    ]


def case_registry():
    lines = [
        "DEV cam1 front_cam cam 3",
        "DEV sen1 temp_probe sensor 2",
        "DEV gw1 edge_gateway gateway 4",
        "DEV hub1 living_hub hub 1",
        "DEV lock1 door_lock lock 5",
        "DEV cam1 shadow_cam cam 2",
        "DEV bad1 bad_class toaster 2",
        "DEV bad2 bad_crit cam 0",
        "DEV bad3 bad_crit2 cam 6",
        "DEV bad4 bad_crit3 cam -2",
        "DEV cam_2 second_view cam 1",
        "LIST ALL",
        "LIST cam",
        "LIST sensor",
        "LIST toaster",
        "STATS",
    ]
    return lines


def case_triage():
    lines = ["DEV cam1 front_cam cam 4", "DEV gw1 edge_gateway gateway 3"]
    for i in range(1, 8):
        lines.append("VULN cam1 c%03d %d %d" % (i, (i % 5) + 1, 1000 + i * 733))
    lines.append("VULN cam1 c001 1 1000")
    lines.append("VULN ghost g001 3 5000")
    lines.append("SCAN cam1")
    lines.append("OPEN cam1")
    lines.append("PATCH c002")
    lines.append("PATCH c002")
    lines.append("SCAN cam1")
    lines.append("OPEN cam1")
    lines.append("STATS")
    return lines


def case_budget():
    lines = ["DEV gw1 edge_gateway gateway 5"]
    for i in range(1, 12):
        lines.append("VULN gw1 b%03d 5 %d" % (i, 9000 - i * 100))
    for i in range(1, 12):
        lines.append("PATCH b%03d" % i)
    lines.append("SCAN gw1")
    lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATS")
    return lines


def case_access():
    lines = ["DEV cam1 front_cam cam 2", "DEV hub1 living_hub hub 2"]
    for i in range(6):
        lines.append("ACCESS cam1 BLOCK")
    for i in range(3):
        lines.append("ACCESS cam1 DENY")
    lines.append("ACCESS cam1 ALLOW")
    lines.append("ACCESS hub1 DENY")
    lines.append("SCAN cam1")
    lines.append("SCAN hub1")
    lines.append("RANK 2")
    lines.append("STATS")
    return lines


def case_formula():
    lines = [
        "DEV gw1 edge_gateway gateway 5",
        "DEV cam1 front_cam cam 1",
        "DEV sen1 temp_probe sensor 3",
        "DEV hub1 living_hub hub 4",
        "DEV lock1 door_lock lock 2",
        "VULN gw1 g1 5 10000",
        "VULN gw1 g2 3 250",
        "VULN cam1 c1 1 9999",
        "ACCESS gw1 BLOCK",
        "ACCESS gw1 BLOCK",
        "ACCESS cam1 DENY",
        "PATCH g2",
        "SCAN gw1",
        "SCAN cam1",
        "SCAN sen1",
        "SCAN hub1",
        "SCAN lock1",
        "RANK 5",
        "STATS",
    ]
    return lines


def case_rank_ties():
    lines = [
        "DEV z1 zeta cam 1",
        "DEV a1 alpha cam 1",
        "DEV m1 mu cam 1",
        "DEV b1 beta cam 2",
        "RANK 4",
        "RANK 1",
        "RANK 0",
        "RANK 9",
        "LIST ALL",
    ]
    return lines


def case_list_open():
    lines = [
        "DEV cam1 front_cam cam 3",
        "DEV cam2 back_cam cam 3",
        "DEV lock1 door_lock lock 1",
        "VULN cam1 a1 1 100",
        "VULN cam1 a2 5 9900",
        "VULN cam1 a3 3 5000",
        "VULN cam2 a4 2 2000",
        "VULN lock1 a5 4 4000",
        "PATCH a2",
        "LIST ALL",
        "LIST cam",
        "LIST lock",
        "LIST hub",
        "OPEN cam1",
        "OPEN cam2",
        "OPEN lock1",
        "STATS",
    ]
    return lines


def case_undo_chain():
    return [
        "DEV cam1 front_cam cam 3",
        "VULN cam1 v1 4 8000",
        "PATCH v1",
        "ACCESS cam1 BLOCK",
        "SCAN cam1",
        "UNDO",
        "SCAN cam1",
        "UNDO",
        "SCAN cam1",
        "UNDO",
        "SCAN cam1",
        "UNDO",
        "STATS",
        "UNDO",
        "RANK 3",
        "STATS",
    ]


def case_empty():
    return ["", "   ", "\t", "  \t  ", ""]


def case_thresholds():
    lines = [
        "DEV lowcam lc cam 1",
        "DEV highcam hc cam 5",
        "DEV crit0 c0 cam 0",
        "DEV crit6 c6 cam 6",
        "VULN lowcam s0 0 0",
        "VULN lowcam s1 1 0",
        "VULN lowcam s5 5 10000",
        "VULN lowcam s6 6 10000",
        "VULN lowcam sx 1 10001",
        "VULN lowcam sy 1 -1",
        "VULN lowcam n1 5 9999",
        "PATCH s1",
        "PATCH s0",
        "PATCH nope",
        "RANK 0",
        "RANK 1",
        "RANK 1000",
        "RANK 1001",
        "RANK -1",
        "SCAN lowcam",
        "STATS",
    ]
    return lines


def case_extremes():
    return [
        "RANK -1",
        "RANK -999",
        "DEV cam1 front_cam cam -5",
        "DEV cam2 front_cam cam 999999999999",
        "DEV cam3 front_cam cam 3",
        "VULN cam3 v1 -1 -1",
        "VULN cam3 v2 5 10000",
        "VULN cam3 v3 5 00000",
        "PATCH v2",
        "PATCH v3",
        "ACCESS cam3 BLOCK",
        "ACCESS cam3 block",
        "SCAN cam3",
        "SCAN missing",
        "STATS",
    ]


def case_single_ties():
    return [
        "DEV solo solo_dev sensor 1",
        "SCAN solo",
        "RANK 1",
        "LIST ALL",
        "STATS",
        "DEV t1 tie_a cam 1",
        "DEV t2 tie_b cam 1",
        "DEV t3 tie_c cam 1",
        "RANK 3",
        "RANK 2",
        "STATS",
    ]


def case_early_exits():
    return [
        "DEV cam1 front_cam cam 2",
        "BOGUS cam1",
        "QUIT",
        "DEV cam2 never_seen cam 2",
        "SCAN cam1",
        "STATS",
    ]


def case_loop_flags():
    lines = ["DEV gw1 edge_gateway gateway 4", "DEV cam1 front_cam cam 2"]
    for i in range(1, 7):
        lines.append("VULN gw1 r%02d %d %d" % (i, ((i - 1) % 5) + 1, 4000))
        lines.append("ACCESS gw1 %s" % ("BLOCK" if i % 2 == 0 else "ALLOW"))
        lines.append("PATCH r%02d" % i)
        lines.append("SCAN gw1")
        lines.append("UNDO")
    lines.append("SCAN gw1")
    lines.append("STATS")
    return lines


def case_syntax():
    return [
        "DEV",
        "DEV a",
        "DEV a b",
        "DEV a b cam",
        "DEV a b cam 3 extra",
        "VULN",
        "VULN cam1",
        "VULN cam1 v1",
        "VULN cam1 v1 3",
        "PATCH",
        "PATCH v1 v2",
        "ACCESS",
        "ACCESS cam1",
        "ACCESS cam1 MAYBE",
        "ACCESS cam1 BLOCK extra",
        "SCAN",
        "SCAN a b",
        "RANK",
        "RANK 1 2",
        "LIST",
        "LIST cam extra",
        "STATS now",
        "UNDO now",
        "FROBNICATE x",
        "DEVV a b cam 1",
        "",
        "DEV ok1 ok_name cam 2",
        "SCAN ok1",
        "STATS",
    ]


def case_domain_recovery():
    return [
        "DEV cam1 front_cam cam 2",
        "DEV cam1 front_cam cam 3",
        "VULN cam1 v1 3 5000",
        "VULN cam1 v1 4 6000",
        "VULN ghost v2 3 5000",
        "PATCH v1",
        "PATCH v1",
        "PATCH v9",
        "ACCESS ghost BLOCK",
        "ACCESS cam1 BLOCK",
        "SCAN ghost",
        "LIST ALL",
        "OPEN ghost",
        "RANK 1",
        "DEV cam_2 second cam 4",
        "VULN cam_2 v2 4 4000",
        "SCAN cam_2",
        "RANK 2",
        "STATS",
        "UNDO",
        "STATS",
    ]


def case_median():
    lines = ["DEV a1 x_a sensor 1", "DEV b1 x_b sensor 1", "DEV c1 x_c sensor 1"]
    lines.append("VULN a1 va 5 9000")
    lines.append("STATS")
    lines.append("DEV d1 x_d sensor 3")
    lines.append("VULN b1 vb 2 1000")
    lines.append("ACCESS c1 DENY")
    lines.append("STATS")
    lines.append("DEV e1 x_e hub 5")
    lines.append("VULN e1 ve 5 10000")
    lines.append("PATCH va")
    lines.append("STATS")
    lines.append("LIST ALL")
    return lines


def case_undo_exhaust():
    lines = ["DEV z1 z_dev cam 2", "VULN z1 v1 2 2000", "ACCESS z1 BLOCK"]
    for i in range(5):
        lines.append("UNDO")
    lines.append("STATS")
    lines.append("DEV z2 z_dev2 cam 3")
    lines.append("UNDO")
    lines.append("RANK 3")
    return lines


def stress_scale(rng):
    lines = []
    ids = []
    classes = ["cam", "sensor", "gateway", "hub", "lock"]
    for i in range(1, 41):
        did = "d%02d" % i
        ids.append(did)
        lines.append("DEV %s node_%02d %s %d" % (did, i, classes[i % 5], (i % 5) + 1))
    vuln_ids = []
    for i in range(1, 61):
        did = ids[(i * 7) % len(ids)]
        vid = "vv%03d" % i
        vuln_ids.append(vid)
        lines.append("VULN %s %s %d %d" % (did, vid, (i % 5) + 1, (i * 157) % 10001))
    for i in range(0, 60, 3):
        lines.append("PATCH %s" % vuln_ids[i])
    for i in range(120):
        did = ids[(i * 11) % len(ids)]
        verdict = ["ALLOW", "DENY", "BLOCK"][i % 3]
        lines.append("ACCESS %s %s" % (did, verdict))
    steps = 0
    while steps < 300:
        pick = (steps * 13 + 5) % 7
        if pick == 0:
            did = ids[(steps * 3) % len(ids)]
            lines.append("SCAN %s" % did)
        elif pick == 1:
            lines.append("RANK %d" % ((steps % 9) + 1))
        elif pick == 2:
            lines.append("STATS")
        elif pick == 3:
            lines.append("LIST %s" % classes[steps % 5])
        elif pick == 4:
            did = ids[(steps * 5) % len(ids)]
            lines.append("OPEN %s" % did)
        elif pick == 5:
            lines.append("UNDO")
        else:
            lines.append("LIST ALL")
        steps += 1
    return lines


def stress_churn(rng):
    lines = []
    ids = []
    classes = ["cam", "sensor", "gateway", "hub", "lock"]
    vuln_ids = []
    for i in range(1, 26):
        did = "c%02d" % i
        ids.append(did)
        lines.append("DEV %s churn_%02d %s %d" % (did, i, classes[(i * 3) % 5], (i % 5) + 1))
    for i in range(1, 41):
        did = ids[(i * 5) % len(ids)]
        vid = "u%03d" % i
        vuln_ids.append(vid)
        lines.append("VULN %s %s %d %d" % (did, vid, ((i * 2) % 5) + 1, (i * 211) % 10001))
    for i in range(1, 51):
        did = ids[(i * 7) % len(ids)]
        verdict = ["ALLOW", "DENY", "BLOCK"][(i * 2) % 3]
        lines.append("ACCESS %s %s" % (did, verdict))
    ops = 0
    while ops < 400:
        pick = (ops * 17 + 3) % 9
        if pick == 0:
            lines.append("PATCH %s" % vuln_ids[(ops * 3) % len(vuln_ids)])
        elif pick == 1:
            lines.append("UNDO")
        elif pick == 2:
            did = ids[(ops * 5) % len(ids)]
            lines.append("SCAN %s" % did)
        elif pick == 3:
            lines.append("RANK %d" % ((ops % 6) + 1))
        elif pick == 4:
            lines.append("LIST %s" % classes[ops % 5])
        elif pick == 5:
            did = ids[ops % len(ids)]
            lines.append("OPEN %s" % did)
        elif pick == 6:
            lines.append("STATS")
        elif pick == 7:
            lines.append("ACCESS %s DENY" % ids[(ops * 9) % len(ids)])
        else:
            lines.append("VULN %s e%03d 2 1500" % (ids[(ops * 11) % len(ids)], ops))
        ops += 1
    return lines


def build():
    rng = random.Random(SEED)
    cases = {
        "01_smoke_basic": case_basic(),
        "02_smoke_workflow": case_workflow(),
        "03_func_registry": case_registry(),
        "04_func_vuln_triage": case_triage(),
        "05_func_patch_budget": case_budget(),
        "06_func_access_threat": case_access(),
        "07_func_scan_formula": case_formula(),
        "08_func_rank_ties": case_rank_ties(),
        "09_func_list_open": case_list_open(),
        "10_func_undo_chain": case_undo_chain(),
        "11_edge_empty": case_empty(),
        "12_edge_thresholds": case_thresholds(),
        "13_edge_zero_neg_extremes": case_extremes(),
        "14_edge_single_and_ties": case_single_ties(),
        "15_cf_early_exits": case_early_exits(),
        "16_cf_loop_continue_break": case_loop_flags(),
        "17_err_syntax_args": case_syntax(),
        "18_err_domain_recovery": case_domain_recovery(),
        "19_stress_scale": stress_scale(rng),
        "20_stress_adversarial_churn": stress_churn(rng),
        "21_func_median_parity": case_median(),
        "22_edge_undo_exhaustion": case_undo_exhaust(),
    }
    return cases


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    cases = build()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p059_securityshield",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for cid, tag, desc in ORDER:
        lines = cases[cid]
        path = os.path.join(CASES_DIR, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(join(lines))
        manifest["cases"].append(
            {
                "id": cid,
                "tag": tag,
                "in_file": "cases/" + cid + ".in",
                "out_file": "cases/" + cid + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": desc,
            }
        )
    out_path = os.path.join(BASE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("wrote %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
