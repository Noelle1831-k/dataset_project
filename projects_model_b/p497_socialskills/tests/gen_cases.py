"""Generate the full deterministic SocialSkills case corpus and manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
SKILLS = ["COMMUNICATION", "EMPATHY", "LISTENING", "RESILIENCE"]
TRACKS = ["CAREER", "FRIENDS", "FAMILY"]


def add(case_id, tag, description, lines):
    """Store one text case and return its manifest descriptor."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": case_id, "tag": tag, "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    }


def smoke_cases():
    """Two compact read/write warmups."""
    c1 = ["REGISTER u1 Ada CAREER", "PRACTICE u1 COMMUNICATION 10",
          "REPORT u1", "LEADERBOARD COMMUNICATION 2", "EXIT",
          "REPORT u1"]
    c2 = ["REGISTER u1 Bea FRIENDS", "REGISTER u2 Cy FAMILY",
          "PRACTICE u1 EMPATHY 8", "PRACTICE u2 LISTENING 5",
          "GOAL u1 EMPATHY 8", "REPORT u1", "FILTER EMPATHY 0 10", "QUIT"]
    return [add("01_smoke_basic", "smoke", "register, practice, report, exit", c1),
            add("02_smoke_workflow", "smoke", "two learners and goal achievement", c2)]


def functional_cases():
    """Cover every command, both orderings, goals, and undo chains."""
    c3 = ["REGISTER u1 Ada CAREER", "REGISTER u1 Ada CAREER",
          "PRACTICE u1 COMMUNICATION 12", "PRACTICE u1 EMPATHY 7",
          "REPORT u1"]
    c4 = ["REGISTER u1 Ada CAREER", "GOAL u1 LISTENING 20",
          "PRACTICE u1 LISTENING 10", "REPORT u1", "PRACTICE u1 LISTENING 10",
          "REPORT u1", "GOAL u1 LISTENING 0", "REPORT u1"]
    c5 = ["REGISTER a Ann FRIENDS", "PRACTICE a COMMUNICATION 60",
          "PRACTICE a EMPATHY 45", "PRACTICE a LISTENING 45",
          "PRACTICE a RESILIENCE 30", "REPORT a",
          "REGISTER b Bob CAREER", "PRACTICE b COMMUNICATION 10",
          "PRACTICE b EMPATHY 20", "PRACTICE b LISTENING 30", "REPORT b"]
    c6 = ["REGISTER a Ann FRIENDS", "REGISTER b Bob CAREER",
          "REGISTER c Cam FAMILY", "PRACTICE a EMPATHY 0",
          "PRACTICE b EMPATHY 15", "PRACTICE c EMPATHY 30",
          "FILTER EMPATHY 0 30", "FILTER EMPATHY 15 15",
          "FILTER EMPATHY 16 29", "FILTER EMPATHY 31 1000"]
    c7 = ["REGISTER z Zed CAREER", "REGISTER a Ann FRIENDS",
          "REGISTER m Mia FAMILY", "PRACTICE z COMMUNICATION 20",
          "PRACTICE a COMMUNICATION 20", "PRACTICE m COMMUNICATION 20",
          "LEADERBOARD COMMUNICATION 2", "LEADERBOARD COMMUNICATION 9",
          "PRACTICE z COMMUNICATION 1", "LEADERBOARD COMMUNICATION 3"]
    c8 = ["REGISTER u1 Ada CAREER", "PRACTICE u1 EMPATHY 10",
          "ROLLBACK 1", "REPORT u1", "PRACTICE u1 EMPATHY 7",
          "ROLLBACK 1", "ROLLBACK 1", "REPORT u1"]
    c9 = ["REGISTER u1 Ada CAREER", "PRACTICE u1 LISTENING 5",
          "GOAL u1 LISTENING 12", "PRACTICE u1 LISTENING 9",
          "ROLLBACK 2", "REPORT u1", "ROLLBACK 5", "LEADERBOARD LISTENING 3"]
    c10 = ["REGISTER u1 Ada CAREER", "REGISTER u2 Bea FRIENDS",
           "GOAL u1 COMMUNICATION 20", "PRACTICE u1 COMMUNICATION 10",
           "PRACTICE u2 COMMUNICATION 20", "FILTER COMMUNICATION 10 20",
           "LEADERBOARD COMMUNICATION 2", "PRACTICE u1 COMMUNICATION 10",
           "REPORT u1", "ROLLBACK 1", "REPORT u1", "FILTER COMMUNICATION 20 20"]
    return [add("03_func_register_practice", "functional", "duplicate and two-skill practice", c3),
            add("04_func_goals", "functional", "goal progress and clearing", c4),
            add("05_func_report_math", "functional", "mean median and extreme rollups", c5),
            add("06_func_filter_bounds", "functional", "inclusive range and empty filter", c6),
            add("07_func_leaderboard_ties", "functional", "ID tie-break and K clamp", c7),
            add("08_func_rollback_single", "functional", "single and stacked rollback", c8),
            add("09_func_rollback_chain", "functional", "multi-operation rollback chain", c9),
            add("10_func_cross_command", "functional", "goal, rank, report, undo integration", c10)]


