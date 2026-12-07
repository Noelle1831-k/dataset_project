"""Deterministic QuickLearn case generator (seed 7777)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
RNG = random.Random(7777)


def reg(ident, title, category="math", level=3, minutes=45, rating=8000, fmt="summary"):
    return ("REGISTER id=%s title=%s category=%s level=%d minutes=%d rating=%d format=%s"
            % (ident, title, category, level, minutes, rating, fmt))


def upd(ident, **fields):
    parts = ["UPDATE", "id=" + ident]
    for key in ("title", "category", "level", "minutes", "rating", "format"):
        if key in fields:
            parts.append("%s=%s" % (key, fields[key]))
    return " ".join(parts)


def make_cases():
    cases = []

    def add(case_id, tag, body, description):
        cases.append((case_id, tag, body.strip() + "\n", description))

    add("01_smoke_basic", "smoke", """
REGISTER id=alg title=Algebra_Basics category=math level=3 minutes=45 rating=8700 format=summary
REGISTER id=geo title=Geometry_Map category=math level=2 minutes=30 rating=7600 format=flashcards
FILTER category=math
REPORT
EXIT
""", "Register two summaries, scan a category, and report aggregates.")

    add("02_smoke_workflow", "smoke", """
REGISTER id=calc title=Calculus_Core category=math level=4 minutes=90 rating=9100 format=guide
REGISTER id=cell title=Cell_Structure category=biology level=2 minutes=25 rating=8400 format=flashcards
REGISTER id=atom title=Atomic_Models category=chemistry level=3 minutes=35 rating=7900 format=summary
UPDATE id=calc minutes=70 rating=9300
LEADERBOARD top=2
REMOVE id=cell
ROLLBACK steps=2
REPORT
EXIT
""", "Exercise register, update, rank, remove, and a two-step rollback.")

    add("03_func_filter", "functional", """
REGISTER id=f1 title=Fractions category=math level=1 minutes=15 rating=6100 format=guide
REGISTER id=f2 title=Photosynthesis category=biology level=3 minutes=40 rating=8800 format=guide
REGISTER id=f3 title=Poetry_Forms category=literature level=2 minutes=20 rating=7300 format=summary
FILTER format=guide
FILTER category=biology max_minutes=40 min_rating=8800
FILTER category=literature format=summary
EXIT
""", "Cover format, range, and textual filter predicates.")

    add("04_func_update_score", "functional", """
REGISTER id=u1 title=Linear_Equations category=math level=2 minutes=50 rating=6000 format=summary
REGISTER id=u2 title=Organic_Chemistry category=chemistry level=4 minutes=80 rating=8200 format=guide
UPDATE id=u1 rating=9000 minutes=25
UPDATE id=u2 format=summary level=5
UPDATE id=u1 title=Linear_Equations_II
FILTER category=math
LEADERBOARD top=3
EXIT
""", "Apply repeated updates and verify score changes and ordering.")

    add("05_func_remove", "functional", """
REGISTER id=r1 title=Algebra category=math level=3 minutes=30 rating=8000 format=summary
REGISTER id=r2 title=Geometry category=math level=3 minutes=30 rating=8000 format=summary
REGISTER id=r3 title=Grammar category=language level=2 minutes=20 rating=7000 format=guide
REMOVE id=r1
FILTER category=math
REPORT
REMOVE id=missing
FILTER id=r2
EXIT
""", "Remove one of two tied entries and query afterwards.")

    add("06_func_rollback_chain", "functional", """
REGISTER id=c1 title=Cell_Biology category=biology level=2 minutes=30 rating=7100 format=summary
REGISTER id=c2 title=Genetics category=biology level=4 minutes=55 rating=8800 format=guide
REGISTER id=c3 title=Ecology category=biology level=3 minutes=45 rating=7600 format=flashcards
UPDATE id=c1 rating=9500
REMOVE id=c2
ROLLBACK steps=3
FILTER category=biology
REPORT
EXIT
""", "Revert remove, update, and registration in one chain.")

    add("07_func_leaderboard_ties", "functional", """
REGISTER id=d title=Tie_D category=math level=3 minutes=90 rating=8100 format=summary
REGISTER id=a title=Tie_A category=math level=3 minutes=30 rating=8000 format=summary
REGISTER id=b title=Tie_B category=math level=3 minutes=60 rating=7900 format=summary
REGISTER id=c title=Tie_C category=math level=3 minutes=60 rating=7900 format=summary
REGISTER id=e title=Tie_E category=math level=4 minutes=160 rating=7900 format=summary
LEADERBOARD top=10 category=math
FILTER category=math max_minutes=60
EXIT
""", "Expose score, rating, minutes, level, and id tie-break keys.")

    add("08_func_report_stats", "functional", """
