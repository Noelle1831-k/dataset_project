"""Generate deterministic Model-B protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def case(case_id, tag, description, lines):
    """Build one case descriptor with a stable line-oriented input block."""
    return {
        "id": case_id,
        "tag": tag,
        "description": description,
        "lines": lines,
    }


def curated_cases():
    """Hand-authored cases covering semantics, edges and recovery."""
    kinds = ("image", "icon", "shape", "layer")
    cases = []

    cases.append(case(
        "01_smoke_basic", "smoke",
        "Register one asset and exercise filter, rank and stats.",
        ["REGISTER id=E1 name=Sunset kind=image tag=warm weight=820",
         "FILTER", "LEADERBOARD k=3", "STATS", "EXIT"]))
    cases.append(case(
        "02_smoke_workflow", "smoke",
        "Register, update, filter, rollback and remove across commands.",
        ["REGISTER id=E1 name=Sunset kind=image tag=warm weight=820",
         "REGISTER id=E2 name=Pin kind=icon tag=mint weight=440",
         "UPDATE id=E1 weight=900",
         "FILTER tag=warm", "LEADERBOARD k=2", "ROLLBACK n=1",
         "STATS", "REMOVE id=E2", "STATS", "EXIT"]))
    cases.append(case(
        "03_func_register_update", "functional",
        "Exercise every UPDATE field and a full FILTER projection.",
        ["REGISTER id=A1 name=Sketch kind=shape tag=ink weight=300",
         "UPDATE id=A1 name=Sketch2 kind=layer tag=wash weight=305",
         "UPDATE id=A1 weight=999",
         "FILTER kind=layer",
         "FILTER tag=wash min=305 max=999",
         "LEADERBOARD k=1", "EXIT"]))
    cases.append(case(
        "04_func_remove_rollback", "functional",
        "Delete an asset then restore it through one rollback.",
        ["REGISTER id=R1 name=Block kind=shape tag=base weight=100",
         "REGISTER id=R2 name=Glow kind=icon tag=light weight=700",
         "REMOVE id=R1", "STATS", "ROLLBACK n=1", "STATS",
         "FILTER tag=base", "EXIT"]))
    cases.append(case(
        "05_func_filter_kind", "functional",
        "Kind and tag predicates combine as a conjunction.",
        ["REGISTER id=F1 name=Rose kind=image tag=flower weight=510",
         "REGISTER id=F2 name=Daisy kind=icon tag=flower weight=220",
         "REGISTER id=F3 name=Leaf kind=shape tag=plant weight=610",
         "FILTER kind=image", "FILTER tag=flower",
         "FILTER kind=icon tag=flower", "FILTER kind=layer", "EXIT"]))
    cases.append(case(
        "06_func_filter_range", "functional",
        "Range filters are inclusive and preserve ascending id order.",
        ["REGISTER id=Z3 name=High kind=image tag=a weight=900",
         "REGISTER id=Z1 name=Low kind=image tag=a weight=100",
         "REGISTER id=Z2 name=Mid kind=icon tag=b weight=500",
         "FILTER min=500", "FILTER max=500",
         "FILTER min=100 max=900", "EXIT"]))
    cases.append(case(
        "07_func_leaderboard_ties", "functional",
        "Leaderboard is weight-descending with id tie-breaking.",
        ["REGISTER id=T3 name=Third kind=shape tag=t weight=700",
         "REGISTER id=T1 name=First kind=shape tag=t weight=700",
         "REGISTER id=T2 name=Second kind=icon tag=t weight=700",
         "REGISTER id=T4 name=Top kind=image tag=t weight=880",
         "LEADERBOARD k=3", "LEADERBOARD k=10", "LEADERBOARD k=1",
         "EXIT"]))
    cases.append(case(
        "08_func_rollback_chain", "functional",
        "A chain of rollbacks restores progressively earlier snapshots.",
        ["REGISTER id=B1 name=One kind=image tag=t weight=111",
         "UPDATE id=B1 weight=222",
         "UPDATE id=B1 name=Two weight=333",
         "ROLLBACK n=1", "STATS",
         "ROLLBACK n=1", "STATS",
         "ROLLBACK n=1", "STATS", "EXIT"]))
    cases.append(case(
        "09_func_cross_state", "functional",
        "Interleaved mutations and queries preserve repository totals.",
        ["REGISTER id=X1 name=Alpha kind=icon tag=red weight=400",
         "REGISTER id=X2 name=Beta kind=shape tag=blue weight=600",
         "UPDATE id=X1 weight=450",
         "REMOVE id=X2", "FILTER", "STATS",
         "ROLLBACK n=1", "FILTER", "LEADERBOARD k=5",
         "ROLLBACK n=2", "STATS", "EXIT"]))
    cases.append(case(
        "10_func_stats_distribution", "functional",
        "Nearest-rank percentiles, even median and outlier band.",
        ["REGISTER id=M1 name=A kind=image tag=s weight=0",
         "REGISTER id=M2 name=B kind=image tag=s weight=10",
         "REGISTER id=M3 name=C kind=image tag=s weight=20",
         "REGISTER id=M4 name=D kind=image tag=s weight=30",
         "REGISTER id=M5 name=E kind=image tag=s weight=1000",
         "STATS", "LEADERBOARD k=2", "EXIT"]))
    cases.append(case(
        "11_edge_empty", "boundary",
        "Queries on an empty catalog and blank-line skipping.",
        ["", "FILTER", "LEADERBOARD k=1", "STATS", "REMOVE id=NOPE",
         "UPDATE id=NOPE weight=1", "ROLLBACK n=1", "", "EXIT"]))
    cases.append(case(
        "12_edge_thresholds", "boundary",
        "Exact inclusive boundaries and outlier equality sweeps.",
        ["REGISTER id=E1 name=Zero kind=image tag=t weight=0",
         "REGISTER id=E2 name=Low kind=image tag=t weight=199",
         "REGISTER id=E3 name=Edge kind=image tag=t weight=200",
         "REGISTER id=E4 name=High kind=image tag=t weight=201",
         "REGISTER id=E5 name=Max kind=image tag=t weight=1000",
         "FILTER min=200", "FILTER max=200",
         "FILTER min=201 max=1000", "STATS", "EXIT"]))
    cases.append(case(
        "13_edge_zero_neg_extremes", "boundary",
        "Reject negative and oversized values without state changes.",
        ["REGISTER id=N1 name=Neg kind=image tag=t weight=-1",
         "REGISTER id=N2 name=Over kind=image tag=t weight=1001",
         "REGISTER id=N3 name=Frac kind=image tag=t weight=1.5",
         "REGISTER id=N4 name=Zero kind=image tag=t weight=0",
         "FILTER min=-1", "FILTER max=1001",
         "UPDATE id=N4 weight=-5", "UPDATE id=N4 weight=1001",
         "STATS", "EXIT"]))
    cases.append(case(
        "14_edge_single_and_ties", "boundary",
        "Single-element statistics followed by equal-weight tie order.",
        ["REGISTER id=S1 name=Solo kind=layer tag=one weight=500",
         "STATS", "LEADERBOARD k=1",
         "REGISTER id=S4 name=Delta kind=icon tag=one weight=500",
         "REGISTER id=S2 name=Bravo kind=shape tag=one weight=500",
         "REGISTER id=S3 name=Charlie kind=image tag=one weight=500",
         "LEADERBOARD k=4",
         "UPDATE id=S1 weight=1000", "STATS", "EXIT"]))
    cases.append(case(
        "15_cf_early_exits", "control_flow",
        "EXIT and QUIT short-circuit later commands; blank lines continue.",
        ["REGISTER id=C1 name=Gate kind=image tag=t weight=1", "",
         "FILTER", "EXIT", "REGISTER id=BAD name=Never kind=image tag=t weight=2",
         "STATS", "QUIT", "UPDATE id=C1 weight=9"]))
    cases.append(case(
        "16_cf_loop_continue_break", "control_flow",
        "Empty filters, guard clauses and alternating success/error paths.",
        ["FILTER kind=image", "REGISTER id=L1 name=Loop kind=layer tag=v weight=2",
         "FILTER kind=image", "FILTER kind=layer", "FILTER min=900 max=100",
         "REGISTER id=L2 name=Loop2 kind=image tag=v weight=3",
         "UPDATE id=L2 weight=4", "REMOVE id=L1",
         "LEADERBOARD k=0", "LEADERBOARD k=9", "STATS", "QUIT"]))
    cases.append(case(
        "17_err_syntax_args", "error_handling",
        "Malformed tokens, duplicate keys and unknown commands stay recoverable.",
        ["REGISTER id=E1 name=Mood kind=image tag=t weight=10 extra=1",
         "REGISTER id=E1 id=E2 name=X kind=image tag=t weight=1",
         "REGISTER id E1 name=X kind=image tag=t weight=1",
         "REGISTER id=E1 name=X kind=image tag=t weight=abc",
         "FILTER min=not-a-number", "FILTER min=10 max=1",
         "FILTER nope=1", "LEADERBOARD", "STATS extra", "NOPE",
         "REGISTER id=OK name=Good kind=image tag=t weight=7",
         "STATS", "EXIT"]))
    cases.append(case(
        "18_err_domain_recovery", "error_handling",
        "Domain violations followed by valid recovery mutations.",
        ["REGISTER id=D1 name=Bad kind=pixel tag=t weight=1",
         "REGISTER id=D1 name=Missing kind=image weight=1",
         "REGISTER id=D1 name=Fine kind=image tag=t weight=8",
         "REGISTER id=D1 name=Dup kind=image tag=t weight=9",
         "UPDATE id=absent weight=4", "UPDATE id=D1 name=",
         "UPDATE id=D1 kind=video", "REMOVE id=ghost",
         "FILTER tag=t", "ROLLBACK n=1", "FILTER", "EXIT"]))
    cases.append(case(
        "19_err_rollback_history", "error_handling",
        "History underflow and excess rollback attempts preserve state.",
        ["ROLLBACK n=1", "REGISTER id=H1 name=Hist kind=image tag=t weight=5",
         "ROLLBACK n=2", "ROLLBACK n=0", "ROLLBACK n=-1",
         "STATS", "ROLLBACK n=1", "STATS", "ROLLBACK n=1",
         "ROLLBACK n=1", "FILTER", "EXIT"]))
    return cases


def stress_scale():
    """A 500+ command catalog sweep with bounded live cardinality."""
    lines = []
    kinds = ("image", "icon", "shape", "layer")
    for index in range(100):
        lines.append(
            "REGISTER id=S%03d name=Art%03d kind=%s tag=t%d weight=%d"
            % (index, index, kinds[index % 4], index % 7,
               RNG.randint(0, 1000))
        )
    for index in range(320):
        target = index % 100
        metric = index % 5
        if metric == 0:
            lines.append("UPDATE id=S%03d weight=%d"
                         % (target, RNG.randint(0, 1000)))
        elif metric == 1:
            lines.append("UPDATE id=S%03d name=N%03d"
                         % (target, RNG.randint(0, 999)))
        elif metric == 2:
            lines.append("UPDATE id=S%03d tag=g%d"
                         % (target, RNG.randint(0, 9)))
        elif metric == 3:
            lines.append("UPDATE id=S%03d kind=%s"
                         % (target, kinds[RNG.randint(0, 3)]))
        else:
            lines.append("UPDATE id=S%03d weight=%d"
                         % (target, index % 1001))
    for _ in range(60):
        lines.append("FILTER kind=%s" % kinds[RNG.randint(0, 3)])
    for _ in range(30):
        lines.append("LEADERBOARD k=%d" % RNG.randint(1, 20))
    for _ in range(15):
        lines.append("STATS")
    for _ in range(20):
        lines.append("UPDATE id=S%03d weight=%d"
                     % (RNG.randint(0, 99), RNG.randint(0, 1000)))
    for _ in range(20):
        lines.append("ROLLBACK n=1")
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleaved create/update/remove/rollback cycles under 128 assets."""
    lines = []
    kinds = ("image", "icon", "shape", "layer")
    for index in range(4):
        lines.append(
            "REGISTER id=I%d name=Init%d kind=%s tag=seed weight=%d"
            % (index, index, kinds[index], index * 100)
        )
    for cycle in range(58):
        first = "C%03dA" % cycle
        second = "C%03dB" % cycle
        lines.append(
            "REGISTER id=%s name=Chaos%d kind=%s tag=cycle%d weight=%d"
            % (first, cycle, kinds[cycle % 4], cycle % 9,
               RNG.randint(0, 1000))
        )
        lines.append(
            "REGISTER id=%s name=Flow%d kind=%s tag=cycle%d weight=%d"
            % (second, cycle, kinds[(cycle + 1) % 4], cycle % 9,
               RNG.randint(0, 1000))
        )
        lines.append("UPDATE id=%s weight=%d"
                     % (first, RNG.randint(0, 1000)))
        if cycle % 2 == 0:
            lines.append("FILTER tag=cycle%d" % (cycle % 9))
        else:
            lines.append("FILTER kind=%s" % kinds[cycle % 4])
        lines.append("REMOVE id=%s" % second)
        lines.append("ROLLBACK n=1")
        lines.append("LEADERBOARD k=%d" % RNG.randint(1, 7))
        lines.append("STATS")
    lines.append("EXIT")
    return lines


def build_all():
    """Assemble exactly 21 cases across all six required tags."""
    cases = curated_cases()
    cases.append(case(
        "20_stress_scale", "stress",
        "Scale sweep of 500+ deterministic register/update/query commands.",
        stress_scale()))
    cases.append(case(
        "21_stress_adversarial_churn", "stress",
        "Repeated mutations, deletion and rollback cycles with live queries.",
        stress_churn()))
    return cases


def write_cases(cases):
    """Write .in files and the strict manifest schema."""
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for item in cases:
        relative = "cases/" + item["id"] + ".in"
        path = ROOT / relative
        text = "\n".join(item["lines"])
        if not text.endswith("\n"):
            text += "\n"
        path.write_text(text, encoding="utf-8")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": relative,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p216_art_element_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2, sort_keys=False) + "\n",
        encoding="utf-8",
    )
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    write_cases(build_all())
