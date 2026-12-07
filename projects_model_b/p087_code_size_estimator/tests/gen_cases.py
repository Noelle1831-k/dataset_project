"""Generate the deterministic 20-case protocol suite and manifest."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
MANIFEST = []

LANGS = ["C", "CPP", "PY", "JS", "GO", "RS", "JAVA", "TS", "OTHER"]


def emit(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines).rstrip() + "\n"
    (CASES / f"{case_id}.in").write_text(text, encoding="utf-8")
    MANIFEST.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": f"cases/{case_id}.in",
            "out_file": f"cases/{case_id}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        }
    )


def registration(module_id, lang, loc, comments=0, blanks=0, deps=0):
    return (
        f"REGISTER id={module_id} lang={lang} loc={loc} comments={comments} "
        f"blanks={blanks} deps={deps}"
    )


def build_static_cases():
    emit(
        "01_smoke_basic",
        "smoke",
        [
            "",
            registration("alpha", "C", 120, 30, 10, 2),
            "   ",
            registration("beta", "JS", 800, 100, 50, 5),
            "FILTER lang=ANY sort=loc order=desc limit=2",
            "REPORT",
            "EXIT",
        ],
        "Two registrations followed by a ranked filter and report.",
    )
    emit(
        "02_smoke_workflow",
        "smoke",
        [
            registration("core", "C", 900, 80, 20, 4),
            registration("ui", "JS", 350, 45, 15, 1),
            registration("docs", "PY", 120, 10, 6, 0),
            "UPDATE id=core field=loc value=2500",
            "REMOVE id=ui",
            "FILTER lang=ANY sort=loc order=desc limit=3",
            "ROLLBACK steps=1",
            "REPORT",
            "QUIT",
        ],
        "Create, update, remove, query, compensate one mutation, and report.",
    )
    emit(
        "03_func_register_update",
        "functional",
        [
            registration("parser", "PY", 400, 60, 20, 3),
            registration("engine", "CPP", 1500, 220, 80, 7),
            registration("empty", "GO", 0, 0, 0, 0),
            "UPDATE id=parser field=comments value=91",
            "UPDATE id=parser field=blanks value=7",
            "UPDATE id=parser field=deps value=9",
            "UPDATE id=empty field=loc value=1",
            "UPDATE id=engine field=loc value=5000",
            "FILTER sort=total order=desc limit=4",
            "REPORT",
            "EXIT",
        ],
        "Every update field, status changes, totals, and aggregate follow-up.",
    )
    emit(
        "04_func_remove",
        "functional",
        [
            registration("keep", "RS", 640, 100, 20, 2),
            registration("drop", "TS", 1200, 300, 100, 6),
            registration("tiny", "C", 12, 4, 2, 1),
            "REMOVE id=drop",
            "FILTER lang=ANY sort=id order=asc limit=10",
            "REPORT",
            "REMOVE id=tiny",
            "FILTER lang=C min_loc=0 max_loc=1000000 sort=loc order=asc limit=2",
            "EXIT",
        ],
        "Removal changes counts and filters without disturbing survivors.",
    )
    emit(
        "05_func_rollback_chain",
        "functional",
        [
            registration("a", "C", 100, 10, 5, 1),
            registration("b", "PY", 20, 2, 1, 0),
            "UPDATE id=a field=loc value=600",
            "REMOVE id=b",
            "FILTER sort=loc order=desc limit=4",
            "ROLLBACK steps=2",
            "FILTER sort=loc order=desc limit=4",
            "ROLLBACK steps=2",
            "REPORT",
            "EXIT",
        ],
        "Nested compensating replay restores an update and a removal.",
    )
    emit(
        "06_func_filter_ranges",
        "functional",
        [
            registration("f1", "JAVA", 10, 2, 1, 0),
            registration("f2", "JAVA", 500, 50, 25, 2),
            registration("f3", "JAVA", 501, 60, 30, 3),
            registration("f4", "JAVA", 2000, 200, 100, 4),
            registration("f5", "C", 2001, 210, 110, 5),
            "FILTER lang=JAVA min_loc=10 max_loc=500 sort=density order=desc limit=5",
            "FILTER lang=JAVA min_loc=501 max_loc=2000 sort=total order=asc limit=3",
            "FILTER lang=C min_loc=2001 max_loc=2001 sort=loc order=desc limit=1",
            "FILTER lang=GO limit=0",
            "EXIT",
        ],
        "Inclusive location bounds, language predicates, and empty limit.",
    )
    emit(
        "07_func_sort_ties",
        "functional",
        [
            registration("zeta", "C", 400, 40, 20, 1),
            registration("alpha", "C", 400, 40, 20, 1),
            registration("mid", "C", 400, 80, 40, 1),
            registration("base", "C", 100, 10, 5, 1),
            "FILTER lang=C sort=loc order=desc limit=4",
            "FILTER lang=C sort=loc order=asc limit=4",
            "FILTER lang=C sort=deps order=desc limit=4",
            "FILTER lang=C sort=id order=desc limit=3",
            "EXIT",
        ],
        "Equal primary values always fall back to ascending module id.",
    )
    emit(
        "08_func_report_metrics",
        "functional",
        [
            registration("r1", "C", 0, 0, 0, 0),
            registration("r2", "C", 100, 10, 5, 2),
            registration("r3", "PY", 500, 40, 10, 4),
            registration("r4", "PY", 501, 60, 20, 6),
            registration("r5", "JS", 2000, 150, 50, 8),
            registration("r6", "JS", 2001, 200, 100, 10),
            "REPORT",
            "EXIT",
        ],
        "Even-count median, p90, density, status buckets, and top selection.",
    )
    emit(
        "09_func_status_boundaries",
        "functional",
        [
            registration("z0", "C", 0, 1, 1, 0),
            registration("z1", "C", 1, 1, 1, 1),
            registration("z500", "C", 500, 10, 10, 2),
            registration("z501", "C", 501, 10, 10, 2),
            registration("z2000", "C", 2000, 20, 20, 3),
            registration("z2001", "C", 2001, 20, 20, 3),
            "FILTER sort=id order=asc limit=10",
            "FILTER min_loc=500 max_loc=501 sort=loc order=asc limit=10",
            "REPORT",
            "EXIT",
        ],
        "Exact EMPTY, SMALL, MEDIUM, and LARGE transition points.",
    )
    emit(
        "10_func_cross_command",
        "functional",
        [
            registration("scan", "OTHER", 700, 70, 30, 3),
            registration("emit", "OTHER", 300, 20, 10, 1),
            "FILTER lang=OTHER sort=density order=desc limit=2",
            "UPDATE id=scan field=comments value=200",
            "FILTER lang=OTHER sort=density order=asc limit=2",
            "REMOVE id=emit",
            "ROLLBACK steps=2",
            "UPDATE id=emit field=deps value=5",
            "FILTER sort=total order=desc limit=2",
            "REPORT",
            "EXIT",
        ],
        "Query, update, remove, rollback, and query again across commands.",
    )

    emit(
        "11_edge_empty",
        "boundary",
        [
            "",
            "REPORT",
            "FILTER",
            "ROLLBACK steps=1",
            "FILTER lang=ANY min_loc=0 max_loc=0 sort=id order=asc limit=0",
            "EXIT",
        ],
        "Empty registry report and filter plus empty-journal rollback.",
    )
    emit(
        "12_edge_thresholds",
        "boundary",
        [
            registration("t0", "C", 0, 0, 0, 0),
            registration("t1", "C", 1, 0, 0, 0),
            registration("t500", "C", 500, 0, 0, 0),
            registration("t501", "C", 501, 0, 0, 0),
            registration("t2000", "C", 2000, 0, 0, 0),
            registration("t2001", "C", 2001, 0, 0, 0),
            "FILTER min_loc=500 max_loc=500 sort=loc order=asc limit=9",
            "FILTER min_loc=501 max_loc=501 sort=loc order=asc limit=9",
            "FILTER min_loc=2000 max_loc=2001 sort=loc order=asc limit=9",
            "REPORT",
            "EXIT",
        ],
        "Inclusive comparisons sweep the exact status and filter thresholds.",
    )
    emit(
        "13_edge_zero_neg_extremes",
        "boundary",
        [
            "REGISTER id=zero lang=C loc=0 comments=0 blanks=0 deps=0",
            "REGISTER id=huge lang=OTHER loc=1000000 comments=1000000 blanks=1000000 deps=1000000",
            "UPDATE id=huge field=deps value=0",
            "UPDATE id=huge field=comments value=0",
            "FILTER sort=total order=desc limit=5",
            "REPORT",
            "UPDATE id=zero field=loc value=-1",
            "UPDATE id=zero field=loc value=1000001",
            "ROLLBACK steps=0",
            "EXIT",
        ],
        "Zero values, field maxima, signed rejection, and density-zero handling.",
    )
    emit(
        "14_edge_single_and_ties",
        "boundary",
        [
            registration("only", "C", 777, 77, 7, 7),
            "REPORT",
            "FILTER sort=id order=desc limit=5",
            "UPDATE id=only field=loc value=777",
            "FILTER sort=loc order=asc limit=1",
            "ROLLBACK steps=1",
            "EXIT",
        ],
        "Single-record statistics, identity update history, and id ordering.",
    )

    emit(
        "15_cf_early_exits",
        "control_flow",
        [
            "",
            registration("before", "PY", 60, 5, 5, 1),
            "FILTER limit=1",
            "EXIT",
            "UPDATE id=before field=loc value=999",
            "REPORT",
            registration("after", "C", 1, 1, 1, 1),
        ],
        "EXIT short-circuits all following input immediately.",
    )
    emit(
        "16_cf_loop_continue_break",
        "control_flow",
        [
            registration("l1", "C", 10, 1, 1, 0),
            "",
            "   ",
            "UPDATE id=l1 field=comments value=2",
            "FILTER lang=C min_loc=0 max_loc=100 sort=loc order=desc limit=1",
            "",
            "FILTER lang=PY limit=2",
            "REPORT",
            registration("l2", "PY", 200, 20, 10, 2),
            "FILTER lang=PY sort=id order=asc limit=2",
            "QUIT",
            "REPORT",
        ],
        "Blank-line skipping lets the loop continue until the QUIT break.",
    )

    emit(
        "17_err_syntax_args",
        "error_handling",
        [
            "REGISTER id=x lang=C loc",
            "REGISTER id=x id=y lang=C loc=1 comments=0 blanks=0 deps=0",
            "UPDATE id=x field=loc value=abc",
            "FILTER lang=ZZZ",
            "FILTER limit=51",
            "REPORT extra=1",
            "BOGUS id=x",
            "REMOVE id=",
            registration("good", "C", 40, 4, 2, 1),
            "FILTER limit=1",
            "EXIT",
        ],
        "Malformed pairs, duplicates, bad types, unknown keys, and recovery.",
    )
    emit(
        "18_err_domain_recovery",
        "error_handling",
        [
            registration("dup", "C", 100, 10, 5, 1),
            registration("dup", "PY", 200, 20, 10, 2),
            "UPDATE id=missing field=loc value=5",
            "REMOVE id=missing",
            "UPDATE id=dup field=loc value=-5",
            "UPDATE id=dup field=loc value=1000001",
            "REGISTER id=dup lang=XX loc=1 comments=0 blanks=0 deps=0",
            "REGISTER id=bad! lang=C loc=1 comments=0 blanks=0 deps=0",
            "REGISTER id=ok lang=CPP loc=300 comments=30 blanks=15 deps=3",
            "FILTER lang=CPP limit=3",
            "ROLLBACK steps=1",
            "REPORT",
            "EXIT",
        ],
        "Duplicate, missing-id, range, language, and identifier failures recover.",
    )


def build_stress_cases():
    lines = []
    active = set()
    counter = 0
    for index in range(280):
        module_id = f"m{index:03d}"
        active.add(module_id)
        loc = RNG.randrange(0, 9000)
        lines.append(
            registration(
                module_id,
                LANGS[index % len(LANGS)],
                loc,
                RNG.randrange(0, 900),
                RNG.randrange(0, 300),
                RNG.randrange(0, 40),
            )
        )
    while len(lines) < 650:
        choice = RNG.randrange(0, 10)
        if choice < 4 and active:
            module_id = RNG.choice(sorted(active))
            field = ["loc", "comments", "blanks", "deps"][RNG.randrange(0, 4)]
            value = RNG.randrange(0, 1000000)
            lines.append(f"UPDATE id={module_id} field={field} value={value}")
        elif choice == 4 and len(active) > 50:
            module_id = RNG.choice(sorted(active))
            active.discard(module_id)
            lines.append(f"REMOVE id={module_id}")
        elif choice == 5:
            module_id = f"x{counter:03d}"
            counter += 1
            active.add(module_id)
            lines.append(registration(module_id, "GO", RNG.randrange(0, 10000), 10, 5, 1))
        elif choice == 6:
            lines.append(f"ROLLBACK steps={RNG.randrange(1, 8)}")
        elif choice == 7:
            lines.append(f"FILTER lang={LANGS[RNG.randrange(0, len(LANGS))]} sort=loc order=desc limit=5")
        elif choice == 8:
            lines.append("REPORT")
        else:
            minimum = RNG.randrange(0, 4000)
            lines.append(f"FILTER min_loc={minimum} max_loc={minimum + 300} sort=density order=asc limit=3")
    lines.append("FILTER sort=loc order=desc limit=8")
    lines.append("REPORT")
    lines.append("EXIT")
    emit(
        "19_stress_scale",
        "stress",
        lines,
        "More than 650 deterministic mixed mutations and queries at scale.",
    )

    churn = []
    active = set()
    for index in range(40):
        module_id = f"c{index:02d}"
        active.add(module_id)
        churn.append(registration(module_id, LANGS[index % 5], 100 + index * 37, index, 3, index % 7))
    counter = 0
    while len(churn) < 600:
        choice = RNG.randrange(0, 12)
        if choice < 4 and active:
            module_id = RNG.choice(sorted(active))
            field = ["loc", "comments", "blanks", "deps"][RNG.randrange(0, 4)]
            churn.append(f"UPDATE id={module_id} field={field} value={RNG.randrange(0, 8000)}")
        elif choice < 7 and len(active) > 12:
            module_id = RNG.choice(sorted(active))
            active.discard(module_id)
            churn.append(f"REMOVE id={module_id}")
        elif choice == 7:
            module_id = f"n{counter:03d}"
            counter += 1
            active.add(module_id)
            churn.append(registration(module_id, LANGS[counter % len(LANGS)], RNG.randrange(0, 5000), 25, 10, 2))
        elif choice == 8:
            churn.append(f"ROLLBACK steps={RNG.randrange(1, 5)}")
        elif choice == 9:
            churn.append("FILTER sort=total order=desc limit=4")
        elif choice == 10:
            churn.append("REPORT")
        else:
            churn.append(f"FILTER lang={LANGS[RNG.randrange(0, len(LANGS))]} min_loc=0 max_loc=2500 sort=id order=asc limit=3")
    churn.append("FILTER sort=deps order=desc limit=5")
    churn.append("REPORT")
    churn.append("EXIT")
    emit(
        "20_stress_adversarial_churn",
        "stress",
        churn,
        "Interleaved register, update, remove, rollback, filter, and report churn.",
    )


def main():
    build_static_cases()
    build_stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p087_code_size_estimator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": MANIFEST,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(MANIFEST)} cases")


if __name__ == "__main__":
    main()
