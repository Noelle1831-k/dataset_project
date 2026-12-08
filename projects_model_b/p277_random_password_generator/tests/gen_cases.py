"""Deterministic generator for the password-engine protocol test corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)


def create(rid, length, upper, lower, digits, symbols, ambiguous, seed):
    return ("CREATE id=%s len=%d upper=%d lower=%d digits=%d symbols=%d "
            "ambiguous=%d seed=%d" % (rid, length, upper, lower, digits,
                                      symbols, ambiguous, seed))


def generate(rid):
    return "GENERATE id=%s" % rid


def update(rid, **fields):
    parts = ["UPDATE id=" + rid]
    for key in ("len", "upper", "lower", "digits", "symbols", "ambiguous", "seed"):
        if key in fields:
            parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def build_static_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke",
                  "Create, generate, inspect and rank one recipe.", [
        create("alpha", 16, 1, 1, 1, 1, 1, 101),
        generate("alpha"),
        "FILTER id=alpha",
        "RANK limit=3",
        "EXIT",
    ]))
    cases.append(("02_smoke_workflow", "smoke",
                  "Two recipes with an update and a rollback.", [
        create("solo", 10, 1, 1, 1, 0, 1, 7),
        generate("solo"),
        create("pair", 12, 1, 1, 0, 1, 0, 9),
        update("pair", len=20),
        generate("pair"),
        "ROLLBACK steps=1",
        "FILTER",
        "RANK limit=2",
    ]))
    cases.append(("03_func_create_policies", "functional",
                  "Every character-class combination is accepted.", [
        create("u", 8, 1, 0, 0, 0, 1, 11),
        create("l", 8, 0, 1, 0, 0, 1, 12),
        create("d", 8, 0, 0, 1, 0, 1, 13),
        create("s", 8, 0, 0, 0, 1, 1, 14),
        create("all", 8, 1, 1, 1, 1, 1, 15),
        "FILTER",
        "RANK limit=20",
    ]))
    cases.append(("04_func_update_lifecycle", "functional",
                  "Updates change versions and invalidate generated values.", [
        create("life", 9, 1, 1, 1, 0, 1, 21),
        generate("life"),
        update("life", len=14, symbols=1),
        generate("life"),
        update("life", upper=0, lower=0, digits=1, symbols=1),
        "FILTER id=life",
        update("life", seed=99, ambiguous=0),
        generate("life"),
        "FILTER id=life",
    ]))
    cases.append(("05_func_remove_chain", "functional",
                  "Removal and two-step restoration of a recipe.", [
        create("gone", 10, 1, 1, 1, 0, 1, 31),
        generate("gone"),
        create("keep", 10, 1, 1, 0, 0, 0, 32),
        "REMOVE id=gone",
        "FILTER",
        "ROLLBACK steps=1",
        "FILTER id=gone",
        "ROLLBACK steps=1",
        "FILTER id=keep",
    ]))
    cases.append(("06_func_generate_ambig", "functional",
                  "Ambiguous-character policy changes the selectable pool.", [
        create("a0", 18, 1, 1, 1, 1, 0, 41),
        create("a1", 18, 1, 1, 1, 1, 1, 41),
        create("n0", 18, 1, 1, 1, 0, 1, 42),
        generate("a0"),
        generate("a1"),
        generate("n0"),
        "FILTER min_len=18",
    ]))
    cases.append(("07_func_filter_scan", "functional",
                  "Filter by length, score, class and ambiguity predicates.", [
        create("f1", 8, 1, 1, 0, 0, 0, 51),
        create("f2", 12, 1, 1, 1, 1, 1, 52),
        create("f3", 16, 0, 1, 1, 0, 0, 53),
        create("f4", 20, 1, 1, 1, 1, 1, 54),
        generate("f1"),
        generate("f4"),
        "FILTER min_len=12 max_len=20",
        "FILTER generated=1",
        "FILTER has_symbols=0",
        "FILTER ambiguous=1 min_score=1",
        "FILTER min_len=30",
    ]))
    cases.append(("08_func_rank_ties", "functional",
                  "Score ties resolve by length then lexical id.", [
        create("b", 10, 1, 1, 1, 0, 0, 61),
        create("a", 10, 1, 1, 1, 0, 0, 62),
        create("c", 10, 1, 1, 1, 0, 0, 63),
        create("long", 15, 1, 1, 1, 0, 0, 64),
        generate("a"),
        generate("b"),
        generate("c"),
        generate("long"),
        "RANK limit=5",
    ]))
    cases.append(("09_func_rollback_replay", "functional",
                  "A four-mutation LIFO rollback chain.", [
        create("r1", 9, 1, 1, 1, 0, 0, 71),
        create("r2", 9, 1, 1, 0, 1, 0, 72),
        update("r1", len=13),
        generate("r1"),
        "REMOVE id=r2",
        "ROLLBACK steps=1",
        "ROLLBACK steps=1",
        "ROLLBACK steps=1",
        "ROLLBACK steps=1",
        "FILTER",
    ]))
    cases.append(("10_func_cross_state", "functional",
                  "Interleaved operations preserve global revision order.", [
        create("x1", 11, 1, 1, 1, 0, 1, 81),
        create("x2", 11, 1, 0, 1, 1, 0, 82),
        generate("x1"),
        update("x2", len=17),
        generate("x2"),
        "REMOVE id=x1",
        "ROLLBACK steps=2",
        "FILTER",
        "RANK limit=2",
        "ROLLBACK steps=1",
    ]))
    return cases


def build_edge_cases():
    cases = []
    cases.append(("11_edge_empty", "boundary",
                  "Queries and rollback on a brand-new registry.", [
        "FILTER",
        "RANK limit=1",
        "ROLLBACK steps=1",
        create("four", 4, 1, 1, 1, 1, 1, 1),
        "FILTER",
        "RANK limit=1",
    ]))
    cases.append(("12_edge_thresholds", "boundary",
                  "Sweep minimum/maximum length, seed and limit values.", [
        create("t1", 4, 1, 1, 1, 1, 1, 1),
        update("t1", len=3),
        update("t1", len=5),
        create("t2", 128, 1, 1, 1, 1, 0, 2147483647),
        create("t3", 4, 1, 0, 0, 0, 0, 2147483648),
        create("t4", 4, 0, 0, 0, 0, 0, 1),
        "RANK limit=20",
        "RANK limit=21",
        "ROLLBACK steps=1",
        "ROLLBACK steps=0",
        "FILTER min_len=4 max_len=4",
    ]))
    cases.append(("13_edge_zero_neg_extremes", "boundary",
                  "Zero-valued filters and negative arguments fail cleanly.", [
        create("z1", 4, 1, 1, 1, 1, 1, 1),
        "FILTER min_len=0 max_len=128 min_score=0",
        update("z1", len=-1),
        update("z1", seed=-5),
        "FILTER min_len=-1",
        "RANK limit=0",
        "ROLLBACK steps=-2",
        generate("z1"),
        "RANK limit=20",
    ]))
    cases.append(("14_edge_single_and_ties", "boundary",
                  "Single recipe and exact score ties with length overrides.", [
        create("single", 12, 1, 1, 1, 0, 1, 91),
        generate("single"),
        "RANK limit=20",
        create("tie1", 12, 1, 1, 1, 0, 1, 92),
        create("tie2", 12, 1, 1, 1, 0, 1, 93),
        create("tie3", 12, 1, 1, 1, 0, 1, 94),
        create("wide", 20, 1, 1, 1, 0, 1, 95),
        generate("tie1"),
        generate("tie2"),
        generate("tie3"),
        generate("wide"),
        "RANK limit=5",
    ]))
    return cases


def build_control_cases():
    cases = []
    cases.append(("15_cf_early_exits", "control_flow",
                  "Blank lines are skipped and EXIT short-circuits the stream.", [

        "FILTER",
        create("early", 8, 1, 1, 1, 0, 1, 111),
        "EXIT",
        create("late", 8, 1, 1, 1, 0, 1, 112),
        "GENERATE id=late",
    ]))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "Invalid guards continue the loop until QUIT stops it.", [
        "BOGUS",
        "CREATE id=x",
        "FILTER id=missing",
        create("ok", 9, 1, 1, 0, 0, 1, 121),
        "EXIT stray=1",
        update("ok", len=11),
        "RANK limit=4",
        "QUIT",
        "FILTER",
    ]))
    return cases


def build_error_cases():
    cases = []
    cases.append(("17_err_syntax_args", "error_handling",
                  "Malformed tokens and unknown keys recover on later lines.", [
        "CREATE",
        "CREATE id",
        "CREATE id=a id=b len=8 upper=1 lower=1 digits=0 symbols=0 ambiguous=0 seed=1",
        "CREATE id=a foo=bar len=8 upper=1 lower=1 digits=0 symbols=0 ambiguous=0 seed=1",
        "CREATE id=a len=xx upper=1 lower=1 digits=0 symbols=0 ambiguous=0 seed=1",
        "CREATE id=a len=8 upper=2 lower=1 digits=0 symbols=0 ambiguous=0 seed=1",
        "CREATE id=bad! len=8 upper=1 lower=1 digits=0 symbols=0 ambiguous=0 seed=1",
        create("a", 8, 1, 1, 0, 0, 0, 1),
        "EXIT extra=1",
        "FILTER min_len=9 max_len=3",
        "FILTER weird=1",
        generate("a"),
    ]))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "Domain errors never corrupt later valid operations.", [
        create("d1", 8, 1, 1, 0, 0, 0, 131),
        create("d1", 8, 1, 1, 0, 0, 0, 132),
        "UPDATE id=missing len=9",
        "REMOVE id=missing",
        "GENERATE id=missing",
        create("bad", 3, 1, 1, 1, 1, 1, 133),
        create("d2", 9, 1, 1, 1, 0, 0, 134),
        "UPDATE id=d2 upper=0 lower=0 digits=0 symbols=0",
        "ROLLBACK steps=99",
        generate("d1"),
        "FILTER",
        "ROLLBACK steps=1",
        "FILTER id=d1",
    ]))
    return cases


def stress_scale():
    lines = []
    for index in range(40):
        rid = "p%02d" % index
        lines.append(create(rid, 8 + index % 17, 1, 1,
                            1 if index % 3 else 0,
                            1 if index % 4 == 0 else 0,
                            index % 2, 1000 + index))
    for index in range(40):
        lines.append(generate("p%02d" % index))
    for index in range(100):
        lines.append("FILTER id=p%02d" % (index % 40))
    for index in range(40):
        rid = "p%02d" % index
        lines.append(update(rid, len=8 + (index + 3) % 20,
                            digits=1, symbols=1 if index % 2 else 0))
    for index in range(40):
        lines.append(generate("p%02d" % index))
    for index in range(60):
        lines.append("RANK limit=%d" % (1 + index % 6))
    for index in range(100):
        lines.append("FILTER max_len=%d generated=%d" %
                     (8 + index % 15, index % 2))
    for index in range(40):
        lines.append("ROLLBACK steps=1")
    for index in range(40):
        lines.append("FILTER id=p%02d" % index)
    for index in range(40):
        lines.append("RANK limit=3")
    for index in range(20):
        lines.append("FILTER generated=0")
    lines.append("EXIT")
    return lines


def stress_churn():
    lines = []
    for index in range(50):
        rid = "c%02d" % index
        length = 8 + index % 11
        lines.append(create(rid, length, 1, 1, 1, 0, index % 2, 2000 + index))
        lines.append(update(rid, len=length + 2))
        lines.append(generate(rid))
        lines.append("FILTER id=" + rid)
        lines.append("REMOVE id=" + rid)
        lines.append("ROLLBACK steps=1")
        lines.append(generate(rid))
        lines.append(update(rid, len=length + 4))
        lines.append("REMOVE id=" + rid)
        lines.append("ROLLBACK steps=1")
        lines.append("FILTER id=" + rid)
    for index in range(50):
        rid = "c%02d" % (index % 50)
        if index < 20:
            lines.append(update(rid, len=10 + index % 6))
            lines.append(generate(rid))
        else:
            lines.append("RANK limit=5")
    for index in range(50):
        lines.append("FILTER generated=1")
    lines.append("EXIT")
    return lines


def write_manifest(items):
    cases = []
    for case_id, tag, description, lines in items:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        (CASES / in_name).write_text("\n".join(lines) + "\n", encoding="utf-8")
        cases.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 5000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p277_random_password_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


def main():
    items = build_static_cases() + build_edge_cases()
    items += build_control_cases() + build_error_cases()
    items.append(("19_stress_scale", "stress",
                  "Scale run with hundreds of create, generate and query steps.",
                  stress_scale()))
    items.append(("20_stress_adversarial_churn", "stress",
                  "Interleaved create/update/remove/rollback churn cycles.",
                  stress_churn()))
    write_manifest(items)
    print("generated %d cases" % len(items))


if __name__ == "__main__":
    main()
