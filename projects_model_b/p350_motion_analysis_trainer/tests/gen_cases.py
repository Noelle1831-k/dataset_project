"""Deterministic test-case generator for the Motion Analysis Trainer CLI."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SPORTS = ["SPRINT", "JUMP", "LIFT", "SWIM", "SERVE", "DUNK"]
JOINTS = ["KNEE", "ELBOW", "HIP", "ANKLE", "SHOULDER", "TORSO"]
TARGETS = {"KNEE": 90, "ELBOW": 120, "HIP": 45, "ANKLE": 20, "SHOULDER": 160, "TORSO": 10}

CASES_LIST = []


def clamp_angle(joint, delta):
    """Return a target offset angle clamped into the legal 0..180 band."""
    value = TARGETS[joint] + delta
    return max(0, min(180, value))


def emit(name, tag, lines, description, timeout=2000):
    """Write one .in case and append its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / (name + ".in")
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    path.write_text(text, encoding="utf-8")
    CASES_LIST.append(
        {
            "id": name,
            "tag": tag,
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": timeout,
            "description": description,
        }
    )


def case_smoke_basic():
    """Minimal register, capture, evaluate and state flow."""
    emit("01_smoke_basic", "smoke", [
        "REGISTER alice SPRINT",
        "CAPTURE alice 0 KNEE 90",
        "CAPTURE alice 10 KNEE 92",
        "EVAL alice",
        "STATE",
        "EXIT",
    ], "single athlete register, capture, evaluate and state")


def case_smoke_workflow():
    """Two athletes with filter, leaderboard and rollback."""
    emit("02_smoke_workflow", "smoke", [
        "REGISTER alice SPRINT",
        "REGISTER bob SPRINT",
        "CAPTURE alice 0 KNEE 90",
        "CAPTURE alice 5 HIP 45",
        "CAPTURE bob 0 KNEE 120",
        "CAPTURE bob 5 HIP 60",
        "EVAL alice",
        "EVAL bob",
        "FILTER SPRINT 0",
        "LEADERBOARD 2",
        "REPORT alice",
        "ROLLBACK 1",
        "STATE",
        "QUIT",
    ], "two athletes, filter, leaderboard, report and one-step rollback")


def case_func_register_capture():
    """Registration variants, duplicate ids and multi-joint capture."""
    emit("03_func_register_capture", "functional", [
        "REGISTER iris SPRINT",
        "REGISTER jonas LIFT",
        "REGISTER mira SWIM",
        "REGISTER iris DUNK",
        "CAPTURE iris 0 KNEE 90",
        "CAPTURE iris 5 ELBOW 118",
        "CAPTURE iris 9 HIP 50",
        "CAPTURE jonas 0 TORSO 10",
        "CAPTURE ghost 1 KNEE 90",
        "CAPTURE mira 3 ANKLE 25",
        "EVAL iris",
        "REPORT jonas",
        "STATE",
    ], "registration, duplicates, multi-joint capture and unknown athlete")


def case_func_eval_grades():
    """Every grade band reached through single and paired samples."""
    lines = ["REGISTER g0 SPRINT", "CAPTURE g0 0 KNEE 90"]
    for idx, delta in enumerate([18, 19, 36, 37, 63, 64, 90]):
        name = "g" + str(idx + 1)
        lines.append("REGISTER " + name + " JUMP")
        lines.append("CAPTURE {0} 0 KNEE {1}".format(name, clamp_angle("KNEE", delta)))
    lines.append("REGISTER hip LIFT")
    lines.append("CAPTURE hip 0 HIP 136")
    lines.extend(["EVAL " + n for n in ["g0", "g1", "g2", "g3", "g4", "g5", "g6", "g7", "hip"]])
    lines.append("LEADERBOARD 9")
    emit("04_func_eval_grades", "functional", lines,
         "grade band sweep from ELITE down to NEEDS_WORK")


def case_func_filter_sport():
    """Sport predicate, wildcard and inclusive minimum score."""
    emit("05_func_filter_sport", "functional", [
        "REGISTER s1 SPRINT", "REGISTER s2 SPRINT", "REGISTER j1 JUMP",
        "REGISTER l1 LIFT", "REGISTER w1 SWIM",
        "CAPTURE s1 0 KNEE 90", "CAPTURE s1 4 KNEE 95",
        "CAPTURE s2 0 KNEE 105", "CAPTURE j1 0 KNEE 90",
        "CAPTURE l1 0 HIP 45", "CAPTURE w1 0 TORSO 40",
        "FILTER SPRINT 0", "FILTER SPRINT 9500", "FILTER JUMP 10000",
        "FILTER * 9000", "FILTER LIFT 10000", "FILTER DUNK 0",
        "FILTER sprint 8945", "STATE",
    ], "sport predicates, wildcard filters and inclusive thresholds")