REGISTER id=s1 title=One category=science level=1 minutes=10 rating=1000 format=guide
REGISTER id=s2 title=Two category=science level=2 minutes=20 rating=3000 format=guide
REGISTER id=s3 title=Three category=history level=3 minutes=30 rating=5000 format=summary
REGISTER id=s4 title=Four category=history level=4 minutes=40 rating=7000 format=summary
REGISTER id=s5 title=Five category=arts level=5 minutes=50 rating=9000 format=flashcards
REPORT
REGISTER id=s6 title=Six category=arts level=1 minutes=60 rating=10000 format=flashcards
REPORT
EXIT
""", "Check odd/even medians, nearest-rank p90, means, and categories.")

    add("09_func_filter_ranges", "functional", """
REGISTER id=g1 title=Short category=math level=1 minutes=10 rating=4000 format=guide
REGISTER id=g2 title=Equal category=math level=2 minutes=20 rating=5000 format=guide
REGISTER id=g3 title=Long category=math level=3 minutes=30 rating=6000 format=summary
FILTER max_minutes=20
FILTER min_rating=5000
FILTER level=2 max_minutes=20 min_rating=5000
FILTER max_minutes=19
LEADERBOARD top=2 category=math
EXIT
""", "Sweep inclusive lower and upper filter boundaries.")

    add("10_func_cross_state", "functional", """
REGISTER id=x1 title=Old_Title category=math level=1 minutes=10 rating=2000 format=guide
UPDATE id=x1 category=physics level=2 minutes=20 rating=4000 format=summary
FILTER category=physics
REMOVE id=x1
LEADERBOARD
ROLLBACK steps=1
FILTER id=x1
ROLLBACK steps=2
FILTER
REPORT
EXIT
""", "Alternate mutations and queries, then unwind across state.")

    add("11_edge_empty", "boundary", """
FILTER
LEADERBOARD
REPORT
ROLLBACK
REMOVE id=ghost

FILTER category=math
LEADERBOARD top=1
EXIT
""", "Empty catalogue queries and empty-history rollback.")

    add("12_edge_thresholds", "boundary", """
REGISTER id=lo title=Low category=edge level=5 minutes=1 rating=0 format=guide
REGISTER id=hi title=High category=edge level=1 minutes=600 rating=10000 format=flashcards
FILTER min_rating=0 max_minutes=1
FILTER max_minutes=600
FILTER min_rating=10000
FILTER level=1
LEADERBOARD top=1
LEADERBOARD top=50
EXIT
""", "Exercise exact inclusive thresholds and extreme valid values.")

    add("13_edge_zero_neg_extremes", "boundary", """
REGISTER id=abcdefghijklmnopqrstuvwx title=T category=edge level=1 minutes=600 rating=0 format=guide
REGISTER id=bad0 title=Zero category=edge level=0 minutes=10 rating=10 format=guide
REGISTER id=bad1 title=Neg category=edge level=1 minutes=-10 rating=10 format=guide
REGISTER id=bad2 title=Big category=edge level=1 minutes=10 rating=10001 format=guide
REGISTER id=bad3 title=Fmt category=edge level=1 minutes=10 rating=10 format=audio
LEADERBOARD top=0
FILTER max_minutes=0
ROLLBACK steps=0
ROLLBACK steps=100
REPORT
EXIT
""", "Reject zero/negative/out-of-range values and clamp large rollback.")

    add("14_edge_single_and_ties", "boundary", """
REGISTER id=only title=Only category=solo level=5 minutes=600 rating=10000 format=summary
FILTER id=only
LEADERBOARD top=5
REPORT
REGISTER id=only title=Again category=solo level=5 minutes=600 rating=10000 format=summary
ROLLBACK steps=1
FILTER
REPORT
EXIT
""", "Single-entity paths, duplicate conflict, and rollback to empty.")

    add("15_cf_early_exits", "control_flow", """
REGISTER id=e1 title=Early category=control level=2 minutes=15 rating=5000 format=guide
FILTER category=control
EXIT
REGISTER id=late title=Ignored category=control level=2 minutes=15 rating=5000 format=guide
THIS IS NOT A COMMAND
""", "Ensure commands after EXIT are never evaluated.")

    add("16_cf_loop_continue_break", "control_flow", """
REGISTER id=l1 title=Loop_One category=loop level=1 minutes=10 rating=1000 format=guide

