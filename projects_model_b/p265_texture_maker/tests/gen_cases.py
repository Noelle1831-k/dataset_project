import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
RNG = random.Random(7777)


def text(lines):
    return "\n".join(lines) + "\n"


def stress_scale():
    ids = ["s{}".format(i) for i in range(10)]
    lines = ["CREATE {} 8 8 {}".format(name, 101 + i) for i, name in enumerate(ids)]
    modes = ["SET", "ADD", "SUB", "MAX"]
    metrics = ["mean", "max", "edge", "area", "checksum"]
    for i in range(600):
        pick = i % 10
        target = RNG.choice(ids)
        if pick == 0:
            lines.append("BRUSH {} {} {} {} {} {}".format(target, RNG.randrange(8), RNG.randrange(8),
                RNG.randrange(4), RNG.randrange(256), RNG.choice(modes)))
        elif pick == 1:
            lines.append("NOISE {} {} {} {}".format(target, RNG.randrange(1, 9),
                RNG.randrange(0, 80), RNG.randrange(-20, 21)))
        elif pick == 2:
            lines.append("BLEND {} {} {} {}".format(target, RNG.choice(ids),
                RNG.choice(["MIX", "ADD", "MUL", "DIFF"]), RNG.randrange(101)))
        elif pick == 3:
            lines.append("REPORT {}".format(target))
        elif pick == 4:
            lines.append("LEADERBOARD {} {}".format(RNG.choice(metrics), RNG.randrange(1, 8)))
        elif pick == 5:
            lines.append("ROLLBACK {} {}".format(target, RNG.randrange(1, 4)))
        elif pick == 6:
            new_id = "c{}".format(i)
            lines.append("CREATE {} {} {} {}".format(new_id, RNG.randrange(2, 10),
                RNG.randrange(2, 10), RNG.randrange(100000)))
            ids.append(new_id)
        elif pick == 7:
            lines.append("BRUSH {} 0 0 16 {} SET".format(target, RNG.randrange(256)))
        elif pick == 8:
            lines.append("REPORT {}".format(RNG.choice(ids)))
        else:
            lines.append("LEADERBOARD {} 20".format(RNG.choice(metrics)))
    lines.append("EXIT")
    return lines


