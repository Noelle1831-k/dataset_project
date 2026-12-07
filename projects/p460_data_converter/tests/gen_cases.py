"""Deterministic semantic-preservation corpus for p460_data_converter."""
import json
import os
import random

ROOT_DIR = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT_DIR, "cases")
RNG = random.Random(2026)

MANIFEST = {
    "schema_version": "2.0",
    "task_id": "p460_data_converter",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": [],
}


def emit(case_id, tag, lines, description):
    path = os.path.join(CASES_DIR, case_id + ".in")
    text = "" if not lines else "\n".join(lines) + "\n"
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    MANIFEST["cases"].append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def column_lines(ds, cols):
    return ["COL {} {} {}".format(ds, name, ctype) for name, ctype in cols]


def smoke_cases():
    emit(
        "01_smoke_basic",
        "smoke",
        [
            "DS main csv",
            "COL main id int",
            "COL main label str",
            "COL main flag bool",
            "ROW main 7 alpha true",
            "ROW main 8 beta NULL",
            "STAT main",
            "CONV main json *",
            "QUIT",
        ],
        "Create a three-column dataset, insert rows and report one conversion.",
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        [
            "DS left tsv",
            "COL left key int",
            "COL left memo str",
            "ROW left 1 one",
            "ROW left 2 two",
            "ROW left 3 three",
            "DS right xml",
            "COL right key int",
            "COL right score int",
            "ROW right 1 40",
            "ROW right 2 90",
            "CONV left csv key,memo",
            "SORT right score desc",
            "TOP left key 2 desc",
            "UNDO 1",
            "STAT right",
        ],
        "Two datasets, conversion and ordering, then a rollback.",
    )


