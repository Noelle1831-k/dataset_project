"""Deterministic generator for the Galactic Defender protocol corpus."""

from __future__ import annotations

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id: str, tag: str, lines, description: str) -> None:
    """Register one newline-terminated deterministic case."""
    body = "\n".join(lines).rstrip("\n") + "\n"
    CASES.append((case_id, tag, body, description))


def smoke_cases() -> None:
    """Two short end-to-end protocol walkthroughs."""
    add("01_smoke_basic", "smoke", [
        "INIT name=orion", "REGISTER pilot=nova ship=2",
        "SCAN sector=alpha threat=40", "INSPECT pilot=nova",
        "RANK metric=score limit=2", "QUIT",
    ], "basic initialization, deployment and inspection")
    add("02_smoke_workflow", "smoke", [
        "INIT name=andromeda", "REGISTER pilot=raptor ship=4",
        "SCAN sector=kepler threat=120",
        "ENGAGE pilot=raptor sector=kepler weapon=3",
        "ENGAGE pilot=raptor sector=kepler weapon=3",
        "INSPECT sector=kepler", "RANK metric=score limit=2", "EXIT",
    ], "combat workflow with two engagement rounds")


def command_case() -> None:
    """Functional coverage of every command and its main branches."""
    add("03_func_all_commands", "functional", [
        "INIT name=cygnus",
        "REGISTER pilot=arc ship=3",
        "REGISTER pilot=bee ship=1",
        "SCAN sector=helix threat=80",
        "SCAN sector=void threat=0",
        "ENGAGE pilot=arc sector=helix weapon=2",
        "INSPECT pilot=arc",
        "INSPECT sector=helix",
        "RANK metric=kills limit=2",
        "ROLLBACK steps=2",
        "INSPECT pilot=arc",
        "EXIT",
    ], "all commands plus a two-frame replay")
    add("04_func_ship_classes", "functional", [
        "INIT name=classes",
        "REGISTER pilot=c1 ship=1",
        "REGISTER pilot=c2 ship=2",
        "REGISTER pilot=c3 ship=3",
        "REGISTER pilot=c4 ship=4",
        "REGISTER pilot=c5 ship=5",
        "INSPECT pilot=c1", "INSPECT pilot=c2", "INSPECT pilot=c3",
        "INSPECT pilot=c4", "INSPECT pilot=c5",
        "RANK metric=hull limit=5", "QUIT",
    ], "all hull classes and hull leaderboard")
    add("05_func_threat_sweep", "functional", [
        "INIT name=sweep",
        "SCAN sector=t000 threat=0", "SCAN sector=t050 threat=50",
        "SCAN sector=t150 threat=150", "SCAN sector=t300 threat=300",
        "INSPECT sector=t000", "INSPECT sector=t050",
        "INSPECT sector=t150", "INSPECT sector=t300", "EXIT",
    ], "sector integrity and reward scaling")
    add("06_func_combat_clear", "functional", [
        "INIT name=clear",
        "REGISTER pilot=hammer ship=5",
        "SCAN sector=nexus threat=0",
        "ENGAGE pilot=hammer sector=nexus weapon=1",
        "ENGAGE pilot=hammer sector=nexus weapon=1",
        "INSPECT sector=nexus", "RANK metric=score limit=3", "EXIT",
    ], "one-shot clear and cleared-sector refusal")
    add("07_func_rollback_chain", "functional", [
        "INIT name=chain",
        "REGISTER pilot=tracer ship=2", "SCAN sector=ring threat=60",
        "ENGAGE pilot=tracer sector=ring weapon=1",
        "ROLLBACK steps=1", "ENGAGE pilot=tracer sector=ring weapon=1",
        "ROLLBACK steps=2", "INSPECT pilot=tracer",
        "INSPECT sector=ring", "RANK metric=score limit=1", "QUIT",
    ], "single and compound rollback chains")
    add("08_func_cross_state", "functional", [
        "INIT name=cross",
        "REGISTER pilot=alpha ship=2", "REGISTER pilot=beta ship=4",
        "SCAN sector=mars threat=30", "SCAN sector=venus threat=210",
        "ENGAGE pilot=alpha sector=mars weapon=1",
        "ENGAGE pilot=beta sector=venus weapon=2",
        "ENGAGE pilot=alpha sector=venus weapon=3",
        "INSPECT pilot=beta", "INSPECT sector=venus",
        "RANK metric=score limit=3", "EXIT",
    ], "shared sector state across pilots")
    add("09_func_rank_ties", "functional", [
        "INIT name=ties",
        "REGISTER pilot=gamma ship=3", "REGISTER pilot=alpha ship=3",
        "REGISTER pilot=beta ship=3",
        "SCAN sector=x threat=44", "SCAN sector=y threat=44",
        "SCAN sector=z threat=44",
        "ENGAGE pilot=gamma sector=x weapon=2",
        "ENGAGE pilot=beta sector=y weapon=2",
        "ENGAGE pilot=alpha sector=z weapon=2",
        "RANK metric=score limit=3", "RANK metric=hull limit=3",
        "RANK metric=kills limit=3", "QUIT",
    ], "three-way ties resolved by ascending pilot id")
    add("10_func_rollback_after_clear", "functional", [
        "INIT name=replay",
        "REGISTER pilot=ember ship=5", "SCAN sector=ash threat=0",
        "ENGAGE pilot=ember sector=ash weapon=3",
        "INSPECT sector=ash", "ROLLBACK steps=1",
        "ENGAGE pilot=ember sector=ash weapon=1",
        "INSPECT sector=ash", "RANK metric=score limit=1", "EXIT",
    ], "clear followed by replay and re-clear")