def edge_cases():
    """Exercise empty input, exact thresholds, and singleton ties."""
    c11 = ["", "   ", "REGISTER u1 Ada CAREER", "", "REPORT u1", "EXIT", "REPORT u1"]
    c12 = ["REGISTER u1 Ada CAREER", "PRACTICE u1 EMPATHY 0",
           "PRACTICE u1 EMPATHY 100", "GOAL u1 EMPATHY 0",
           "GOAL u1 EMPATHY 1000", "PRACTICE u1 EMPATHY 100",
           "FILTER EMPATHY 0 0", "FILTER EMPATHY 100 100",
           "LEADERBOARD EMPATHY 1", "ROLLBACK 0", "REPORT u1"]
    c13 = ["REGISTER u1 Ada CAREER", "PRACTICE u1 COMMUNICATION -1",
           "GOAL u1 COMMUNICATION -4", "FILTER COMMUNICATION -2 5",
           "PRACTICE u1 COMMUNICATION 0", "GOAL u1 LISTENING 1000",
           "PRACTICE u1 LISTENING 100", "FILTER LISTENING 0 1000",
           "ROLLBACK 1000", "REPORT u1"]
    c14 = ["REGISTER only Sol CAREER", "REPORT only", "LEADERBOARD COMMUNICATION 1",
           "LEADERBOARD LISTENING 5", "FILTER RESILIENCE 0 1000", "GOAL only EMPATHY 0",
           "PRACTICE only EMPATHY 0", "REPORT only"]
    return [add("11_edge_empty", "boundary", "blank lines and early exit", c11),
            add("12_edge_thresholds", "boundary", "zero and ceiling sweeps", c12),
            add("13_edge_zero_neg_extremes", "boundary", "negative rejection and large rollback", c13),
            add("14_edge_single_and_ties", "boundary", "singleton and four-way zero ties", c14)]


def control_cases():
    """Alternative command guards, continue/break, and early termination."""
    c15 = ["REGISTER a Ada CAREER", "EXIT", "PRACTICE a EMPATHY 8", "REPORT a",
           "QUIT", "FILTER EMPATHY 0 100"]
    c16 = ["REGISTER a Ada CAREER", "PRACTICE a BAD 4", "PRACTICE a EMPATHY 4",
           "REGISTER a Ada CAREER", "PRACTICE a EMPATHY 6", "REPORT a",
           "FILTER EMPATHY 0 10", "GOAL a EMPATHY 10", "PRACTICE a EMPATHY 0",
           "ROLLBACK 1", "REPORT a", "LEADERBOARD EMPATHY 1", "QUIT"]
    c17 = ["REGISTER a Ada CAREER", "REPORT a", "QUIT", "LEADERBOARD EMPATHY 1"]
    return [add("15_cf_early_exits", "control_flow", "EXIT and QUIT short-circuit loops", c15),
            add("16_cf_loop_continue_break", "control_flow", "alternating invalid and recovery paths", c16),
            add("17_cf_guard_chain", "control_flow", "valid query then terminal exit", c17)]


