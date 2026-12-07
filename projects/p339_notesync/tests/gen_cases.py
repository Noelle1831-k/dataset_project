"""Deterministic generator for the NoteSync+ semantic-preservation suite.

Twenty cases cover the six mandated tags.  Every input is produced from fixed
seeds so regeneration is byte-identical; the oracle outputs are recorded by
smoke_runner.py from the Python reference engine.
"""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
SEED = 2026
_register = []


def add_case(cid, tag, text, description):
    if not text.endswith("\n"):
        text += "\n"
    _register.append(
        {
            "id": cid,
            "tag": tag,
            "in_file": "cases/%s.in" % cid,
            "out_file": "cases/%s.out" % cid,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "text": text,
        }
    )


def tag_word(rng, n):
    stems = ["work", "home", "idea", "todo", "arch", "draft", "lab", "memo"]
    return "%s%d" % (stems[n % len(stems)], rng.randrange(0, 9))


def body_word(rng, n):
    return "b%sx%d" % (chr(97 + n % 26), rng.randrange(0, 99))


def build_smoke():
    add_case(
        "01_smoke_basic",
        "smoke",
        "\n".join(
            [
                "CREATE alpha Notes alphaBody work",
                "CREATE beta Ideas betaBody home",
                "EDIT alpha alphaV2",
                "TAG beta archive",
                "HIST alpha",
                "RANK * 2",
                "STATS",
                "QUIT",
            ]
        ),
        "Create two notes, edit, retag, inspect history, rank and stats.",
    )
    add_case(
        "02_smoke_workflow",
        "smoke",
        "\n".join(
            [
                "CREATE n1 Title b1 work",
                "CREATE n2 Title b2 work",
                "SYNC devA",
                "EDIT n1 b1x",
                "DEL n2",
                "SYNC devA",
                "SYNC devB",
                "UNDO",
                "STATS",
            ]
        ),
        "Sync cursors across two devices with a delete rolled back by UNDO.",
    )


def build_functional(rng):
    add_case(
        "03_func_create_edit",
        "functional",
        "\n".join(
            [
                "CREATE n1 First v1 work",
                "CREATE n1 Again v9 work",
                "EDIT n1 v2",
                "EDIT n1 v3",
                "EDIT n1 v4",
                "HIST n1",
                "EDIT ghost v2",
                "EDIT n1 v5",
                "STATS notes",
            ]
        ),
        "Repeated edits grow revisions and the version trail; duplicate rejected.",
    )
    add_case(
        "04_func_tag_del",
        "functional",
        "\n".join(
            [
                "CREATE a A bodya work",
                "CREATE b B bodyb home",
                "TAG a home",
                "TAG b home",
                "TAG a draft",
                "DEL b",
                "DEL b",
                "CREATE b B bodyb2 home",
                "RANK home 5",
                "STATS",
            ]
        ),
        "Retag, delete, delete-missing and recreate the same identifier.",
    )
    add_case(
        "05_func_sync_cursor",
        "functional",
        "\n".join(
            [
                "CREATE s1 T b1 work",
                "CREATE s2 T b2 work",
                "SYNC dev1",
                "EDIT s1 b1a",
                "SYNC dev1",
                "EDIT s2 b2a",
                "SYNC dev2",
                "TAG s1 home",
                "SYNC dev1",
                "SYNC dev2",
                "SYNC dev1",
                "STATS",
            ]
        ),
        "Independent device cursors only replay changes stamped after the cursor.",
    )
    add_case(
        "06_func_history_restore",
        "functional",
        "\n".join(
            [
                "CREATE h1 T one work",
                "EDIT h1 two",
                "EDIT h1 three",
                "RESTORE h1 1",
                "HIST h1",
                "RESTORE h1 3",
                "RESTORE h1 2",
                "HIST h1",
                "RANK * 4",
            ]
        ),
        "Restore old bodies, which are themselves appended to the version trail.",
    )
    add_case(
        "07_func_undo_chain",
        "functional",
        "\n".join(
            [
                "CREATE u1 T a work",
                "CREATE u2 T b home",
                "EDIT u1 a2",
                "TAG u2 draft",
                "DEL u1",
                "SYNC devZ",
                "UNDO",
                "UNDO",
                "UNDO",
                "UNDO",
                "UNDO",
                "STATS",
                "HIST u1",
            ]
        ),
        "A five-deep rollback walks the notebook back to its initial state.",
    )
    add_case(
        "08_func_rank_ties",
        "functional",
        "\n".join(
            [
                "CREATE bbb T xy work",
                "CREATE aaa T xy work",
                "CREATE ccc T xy work",
                "CREATE ddd LongBodyHere work",
                "EDIT bbb xy",
                "TAG aaa home",
                "RANK * 10",
                "RANK work 10",
                "RANK home 10",
                "RANK * 3",
                "RANK * 0",
            ]
        ),
        "Equal scores must break ties by ascending identifier before applying K.",
    )
    add_case(
        "09_func_stats_aggregate",
        "functional",
        "\n".join(
            [
                "CREATE s1 T b1 alpha",
                "CREATE s2 T b2 alpha",
                "CREATE s3 T b3 beta",
                "EDIT s1 b1a",
                "EDIT s2 b2a",
                "TAG s3 alpha",
                "STATS",
                "DEL s2",
                "STATS",
                "UNDO",
                "STATS",
            ]
        ),
        "Tag histogram, revision sums, lower median and synced counters.",
    )
    add_case(
        "10_func_cross_command",
        "functional",
        "\n".join(
            [
                "CREATE x1 Alpha bodyone work",
                "CREATE x2 Beta bodytwo work",
                "SYNC phone",
                "EDIT x1 bodyoneplus",
                "SYNC phone",
                "RESTORE x1 1",
                "SYNC tablet",
                "TAG x2 home",
                "RANK work 2",
                "HIST x1",
                "UNDO",
                "SYNC tablet",
                "STATS",
            ]
        ),
        "Sync, restore and undo compose without corrupting revision stamps.",
    )


