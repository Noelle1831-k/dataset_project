#!/usr/bin/env python3
"""Generate the deterministic Model-B case corpus and oracle outputs."""
import json
import random
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ENGINE = ROOT / "py" / "src" / "main.py"
CASES_DIR = ROOT / "tests" / "cases"
MANIFEST = ROOT / "tests" / "manifest.json"
SEED = 7777


def block(lines):
    """Join command lines with a trailing newline."""
    return "\n".join(lines) + "\n"


def mask_cases():
    """Build the non-stress corpus covering every required tag."""
    cases = []

    def add(cid, tag, desc, lines):
        cases.append((cid, tag, desc, block(lines)))

    add("01_smoke_basic", "smoke", "register, tick, report and stats",
        ["# basic phase timer", "REGISTER id=a phase=setup turns=2 budget=60 alert=15",
         "TICK id=a sec=50", "REPORT id=a", "STATS", "EXIT"])
    add("02_smoke_workflow", "smoke", "two timers with hold, next and rank",
        ["REGISTER id=red phase=setup turns=3 budget=120 alert=30",
         "REGISTER id=blue phase=main turns=2 budget=90 alert=15",
         "TICK id=red sec=95", "HOLD id=red", "TICK id=red sec=10",
         "RESUME id=red", "NEXT id=blue", "FILTER state=ACTIVE",
         "RANK k=3", "STATS", "EXIT"])
    add("03_func_register_report", "functional", "creation, duplicate guard and detail records",
        ["REGISTER id=p1 phase=setup turns=1 budget=45 alert=10",
         "REGISTER id=p1 phase=setup turns=1 budget=45 alert=10",
         "REGISTER id=p2 phase=main turns=4 budget=200 alert=30",
         "REPORT id=p1", "REPORT id=p2", "STATS", "EXIT"])
    add("04_func_tick_alert", "functional", "alert threshold and once-per-turn flag",
        ["REGISTER id=fast phase=main turns=2 budget=30 alert=10",
         "TICK id=fast sec=20", "TICK id=fast sec=2",
         "TICK id=fast sec=8", "TICK id=fast sec=7",
         "REPORT id=fast", "STATS", "EXIT"])
    add("05_func_turn_overflow", "functional", "one tick spanning three turns",
        ["REGISTER id=big phase=bonus turns=4 budget=20 alert=5",
         "TICK id=big sec=75", "REPORT id=big",
         "TICK id=big sec=5", "REPORT id=big", "STATS", "EXIT"])
    add("06_func_hold_resume", "functional", "pause, illegal tick, resume and rollback",
        ["REGISTER id=slow phase=main turns=3 budget=100 alert=25",
         "TICK id=slow sec=40", "HOLD id=slow", "TICK id=slow sec=10",
         "RESUME id=slow", "TICK id=slow sec=60",
         "ROLLBACK n=2", "REPORT id=slow", "STATS", "EXIT"])
    add("07_func_next_finish", "functional", "manual turn closure until finished",
        ["REGISTER id=short phase=end turns=2 budget=15 alert=3",
         "NEXT id=short", "NEXT id=short", "REPORT id=short",
         "NEXT id=short", "TICK id=short sec=1", "STATS", "EXIT"])
    add("08_func_filter_phase", "functional", "phase, state and alert-band predicates",
        ["REGISTER id=a phase=setup turns=2 budget=50 alert=10",
         "REGISTER id=b phase=main turns=2 budget=50 alert=10",
         "REGISTER id=c phase=main turns=1 budget=100 alert=50",
         "TICK id=a sec=45", "TICK id=c sec=55", "HOLD id=b",
         "FILTER phase=main", "FILTER state=PAUSED", "FILTER alert=yes",
         "FILTER phase=main state=ACTIVE", "EXIT"])
    add("09_func_rank_ties", "functional", "leaderboard ties resolved by turns then id",
        ["REGISTER id=z phase=main turns=2 budget=80 alert=20",
         "REGISTER id=y phase=main turns=3 budget=80 alert=20",
         "REGISTER id=x phase=main turns=3 budget=80 alert=20",
         "REGISTER id=w phase=end turns=3 budget=80 alert=20",
         "RANK k=2", "RANK k=10", "RANK k=5 phase=main",
         "TICK id=y sec=5", "RANK k=4", "EXIT"])
    add("10_func_rollback_chain", "functional", "nested rollback including register removal",
        ["REGISTER id=a phase=main turns=3 budget=60 alert=15",
         "REGISTER id=b phase=main turns=2 budget=40 alert=10",
         "TICK id=a sec=20", "HOLD id=a", "TICK id=b sec=35",
         "ROLLBACK n=2", "REPORT id=b", "STATS",
         "ROLLBACK n=6", "STATS", "REGISTER id=a phase=main turns=1 budget=5 alert=1",
         "ROLLBACK n=1", "STATS", "EXIT"])
    add("11_edge_empty", "boundary", "empty corpus and zero-data aggregates",
        ["", "# only whitespace and comments", "", "STATS", "FILTER", "RANK k=1",
         "EXIT"])
    add("12_edge_thresholds", "boundary", "exact == and <= alert boundaries",
        ["REGISTER id=eq phase=main turns=1 budget=10 alert=10",
         "TICK id=eq sec=1", "REPORT id=eq", "TICK id=eq sec=8",
         "TICK id=eq sec=1", "REPORT id=eq",
         "REGISTER id=one phase=main turns=2 budget=1 alert=1",
         "TICK id=one sec=1", "TICK id=one sec=1", "REPORT id=one", "EXIT"])
    add("13_edge_zero_neg_extremes", "boundary", "zero, negative, huge and malformed scalars",
        ["REGISTER id=ok phase=x turns=1 budget=1 alert=1",
         "TICK id=ok sec=0", "TICK id=ok sec=-1", "TICK id=ok sec=+5",
         "REGISTER id=bad phase=x turns=0 budget=10 alert=1",
         "REGISTER id=bad2 phase=x turns=1 budget=999999 alert=1",
         "REGISTER id=bad3 phase=x turns=1 budget=10 alert=0",
         "REGISTER id=this_identifier_is_far_too_long phase=x turns=1 budget=10 alert=1",
         "REGISTER id=ok phase=x turns=1 budget=10 alert=10", "EXIT"])
    add("14_edge_single_and_ties", "boundary", "single entity and identical triples",
        ["REGISTER id=solo phase=end turns=1 budget=9 alert=9",
         "REPORT id=solo", "RANK k=50",
         "REGISTER id=t1 phase=tie turns=1 budget=30 alert=5",
         "REGISTER id=t2 phase=tie turns=1 budget=30 alert=5",
         "REGISTER id=t3 phase=tie turns=1 budget=30 alert=5",
         "RANK k=3", "FILTER phase=tie", "EXIT"])
    add("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining input",
        ["REGISTER id=last phase=main turns=1 budget=20 alert=5",
         "TICK id=last sec=5", "EXIT", "REGISTER id=ignored phase=main turns=1 budget=1 alert=1",
         "TICK id=ignored sec=1", "STATS"])
    add("16_cf_loop_continue_break", "control_flow", "invalid interleaving then lowercase recovery",
        ["REGISTER id=mix phase=main turns=2 budget=40 alert=10",
         "BADCOMMAND id=mix", "TICK id=mix", "TICK id=mix sec=abc",
         "", "# comment line is skipped", "tick ID=mix SEC=12",
         "FILTER state=bogus", "REPORT ID=MIX", "HOLD id=mix",
         "HOLD id=mix", "RESUME id=mix", "RANK k=0", "STATS", "QUIT"])
    add("17_err_syntax_args", "error_handling", "syntax, pair, key and range failures",
        ["BOGUS", "REGISTER id=a phase=p turns=2 budget=10",
         "REGISTER id=a phase=p turns=2 budget=10 alert=2 extra=1",
         "REGISTER id=a phase=p turns=two budget=10 alert=2",
         "TICK id=a sec", "TICK id=a sec=1 sec=2",
         "TICK id=a sec=10.5", "FILTER alert=maybe",
         "ROLLBACK n=0", "RANK k=51", "EXIT"])
    add("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
        ["REPORT id=ghost", "TICK id=ghost sec=5", "ROLLBACK n=3",
         "REGISTER id=a phase=main turns=1 budget=10 alert=2",
         "REGISTER id=a phase=main turns=1 budget=10 alert=2",
         "TICK id=a sec=9", "HOLD id=a", "RESUME id=a",
         "TICK id=a sec=2", "ROLLBACK n=1", "REPORT id=a", "STATS",
         "REGISTER id=b phase=main turns=1 budget=5 alert=1", "EXIT"])
    return cases