def case_func_leaderboard_ties():
    """Score ties resolved by ascending identifier order."""
    lines = []
    for name, sport in [("c3", "SERVE"), ("a1", "SERVE"), ("b2", "SERVE")]:
        lines.extend(["REGISTER " + name + " " + sport, "CAPTURE {0} 0 KNEE 90".format(name)])
    lines.append("REGISTER d4 DUNK")
    lines.append("CAPTURE d4 0 KNEE 108")
    lines.extend(["LEADERBOARD 2", "LEADERBOARD 4", "LEADERBOARD 100", "FILTER SERVE 10000"])
    emit("06_func_leaderboard_ties", "functional", lines,
         "multi-key leaderboard ordering with exact score ties")


def case_func_report_stats():
    """Even and odd sample counts across mean, median, p90 and spread."""
    emit("07_func_report_stats", "functional", [
        "REGISTER even SPRINT", "REGISTER odd SWIM", "REGISTER lone LIFT",
        "CAPTURE even 0 KNEE 10", "CAPTURE even 1 KNEE 20",
        "CAPTURE even 2 KNEE 30", "CAPTURE even 3 KNEE 40",
        "CAPTURE odd 0 ELBOW 40", "CAPTURE odd 1 ELBOW 80",
        "CAPTURE odd 2 ELBOW 120", "CAPTURE odd 3 ELBOW 160",
        "CAPTURE odd 4 ELBOW 180",
        "CAPTURE lone 0 ANKLE 0",
        "REPORT even", "REPORT odd", "REPORT lone", "REPORT even",
        "STATE",
    ], "order statistics for even, odd and single sample lists")


def case_func_rollback_chain():
    """Chained rollbacks, replay correctness and depth rejection."""
    emit("08_func_rollback_chain", "functional", [
        "REGISTER r1 SPRINT", "REGISTER r2 SPRINT", "REGISTER r3 JUMP",
        "CAPTURE r1 0 KNEE 90", "CAPTURE r1 3 KNEE 100",
        "CAPTURE r2 0 HIP 45", "CAPTURE r3 0 ANKLE 20",
        "ROLLBACK 2", "STATE", "EVAL r1", "REPORT r3",
        "ROLLBACK 1", "STATE", "EVAL r2",
        "ROLLBACK 9", "ROLLBACK 0",
        "CAPTURE r1 7 KNEE 91", "EVAL r1", "STATE",
    ], "rollback chains, replay after truncation and range rejection")


def case_func_cross_command():
    """Lowercase input, ragged spacing and interleaved commands."""
    emit("09_func_cross_command", "functional", [
        "  register   x1   sprint  ",
        "capture x1 0 knee 90",
        "\tCAPTURE\tx1\t2\tKNEE\t100\t",
        "eval X1", "FILTER * 0", "leaderboard 1",
        "register x2 dunk", "CAPTURE x2 0 SHOULDER 160",
        "EVAL x2", "REPORT x1", "ROLLBACK 1", "leaderboard 3",
        "STATE", "QUIT",
    ], "case-insensitive routing and cross-command state coupling")


def case_func_joint_targets():
    """Per-joint targets, exact deviation 45 and over-extension at 46."""
    lines = []
    line = 0
    for joint in JOINTS:
        name = joint.lower()
        lines.append("REGISTER " + name + " SPRINT")
        for delta in (0, 45, 46, 47):
            lines.append("CAPTURE {0} {1} {2} {3}".format(
                name, line, joint, clamp_angle(joint, delta)))
            line += 1
        lines.append("EVAL " + name)
        lines.append("REPORT " + name)
    lines.append("LEADERBOARD 6")
    emit("10_func_joint_targets", "functional", lines,
         "joint target accuracy plus over-extension boundary")


def case_edge_empty():
    """Empty and whitespace-only input still answers aggregate queries."""
    emit("11_edge_empty", "boundary", [
        "", "   ", "\t", "STATE", "", "FILTER * 0",
        "LEADERBOARD 10", "ROLLBACK 1", "", "STATE", "EXIT",
    ], "empty registry queries and ignored blank lines")