def build_boundary():
    add_case(
        "11_edge_empty",
        "boundary",
        "   \n\t\n\n \t \n",
        "Whitespace-only input must produce no output and exit zero.",
    )
    add_case(
        "12_edge_thresholds",
        "boundary",
        "\n".join(
            [
                "CREATE " + "i" * 16 + " T b work",
                "CREATE " + "j" * 17 + " T b work",
                "CREATE k " + "t" * 24 + " b work",
                "CREATE k " + "t" * 25 + " b work",
                "CREATE m T " + "b" * 64 + " work",
                "CREATE m T " + "b" * 65 + " work",
                "CREATE t T b " + "g" * 16,
                "CREATE t T b " + "g" * 17,
                "CREATE z Z z work",
                "EDIT z " + "q" * 64,
                "EDIT z " + "q" * 65,
                "RANK * 1000000",
                "RANK * 1000001",
                "RANK * -1",
                "RANK * 0",
                "STATS",
            ]
        ),
        "Exact length and numeric ceilings at 16/17, 24/25, 64/65 and K bounds.",
    )
    add_case(
        "13_edge_zero_neg_extremes",
        "boundary",
        "\n".join(
            [
                "RANK * 0",
                "RANK work 0",
                "CREATE z0 T b0 work",
                "RESTORE z0 0",
                "RESTORE z0 -3",
                "RANK * 0",
                "RANK * 0001",
                "CREATE z1 T b1 work",
                "RANK * 1",
                "RANK * 999999",
                "STATS",
            ]
        ),
        "Zero K, leading zeros, version zero and signed arguments at the edges.",
    )
    add_case(
        "14_edge_single_and_ties",
        "boundary",
        "\n".join(
            [
                "CREATE only Solo body work",
                "HIST only",
                "RANK * 1",
                "RANK * 5",
                "STATS",
                "DEL only",
                "HIST only",
                "RANK * 1",
                "STATS",
                "STATS",
            ]
        ),
        "Single-note notebook, empty notebook and repeated idempotent stats.",
    )


def build_control_flow():
    add_case(
        "15_cf_early_exits",
        "control_flow",
        "\n".join(
            [
                "create lower Mixed body Tag1",
                "EDIT lower Mixed2",
                "",
                "  EDIT lower Mixed3  ",
                "SYNC d1",
                "DEL lower",
                "STATS",
                "QUIT",
                "CREATE after Quit ignored",
                "STATS",
            ]
        ),
        "Lowercase verbs, blank lines and QUIT halting the stream immediately.",
    )
    seed = "\n".join(
        ["CREATE w%d Title body%d work" % (i, i) for i in range(20)]
        + ["EDIT w%d body%dv2" % (i, i) for i in range(0, 20, 2)]
        + ["TAG w%d home" % i for i in range(0, 20, 3)]
        + ["RANK * 6", "RANK work 6", "RANK home 6", "STATS"]
    )
    add_case(
        "16_cf_loop_continue_break",
        "control_flow",
        seed,
        "Dense scans exercise wildcard filtering, continue branches and sorting.",
    )