def boundary_cases() -> None:
    """Exact threshold, sign and single-entity boundaries."""
    add("11_edge_empty", "boundary", [
        "", "   ", "# a protocol comment", "",
        "INSPECT pilot=ghost", "INIT name=emptycase",
        "INSPECT pilot=ghost", "RANK metric=score limit=10",
        "EXIT",
    ], "blank input, empty registries and missing lookup")
    add("12_edge_thresholds", "boundary", [
        "INIT name=limits",
        "REGISTER pilot=one ship=0", "REGISTER pilot=one ship=6",
        "REGISTER pilot=one ship=1", "SCAN sector=max threat=300",
        "SCAN sector=over threat=301", "SCAN sector=min threat=0",
        "ENGAGE pilot=one sector=min weapon=0",
        "ENGAGE pilot=one sector=min weapon=4",
        "ENGAGE pilot=one sector=min weapon=1",
        "RANK metric=score limit=10", "EXIT",
    ], "inclusive ship, threat, weapon and limit boundaries")
    add("13_edge_zero_neg_extremes", "boundary", [
        "INIT name=signs", "REGISTER pilot=p ship=+1",
        "REGISTER pilot=q ship=-1", "SCAN sector=neg threat=-1",
        "SCAN sector=zero threat=+0", "ROLLBACK steps=0",
        "ROLLBACK steps=13", "ROLLBACK steps=1",
        "INSPECT sector=zero", "RANK metric=hull limit=-2",
        "RANK metric=hull limit=1", "QUIT",
    ], "signed zero/negative extremes and replay depth")
    add("14_edge_single_and_ties", "boundary", [
        "INIT name=solo", "REGISTER pilot=solo ship=3",
        "SCAN sector=only threat=55",
        "ENGAGE pilot=solo sector=only weapon=2",
        "RANK metric=score limit=3", "RANK metric=kills limit=3",
        "RANK metric=hull limit=3", "INSPECT pilot=solo", "EXIT",
    ], "single entity across all ranking metrics")


def control_cases() -> None:
    """Early termination and protocol-loop continuation paths."""
    add("15_cf_early_exits", "control_flow", [
        "INIT name=exitcase", "REGISTER pilot=gone ship=2",
        "EXIT", "REGISTER pilot=ignored ship=5",
        "SCAN sector=ignored threat=1", "QUIT",
    ], "EXIT terminates immediately and ignores trailing input")
    add("16_cf_loop_continue_break", "control_flow", [
        "", "   ", "# continuation", "EXIT now", "INSPECT pilot=x",
        "INIT name=flow", "REGISTER pilot=p ship=2 extra=no",
        "REGISTER pilot=p ship=2", "SCAN sector=s threat=10",
        "ENGAGE pilot=p sector=s weapon=2",
        "RANK metric=score limit=0", "QUIT", "REGISTER pilot=late ship=1",
    ], "blank/comment/error frames followed by recovery and QUIT")