REGISTER id=l2 title=Loop_Two category=loop level=2 minutes=20 rating=2000 format=guide
BADARG
UPDATE id=l1 level=3
FILTER category=loop max_minutes=10
UPDATE id=l2 minutes=25
FILTER category=loop
LEADERBOARD top=1
UPDATE id=l1 format=summary
FILTER format=guide
REPORT
EXIT
""", "Drive loops through blanks, an error, and alternating branches.")

    add("17_err_syntax_args", "error_handling", """
NOPE
REGISTER id=e title=Missing_Fields category=err level=3 minutes=10 rating=100 format=guide
REGISTER id=e title=Okay category=err level=3 minutes=10 rating=100 format=guide extra=1
REGISTER id=e title=Okay category=err level=3 minutes=10 rating=100 format=guide title=Again
UPDATE id=e
FILTER max_minutes=abc
LEADERBOARD top=51
REMOVE
REGISTER id=ok title=Recovered category=err level=2 minutes=20 rating=900 format=summary
REPORT
EXIT
""", "Malformed syntax, unknown fields, duplicate keys, and bad ranges.")

    add("18_err_domain_recovery", "error_handling", """
ROLLBACK
REGISTER id=d1 title=Domain category=err level=3 minutes=30 rating=7000 format=guide
REGISTER id=d1 title=Duplicate category=err level=3 minutes=30 rating=7000 format=guide
UPDATE id=absent rating=9000
REMOVE id=absent
UPDATE id=d1 rating=10001
UPDATE id=d1 format=audio
REMOVE id=d1
ROLLBACK steps=1
FILTER id=d1
UPDATE id=d1 rating=8000
REPORT
EXIT
""", "Domain failures followed by successful recovery commands.")

    scale = [reg("m%02d" % i, "Summary_%02d" % i,
                 "cat%d" % (i % 5), 1 + i % 5, 5 + i * 7 % 600,
                 1000 + i * 137 % 9001, ("summary", "guide", "flashcards")[i % 3])
             for i in range(30)]
    for _ in range(300):
        i = RNG.randrange(30)
        scale.append(upd("m%02d" % i, minutes=1 + RNG.randrange(600),
                         rating=RNG.randrange(10001)))
    for _ in range(250):
        scale.append("FILTER category=cat%d max_minutes=%d min_rating=%d"
                     % (RNG.randrange(5), 1 + RNG.randrange(600), RNG.randrange(10001)))
    for n in range(100):
        scale.append("LEADERBOARD top=%d category=cat%d" % (1 + n % 10, n % 5))
    for _ in range(50):
        scale.append("REPORT")
    for _ in range(35):
        i = RNG.randrange(30)
        scale.append("REMOVE id=m%02d" % i)
        scale.append("ROLLBACK steps=1")
    scale.append("EXIT")
    add("19_stress_scale", "stress", "\n".join(scale), "Seven hundred register/update/query commands.")

    churn = [reg("z%02d" % i, "Churn_%02d" % i, "grp%d" % (i % 4),
                 1 + i % 5, 10 + i * 13 % 500, 2000 + i * 211 % 8001,
                 ("summary", "guide", "flashcards")[i % 3]) for i in range(40)]
    all_ids = ["z%02d" % i for i in range(40)]
    for step in range(460):
        pick = RNG.randrange(100)
        if pick < 18:
            ident = "n%03d" % step
            all_ids.append(ident)
            churn.append(reg(ident, "New_%03d" % step, "grp%d" % (step % 4),
                             1 + step % 5, 5 + (step * 17) % 600,
                             (step * 251) % 10001,
                             ("summary", "guide", "flashcards")[step % 3]))
        elif pick < 55:
            ident = all_ids[RNG.randrange(len(all_ids))]
            churn.append(upd(ident, minutes=1 + (step * 11) % 600,
                             rating=(step * 97) % 10001))
        elif pick < 68:
            ident = all_ids[RNG.randrange(len(all_ids))]
            churn.append("REMOVE id=" + ident)
        elif pick < 80:
            churn.append("ROLLBACK steps=%d" % (1 + RNG.randrange(3)))
        elif pick < 93:
            churn.append("FILTER category=grp%d max_minutes=%d"
                         % (RNG.randrange(4), 1 + (step * 7) % 600))
        elif pick < 98:
            churn.append("LEADERBOARD top=%d category=grp%d"
                         % (1 + step % 10, step % 4))
        else:
            churn.append("REPORT")
    churn.append("EXIT")
    add("20_stress_adversarial_churn", "stress", "\n".join(churn),
        "Interleaved creation, updates, removal, rollback, and query churn.")

    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, body, description in make_cases():
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        with open(os.path.join(CASES, in_name), "w", encoding="utf-8") as handle:
            handle.write(body)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 3000 if tag == "stress" else 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p394_quicklearn",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases with seed 7777" % len(entries))


if __name__ == "__main__":
    main()
