"""Deterministic case generator for the language practice scheduler (seed 7777)."""
import json
import random
from pathlib import Path

SEED = 7777
HERE = Path(__file__).resolve().parent
CASES_DIR = HERE / "cases"
LANGS = ("es", "fr", "de", "ja", "it", "pt", "en", "ko")
SKILLS = ("vocab", "grammar", "listening", "speaking", "reading", "writing")


def blank():
    return [""]


def smoke_basic():
    return [
        "REGISTER 101 es vocab 30 2",
        "REGISTER 102 fr listening 25 3",
        "LOG 101 30 9000",
        "REPORT es",
        "LEADERBOARD 2",
        "EXIT",
    ]


def smoke_workflow():
    return [
        "REGISTER 1 de grammar 40 4",
        "REGISTER 2 de speaking 20 2",
        "LOG 1 20 7500",
        "LOG 2 25 8200",
        "FILTER any 0 7000",
        "FILTER speaking 0 0",
        "REPORT de",
        "ROLLBACK 1",
        "LEADERBOARD 2",
        "EXIT",
    ]


def func_register():
    lines = []
    for sid, lang, skill, minutes, diff in [
        (1, "es", "vocab", 5, 1), (2, "es", "grammar", 600, 5),
        (3, "fr", "reading", 120, 3), (4, "ja", "speaking", 45, 2),
        (5, "it", "listening", 90, 4), (6, "pt", "writing", 15, 5),
    ]:
        lines.append("REGISTER {} {} {} {} {}".format(sid, lang, skill, minutes, diff))
    lines += ["FILTER any 0 0", "REPORT es", "EXIT"]
    return lines


def func_log_accumulate():
    return [
        "REGISTER 10 en vocab 30 2",
        "LOG 10 10 4000",
        "LOG 10 15 6500",
        "LOG 10 5 6500",
        "LOG 10 30 9000",
        "FILTER any 0 0",
        "LEADERBOARD 1",
        "EXIT",
    ]


def func_remove():
    return [
        "REGISTER 20 es vocab 30 2",
        "REGISTER 21 es vocab 30 2",
        "REGISTER 22 fr grammar 45 3",
        "LOG 20 20 8000",
        "REMOVE 21",
        "REMOVE 20",
        "FILTER any 0 0",
        "REPORT fr",
        "LEADERBOARD 1",
        "EXIT",
    ]


def func_filter():
    return [
        "REGISTER 31 es vocab 20 2",
        "REGISTER 32 es vocab 40 3",
        "REGISTER 33 es grammar 30 2",
        "REGISTER 34 fr vocab 30 4",
        "REGISTER 35 es listening 60 5",
        "LOG 31 20 5000",
        "LOG 32 40 5000",
        "LOG 33 30 9000",
        "LOG 34 30 7000",
        "LOG 35 60 5000",
        "FILTER vocab 30 5000",
        "FILTER vocab 0 0",
        "FILTER any 45 0",
        "FILTER grammar 0 10000",
        "EXIT",
    ]


def func_leaderboard():
    return [
        "REGISTER 41 es vocab 10 1",
        "REGISTER 42 es vocab 20 2",
        "REGISTER 43 es vocab 30 3",
        "REGISTER 44 fr vocab 40 4",
        "LOG 43 30 10000",
        "LOG 41 10 7000",
        "LOG 44 40 7000",
        "LOG 42 20 3000",
        "LEADERBOARD 10",
        "LEADERBOARD 2",
        "LEADERBOARD 1",
        "EXIT",
    ]


def func_report():
    return [
        "REGISTER 51 es vocab 10 1",
        "REGISTER 52 es grammar 20 2",
        "REGISTER 53 es listening 30 3",
        "REGISTER 54 es reading 40 4",
        "REGISTER 55 es writing 50 5",
        "LOG 51 10 1000",
        "LOG 52 20 3000",
        "LOG 53 30 5000",
        "LOG 54 40 7000",
        "LOG 55 50 9000",
        "REGISTER 56 fr vocab 10 1",
        "REGISTER 57 fr grammar 20 2",
        "REGISTER 58 fr listening 30 3",
        "REGISTER 59 fr reading 40 4",
        "LOG 56 10 2000",
        "LOG 57 20 4000",
        "LOG 58 30 6000",
        "LOG 59 40 8000",
        "REPORT es",
        "REPORT fr",
        "FILTER any 0 0",
        "EXIT",
    ]


def func_rollback():
    return [
        "REGISTER 61 es vocab 30 1",
        "LOG 61 30 5000",
        "LOG 61 15 6000",
        "REGISTER 62 es grammar 20 2",
        "REMOVE 61",
        "ROLLBACK 2",
        "FILTER any 0 0",
        "ROLLBACK 3",
        "FILTER any 0 0",
        "REGISTER 63 es reading 60 5",
        "ROLLBACK 1",
        "LEADERBOARD 1",
        "EXIT",
    ]


