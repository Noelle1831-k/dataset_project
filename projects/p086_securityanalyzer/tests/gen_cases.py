"""Deterministic generator for the SecurityAnalyzer semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def add(cid, tag, desc, body):
    path = os.path.join(CASES_DIR, cid + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(body)
    CASES.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        }
    )


def block(*lines):
    return "\n".join(lines) + "\n"


def stress_scale(rng):
    lines = []
    assets = []
    vulns = []
    for i in range(60):
        aid = "A%03d" % i
        lines.append("ASSET %s host%03d %d" % (aid, i, rng.randint(1, 5)))
        assets.append(aid)
    for i in range(320):
        vid = "V%04d" % i
        aid = assets[rng.randrange(len(assets))]
        lines.append(
            "VULN %s %s %d %d" % (vid, aid, rng.randint(1, 4), rng.randrange(0, 10001))
        )
        vulns.append(vid)
        if i % 20 == 7:
            lines.append("RANK %d" % rng.randint(1, 6))
        if i % 25 == 3:
            lines.append("AUDIT")
        if i % 15 == 0:
            lines.append("LIST %d" % rng.randint(0, 4))
    for _ in range(150):
        vid = vulns[rng.randrange(len(vulns))]
        choice = rng.randint(0, 9)
        if choice < 6:
            lines.append("PATCH " + vid)
        elif choice == 6:
            lines.append("UNDO")
        elif choice == 7:
            lines.append("LIST 3")
        elif choice == 8:
            lines.append("AUDIT")
        else:
            lines.append("RANK 4")
    lines.append("AUDIT")
    lines.append("RANK 12")
    lines.append("LIST 2")
    return block(*lines)


def stress_churn(rng):
    lines = []
    for i in range(40):
        lines.append("ASSET C%02d node%02d %d" % (i, i, rng.randint(1, 5)))
    vulns = []
    for i in range(90):
        vid = "W%03d" % i
        lines.append(
            "VULN %s C%02d %d %d"
            % (vid, rng.randrange(40), rng.randint(1, 4), rng.randint(0, 10000))
        )
        vulns.append(vid)
        op = rng.randrange(7)
        if op == 0:
            lines.append("PATCH %s" % vulns[rng.randrange(len(vulns))])
        elif op == 1:
            lines.append("UNDO")
        elif op == 2:
            lines.append("LIST %d" % rng.randint(0, 4))
        elif op == 3:
            lines.append("RANK %d" % rng.randint(1, 8))
        elif op == 4:
            lines.append("AUDIT")
        elif op == 5:
            lines.append("VULN %s C99 3 500" % vid)
        else:
            lines.append("PATCH W999")
    for _ in range(25):
        lines.append("UNDO")
    lines.append("AUDIT")
    lines.append("LIST 4")
    lines.append("RANK 5")
    lines.append("ASSET C40 fresh 4")
    lines.append("VULN W900 C40 4 8800")
    lines.append("AUDIT")
    return block(*lines)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    rng = random.Random(2026)
    add(
        "01_smoke_basic",
        "smoke",
        "Register two assets and two findings, list and audit.",
        block(
            "ASSET A1 web-server 2",
            "ASSET A2 db-server 4",
            "VULN V1 A1 3 6000",
            "VULN V2 A2 4 7500",
            "LIST 0",
            "AUDIT",
            "QUIT",
        ),
    )
    add(
        "02_smoke_workflow",
        "smoke",
        "Rank, patch, audit and roll the patch back.",
        block(
            "ASSET A1 edge 3",
            "VULN V1 A1 4 8800",
            "VULN V2 A1 2 4100",
            "RANK 1",
            "PATCH V1",
            "AUDIT",
            "UNDO",
            "AUDIT",
            "UNDO",
            "LIST 4",
        ),
    )
    add(
        "03_func_asset_crud",
        "functional",
        "Asset duplicates, range rejection and undo removal.",
        block(
            "ASSET A1 alpha 4",
            "ASSET A1 alpha 4",
            "ASSET A2 beta 0",
            "ASSET A3 gamma 9",
            "ASSET A4 1234567890123456789012345678901234 1",
            "AUDIT",
            "UNDO",
            "AUDIT",
            "ASSET A2 beta 3",
            "LIST 0",
        ),
    )
    add(
        "04_func_findings_crud",
        "functional",
        "Finding validation, duplicate ids, patching and audit counts.",
        block(
            "ASSET A1 core 5",
            "VULN V1 A1 4 9500",
            "VULN V1 A1 2 100",
            "VULN V2 A1 5 9000",
            "VULN V3 A1 0 500",
            "VULN V4 A1 3 10001",
            "VULN V5 A9 2 3000",
            "VULN V6 A1 1 0",
            "LIST 1",
            "PATCH V1",
            "PATCH V1",
            "PATCH V9",
            "AUDIT",
        ),
    )
    add(
        "05_func_list_filter",
        "functional",
        "Every min-severity filter level over a mixed finding set.",
        block(
            "ASSET A1 one 1",
            "ASSET A2 two 2",
            "VULN V1 A1 1 10",
            "VULN V2 A1 2 20",
            "VULN V3 A2 3 30",
            "VULN V4 A2 4 40",
            "VULN V5 A1 2 50",
            "LIST 0",
            "LIST 1",
            "LIST 2",
            "LIST 3",
            "LIST 4",
        ),
    )
    add(
        "06_func_rank_ties",
        "functional",
        "Score ties break by ascending asset id, k is clamped.",
        block(
            "ASSET A2 two 2",
            "ASSET A1 one 2",
            "ASSET A3 three 2",
            "VULN V1 A1 2 5000",
            "VULN V2 A2 2 5000",
            "VULN V3 A3 4 1000",
            "RANK 5",
            "RANK 1",
            "RANK 2",
        ),
    )
    add(
        "07_func_risk_formula",
        "functional",
        "Patched findings leave the risk sum; floor division truncates.",
        block(
            "ASSET A1 f 1",
            "ASSET A2 g 5",
            "VULN V1 A1 1 999",
            "VULN V2 A1 4 10000",
            "VULN V3 A2 2 1",
            "VULN V4 A2 3 3333",
            "PATCH V2",
            "RANK 2",
            "AUDIT",
        ),
    )
    add(
        "08_func_undo_stack",
        "functional",
        "Deep LIFO unwind across findings, patches and assets.",
        block(
            "ASSET A1 x 1",
            "ASSET A2 y 2",
            "VULN V1 A1 3 2000",
            "VULN V2 A1 2 1000",
            "UNDO",
            "UNDO",
            "VULN V3 A1 1 500",
            "PATCH V3",
            "UNDO",
            "PATCH V3",
            "UNDO",
            "UNDO",
            "UNDO",
            "UNDO",
            "AUDIT",
        ),
    )
    add(
        "09_func_patch_cycle",
        "functional",
        "Patch several findings, unwind and re-patch selectively.",
        block(
            "ASSET A1 s 4",
            "ASSET A2 t 2",
            "VULN V1 A1 4 9000",
            "VULN V2 A1 3 7000",
            "VULN V3 A2 2 4000",
            "VULN V4 A2 1 1000",
            "PATCH V1",
            "PATCH V3",
            "AUDIT",
            "UNDO",
            "AUDIT",
            "PATCH V3",
            "PATCH V2",
            "AUDIT",
            "LIST 3",
        ),
    )
    add(
        "10_func_cross_state",
        "functional",
        "Interleaved CRUD, filters, ranking and aggregate queries.",
        block(
            "ASSET A3 gamma 1",
            "ASSET A1 alpha 5",
            "ASSET A2 beta 2",
            "VULN V5 A2 1 100",
            "VULN V2 A1 3 6000",
            "VULN V7 A3 2 2500",
            "PATCH V2",
            "RANK 3",
            "AUDIT",
            "LIST 2",
            "UNDO",
            "UNDO",
            "VULN V9 A3 4 8100",
            "RANK 2",
            "AUDIT",
        ),
    )
    add(
        "11_edge_empty",
        "boundary",
        "Whitespace-only stdin produces no output.",
        "\n   \n\t\n\r\n\n",
    )
    add(
        "12_edge_thresholds",
        "boundary",
        "Exact acceptance edges for tier, severity and basis points.",
        block(
            "ASSET T1 t1 1",
            "ASSET T5 t5 5",
            "ASSET T6 t6 6",
            "ASSET T0 t0 0",
            "ASSET TP tplus +5",
            "VULN V1 T1 1 0",
            "VULN V2 T5 4 10000",
            "VULN V3 T1 5 1",
            "VULN V4 T5 0 1",
            "VULN V5 T1 2 -1",
            "VULN V6 T1 3 10001",
            "VULN V7 T1 4 0",
            "LIST 4",
            "AUDIT",
            "RANK 3",
        ),
    )
    add(
        "13_edge_zero_neg_extremes",
        "boundary",
        "Zero scores, negative numbers and out-of-domain ids.",
        block(
            "ASSET Z1 z 1",
            "ASSET Z2 zz 5",
            "VULN V1 Z1 1 0",
            "VULN V2 Z2 4 10000",
            "VULN V3 Z1 3 999",
            "RANK 3",
            "AUDIT",
            "ASSET Q1 q -3",
            "ASSET Q2 q 100",
            "VULN V4 Z9 2 5",
            "LIST 0",
        ),
    )
    add(
        "14_edge_single_and_ties",
        "boundary",
        "Single-asset reports and an all-zero score tie cluster.",
        block(
            "ASSET A1 only 3",
            "RANK 4",
            "AUDIT",
            "ASSET A2 pair 3",
            "ASSET A3 pair 3",
            "RANK 3",
            "AUDIT",
            "RANK 1",
        ),
    )
    add(
        "15_cf_early_exits",
        "control_flow",
        "Arity guards short-circuit before any state mutation.",
        block(
            "BOGUS",
            "ASSET",
            "ASSET A1 n 3",
            "ASSET A1 n 3",
            "VULN V1 A1 4",
            "PATCH A1",
            "RANK 0",
            "LIST 9",
            "UNDO extra",
            "AUDIT extra",
            "AUDIT",
        ),
    )
    add(
        "16_cf_loop_continue_break",
        "control_flow",
        "Patched rows are skipped while scans continue to later ids.",
        block(
            "ASSET A1 x 2",
            "ASSET A2 x 3",
            "ASSET A3 x 1",
            "ASSET A4 x 5",
            "ASSET A5 x 2",
            "VULN V1 A1 2 500",
            "VULN V2 A1 4 9000",
            "VULN V3 A2 3 4000",
            "VULN V4 A2 1 100",
            "VULN V5 A3 4 7000",
            "VULN V6 A3 2 6000",
            "VULN V7 A4 1 0",
            "VULN V8 A5 3 2500",
            "VULN V9 A5 4 10000",
            "VULN V10 A1 1 300",
            "PATCH V2",
            "PATCH V4",
            "PATCH V7",
            "PATCH V10",
            "LIST 3",
            "RANK 5",
            "AUDIT",
            "LIST 0",
        ),
    )
    add(
        "17_err_syntax_args",
        "error_handling",
        "Unknown commands, bad arity, bad numbers, then clean recovery.",
        block(
            "FLUSH",
            "ASSET A1",
            "ASSET A1 ok 2.5",
            "ASSET A1 ok two",
            "ASSET A1 12345678901234567890123456789012345 3",
            "VULN V1 A1 x 100",
            "PATCH",
            "LIST",
            "LIST a",
            "RANK",
            "RANK -2",
            "AUDIT",
            "ASSET A1 ok 2",
            "VULN V1 A1 3 4500",
            "PATCH V1",
            "RANK 1",
        ),
    )
    add(
        "18_err_domain_recovery",
        "error_handling",
        "Domain errors followed by valid mutations of the same entities.",
        block(
            "PATCH V0",
            "VULN V1 A0 3 100",
            "ASSET A1 base 2",
            "ASSET A1 base 4",
            "VULN V1 A1 2 3000",
            "VULN V1 A1 4 9000",
            "PATCH V1",
            "PATCH V1",
            "UNDO",
            "UNDO",
            "PATCH V1",
            "AUDIT",
            "RANK 2",
        ),
    )
    add(
        "19_stress_scale",
        "stress",
        "Large deterministic asset/finding workload with mixed queries.",
        stress_scale(rng),
    )
    add(
        "20_stress_adversarial_churn",
        "stress",
        "Adversarial interleaving of adds, errors, patches and undos.",
        stress_churn(rng),
    )
    add(
        "21_err_undo_empty",
        "error_handling",
        "Empty undo stack errors, then stack rebuild and full unwind.",
        block(
            "UNDO",
            "UNDO",
            "ASSET A1 e 2",
            "UNDO",
            "VULN V1 A1 3 500",
            "UNDO",
            "UNDO",
            "VULN V1 A1 3 500",
            "PATCH V1",
            "UNDO",
            "UNDO",
            "UNDO",
        ),
    )
    add(
        "22_boundary_max_scores",
        "boundary",
        "Maximum tier, severity and basis points with floor truncation.",
        block(
            "ASSET A1 max 5",
            "VULN V1 A1 4 10000",
            "VULN V2 A1 4 9999",
            "VULN V3 A1 3 3333",
            "RANK 1",
            "AUDIT",
            "PATCH V1",
            "RANK 1",
            "AUDIT",
        ),
    )
    manifest = {
        "schema_version": "2.0",
        "task_id": "p086_securityanalyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