def stress_scale():
    """600+ deterministic commands across registration and query traffic."""
    rng = random.Random(SEED)
    lines = []
    for index in range(60):
        budget = rng.randint(30, 600)
        lines.append("REGISTER id=t%02d phase=%s turns=%d budget=%d alert=%d"
                     % (index, rng.choice(["setup", "main", "end", "bonus"]),
                        rng.randint(1, 12), budget, rng.randint(1, min(30, budget))))
    phases = ["setup", "main", "end", "bonus"]
    for step in range(560):
        ident = "t%02d" % rng.randint(0, 59)
        kind = rng.randint(0, 9)
        if kind < 4:
            lines.append("TICK id=%s sec=%d" % (ident, rng.randint(1, 90)))
        elif kind == 4:
            lines.append("HOLD id=%s" % ident)
        elif kind == 5:
            lines.append("RESUME id=%s" % ident)
        elif kind == 6:
            lines.append("NEXT id=%s" % ident)
        elif kind == 7:
            lines.append("FILTER phase=%s" % rng.choice(phases))
        elif kind == 8:
            lines.append("RANK k=%d phase=%s"
                         % (rng.randint(1, 10), rng.choice(phases)))
        else:
            lines.append("REPORT id=%s" % ident)
    lines += ["STATS", "RANK k=20", "EXIT"]
    return "\n".join(lines) + "\n"