def error_cases() -> None:
    """Syntax/type failures and domain-state recovery."""
    add("17_err_syntax_args", "error_handling", [
        "INIT name=syntax", "BOGUS", "REGISTER pilot=x",
        "REGISTER pilot=x ship=abc", "REGISTER pilot=x ship=2 ship=3",
        "REGISTER pilot=x ship2=3", "REGISTER pilot=x ship=2 extra",
        "SCAN sector=s threat", "REGISTER pilot=x ship=+2",
        "INSPECT pilot=x", "RANK metric=score limit=1", "EXIT",
    ], "unknown, malformed, duplicate and surplus argument errors")
    lines = [
        "INIT name=recover", "REGISTER pilot=ace ship=1",
        "REGISTER pilot=ace ship=1", "SCAN sector=deep threat=300",
        "SCAN sector=deep threat=1", "ENGAGE pilot=ghost sector=deep weapon=1",
        "ENGAGE pilot=ace sector=ghost weapon=1",
        "ENGAGE pilot=ace sector=deep weapon=9",
    ]
    lines += ["ENGAGE pilot=ace sector=deep weapon=1"] * 9
    lines += [
        "INSPECT pilot=ace", "ENGAGE pilot=ace sector=deep weapon=1",
        "ROLLBACK steps=2", "INSPECT pilot=ace",
        "ENGAGE pilot=ace sector=deep weapon=1",
        "RANK metric=score limit=2", "ROLLBACK steps=3",
        "INSPECT sector=deep", "EXIT",
    ]
    add("18_err_domain_recovery", "error_handling", lines,
        "duplicates, missing ids, downed pilot and replay recovery")


def stress_cases() -> None:
    """Bounded deterministic scale and adversarial churn."""
    lines = ["INIT name=stress"]
    lines += [f"REGISTER pilot=p{i:02d} ship={1 + i % 5}" for i in range(1, 31)]
    lines += [f"SCAN sector=s{i:02d} threat={(i * 17) % 301}" for i in range(1, 21)]
    for i in range(450):
        if i % 43 == 0:
            lines.append("INSPECT pilot=p%02d" % (1 + i % 30))
        if i % 40 == 0:
            lines.append("RANK metric=score limit=5")
        if i % 95 == 0:
            lines.append("ROLLBACK steps=1")
        lines.append(
            "ENGAGE pilot=p%02d sector=s%02d weapon=%d"
            % (1 + RNG.randrange(30), 1 + RNG.randrange(20), 1 + RNG.randrange(3))
        )
    lines += ["RANK metric=kills limit=10", "EXIT"]
    add("19_stress_scale", "stress", lines, "30 pilots, 20 sectors and 450 rounds")

    lines = ["INIT name=churn"]
    lines += [f"REGISTER pilot=p{i} ship={1 + i % 5}" for i in range(1, 26)]
    lines += [f"SCAN sector=s{i} threat={(i * 29) % 301}" for i in range(1, 21)]
    for i in range(480):
        kind = i % 11
        pilot = "p%d" % (1 + RNG.randrange(25))
        sector = "s%d" % (1 + RNG.randrange(20))
        if kind == 0:
            lines.append(f"REGISTER pilot=n{i} ship={1 + i % 5}")
        elif kind == 1:
            lines.append(f"SCAN sector=z{i} threat={(i * 13) % 301}")
        elif kind == 2:
            lines.append("ROLLBACK steps=1")
        elif kind == 3:
            lines.append(f"INSPECT pilot={pilot}")
        elif kind in (4, 6, 9):
            lines.append(f"ENGAGE pilot={pilot} sector={sector} weapon={1 + i % 3}")
        elif kind == 5:
            lines.append("RANK metric=score limit=3")
        elif kind == 7:
            lines.append(f"INSPECT sector={sector}")
        elif kind == 8:
            lines.append("ROLLBACK steps=2")
        else:
            lines.append("RANK metric=hull limit=5")
    lines += ["RANK metric=kills limit=5", "EXIT"]
    add("20_stress_adversarial_churn", "stress", lines,
        "interleaved create, engage, inspect, rank and rollback cycles")


def main() -> None:
    """Write every .in file and the exact manifest contract."""
    smoke_cases()
    command_case()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    records = []
    for case_id, tag, body, description in CASES:
        path = CASES_DIR / f"{case_id}.in"
        path.write_text(body, encoding="utf-8")
        records.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p130_galactic_defender",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(json.dumps({"cases": len(records), "tags": sorted({r["tag"] for r in records})}))
    counts = [len((CASES_DIR / f"{cid}.in").read_text(encoding="utf-8").splitlines())
              for cid, _, _, _ in CASES]
    print(json.dumps({"stress_lines": counts[-2:], "min_lines": min(counts)}))


if __name__ == "__main__":
    main()