def func_cross_state():
    return [
        "REGISTER 71 de vocab 20 1",
        "LOG 71 20 9000",
        "REMOVE 71",
        "REGISTER 71 de reading 60 4",
        "LOG 71 60 3000",
        "LEADERBOARD 1",
        "ROLLBACK 2",
        "FILTER any 0 0",
        "REPORT de",
        "REGISTER 72 fr grammar 25 2",
        "REPORT fr",
        "EXIT",
    ]


def edge_empty():
    return [
        "", "   ", "FILTER any 0 10000", "LEADERBOARD 2",
        "REPORT es", "ROLLBACK 1", "", "EXIT",
    ]


def edge_thresholds():
    return [
        "REGISTER 1 es vocab 5 1",
        "REGISTER 2 es vocab 600 5",
        "REGISTER 3 es vocab 5 5",
        "LOG 1 5 0",
        "LOG 2 600 10000",
        "LOG 3 5 10000",
        "FILTER any 5 10000",
        "FILTER any 6 0",
        "FILTER any 0 9999",
        "FILTER any 0 10000",
        "LEADERBOARD 100",
        "REPORT es",
        "EXIT",
    ]


def edge_extremes():
    return [
        "REGISTER 0 es vocab 5 1",
        "REGISTER -1 es vocab 5 1",
        "REGISTER 999999 es vocab 5 1",
        "REGISTER 1000000 es vocab 5 1",
        "REGISTER 4 es vocab 0 1",
        "REGISTER 5 es vocab 4 1",
        "REGISTER 6 es vocab 601 1",
        "REGISTER 7 es vocab 5 0",
        "REGISTER 8 es vocab 5 6",
        "LOG 999999 0 0",
        "LOG 999999 1 10001",
        "LOG 999999 12x 0",
        "LOG 999999 1 1",
        "FILTER any -1 0",
        "LEADERBOARD 0",
        "REPORT es",
        "EXIT",
    ]


def edge_single_and_ties():
    return [
        "REGISTER 90 es vocab 10 2",
        "LOG 90 10 5000",
        "REPORT es",
        "LEADERBOARD 1",
        "FILTER any 10 5000",
        "FILTER any 10 5001",
        "REGISTER 95 es vocab 10 1",
        "REGISTER 93 es vocab 10 1",
        "LOG 95 10 7000",
        "LOG 93 10 7000",
        "LEADERBOARD 2",
        "EXIT",
    ]


def cf_early_exits():
    return [
        "REGISTER 1 es vocab 20 1",
        "LOG 1 20 4000",
        "EXIT",
        "REGISTER 2 fr grammar 10 1",
        "REPORT fr",
    ]


def cf_loop_continue():
    return [
        "",
        "REGISTER 1 es vocab 10 1",
        "REGISTER 2 es grammar 10 1",
        "LOG 1 10 1000",
        "BOGUS",
        "LOG 2 99 5000",
        "LOG 2 10 4000",
        "FILTER any 0 0",
        "",
        "LOG 2 10 6000",
        "LEADERBOARD 2",
        "QUIT",
        "FILTER any 0 0",
    ]


def err_syntax():
    return [
        "REGISTER", "REGISTER 1", "REGISTER 1 es vocab 30",
        "REGISTER 1 es vocab 30 2 extra", "register 1 es vocab 30 2",
        "REGISTER 1 ES vocab 30 2", "REGISTER 1 es dance 30 2",
        "REGISTER 1 e$ vocab 30 2", "REGISTER x es vocab 30 2",
        "REGISTER 1 es vocab abc 2", "FILTER vocab", "FILTER dance 0 0",
        "FILTER any 0", "LEADERBOARD", "LEADERBOARD x", "REPORT",
        "REPORT ES", "REPORT es", "REGISTER 1 es vocab 30 2", "EXIT",
    ]


def err_domain_recovery():
    return [
        "LOG 1 10 100", "REMOVE 1", "ROLLBACK 5",
        "REGISTER 1 es vocab 30 2", "REGISTER 1 es vocab 30 2",
        "LOG 1 30 5000", "LOG 1 30 5000", "LOG 1 30 5000",
        "REPORT es", "ROLLBACK 2", "LEADERBOARD 2", "REPORT es",
        "REGISTER 2 es grammar 20 3", "ROLLBACK 0", "FILTER any 0 0",
        "EXIT",
    ]


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    ids = list(range(1000, 1150))
    for sid in ids:
        lang = LANGS[sid % len(LANGS)]
        skill = SKILLS[sid % len(SKILLS)]
        lines.append("REGISTER {} {} {} {} {}".format(
            sid, lang, skill, rng.randrange(5, 121), rng.randrange(1, 6)))
    for _ in range(400):
        sid = ids[rng.randrange(0, len(ids))]
        lines.append("LOG {} {} {}".format(sid, rng.randrange(5, 61),
                                           rng.randrange(0, 10001)))
    lines += ["FILTER any 30 5000", "LEADERBOARD 10", "REPORT es",
              "REPORT ja", "ROLLBACK 5", "LEADERBOARD 5", "EXIT"]
    return lines