def functional_cases():
    emit(
        "03_func_dataset_lifecycle",
        "functional",
        [
            "DS core json",
            "DS core csv",
            "DS Core csv",
            "DS core yaml",
            "DS core json",
            "COL core a int",
            "COL core a str",
            "COL core A int",
            "COL core b str",
            "COL core c bool",
            "CONV core json *",
            "STAT core",
        ],
        "Dataset creation guards, duplicate dataset and duplicate column errors.",
    )
    emit(
        "04_func_row_coercion",
        "functional",
        [
            "DS coerce csv",
            "COL coerce n int",
            "COL coerce s str",
            "COL coerce f bool",
            "ROW coerce 0007 ab_12 TRUE",
            "ROW coerce -0 x.y:z False",
            "ROW coerce -42 NULL 1",
            "ROW coerce 12 ok yes",
            "ROW coerce 3 only",
            "ROW coerce 4 too_long_token_here 0",
            "ROW coerce +5 plus 1",
            "ROW coerce 6 dash - 1",
            "CONV coerce csv *",
            "STAT coerce",
        ],
        "Numeric, string and boolean canonicalisation including rejected tokens.",
    )
    emit(
        "05_func_convert_formats",
        "functional",
        [
            "DS payload csv",
            "COL payload id int",
            "COL payload name str",
            "COL payload live bool",
            "COL payload note str",
            "ROW payload 1 neo true NULL",
            "ROW payload 2 trinity false x",
            "ROW payload 3 NULL 1 NULL",
            "CONV payload csv *",
            "CONV payload tsv *",
            "CONV payload json *",
            "CONV payload xml *",
            "CONV payload json id,name",
            "CONV payload xml note",
            "CONV payload tsv name,id",
            "DS blank csv",
            "COL blank k int",
            "CONV blank json *",
            "CONV blank xml *",
            "CONV blank tsv *",
            "CONV blank csv *",
        ],
        "Every renderer over full and projected column sets plus a header-only frame.",
    )
    emit(
        "06_func_sort_tiebreak",
        "functional",
        [
            "DS queue tsv",
            "COL queue rank int",
            "COL queue tag str",
            "COL queue live bool",
            "ROW queue 5 beta 1",
            "ROW queue 5 alpha 0",
            "ROW queue 2 zeta 1",
            "ROW queue NULL eta 0",
            "ROW queue 5 alpha 1",
            "ROW queue 9 alpha 1",
            "ROW queue 5 NULL 0",
            "SORT queue rank asc",
            "SORT queue tag desc",
            "SORT queue live asc",
            "SORT queue rank desc",
        ],
        "Duplicate rank values expose stable index tie-breaks in both directions.",
    )
    emit(
        "07_func_top_ranking",
        "functional",
        [
            "DS board csv",
            "COL board player str",
            "COL board points int",
            "COL board bonus int",
            "ROW board ivy 30 1",
            "ROW board jack 12 4",
            "ROW board kim 30 3",
            "ROW board lee NULL 2",
            "ROW board max 18 0",
            "TOP board points 3 desc",
            "TOP board points 3 asc",
            "TOP board bonus 9 desc",
            "TOP board player 4 asc",
            "TOP board points 0 desc",
            "TOP board points 1 desc",
        ],
        "Top-K selection with ties, nulls, k larger than the frame and k equal to zero.",
    )
    emit(
        "08_func_stats_integers",
        "functional",
        [
            "DS audit csv",
            "COL audit qty int",
            "COL audit label str",
            "COL audit ok bool",
            "ROW audit -7 a 0",
            "ROW audit -4 b NULL",
            "ROW audit 5 c 1",
            "ROW audit NULL d 1",
            "ROW audit 0 e 0",
            "STAT audit",
            "SORT audit qty asc",
            "STAT audit",
            "DELROW audit 2",
            "STAT audit",
        ],
        "Integer sum, truncated mean and median across negative values and nulls.",
    )
    emit(
        "09_func_undo_replay",
        "functional",
        [
            "DS log json",
            "COL log seq int",
            "COL log msg str",
            "ROW log 1 first",
            "ROW log 2 second",
            "ROW log 3 third",
            "SORT log seq desc",
            "UNDO 1",
            "UNDO 1",
            "UNDO 0",
            "STAT log",
            "UNDO 5",
            "CONV log csv *",
            "UNDO 1",
            "UNDO 1000000",
        ],
        "Repeated rollbacks, a zero step and clamping to the recorded depth.",
    )
    emit(
        "10_func_cross_state",
        "functional",
        [
            "DS work csv",
            "COL work id int",
            "COL work city str",
            "COL work cost int",
            "ROW work 1 oslo 10",
            "ROW work 2 lisbon 30",
            "ROW work 3 oslo 20",
            "SET work 1 city oslo",
            "SET work 1 cost 55",
            "DELROW work 0",
            "CONV work json *",
            "TOP work cost 2 desc",
            "STAT work",
            "UNDO 2",
            "CONV work csv *",
            "SORT work city asc",
            "STAT work",
        ],
        "Updates and deletion feed later conversion, ranking and statistics.",
    )


def boundary_cases():
    emit("11_edge_empty", "boundary", [], "Empty stdin: the engine must exit 0 silently.")
    emit(
        "12_edge_thresholds",
        "boundary",
        [
            "DS bounds csv",
            "COL bounds max int",
            "COL bounds min int",
            "COL bounds k_str str",
            "ROW bounds 1000000000 -1000000000 " + "n" * 16,
            "ROW bounds 1000000001 -1000000000 x",
            "ROW bounds 1000000000 -1000000001 x",
            "COL bounds x" + "y" * 16 + " int",
            "ROW bounds -0 0 " + "q" * 16,
            "TOP bounds max 1000000 desc",
            "TOP bounds max 1000001 desc",
            "SET bounds 9999999999999 max 1",
            "CONV bounds csv *",
            "STAT bounds",
        ],
        "Signed integer and identifier magnitude boundaries exactly at the limit.",
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            "DS neg csv",
            "COL neg v int",
            "COL neg s str",
            "ROW neg -0 a",
            "ROW neg 0 b",
            "ROW neg -1000000000 NULL",
            "CONV neg json *",
            "STAT neg",
            "SORT neg v asc",
            "SORT neg v desc",
            "DS hollow csv",
            "CONV hollow csv *",
            "CONV hollow json *",
            "STAT hollow",
            "ROW hollow 1",
            "STAT neg",
            "UNDO 3",
            "STAT neg",
        ],
        "Zeros, negative zero and the lowest allowed integer, plus a column-less frame.",
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        [
            "DS solo json",
            "COL solo only int",
            "ROW solo 4",
            "SORT solo only asc",
            "SORT solo only desc",
            "TOP solo only 1 asc",
            "STAT solo",
            "DS ties csv",
            "COL ties mark int",
            "COL ties pad str",
            "ROW ties 2 aa",
            "ROW ties 2 aa",
            "ROW ties 2 aa",
            "ROW ties NULL NULL",
            "TOP ties mark 4 asc",
            "SORT ties mark desc",
            "SORT ties pad asc",
            "CONV ties tsv *",
        ],
        "Single-row frames and fully tied columns, including an all-null column.",
    )