def case_edge_thresholds():
    """Exact grade floors, equality versus strictness and k bounds."""
    lines = []
    for idx, delta in enumerate([18, 19, 36, 37, 63, 64, 90, 91]):
        name = "t" + str(idx)
        lines.extend(["REGISTER " + name + " SPRINT",
                      "CAPTURE {0} 0 HIP {1}".format(name, clamp_angle("HIP", delta))])
    lines.extend(["EVAL " + ("t" + str(i)) for i in range(8)])
    for floor in [10000, 9000, 8945, 8000, 7945, 6500, 6444, 5000, 4944, 0]:
        lines.append("FILTER SPRINT " + str(floor))
    lines.extend(["FILTER SPRINT 1", "LEADERBOARD 1", "LEADERBOARD 100",
                  "LEADERBOARD 101", "STATE"])
    emit("12_edge_thresholds", "boundary", lines,
         "grade floors, inclusive filters and leaderboard k bounds")


def case_edge_zero_neg_extremes():
    """Angle and tick extremes plus negative and oversized integers."""
    emit("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER z1 SPRINT", "REGISTER z2 JUMP",
        "CAPTURE z1 0 KNEE 0", "CAPTURE z1 1000000 KNEE 180",
        "CAPTURE z2 0 TORSO 0", "CAPTURE z2 999 TORSO 180",
        "CAPTURE z1 -1 KNEE 90", "CAPTURE z1 1000001 KNEE 90",
        "CAPTURE z1 0 KNEE -1", "CAPTURE z1 1 KNEE 181",
        "CAPTURE z1 2 KNEE 99999999999999999999",
        "REGISTER z3 SPRINT", "CAPTURE z3 0 KNEE 90",
        "EVAL z1", "EVAL z2", "REPORT z1", "STATE",
    ], "extremes, negative values and overflow-shaped integers")


def case_edge_single_and_ties():
    """Single sample athlete, duplicate scores and oversized k."""
    emit("14_edge_single_and_ties", "boundary", [
        "REGISTER solo SPRINT", "REGISTER dup1 SPRINT", "REGISTER dup2 SPRINT",
        "CAPTURE solo 0 KNEE 90",
        "CAPTURE dup1 0 ELBOW 120", "CAPTURE dup2 0 ELBOW 120",
        "EVAL solo", "EVAL dup1", "EVAL dup2", "REPORT solo",
        "LEADERBOARD 1", "LEADERBOARD 3", "LEADERBOARD 10",
        "FILTER SPRINT 10000", "FILTER SPRINT 10001", "STATE",
    ], "single sample, score ties and k greater than population")


def case_cf_early_exits():
    """EXIT and QUIT stop the loop immediately, even with trailing lines."""
    emit("15_cf_early_exits", "control_flow", [
        "REGISTER e1 SPRINT", "CAPTURE e1 0 KNEE 90", "EVAL e1",
        "EXIT", "REGISTER never SPRINT", "STATE", "EVAL never",
    ], "EXIT short-circuits remaining input")


def case_cf_loop_continue_break():
    """Guard clauses, blank-line continues and early loop break."""
    emit("16_cf_loop_continue_break", "control_flow", [
        "REGISTER loop SPRINT", "", "CAPTURE loop 0 KNEE 90",
        "CAPTURE loop 0 KNEE 95", "CAPTURE loop 2 BADJOINT 95",
        "CAPTURE loop 3 KNEE 95", "EVAL loop", "ROLLBACK 1",
        "EVAL loop", "ROLLBACK 5", "ROLLBACK 2", "",
        "STATE", "QUIT", "STATE",
    ], "guard clauses, error continue and early break")


def case_err_syntax_args():
    """Arity, unknown command, type and range rejections."""
    emit("17_err_syntax_args", "error_handling", [
        "REGISTER", "REGISTER a", "REGISTER a SPRINT extra",
        "CAPTURE a1", "CAPTURE a1 1 KNEE", "EVAL", "REPORT", "STATE extra",
        "ROLLBACK", "FILTER SPRINT", "LEADERBOARD", "NOPE", "REGISTER",
        "REGISTER ok SPRINT", "CAPTURE ok x KNEE 90", "CAPTURE ok 1 KNEE x",
        "CAPTURE ok 1 9KNEE 90", "REGISTER bad! SPRINT",
        "EVAL ok", "STATE", "EXIT",
    ], "syntax and argument validation errors with recovery")