def error_cases():
    """Malformed syntax first, then domain recovery in the same state."""
    c18 = ["BOGUS", "REGISTER", "REGISTER u1 Ada", "REGISTER u1 Ada CAREER extra",
           "REGISTER u1 Ada NOPE", "REGISTER bad!name Ada CAREER",
           "REGISTER u1 Ada CAREER", "PRACTICE u1 WRONG 5",
           "PRACTICE u2 EMPATHY 5", "GOAL u1 EMPATHY 1001",
           "FILTER EMPATHY 9 4", "LEADERBOARD EMPATHY 0",
           "ROLLBACK nope", "REPORT u1", "REPORT missing"]
    c19 = ["REGISTER u1 Ada CAREER", "PRACTICE u1 COMMUNICATION 100",
           "PRACTICE u1 COMMUNICATION 100", "PRACTICE u1 COMMUNICATION 100",
           "PRACTICE u1 COMMUNICATION 100", "PRACTICE u1 COMMUNICATION 100",
           "PRACTICE u1 COMMUNICATION 100", "PRACTICE u1 COMMUNICATION 100",
           "PRACTICE u1 COMMUNICATION 100", "PRACTICE u1 COMMUNICATION 100",
           "PRACTICE u1 COMMUNICATION 100", "PRACTICE u1 COMMUNICATION 100",
           "GOAL u1 COMMUNICATION 1000", "ROLLBACK 2", "REPORT u1",
           "GOAL u1 COMMUNICATION 0", "REPORT u1"]
    return [add("18_err_syntax_args", "error_handling", "bad syntax and argument recovery", c18),
            add("19_err_domain_recovery", "error_handling", "score ceiling and rollback recovery", c19)]


def stress_scale():
    """Build 700 mostly valid commands over a stable member population."""
    lines = []
    members = ["m%02d" % index for index in range(24)]
    for index, member in enumerate(members):
        lines.append("REGISTER %s User%s %s" % (member, str(index + 1), TRACKS[index % 3]))
    while len(lines) < 700:
        member = RNG.choice(members)
        skill = RNG.choice(SKILLS)
        choice = RNG.randrange(8)
        if choice < 4:
            lines.append("PRACTICE %s %s %d" % (member, skill, RNG.randrange(0, 31)))
        elif choice == 4:
            lines.append("GOAL %s %s %d" % (member, skill, RNG.choice([0, 25, 50, 100, 250])))
        elif choice == 5:
            low = RNG.randrange(0, 40)
            lines.append("FILTER %s %d %d" % (skill, low, low + RNG.randrange(1, 80)))
        elif choice == 6:
            lines.append("LEADERBOARD %s %d" % (skill, RNG.randrange(1, 12)))
        elif choice == 7:
            lines.append("REPORT %s" % member)
        else:
            lines.append("ROLLBACK %d" % RNG.randrange(0, 4))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Build 700 interleaved mutation, undo, and query cycles."""
    lines = []
    members = ["c%02d" % index for index in range(10)]
    for index, member in enumerate(members):
        lines.append("REGISTER %s Rider%s %s" % (member, str(index), TRACKS[index % 3]))
    while len(lines) < 700:
        member = RNG.choice(members)
        skill = RNG.choice(SKILLS)
        mode = RNG.randrange(10)
        if mode < 3:
            lines.append("PRACTICE %s %s %d" % (member, skill, RNG.randrange(0, 81)))
        elif mode < 5:
            lines.append("GOAL %s %s %d" % (member, skill, RNG.choice([0, 40, 80, 120])))
        elif mode < 7:
            lines.append("ROLLBACK %d" % RNG.randrange(1, 9))
        elif mode == 7:
            lines.append("REPORT %s" % member)
        elif mode == 8:
            lines.append("FILTER %s %d %d" % (skill, RNG.randrange(0, 20), RNG.randrange(20, 120)))
        else:
            lines.append("LEADERBOARD %s %d" % (skill, RNG.randrange(1, 9)))
    lines.append("QUIT")
    return lines


def build():
    """Emit cases and the exact schema-2.0 manifest."""
    cases = []
    cases += smoke_cases()
    cases += functional_cases()
    cases += edge_cases()
    cases += control_cases()
    cases += error_cases()
    cases.append(add("20_stress_scale", "stress", "700 mixed deterministic commands", stress_scale()))
    cases.append(add("21_stress_adversarial_churn", "stress", "700 create/update/undo/query cycles", stress_churn()))
    manifest = {"schema_version": "2.0", "task_id": "p497_socialskills",
                "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    build()