def control_flow_cases():
    emit(
        "15_cf_early_exits",
        "control_flow",
        [
            "",
            "   ",
            "DS flow xml",
            "COL flow n int",
            "COL flow s str",
            "ROW flow 3 gamma",
            "ROW flow 1 alpha",
            "\t",
            "SORT flow n asc",
            "QUIT",
            "ROW flow 9 ignored",
            "STAT flow",
        ],
        "Blank lines, indentation and a QUIT that must suppress all later commands.",
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        [
            "DS loop csv",
            "COL loop v int",
            "COL loop s str",
        ]
        + ["ROW loop {} s{}".format(n, n % 4) for n in [4, -3, 0, 8, -3, 2, 8, 0, -9, 2]]
        + [
            "SORT loop v asc",
            "TOP loop v 10 desc",
            "TOP loop s 3 asc",
            "SORT loop s desc",
            "SORT loop v desc",
            "TOP loop v 0 asc",
            "CONV loop json s,v",
            "STAT loop",
            "DELROW loop 3",
            "TOP loop v 2 desc",
            "UNDO",
            "TOP loop v 2 desc",
        ],
        "Repeated order flips over duplicated keys exercise scan and selection loops.",
    )


def error_cases():
    emit(
        "17_err_syntax_args",
        "error_handling",
        [
            "BOGUS",
            "DS",
            "DS onlyname",
            "DS bad name csv",
            "DS ok yaml",
            "DS ok_csv csv extra",
            "COL ok_csv a",
            "COL ok_csv a int extra",
            "COL ok_csv b money",
            "ROW ok_csv",
            "SET ok_csv 0 a",
            "DELROW ok_csv",
            "TOP ok_csv a x asc",
            "SORT ok_csv a upward",
            "UNDO many",
            "CONV ok_csv csv a b",
            "CONV ok_csv csv missing",
            "DS ok_csv csv",
            "COL ok_csv a int",
            "ROW ok_csv 5",
            "STAT ok_csv",
        ],
        "Arity, keyword and token errors each followed by a valid recovery command.",
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        [
            "STAT ghost",
            "COL ghost a int",
            "CONV ghost csv *",
            "DS live csv",
            "COL live p int",
            "ROW live 4",
            "SET live 3 p 1",
            "SET live 0 q 1",
            "SET live 0 p nope",
            "DELROW live 2",
            "TOP live p 2 desc",
            "CONV live xml *",
            "SORT live p asc",
            "UNDO 1",
            "CONV live csv *",
            "STAT live",
        ],
        "Missing dataset, column, row and value failures with successful recovery.",
    )


def stress_cases():
    emit("19_stress_scale", "stress", stress_scale(), "Hundreds of mixed commands across three datasets.")
    emit("20_stress_adversarial_churn", "stress", stress_churn(), "Interleaved inserts, updates, deletes, undos and queries.")