def build_errors():
    add_case(
        "17_err_syntax_args",
        "error_handling",
        "\n".join(
            [
                "NOPE a b",
                "CREATE",
                "CREATE a b",
                "CREATE a b c",
                "CREATE a b c d e",
                "EDIT",
                "EDIT a",
                "TAG a",
                "DEL",
                "DEL a b",
                "SYNC",
                "SYNC a b",
                "RANK",
                "RANK *",
                "RANK * x",
                "RANK * 3x",
                "RANK wo#k 2",
                "RESTORE a",
                "RESTORE a x",
                "HIST",
                "STATS extra",
                "UNDO now",
                "CREATE bad!id T b work",
                "CREATE badé T b work",
                "CREATE ok T b work",
                "STATS",
            ]
        ),
        "Malformed arity, types and identifiers each yield a single ERR line.",
    )
    add_case(
        "18_err_domain_recovery",
        "error_handling",
        "\n".join(
            [
                "DEL missing",
                "EDIT missing x",
                "HIST missing",
                "RESTORE missing 1",
                "RANK * 2",
                "CREATE e1 T b one",
                "CREATE e1 T b two",
                "RESTORE e1 99",
                "TAG e1 fresh",
                "DEL e1",
                "DEL e1",
                "HIST e1",
                "UNDO",
                "UNDO",
                "STATS",
                "CREATE e2 T b two",
                "EDIT e2 b2",
                "RESTORE e2 2",
                "HIST e2",
                "STATS",
            ]
        ),
        "Domain errors (missing ids, duplicate ids, bad versions) then clean recovery.",
    )


def build_stress(rng):
    lines = []
    for i in range(200):
        lines.append(
            "CREATE n%03d Title%02d %s %s" % (i, i % 24, body_word(rng, i), tag_word(rng, i))
        )
    for i in range(0, 200, 2):
        lines.append("EDIT n%03d %s" % (i, body_word(rng, i + 7)))
    for i in range(0, 200, 5):
        lines.append("TAG n%03d %s" % (i, tag_word(rng, i + 3)))
    for i in range(12):
        lines.append("SYNC dev%d" % (i % 4))
        for j in range(6):
            idx = (i * 17 + j * 23) % 200
            if rng.randrange(0, 3) == 0:
                lines.append("EDIT n%03d %s" % (idx, body_word(rng, idx + j)))
    for i in range(30):
        lines.append("RANK * %d" % (i % 9))
    for i in range(20):
        lines.append("STATS")
    for i in range(0, 200, 10):
        lines.append("DEL n%03d" % i)
    for i in range(0, 200, 7):
        lines.append("HIST n%03d" % i)
    for i in range(15):
        lines.append("UNDO")
    for i in range(0, 200, 9):
        lines.append("RESTORE n%03d 1" % i)
    for i in range(20):
        lines.append("RANK %s 4" % tag_word(rng, i))
    lines.append("STATS")
    add_case(
        "19_stress_scale",
        "stress",
        "\n".join(lines),
        "Hundreds of interleaved mutations exercise bounded trails and undo depth.",
    )

    churn = []
    live = []
    for round_no in range(60):
        nid = "c%03d" % round_no
        churn.append("CREATE %s T%s %s %s" % (nid, round_no % 7, body_word(rng, round_no), tag_word(rng, round_no)))
        live.append(nid)
        if round_no % 3 == 0 and live:
            victim = live[rng.randrange(0, len(live))]
            churn.append("EDIT %s %s" % (victim, body_word(rng, round_no + 1)))
        if round_no % 4 == 0 and live:
            victim = live[rng.randrange(0, len(live))]
            churn.append("TAG %s %s" % (victim, tag_word(rng, round_no + 2)))
        if round_no % 5 == 0:
            churn.append("SYNC client%d" % (round_no % 3))
        if round_no % 6 == 0 and live:
            victim = live.pop(rng.randrange(0, len(live)))
            churn.append("DEL %s" % victim)
        if round_no % 7 == 0:
            churn.append("UNDO")
        if round_no % 2 == 0:
            churn.append("RANK * %d" % (round_no % 5))
        if round_no % 9 == 0:
            churn.append("STATS")
        if round_no % 11 == 0:
            churn.append("RESTORE %s 1" % ("c%03d" % round_no))
    churn.append("STATS")
    add_case(
        "20_stress_adversarial_churn",
        "stress",
        "\n".join(churn),
        "Add/edit/tag/delete/undo/rank churn with randomized victim selection.",
    )


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    rng = random.Random(SEED)
    build_smoke()
    build_functional(rng)
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress(rng)
    for case in _register:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8", newline="\n") as handle:
            handle.write(case["text"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p339_notesync",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [
            {key: case[key] for key in (
                "id", "tag", "in_file", "out_file", "expected_exit_code",
                "timeout_ms", "description")}
            for case in _register
        ],
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(_register))


if __name__ == "__main__":
    main()