def case_err_domain_recovery():
    """Domain rejections each followed by a successful recovery command."""
    emit("18_err_domain_recovery", "error_handling", [
        "REGISTER a SPRINT", "REGISTER a SPRINT",
        "CAPTURE ghost 0 KNEE 90", "CAPTURE a 0 KNEE 90",
        "CAPTURE a 0 KNEE 91", "CAPTURE a 1 BOGUS 91",
        "CAPTURE a 2 KNEE 181", "CAPTURE a 3 KNEE 90",
        "REGISTER b MARTIAL", "REGISTER b JUMP",
        "ROLLBACK 3", "ROLLBACK 99", "STATE",
        "CAPTURE b 0 HIP 45", "EVAL a", "EVAL b",
        "FILTER BOGUS 0", "FILTER SPRINT 10000", "REPORT b", "STATE",
    ], "domain errors followed by valid recovery commands")


def case_stress_scale():
    """Seeded 700-command scale run over forty athletes."""
    rng = random.Random(7777)
    lines = []
    athletes = []
    for idx in range(40):
        name = "a" + str(idx).zfill(2)
        athletes.append(name)
        lines.append("REGISTER {0} {1}".format(name, SPORTS[idx % len(SPORTS)]))
    ticks = {name: 0 for name in athletes}
    for step in range(560):
        name = athletes[rng.randrange(len(athletes))]
        joint = JOINTS[rng.randrange(len(JOINTS))]
        delta = rng.choice([0, 0, 3, -2, 10, -8, 25, -25, 40, 46, 60])
        lines.append("CAPTURE {0} {1} {2} {3}".format(
            name, ticks[name], joint, clamp_angle(joint, delta)))
        ticks[name] += rng.randrange(1, 9)
        if step % 70 == 0:
            lines.append("EVAL " + name)
        if step % 110 == 0:
            lines.append("FILTER * " + str(rng.choice([0, 5000, 8000, 9500])))
        if step % 140 == 0:
            lines.append("LEADERBOARD " + str(rng.choice([3, 5, 10])))
        if step % 200 == 0:
            lines.append("STATE")
    lines.extend(["STATE", "LEADERBOARD 10", "REPORT a00", "REPORT a39", "EXIT"])
    emit("19_stress_scale", "stress", lines,
         "seeded 700-command scale run with forty athletes", timeout=3000)


def case_stress_adversarial_churn():
    """Interleaved create, capture, rollback and query churn cycles."""
    rng = random.Random(7777)
    lines = []
    ticks = {}
    alive = []
    for cycle in range(90):
        name = "c" + str(cycle % 17)
        if name not in ticks:
            ticks[name] = 0
            if name not in alive:
                alive.append(name)
            lines.append("REGISTER {0} {1}".format(name, SPORTS[cycle % len(SPORTS)]))
        for _ in range(rng.randrange(2, 6)):
            joint = JOINTS[rng.randrange(len(JOINTS))]
            delta = rng.choice([0, 1, 5, -5, 20, 44, 45, 46, 70, 90])
            lines.append("CAPTURE {0} {1} {2} {3}".format(
                name, ticks[name], joint, clamp_angle(joint, delta)))
            ticks[name] += rng.randrange(1, 6)
        action = rng.randrange(6)
        if action == 0:
            lines.append("EVAL " + name)
        elif action == 1:
            lines.append("ROLLBACK " + str(rng.randrange(1, 4)))
        elif action == 2:
            lines.append("FILTER * " + str(rng.choice([0, 4000, 6500, 9000])))
        elif action == 3:
            lines.append("LEADERBOARD " + str(rng.choice([1, 4, 8])))
        elif action == 4:
            lines.append("REPORT " + name)
        else:
            lines.append("STATE")
        if cycle % 23 == 0:
            lines.append("CAPTURE ghost 0 KNEE 90")
            lines.append("ROLLBACK 999")
    lines.extend(["STATE", "FILTER * 0", "LEADERBOARD 5", "QUIT"])
    emit("20_stress_adversarial_churn", "stress", lines,
         "interleaved create, capture, rollback and query churn", timeout=3000)


def main():
    """Generate every case file and the manifest in a fixed order."""
    case_smoke_basic()
    case_smoke_workflow()
    case_func_register_capture()
    case_func_eval_grades()
    case_func_filter_sport()
    case_func_leaderboard_ties()
    case_func_report_stats()
    case_func_rollback_chain()
    case_func_cross_command()
    case_func_joint_targets()
    case_edge_empty()
    case_edge_thresholds()
    case_edge_zero_neg_extremes()
    case_edge_single_and_ties()
    case_cf_early_exits()
    case_cf_loop_continue_break()
    case_err_syntax_args()
    case_err_domain_recovery()
    case_stress_scale()
    case_stress_adversarial_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p350_motion_analysis_trainer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {0} cases".format(len(CASES_LIST)))


if __name__ == "__main__":
    main()