def stress_scale():
    lines = []
    datasets = ["alpha", "beta", "gamma"]
    formats = ["csv", "tsv", "json", "xml"]
    cols = [("id", "int"), ("tag", "str"), ("act", "bool"), ("qty", "int")]
    names = ["id", "tag", "act", "qty"]
    for pos, ds in enumerate(datasets):
        lines.append("DS {} {}".format(ds, formats[pos]))
        lines.extend(column_lines(ds, cols))
    rows = 0
    for warm in range(20):
        lines.append(
            "ROW {} {} tag{} {} {}".format(
                datasets[warm % 3], warm - 10, warm % 5, warm % 2, warm * 3
            )
        )
        rows += 1
    while len(lines) < 560:
        ds = RNG.choice(datasets)
        roll = RNG.random()
        if roll < 0.42 and rows < 80:
            lines.append(
                "ROW {} {} tag{} {} {}".format(
                    ds, RNG.randint(-500, 500), RNG.randint(0, 9),
                    RNG.choice(["true", "false", "0", "1", "NULL"]),
                    RNG.randint(-900, 900),
                )
            )
            rows += 1
        elif roll < 0.60:
            spec = RNG.choice(["*", "id,tag", "qty,id", "act", "tag,qty"])
            lines.append("CONV {} {} {}".format(ds, RNG.choice(formats), spec))
        elif roll < 0.72:
            lines.append("STAT {}".format(ds))
        elif roll < 0.82:
            lines.append("SORT {} {} {}".format(ds, RNG.choice(names), RNG.choice(["asc", "desc"])))
        elif roll < 0.91:
            lines.append("TOP {} {} {} {}".format(ds, RNG.choice(names), RNG.randint(0, 6), RNG.choice(["asc", "desc"])))
        elif roll < 0.96:
            lines.append(
                "SET {} {} {} {}".format(
                    ds, RNG.randint(0, 90), RNG.choice(names),
                    RNG.choice(["7", "-7", "NULL", "tag7", "true", "bad token"]),
                )
            )
        else:
            lines.append("UNDO {}".format(RNG.choice(["", "0", "1", "2"])))
    lines.append("STAT alpha")
    lines.append("CONV gamma json id,tag,act")
    return lines


def stress_churn():
    lines = []
    for ds in ["churn", "mix"]:
        lines.append("DS {} csv".format(ds))
        lines.extend(column_lines(ds, [("k", "int"), ("v", "int"), ("s", "str")]))
    for warm in range(20):
        target = "churn" if warm % 2 == 0 else "mix"
        lines.append("ROW {} {} {} s{}".format(target, warm - 8, warm % 5, warm % 3))
    ops = 0
    while ops < 540:
        ds = RNG.choice(["churn", "mix"])
        roll = RNG.random()
        if roll < 0.30:
            lines.append("ROW {} {} {} s{}".format(ds, RNG.randint(0, 40), RNG.randint(-5, 5), RNG.randint(0, 3)))
        elif roll < 0.52:
            col = RNG.choice(["k", "v", "s"])
            value = RNG.choice(["3", "-3", "NULL", "sx"]) if col == "s" else RNG.choice(["3", "-3", "NULL", "7"])
            lines.append("SET {} {} {} {}".format(ds, RNG.randint(0, 40), col, value))
        elif roll < 0.68:
            lines.append("DELROW {} {}".format(ds, RNG.randint(0, 40)))
        elif roll < 0.80:
            lines.append("UNDO {}".format(RNG.choice(["", "1", "2", "3"])))
        elif roll < 0.90:
            lines.append("CONV {} {} *".format(ds, RNG.choice(["csv", "json", "xml"])))
        elif roll < 0.96:
            lines.append("SORT {} {} {}".format(ds, RNG.choice(["k", "v", "s"]), RNG.choice(["asc", "desc"])))
        else:
            lines.append("STAT {}".format(ds))
        ops += 1
    lines.append("TOP churn v 4 desc")
    lines.append("STAT mix")
    return lines


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    manifest_path = os.path.join(ROOT_DIR, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(MANIFEST, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated {} cases".format(len(MANIFEST["cases"])))


if __name__ == "__main__":
    main()