def stress_churn():
    """36 create/update/rollback cycles with repeated snapshot replay."""
    lines = []
    for cycle in range(36):
        ident = "c%02d" % cycle
        lines += [
            "REGISTER id=%s phase=churn turns=3 budget=120 alert=20" % ident,
            "TICK id=%s sec=40" % ident,
            "HOLD id=%s" % ident,
            "RESUME id=%s" % ident,
            "TICK id=%s sec=95" % ident,
            "NEXT id=%s" % ident,
            "REPORT id=%s" % ident,
            "ROLLBACK n=2",
            "ROLLBACK n=4",
            "FILTER phase=churn",
            "RANK k=3",
            "STATS",
            "TICK id=%s sec=10" % ident,
            "ROLLBACK n=1",
        ]
    lines += ["STATS", "EXIT"]
    return "\n".join(lines) + "\n"


def main():
    """Write cases, compute oracle outputs, and emit the manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = mask_cases()
    cases.append(("19_stress_scale", "stress",
                  "620 deterministic mixed commands at scale", stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "interleaved creation, ticks, rollback and query cycles",
                  stress_churn()))
    entries = []
    for cid, tag, desc, text in cases:
        source = CASES_DIR / (cid + ".in")
        target = CASES_DIR / (cid + ".out")
        source.write_text(text, encoding="utf-8")
        result = subprocess.run([sys.executable, str(ENGINE)], input=text,
                                capture_output=True, text=True, check=False)
        if result.returncode != 0:
            raise SystemExit("oracle failed for %s: %s" % (cid, result.stderr))
        target.write_text(result.stdout, encoding="utf-8")
        entries.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    payload = {
        "schema_version": "2.0",
        "task_id": "p414_board_game_timer_assistant",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    MANIFEST.write_text(json.dumps(payload, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases (seed=%d)" % (len(entries), SEED))


if __name__ == "__main__":
    main()
