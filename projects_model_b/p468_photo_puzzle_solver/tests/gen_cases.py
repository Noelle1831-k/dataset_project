"""Deterministic generator for the Model-B photo puzzle case suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def joined(lines):
    return "\n".join(lines) + "\n"


def stress_scale():
    lines = []
    cats = ["land", "animal", "landmark", "city", "space", "ocean"]
    for i in range(1, 61):
        lines.append(f"REGISTER id=P{i:03d} slot={i} rot={i % 4} cat={cats[i % 6]}")
    lines += ["INSPECT", "LEADERBOARD n=6", "PLACE id=P001 slot=1 rot=1", "HINT id=P002"]
    while len(lines) < 520:
        i = RNG.randrange(1, 61)
        pid = f"P{i:03d}"
        action = len(lines) % 5
        if action == 0:
            lines.append(f"PLACE id={pid} slot={i} rot={(i + len(lines)) % 4}")
        elif action == 1:
            lines.append(f"ROTATE id={pid} by={1 + len(lines) % 3}")
        elif action == 2:
            lines.append(f"INSPECT id={pid}")
        elif action == 3:
            lines.append(f"INSPECT cat={cats[i % 6]} state=placed")
        else:
            lines.append(f"LEADERBOARD n={1 + len(lines) % 6}")
    lines.append("INSPECT")
    lines.append("EXIT")
    return lines


def stress_churn():
    lines = []
    cats = ["flora", "fauna", "tower", "street", "desert"]
    for i in range(1, 41):
        lines.append(f"REGISTER id=Q{i:02d} slot={i * 7} rot={(i + 2) % 4} cat={cats[i % 5]}")
    while len(lines) < 500:
        i = RNG.randrange(1, 41)
        pid = f"Q{i:02d}"
        action = RNG.randrange(6)
        if action == 0:
            rot = RNG.randrange(4)
            lines.append(f"PLACE id={pid} slot={i * 7} rot={rot}")
        elif action == 1:
            lines.append(f"ROTATE id={pid} by={RNG.randrange(1, 4)}")
        elif action == 2:
            lines.append(f"HINT id={pid}")
        elif action == 3:
            lines.append("ROLLBACK n=1")
        elif action == 4:
            lines.append(f"INSPECT state={['pending', 'placed', 'solved', 'twisted', 'misplaced'][i % 5]}")
        else:
            lines.append("LEADERBOARD n=5")
    lines += ["INSPECT", "ROLLBACK n=2", "INSPECT", "EXIT"]
    return lines


CASE_SPECS = [
    ("01_smoke_basic", "smoke", [
        "REGISTER id=A slot=1 rot=0 cat=land",
        "REGISTER id=B slot=2 rot=1 cat=land",
        "PLACE id=A slot=1 rot=0",
        "INSPECT id=A",
        "ROTATE id=B by=1",
        "INSPECT",
        "LEADERBOARD n=2",
        "EXIT"]),
    ("02_smoke_workflow", "smoke", [
        "REGISTER id=SUN slot=1 rot=0 cat=land",
        "REGISTER id=CAT slot=2 rot=2 cat=animal",
        "PLACE id=SUN slot=1 rot=0",
        "PLACE id=CAT slot=2 rot=0",
        "ROTATE id=CAT by=2",
        "HINT id=SUN",
        "INSPECT cat=animal",
        "LEADERBOARD n=2",
        "ROLLBACK n=2",
        "INSPECT",
        "QUIT", "PLACE id=SUN slot=9 rot=0"]),
    ("03_func_register_duplicate", "functional", [
        "REGISTER id=A slot=3 rot=1 cat=city",
        "REGISTER id=A slot=4 rot=2 cat=city",
        "REGISTER id=B slot=5 rot=3 cat=city",
        "INSPECT",
        "INSPECT id=B"]),
    ("04_func_place_move_collision", "functional", [
        "REGISTER id=A slot=2 rot=1 cat=sea",
        "REGISTER id=B slot=4 rot=3 cat=sea",
        "PLACE id=A slot=2 rot=1",
        "PLACE id=B slot=2 rot=3",
        "PLACE id=A slot=4 rot=1",
        "PLACE id=B slot=2 rot=3",
        "INSPECT cat=sea"]),
    ("05_func_rotate_cycle", "functional", [
        "REGISTER id=R slot=8 rot=2 cat=gear",
        "PLACE id=R slot=8 rot=0",
        "ROTATE id=R by=1",
        "ROTATE id=R by=2",
        "ROTATE id=R by=3",
        "INSPECT id=R"]),
    ("06_func_hint_penalty", "functional", [
        "REGISTER id=H slot=9 rot=1 cat=night",
        "HINT id=H", "HINT id=H",
        "PLACE id=H slot=9 rot=1",
        "HINT id=H",
        "INSPECT id=H",
        "REGISTER id=I slot=10 rot=0 cat=night",
        "PLACE id=I slot=10 rot=0",
        "HINT id=I"]),
    ("07_func_inspect_summary", "functional", [
        "REGISTER id=A slot=1 rot=0 cat=x",
        "REGISTER id=B slot=2 rot=1 cat=x",
        "REGISTER id=C slot=3 rot=2 cat=y",
        "PLACE id=A slot=1 rot=0",
        "PLACE id=B slot=9 rot=1",
        "ROTATE id=C by=1",
        "HINT id=B",
        "INSPECT"]),
    ("08_func_inspect_filters", "functional", [
        "REGISTER id=A slot=1 rot=0 cat=one",
        "REGISTER id=B slot=2 rot=1 cat=one",
        "REGISTER id=C slot=3 rot=2 cat=two",
        "PLACE id=A slot=1 rot=0",
        "PLACE id=B slot=2 rot=0",
        "INSPECT cat=one",
        "INSPECT state=solved",
        "INSPECT state=aligned",
        "INSPECT state=pending",
        "INSPECT state=any",
        "INSPECT state=placed"]),
    ("09_func_leaderboard_ties", "functional", [
        "REGISTER id=A1 slot=1 rot=0 cat=alpha",
        "REGISTER id=A2 slot=2 rot=0 cat=alpha",
        "REGISTER id=B1 slot=3 rot=0 cat=beta",
        "REGISTER id=B2 slot=4 rot=0 cat=beta",
        "REGISTER id=C1 slot=5 rot=0 cat=gamma",
        "PLACE id=A1 slot=1 rot=0", "PLACE id=A2 slot=2 rot=0",
        "PLACE id=B1 slot=3 rot=0", "PLACE id=B2 slot=4 rot=0",
        "PLACE id=C1 slot=5 rot=0",
        "LEADERBOARD n=2", "LEADERBOARD n=10"]),
    ("10_func_rollback_chain", "functional", [
        "REGISTER id=A slot=1 rot=0 cat=z",
        "PLACE id=A slot=1 rot=0",
        "ROTATE id=A by=1",
        "HINT id=A",
        "ROLLBACK n=1", "INSPECT id=A",
        "ROLLBACK n=2", "INSPECT",
        "REGISTER id=B slot=2 rot=2 cat=z",
        "ROLLBACK n=100", "ROLLBACK n=1"]),
    ("11_edge_empty", "boundary", [
        "", "   ", "INSPECT", "LEADERBOARD n=1", "INSPECT cat=none",
        "INSPECT state=solved", "ROLLBACK n=1", "EXIT"]),
    ("12_edge_thresholds", "boundary", [
        "REGISTER id=A slot=1 rot=0 cat=low",
        "REGISTER id=B slot=999 rot=3 cat=high",
        "REGISTER id=C slot=0 rot=0 cat=bad",
        "REGISTER id=D slot=1000 rot=4 cat=bad",
        "PLACE id=A slot=1 rot=0",
        "PLACE id=B slot=999 rot=3",
        "HINT id=A",
        "ROLLBACK n=1", "ROLLBACK n=0", "LEADERBOARD n=1", "LEADERBOARD n=100"]),
    ("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER id=Z slot=500 rot=0 cat=zero",
        "PLACE id=Z slot=500 rot=3",
        "ROTATE id=Z by=1", "ROTATE id=Z by=3",
        "REGISTER id=Y slot=1 rot=1 cat=zero",
        "PLACE id=Y slot=1 rot=1",
        "HINT id=Y",
        "HINT id=Y", "HINT id=Y", "HINT id=Y", "HINT id=Y",
        "INSPECT id=Y",
        "REGISTER id=X slot=2 rot=0 cat=zero",
        "HINT id=X", "HINT id=X", "HINT id=X",
        "INSPECT id=X"]),
    ("14_edge_single_and_ties", "boundary", [
        "REGISTER id=ONLY slot=7 rot=2 cat=solo",
        "LEADERBOARD n=1",
        "PLACE id=ONLY slot=7 rot=1",
        "LEADERBOARD n=1",
        "REGISTER id=T2 slot=8 rot=0 cat=tie",
        "REGISTER id=T1 slot=9 rot=0 cat=tie",
        "PLACE id=T1 slot=9 rot=0",
        "PLACE id=T2 slot=8 rot=0",
        "LEADERBOARD n=3"]),
    ("15_cf_early_exits", "control_flow", [
        "REGISTER id=A slot=1 rot=0 cat=x",
        "INSPECT",
        "EXIT",
        "PLACE id=A slot=1 rot=0",
        "ROLLBACK n=1"]),
    ("16_cf_loop_continue_break", "control_flow", [
        "", "BOGUS z=1", "REGISTER id=A slot=1 rot=0 cat=x",
        "PLACE id=A slot=1 rot=0",
        "", "INSPECT id=missing", "INSPECT",
        "ROTATE id=A by=9", "REGISTER id=B slot=2 rot=1 cat=x",
        "QUIT"]),
    ("17_err_syntax_args", "error_handling", [
        "NOPE", "REGISTER id=A slot=1", "REGISTER id=A id=B slot=1 rot=0 cat=x",
        "REGISTER id=TOO-LONG-IDENTIFIER slot=1 rot=0 cat=x",
        "REGISTER id=A slot=-1 rot=0 cat=x",
        "REGISTER id=A slot=1 rot=4 cat=x",
        "REGISTER id=A slot=1 rot=0 cat=",
        "REGISTER id=A slot=1 rot=0 cat=x extra=1",
        "INSPECT id=", "LEADERBOARD", "LEADERBOARD n=0",
        "REGISTER id=A slot=1 rot=0 cat=x", "INSPECT"]),
    ("18_err_domain_recovery", "error_handling", [
        "PLACE id=missing slot=1 rot=0",
        "REGISTER id=A slot=1 rot=0 cat=x",
        "REGISTER id=B slot=2 rot=1 cat=x",
        "PLACE id=B slot=1 rot=0",
        "PLACE id=A slot=1 rot=0",
        "PLACE id=B slot=2 rot=1",
        "HINT id=B",
        "ROLLBACK n=9",
        "ROTATE id=missing by=1",
        "INSPECT cat=x",
        "LEADERBOARD n=2"]),
    ("19_stress_scale", "stress", stress_scale()),
    ("20_stress_adversarial_churn", "stress", stress_churn()),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p468_photo_puzzle_solver",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for name, tag, lines in CASE_SPECS:
        (CASES / f"{name}.in").write_text(joined(lines), encoding="utf-8")
        manifest["cases"].append({
            "id": name,
            "tag": tag,
            "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": f"Model-B {tag} protocol scenario: {name}",
        })
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
