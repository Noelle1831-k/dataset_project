"""Deterministic case generator for the office document engine (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
KINDS = ["LETTER", "MEMO", "REPORT", "SLIDES"]
STYLES = ["BASIC", "PRO", "POLISHED"]
FIELDS = ["words", "tables", "images", "style"]


def create(doc_id, kind, style, words, tables, images):
    return "CREATE id=%s kind=%s style=%s words=%d tables=%d images=%d" % (
        doc_id, kind, style, words, tables, images)


def update(doc_id, field, value):
    return "UPDATE id=%s field=%s value=%s" % (doc_id, field, value)


def case_smoke_basic(_rng):
    return [
        create("brief01", "MEMO", "BASIC", 120, 0, 0),
        create("brief02", "LETTER", "PRO", 340, 1, 0),
        create("brief03", "REPORT", "POLISHED", 820, 3, 1),
        "REPORT",
        "INSPECT id=brief02",
        "EXIT",
    ]


def case_smoke_workflow(_rng):
    return [
        create("memo_a", "MEMO", "PRO", 200, 1, 0),
        create("memo_b", "MEMO", "BASIC", 60, 0, 1),
        update("memo_a", "words", 950),
        "FILTER kind=MEMO",
        "RANK k=2",
        "ROLLBACK steps=1",
        "INSPECT id=memo_a",
        "QUIT",
    ]


def case_create_update(_rng):
    return [
        create("draft_a", "LETTER", "BASIC", 0, 0, 0),
        update("draft_a", "words", 45),
        update("draft_a", "tables", 2),
        update("draft_a", "images", 3),
        update("draft_a", "style", "POLISHED"),
        create("draft_b", "SLIDES", "PRO", 120, 4, 2),
        update("draft_b", "words", 99999),
        "INSPECT id=draft_a",
        "INSPECT id=draft_b",
        "EXIT",
    ]


def case_remove_recreate(_rng):
    return [
        create("cycle_1", "MEMO", "BASIC", 10, 0, 0),
        create("cycle_2", "MEMO", "PRO", 70, 1, 1),
        "REMOVE id=cycle_1",
        "FILTER kind=MEMO",
        create("cycle_1", "REPORT", "POLISHED", 500, 2, 0),
        "INSPECT id=cycle_1",
        "REMOVE id=cycle_2",
        "REMOVE id=cycle_2",
        "REPORT",
        "EXIT",
    ]


def case_filter_matrix(_rng):
    return [
        create("f_a", "LETTER", "BASIC", 0, 0, 0),
        create("f_b", "LETTER", "PRO", 30, 0, 0),
        create("f_c", "MEMO", "POLISHED", 300, 1, 0),
        create("f_d", "REPORT", "BASIC", 301, 0, 2),
        create("f_e", "SLIDES", "PRO", 12, 0, 0),
        "FILTER kind=LETTER",
        "FILTER style=BASIC",
        "FILTER minwords=30",
        "FILTER kind=LETTER minwords=30",
        "FILTER kind=MEMO style=POLISHED minwords=299",
        "FILTER kind=SLIDES minwords=13",
        "FILTER minwords=0",
        "EXIT",
    ]


def case_rank_tiebreak(_rng):
    lines = [
        create("r_alpha", "MEMO", "BASIC", 100, 0, 0),
        create("r_beta", "MEMO", "BASIC", 100, 0, 0),
        create("r_gamma", "MEMO", "PRO", 100, 0, 0),
        create("r_delta", "LETTER", "BASIC", 0, 1, 1),
        create("r_epsilon", "SLIDES", "POLISHED", 10, 0, 0),
        "RANK k=5",
        "RANK k=3",
        "RANK",
        "RANK k=1",
        "EXIT",
    ]
    return lines


def case_rollback_chain(_rng):
    return [
        create("rb_one", "LETTER", "BASIC", 10, 0, 0),
        update("rb_one", "words", 20),
        update("rb_one", "words", 30),
        "CREATE id=rb_two kind=MEMO style=PRO words=40 tables=1 images=0",
        "REMOVE id=rb_one",
        "ROLLBACK steps=1",
        "ROLLBACK steps=2",
        "INSPECT id=rb_one",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=1",
        "EXIT",
    ]


def case_report_stats(_rng):
    return [
        create("s1", "MEMO", "BASIC", 0, 0, 0),
        create("s2", "MEMO", "BASIC", 10, 0, 0),
        create("s3", "MEMO", "BASIC", 40, 0, 0),
        create("s4", "MEMO", "BASIC", 900, 0, 0),
        "REPORT",
        update("s4", "words", 0),
        "REPORT",
        "REMOVE id=s1",
        "REPORT",
        "REMOVE id=s2",
        "REMOVE id=s3",
        "REMOVE id=s4",
        "REPORT",
        "EXIT",
    ]


def case_inspect_audit(_rng):
    return [
        create("audit_x", "REPORT", "PRO", 400, 2, 1),
        update("audit_x", "tables", 5),
        update("audit_x", "style", "POLISHED"),
        "INSPECT id=audit_x",
        "CREATE id=audit_y kind=SLIDES style=BASIC words=7 tables=0 images=0",
        "ROLLBACK steps=2",
        "INSPECT id=audit_x",
        "INSPECT id=audit_y",
        "EXIT",
    ]


def case_style_policy(_rng):
    return [
        create("p_basic", "LETTER", "BASIC", 500, 3, 2),
        "INSPECT id=p_basic",
        update("p_basic", "style", "PRO"),
        update("p_basic", "style", "POLISHED"),
        update("p_basic", "style", "TITLED"),
        update("p_basic", "words", 100001),
        update("p_basic", "tables", 1001),
        create("p_pro", "SLIDES", "PRO", 0, 0, 0),
        create("p_pol", "SLIDES", "POLISHED", 0, 0, 0),
        "RANK k=2",
        "EXIT",
    ]


def case_cross_state(_rng):
    return [
        create("cs_1", "LETTER", "PRO", 250, 1, 0),
        create("cs_2", "MEMO", "BASIC", 80, 0, 1),
        update("cs_1", "images", 4),
        "RANK k=4",
        "FILTER style=PRO",
        "REMOVE id=cs_2",
        "FILTER minwords=80",
        "ROLLBACK steps=2",
        "FILTER kind=MEMO",
        "REPORT",
        "ROLLBACK steps=1",
        "RANK k=2",
        "EXIT",
    ]


def case_empty(_rng):
    return [
        "FILTER",
        "RANK",
        "REPORT",
        "INSPECT id=ghost",
        "REMOVE id=ghost",
        "ROLLBACK steps=1",
        "",
        "FILTER kind=MEMO",
        "RANK k=7",
        "EXIT",
    ]


def case_thresholds(_rng):
    return [
        create("t_a", "MEMO", "BASIC", 0, 0, 0),
        create("t_b", "MEMO", "BASIC", 1, 0, 0),
        create("t_c", "MEMO", "BASIC", 666, 0, 0),
        create("t_d", "MEMO", "BASIC", 667, 0, 0),
        create("t_e", "MEMO", "PRO", 1000, 1, 0),
        create("t_f", "REPORT", "POLISHED", 0, 10, 0),
        "FILTER minwords=667",
        "FILTER minwords=666",
        "FILTER minwords=1",
        "FILTER minwords=0",
        "RANK k=6",
        "EXIT",
    ]


def case_zero_neg_extremes(_rng):
    return [
        create("z_zero", "LETTER", "BASIC", 0, 0, 0),
        create("z_max", "REPORT", "POLISHED", 100000, 1000, 1000),
        "INSPECT id=z_max",
        update("z_zero", "words", 100000),
        update("z_zero", "words", 1000000),
        update("z_zero", "words", -1),
        update("z_zero", "tables", 1000),
        update("z_zero", "images", 999),
        "REPORT",
        "RANK k=2",
        "EXIT",
    ]


def case_single_and_ties(_rng):
    return [
        create("only_one", "SLIDES", "POLISHED", 25, 0, 0),
        "REPORT",
        "RANK k=1",
        "FILTER style=POLISHED",
        "ROLLBACK steps=1",
        "REPORT",
        "ROLLBACK steps=1",
        create("tie_a", "MEMO", "BASIC", 60, 0, 0),
        create("tie_b", "MEMO", "BASIC", 60, 0, 0),
        create("tie_c", "MEMO", "BASIC", 60, 0, 0),
        "RANK k=3",
        "FILTER kind=MEMO minwords=60",
        "EXIT",
    ]


def case_bounds(_rng):
    return [
        create("b_ok", "LETTER", "BASIC", 100, 3, 4),
        update("b_ok", "words", 0),
        update("b_ok", "words", 100000),
        update("b_ok", "tables", 0),
        update("b_ok", "tables", 1000),
        update("b_ok", "images", 1000),
        create("b_bad1", "MEMO", "BASIC", 100001, 0, 0),
        create("b_bad2", "MANUAL", "BASIC", 5, 0, 0),
        create("b_bad3", "MEMO", "MODERN", 5, 0, 0),
        "INSPECT id=b_ok",
        "EXIT",
    ]


def case_early_exits(_rng):
    return [
        create("e_first", "LETTER", "PRO", 90, 0, 1),
        "EXIT",
        create("e_second", "MEMO", "BASIC", 5, 0, 0),
        "REPORT",
        "",
        "   ",
        "EXIT",
    ]


def case_loop_continue_break(_rng):
    return [
        create("l_odd", "MEMO", "BASIC", 30, 0, 0),
        create("l_even", "MEMO", "PRO", 31, 0, 0),
        create("l_skip", "REPORT", "POLISHED", 0, 0, 0),
        "FILTER kind=MEMO minwords=31",
        "FILTER kind=MEMO minwords=30",
        "UPDATE id=l_skip field=style value=BASIC",
        "FILTER style=POLISHED",
        "QUIT",
        "REPORT",
    ]


def case_err_syntax(_rng):
    return [
        "CREATE",
        "CREATE id=bad1 kind=MEMO words=5",
        "CREATE id=bad1 kind=MEMO style=PRO words=five tables=0 images=0",
        "CREATE id=bad1 kind=MEMO style=PRO words=5 tables=0 images=0 extra=1",
        "CREATE id=bad1 kind=MEMO style=PRO words=5 tables=-1 images=0",
        "UPDATE id=bad1",
        "UPDATE id=bad1 field=size value=3",
        "FILTER minwords=abc",
        "FILTER minwords=-2",
        "RANK k=0",
        "RANK k=101",
        "ROLLBACK steps=0",
        "INSPECT",
        "NOPE",
        "CREATE id=good1 kind=MEMO style=BASIC words=5 tables=0 images=0",
        "REPORT",
        "EXIT",
    ]


def case_err_domain(_rng):
    return [
        create("err_seed", "LETTER", "BASIC", 10, 0, 0),
        "UPDATE id=err_missing field=words value=8",
        "REMOVE id=err_seed",
        "REMOVE id=err_seed",
        create("err_seed", "REPORT", "PRO", 600, 3, 1),
        "ROLLBACK steps=1",
        "INSPECT id=err_seed",
        create("err_seed", "REPORT", "PRO", 600, 3, 1),
        "ROLLBACK steps=3",
        "FILTER kind=LETTER",
        "REPORT",
        "EXIT",
    ]


def field_value(rng, field):
    """Pick a legal value for the chosen update field."""
    if field == "style":
        return rng.choice(STYLES)
    if field == "words":
        return rng.randrange(0, 4000)
    return rng.randrange(0, 30)


def stress_scale(rng):
    lines = []
    ids = []
    for i in range(420):
        doc_id = "s%04d" % i
        kind = rng.choice(KINDS)
        style = rng.choice(STYLES)
        lines.append(create(doc_id, kind, style, rng.randrange(0, 3001),
                            rng.randrange(0, 7), rng.randrange(0, 7)))
        ids.append(doc_id)
        if i % 5 == 4:
            target = ids[rng.randrange(len(ids))]
            field = rng.choice(FIELDS)
            value = field_value(rng, field)
            lines.append(update(target, field, value))
        if i % 15 == 14:
            lines.append("FILTER minwords=%d" % rng.randrange(0, 1800))
        if i % 30 == 29:
            lines.append("RANK k=%d" % rng.randrange(1, 20))
        if i % 60 == 59:
            lines.append("REPORT")
    for i in range(0, 420, 9):
        lines.append("REMOVE id=s%04d" % i)
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    lines = []
    live = []
    for round_no in range(150):
        doc_id = "c%03d" % round_no
        lines.append(create(doc_id, rng.choice(KINDS), rng.choice(STYLES),
                            rng.randrange(0, 5000), rng.randrange(0, 9),
                            rng.randrange(0, 9)))
        live.append(doc_id)
        if live:
            target = live[rng.randrange(len(live))]
            field = rng.choice(FIELDS)
            value = field_value(rng, field)
            lines.append(update(target, field, value))
        if round_no % 4 == 3 and len(live) > 3:
            victim = live.pop(rng.randrange(len(live)))
            lines.append("REMOVE id=%s" % victim)
        if round_no % 5 == 4:
            lines.append("ROLLBACK steps=%d" % rng.randrange(1, 4))
        if round_no % 6 == 5:
            lines.append("FILTER kind=%s minwords=%d" % (rng.choice(KINDS),
                                                         rng.randrange(0, 900)))
        if round_no % 10 == 9:
            lines.append("RANK k=%d" % rng.randrange(1, 12))
        if round_no % 15 == 14:
            lines.append("REPORT")
        if round_no % 25 == 24:
            lines.append("INSPECT id=%s" % live[rng.randrange(len(live))])
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


CASE_TABLE = [
    ("01_smoke_basic", "smoke", "Create a small document set and report aggregate state.", case_smoke_basic),
    ("02_smoke_workflow", "smoke", "Create, edit, filter, rank and undo one step.", case_smoke_workflow),
    ("03_func_create_update", "functional", "Exercise every CREATE field and single-field UPDATE.", case_create_update),
    ("04_func_remove_recreate", "functional", "Removal, missing-id removal and id reuse.", case_remove_recreate),
    ("05_func_filter_matrix", "functional", "Single, combined and unsatisfiable filter predicates.", case_filter_matrix),
    ("06_func_rank_tiebreak", "functional", "Score ties resolved by id and truncated top-K.", case_rank_tiebreak),
    ("07_func_rollback_chain", "functional", "Chained rollbacks across create, update and remove.", case_rollback_chain),
    ("08_func_report_stats", "functional", "Mean, median, p90 and outlier rollups.", case_report_stats),
    ("09_func_inspect_audit", "functional", "Audit versions after edits and partial rollback.", case_inspect_audit),
    ("10_func_style_policy", "functional", "Style upgrades, invalid values and alert thresholds.", case_style_policy),
    ("11_func_cross_state", "functional", "State shared across rank, filter, remove and rollback.", case_cross_state),
    ("12_edge_empty", "boundary", "Queries against an empty registry with blank lines.", case_empty),
    ("13_edge_thresholds", "boundary", "Exact minwords and score boundary sweeps.", case_thresholds),
    ("14_edge_zero_neg_extremes", "boundary", "Zero, maximum and rejected negative magnitudes.", case_zero_neg_extremes),
    ("15_edge_single_and_ties", "boundary", "One-document state plus equal-score ties.", case_single_and_ties),
    ("16_edge_bounds", "boundary", "Numeric and enumeration bound acceptance/rejection.", case_bounds),
    ("17_cf_early_exits", "control_flow", "EXIT before later commands and blank-line skipping.", case_early_exits),
    ("18_cf_loop_continue_break", "control_flow", "Empty-filter short-circuits and QUIT mid-stream.", case_loop_continue_break),
    ("19_err_syntax", "error_handling", "Malformed tokens, missing args and bad ranges then recovery.", case_err_syntax),
    ("20_err_domain", "error_handling", "Domain errors (missing id, rollback depth) then recovery.", case_err_domain),
    ("21_stress_scale", "stress", "420 creates with interleaved edits, filters and rankings.", stress_scale),
    ("22_stress_adversarial_churn", "stress", "150 cyclic create/edit/remove/rollback/query rounds.", stress_churn),
]


def main():
    rng = random.Random(7777)
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p207_office_document_generator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, builder in CASE_TABLE:
        lines = builder(rng)
        in_name = "cases/%s.in" % case_id
        path = os.path.join(HERE, in_name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": in_name,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