def stress_churn():
    ids = ["t{}".format(i) for i in range(8)]
    lines = ["CREATE {} 4 4 {}".format(name, 700 + i) for i, name in enumerate(ids)]
    modes = ["SET", "ADD", "SUB", "MAX"]
    for i in range(240):
        target = RNG.choice(ids)
        if i % 12 == 0:
            new_id = "x{}".format(i)
            lines.append("CREATE {} 3 3 {}".format(new_id, i * 37))
            ids.append(new_id)
        elif i % 5 == 0:
            lines.append("ROLLBACK {} {}".format(target, RNG.randrange(1, 5)))
        elif i % 5 == 1:
            lines.append("NOISE {} {} {} {}".format(target, RNG.randrange(1, 5),
                RNG.randrange(0, 100), RNG.randrange(-30, 31)))
        elif i % 5 == 2:
            lines.append("BRUSH {} {} {} {} {} {}".format(target, RNG.randrange(4), RNG.randrange(4),
                1, RNG.randrange(256), RNG.choice(modes)))
        elif i % 5 == 3:
            lines.append("BLEND {} {} {} {}".format(target, RNG.choice(ids),
                RNG.choice(["MIX", "ADD", "MUL", "DIFF"]), RNG.randrange(101)))
        else:
            lines.append("REPORT {}".format(target))
        if i % 40 == 39:
            lines.append("LEADERBOARD checksum 6")
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "Blank-tolerant create, brush, report and exit.", [
        "CREATE a 4 4 7", "", "BRUSH a 1 1 1 90 ADD", "REPORT a", "LEADERBOARD mean 3", "EXIT"]),
    ("02_smoke_workflow", "smoke", "Cross-command noise, blend, report, rollback workflow.", [
        "CREATE base 5 3 42", "CREATE mask 5 3 9", "NOISE base 2 20 -5",
        "BLEND base mask MIX 40", "REPORT base", "ROLLBACK base 1", "REPORT base", "EXIT"]),
    ("03_func_create", "functional", "Create variants, duplicates and identifier checks.", [
        "CREATE x 2 3 100", "CREATE y 1 1 0", "CREATE x 3 3 100", "CREATE z 0 1 5",
        "CREATE TOO_LONG_1 1 1 1", "CREATE x2 64 64 2147483647", "REPORT y", "EXIT"]),
    ("04_func_brush_modes", "functional", "All brush modes, circle boundary and clipping.", [
        "CREATE b 7 7 13", "BRUSH b 3 3 2 200 SET", "BRUSH b 0 0 1 90 ADD",
        "BRUSH b 6 6 1 30 SUB", "BRUSH b 5 0 0 240 MAX", "BRUSH b 3 3 1 255 BOGUS",
        "BRUSH b 7 0 1 10 ADD", "REPORT b", "EXIT"]),
    ("05_func_noise_scales", "functional", "Noise scale, intensity and signed bias branches.", [
        "CREATE n 6 5 321", "NOISE n 1 0 0", "NOISE n 2 64 -10",
        "NOISE n 32 128 64", "NOISE n 0 1 0", "REPORT n", "EXIT"]),
    ("06_func_blend_modes", "functional", "Every blend mode plus bad mode and missing source.", [
        "CREATE base 4 4 55", "CREATE src 4 4 66", "BLEND base src MIX 0",
        "BLEND base src ADD 100", "BLEND base src MUL 50", "BLEND base src DIFF 100",
        "BLEND base src X 50", "BLEND base missing MIX 50", "REPORT base", "EXIT"]),
    ("07_func_rollback_chain", "functional", "Chained snapshots, depth consumption and empty undo.", [
        "CREATE r 5 5 9", "BRUSH r 2 2 2 255 SET", "NOISE r 1 30 0",
        "CREATE s 5 5 10", "BLEND r s MIX 30", "ROLLBACK r 2", "ROLLBACK r 1",
        "ROLLBACK r 2", "REPORT r", "EXIT"]),
    ("08_func_report_stats", "functional", "Reports for odd, even, single-cell and saturated grids.", [
        "CREATE o 3 3 1", "CREATE e 2 2 2", "CREATE one 1 1 3",
        "BRUSH e 0 0 0 255 SET", "BRUSH e 1 1 1 255 MAX", "REPORT o", "REPORT e", "REPORT one", "EXIT"]),
    ("09_func_leaderboard_sort", "functional", "Tie-breaking by id across all leaderboard metrics.", [
        "CREATE aa 3 3 77", "CREATE ab 3 3 77", "CREATE ba 4 2 77", "CREATE bb 2 4 77",
        "LEADERBOARD mean 20", "LEADERBOARD max 20", "LEADERBOARD edge 20",
        "LEADERBOARD area 20", "LEADERBOARD checksum 20", "EXIT"]),
    ("10_func_leaderboard_k", "functional", "Top-K limits, invalid metric and empty registry.", [
        "CREATE k1 2 2 1", "CREATE k2 2 2 2", "CREATE k3 3 3 3", "CREATE k4 1 4 4",
        "CREATE k5 4 1 5", "CREATE k6 2 3 6", "LEADERBOARD max 2",
        "LEADERBOARD checksum 20", "LEADERBOARD nope 2", "LEADERBOARD edge 0", "EXIT"]),
    ("11_edge_empty", "boundary", "Empty registry reports and blank-line handling.", [
        "", "REPORT ghost", "LEADERBOARD mean 5", "ROLLBACK x 1", "", "EXIT"]),
    ("12_edge_thresholds", "boundary", "Inclusive and exclusive threshold sweeps.", [
        "CREATE t 7 7 8", "CREATE one 1 1 8", "BRUSH t 0 0 0 0 SET",
        "BRUSH t 6 6 16 255 MAX", "BRUSH one 0 0 16 0 SUB", "NOISE t 1 0 -64",
        "NOISE t 1 128 64", "BLEND t one MIX 0", "BLEND t one MIX 100",
        "LEADERBOARD max 1", "LEADERBOARD max 20", "LEADERBOARD max 0", "EXIT"]),
    ("13_edge_zero_neg_extremes", "boundary", "Zero seeds, saturation, extreme bias and subtract floor.", [
        "CREATE z 2 2 0", "BRUSH z 1 1 1 255 SET", "NOISE z 1 128 -64",
        "CREATE q 2 2 2147483647", "BLEND z q DIFF 0", "BRUSH z 0 0 1 255 SUB",
        "NOISE z 32 0 64", "REPORT z", "ROLLBACK z 1", "EXIT"]),
    ("14_edge_single_and_ties", "boundary", "Single-cell textures and deterministic metric ties.", [
        "CREATE a 1 1 5", "CREATE b 1 1 5", "CREATE c 1 1 6", "LEADERBOARD mean 20",
        "LEADERBOARD max 20", "REPORT a", "REPORT b", "EXIT"]),
    ("15_cf_early_exits", "control_flow", "Exit short-circuits all trailing input.", [
        "CREATE a 2 2 1", "REPORT a", "EXIT", "CREATE b 3 3 2", "REPORT b", "GARBAGE"]),
    ("16_cf_loop_continue_break", "control_flow", "Blank continuation, mixed command case and quit.", [
        "", "create low 2 2 9", "", "noise low 1 10 0", "BOGUS a b", "REPORT low",
        "leaderboard checksum 1", "QUIT"]),
    ("17_err_syntax_args", "error_handling", "Arity, type, bound, id and mode errors followed by recovery.", [
        "CREATE", "CREATE a 1 1", "CREATE a 1 1 1 extra", "CREATE -bad 1 1 1",
        "CREATE a 1 1 999999999999", "CREATE ok 2 2 4", "BRUSH ok 0 0 0 0",
        "BRUSH ok 0 0 1 256 SET", "BRUSH ok 0 0 1 10 NOPE", "REPORT ok", "EXIT"]),
    ("18_err_domain_recovery", "error_handling", "Domain conflicts, empty/range undo, size mismatch, then valid work.", [
        "CREATE d 3 3 7", "CREATE d 3 3 7", "REPORT missing", "ROLLBACK d 1",
        "BRUSH d 1 1 1 20 ADD", "ROLLBACK d 5", "CREATE h 2 2 8",
        "BLEND d h MIX 50", "NOISE d 2 10 3", "REPORT d", "BLEND d d ADD 0", "REPORT d", "EXIT"]),
    ("19_stress_scale", "stress", "610 deterministic mixed commands over a growing texture registry.", stress_scale()),
    ("20_stress_adversarial_churn", "stress", "Interleaved create, brush, noise, blend, rollback and ranking.", stress_churn()),
]


def main():
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case_id, tag, description, lines in CASES:
        in_name = "{}.in".format(case_id)
        (CASE_DIR / in_name).write_text(text(lines), encoding="utf-8")
        manifest_cases.append({
            "id": case_id, "tag": tag, "in_file": "cases/{}".format(in_name),
            "out_file": "cases/{}.out".format(case_id),
            "expected_exit_code": 0, "timeout_ms": 2000, "description": description,
        })
    manifest = {"schema_version": "2.0", "task_id": "p265_texture_maker",
                "default_timeout_ms": 2000, "float_tol": None, "cases": manifest_cases}
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
