"""Deterministic case generator for the Model-B scientific calculator."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def render(lines):
    return "\n".join(lines) + "\n"


def fixed_cases():
    return [
        ("01_smoke_basic", "smoke", [
            "SET x 10", "EVAL a x+5", "INSPECT a", "REPORT", "EXIT"]),
        ("02_smoke_workflow", "smoke", [
            "SET radius 7", "EVAL area radius^2", "SET radius 9",
            "EVAL big radius^2", "LEADERBOARD 2", "ROLLBACK 1",
            "INSPECT big", "EXIT"]),
        ("03_func_variables", "functional", [
            "SET alpha 12", "SET beta 5", "EVAL p alpha*beta",
            "EVAL q alpha^2+beta", "INSPECT p", "REPORT", "EXIT"]),
        ("04_func_trig", "functional", [
            "EVAL s30 sin(30)", "EVAL c60 cos(60)", "EVAL s90 sin(90)",
            "EVAL sneg sin(-45)", "INSPECT c60", "REPORT", "EXIT"]),
        ("05_func_log_exp", "functional", [
            "SET n 999", "EVAL l1 log(n)", "EVAL e1 exp(10)",
            "EVAL p pow(3,7)", "EVAL q sqrt(169)", "INSPECT e1",
            "REPORT", "EXIT"]),
        ("06_func_precedence", "functional", [
            "EVAL a 2+3*4", "EVAL b (2+3)*4", "EVAL c 2^3^2",
            "EVAL d -2^2", "EVAL e 17%5", "REPORT", "EXIT"]),
        ("07_func_filter", "functional", [
            "SET k 100", "EVAL z k-100", "EVAL s k-90",
            "EVAL m k*k", "EVAL l -k*k", "FILTER band=ZERO",
            "FILTER min=0 max=5000", "FILTER", "EXIT"]),
        ("08_func_leaderboard", "functional", [
            "EVAL b 5", "EVAL a 5", "EVAL c -5", "EVAL d 100",
            "FILTER", "LEADERBOARD 2", "LEADERBOARD 10", "EXIT"]),
        ("09_func_rollback", "functional", [
            "SET x 1", "EVAL a x", "SET x 2", "EVAL b x", "SET x 3",
            "EVAL c x", "ROLLBACK 2", "INSPECT a", "INSPECT b",
            "INSPECT c", "REPORT", "EXIT"]),
        ("10_func_cross_state", "functional", [
            "SET base 2", "EVAL p pow(base,8)", "SET vp 256",
            "EVAL q vp/3", "EVAL r vp%7", "INSPECT q", "FILTER min=50",
            "LEADERBOARD 1", "REPORT", "EXIT"]),
        ("11_edge_empty", "boundary", [
            "FILTER", "LEADERBOARD 5", "REPORT", "INSPECT ghost", "EXIT"]),
        ("12_edge_thresholds", "boundary", [
            "EVAL z 0", "EVAL s100 100", "EVAL s101 101",
            "EVAL m10000 10000", "EVAL m10001 10001",
            "FILTER band=SMALL", "FILTER band=MEDIUM",
            "FILTER band=LARGE", "REPORT", "EXIT"]),
        ("13_edge_zero_neg_extremes", "boundary", [
            "SET n -1000000000000", "EVAL pos abs(n)",
            "SET nv -1000000000000", "EVAL neg nv", "EVAL q nv/7",
            "EVAL r nv%7", "INSPECT pos", "REPORT", "EXIT"]),
        ("14_edge_single_and_ties", "boundary", [
            "SET x -5", "EVAL solo x^3", "FILTER min=-125 max=-124",
            "LEADERBOARD 3", "REPORT", "EXIT"]),
        ("15_cf_early_exits", "control_flow", [
            "HALT", "EXIT", "SET x 9", "EVAL y x"]),
        ("16_cf_loop_continue_break", "control_flow", [
            "EVAL a 3", "EVAL b 4", "EVAL c 0", "EVAL d -2",
            "FILTER band=SMALL", "FILTER min=-3 max=3",
            "LEADERBOARD 1", "REPORT", "EXIT"]),
        ("17_err_syntax_args", "error_handling", [
            "EVAL", "EVAL bad", "EVAL a 1+", "EVAL b (1+2",
            "EVAL c foo(2)", "EVAL d 10/0", "SET", "SET 2x 3",
            "FILTER wat=1", "LEADERBOARD zero", "FILTER min=9 max=2",
            "EVAL ok 2+2", "EXIT"]),
        ("18_err_domain_recovery", "error_handling", [
            "EVAL a 5", "EVAL a 6", "INSPECT missing", "SET x 3",
            "EVAL b x^2", "FILTER min=10 max=1", "ROLLBACK 99",
            "EVAL c sqrt(-1)", "EVAL d exp(99)",
            "EVAL e 1000000000000+1", "SET x 4", "EVAL f x+1",
            "REPORT", "EXIT"]),
    ]


def stress_scale():
    lines = []
    for i in range(180):
        base = RNG.randint(-1200, 1200)
        lines.append(f"SET v{i % 12} {base}")
        mode = i % 4
        expr = [f"v{i % 12}^2", f"abs(v{i % 12})+{i}",
                f"pow(v{i % 12},2)-{i}", f"(v{i % 12}+{i})*3"][mode]
        lines.append(f"EVAL e{i} {expr}")
        if i % 15 == 0:
            lines.append(f"FILTER min={base} max={base + 2000000}")
        if i % 30 == 0:
            lines.append(f"INSPECT e{i}")
        if i % 45 == 0:
            lines.append("LEADERBOARD 5")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn():
    lines = []
    for cycle in range(60):
        value = RNG.randint(-500, 500)
        lines.append(f"SET x {value}")
        lines.append(f"EVAL c{cycle} x*{cycle % 9 + 1}")
        if cycle % 5 == 0:
            lines.append(f"FILTER band={['ZERO', 'SMALL', 'MEDIUM', 'LARGE'][cycle % 4]}")
        if cycle % 8 == 7:
            lines.append("ROLLBACK 2")
            lines.append(f"INSPECT c{cycle - 1}")
        if cycle % 10 == 0:
            lines.append("LEADERBOARD 3")
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def all_cases():
    cases = fixed_cases()
    cases.append(("19_stress_scale", "stress", stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", stress_churn()))
    return cases


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, lines in all_cases():
        infile = CASES / f"{case_id}.in"
        infile.write_text(render(lines), encoding="utf-8")
        manifest_cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 5000 if tag == "stress" else 2000,
            "description": f"{tag}: {case_id.replace('_', ' ')}",
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p349_scientific_calculator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                       encoding="utf-8")
    print(f"generated {len(manifest_cases)} cases")


if __name__ == "__main__":
    main()