def stress_churn():
    rng = random.Random(SEED)
    lines = []
    live = []
    for sid in range(2000, 2040):
        lines.append("REGISTER {} {} {}".format(sid, LANGS[sid % 8],
                                                SKILLS[sid % 6],
                                                ) + " {} {}".format(
            rng.randrange(5, 90), rng.randrange(1, 6)))
        live.append(sid)
    next_id = 2040
    for step in range(260):
        action = rng.randrange(0, 10)
        if action < 4 and live:
            sid = live[rng.randrange(0, len(live))]
            lines.append("LOG {} {} {}".format(sid, rng.randrange(1, 61),
                                               rng.randrange(0, 10001)))
        elif action == 4 and live:
            sid = live.pop(rng.randrange(0, len(live)))
            lines.append("REMOVE {}".format(sid))
        elif action == 5:
            lines.append("ROLLBACK {}".format(rng.randrange(0, 4)))
        elif action == 6:
            lines.append("FILTER {} {} {}".format(
                SKILLS[rng.randrange(0, 6)], rng.randrange(0, 60),
                rng.randrange(0, 10001)))
        elif action == 7:
            lines.append("LEADERBOARD {}".format(rng.randrange(1, 8)))
        elif action == 8:
            lines.append("REPORT {}".format(LANGS[rng.randrange(0, 8)]))
        elif next_id < 2060:
            sid = next_id
            next_id += 1
            lines.append("REGISTER {} {} {} {} {}".format(
                sid, LANGS[step % 8], SKILLS[step % 6],
                rng.randrange(5, 90), rng.randrange(1, 6)))
            live.append(sid)
        else:
            lines.append("FILTER any 0 0")
    lines += ["FILTER any 0 0", "REPORT es", "LEADERBOARD 5",
              "ROLLBACK 10", "LEADERBOARD 5", "EXIT"]
    return lines


CASES = [
    ("01_smoke_basic", "smoke", "basic register/log/report/leaderboard flow", smoke_basic),
    ("02_smoke_workflow", "smoke", "multi-command workflow with rollback", smoke_workflow),
    ("03_func_register", "functional", "register all skills and valid range extremes", func_register),
    ("04_func_log_accumulate", "functional", "log accumulation, best score and overrun pace", func_log_accumulate),
    ("05_func_remove", "functional", "remove entities and recompute counters", func_remove),
    ("06_func_filter", "functional", "predicate filters with score/id tie ordering", func_filter),
    ("07_func_leaderboard", "functional", "top-K clamping and tied score ordering", func_leaderboard),
    ("08_func_report_stats", "functional", "odd/even count mean median p90 rollups", func_report),
    ("09_func_rollback_chain", "functional", "chained register/log/remove rollback replay", func_rollback),
    ("10_func_cross_state", "functional", "id reuse plus rollback across command families", func_cross_state),
    ("11_edge_empty", "boundary", "empty registry, blank lines and empty journal", edge_empty),
    ("12_edge_thresholds", "boundary", "exact range and score threshold sweeps", edge_thresholds),
    ("13_edge_zero_neg_extremes", "boundary", "zero negative and max id boundary rejects", edge_extremes),
    ("14_edge_single_and_ties", "boundary", "single entity plus deterministic score ties", edge_single_and_ties),
    ("15_cf_early_exits", "control_flow", "EXIT short-circuits remaining input", cf_early_exits),
    ("16_cf_loop_continue_break", "control_flow", "errors continue the loop, QUIT stops it", cf_loop_continue),
    ("17_err_syntax_args", "error_handling", "syntax arity type skill token failures with recovery", err_syntax),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands", err_domain_recovery),
    ("19_stress_scale", "stress", "550+ deterministic register/log/query commands", stress_scale),
    ("20_stress_adversarial_churn", "stress", "interleaved create/log/remove/rollback/query churn", stress_churn),
]


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    cases = []
    for name, tag, description, builder in CASES:
        lines = builder()
        in_file = "cases/{}.in".format(name)
        out_file = "cases/{}.out".format(name)
        text = "\n".join(lines) + "\n"
        (CASES_DIR / "{}.in".format(name)).write_text(text, encoding="utf-8")
        cases.append({
            "id": name,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p381_language_practice_scheduler",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(cases)))


if __name__ == "__main__":
    main()
