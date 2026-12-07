#!/usr/bin/env python3
"""Generate the deterministic 20-case Model-B protocol suite."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
LANGS = ["en", "fr", "de", "es", "ja"]


def stress_scale():
    """Build a mixed 630-command workload with a fixed seed."""
    rng = random.Random(7777)
    lines = []
    live = []
    for number in range(260):
        track_id = f"s{number:04d}"
        live.append(track_id)
        lines.append(
            f"REGISTER id={track_id} lang={rng.choice(LANGS)} "
            f"cues={rng.randint(1, 50000)} offset={rng.randint(-200000, 200000)} "
            f"confidence={rng.randint(0, 10000)}"
        )
    for _ in range(180):
        track_id = rng.choice(live)
        field = rng.choice(["lang", "cues", "offset", "confidence"])
        if field == "lang":
            value = rng.choice(LANGS)
        elif field == "cues":
            value = rng.randint(1, 50000)
        elif field == "offset":
            value = rng.randint(-200000, 200000)
        else:
            value = rng.randint(0, 10000)
        lines.append(f"UPDATE id={track_id} {field}={value}")
    for _ in range(60):
        lines.append(f"FILTER lang={rng.choice(LANGS)} "
                     f"min_conf={rng.randint(0, 6000)} max_conf={rng.randint(6000, 10000)}")
    for _ in range(40):
        lines.append(f"LEADERBOARD metric={rng.choice(['score', 'confidence', 'offset'])} "
                     f"limit={rng.randint(1, 20)}")
    for _ in range(30):
        lines.append("REPORT")
    for _ in range(40):
        statement = rng.choice(live)
        lines.append(f"REMOVE id={statement}")
        if statement in live:
            live.remove(statement)
    for _ in range(20):
        lines.append(f"ROLLBACK steps={rng.randint(1, 3)}")
    lines.append("EXIT")
    return lines


def adversarial_churn():
    """Interleave mutation and query cycles without a growing idle set."""
    rng = random.Random(7777)
    lines = []
    for cycle in range(40):
        first = f"churn_{cycle:02d}_a"
        second = f"churn_{cycle:02d}_b"
        lines.append(f"REGISTER id={first} lang={rng.choice(LANGS)} cues={rng.randint(50, 12000)} "
                     f"offset={rng.randint(-90000, 90000)} confidence={rng.randint(3000, 9800)}")
        lines.append(f"REGISTER id={second} lang={rng.choice(LANGS)} cues={rng.randint(50, 12000)} "
                     f"offset={rng.randint(-90000, 90000)} confidence={rng.randint(3000, 9800)}")
        lines.append(f"UPDATE id={first} offset={rng.randint(-120000, 120000)} "
                     f"confidence={rng.randint(2000, 10000)}")
        lines.append(f"LEADERBOARD metric=score limit=5")
        lines.append(f"FILTER lang={rng.choice(LANGS)} min_conf={rng.randint(0, 5000)}")
        lines.append(f"REMOVE id={second}")
        lines.append("ROLLBACK steps=2")
        lines.append("REPORT")
    lines.append("EXIT")
    return lines


def case(name, tag, description, body, timeout=2000):
    """Assemble a case record while retaining explicit blank input lines."""
    lines = body.splitlines()
    while lines and lines[-1] == "":
        lines.pop()
    return {
        "id": name,
        "tag": tag,
        "lines": lines,
        "description": description,
        "timeout_ms": timeout,
    }


CASES = [
    case("01_smoke_basic", "smoke", "Register one track and inspect filter/report output.", """REGISTER id=lecture01 lang=en cues=1200 offset=120 confidence=9100
FILTER id=lecture01
REPORT
EXIT"""),
    case("02_smoke_workflow", "smoke", "Two-register update, rank, rollback, filter and report workflow.", """REGISTER id=film_a lang=fr cues=800 offset=-40 confidence=7600
REGISTER id=film_b lang=de cues=2500 offset=300 confidence=6400
UPDATE id=film_a offset=20 confidence=8800
LEADERBOARD metric=score limit=2
ROLLBACK steps=1
FILTER lang=fr
REPORT
QUIT"""),
    case("03_func_register_filters", "functional", "Exercise all filter predicates and language selection.", """REGISTER id=clip_01 lang=en cues=300 offset=500 confidence=8100
REGISTER id=clip_02 lang=en cues=6000 offset=-1200 confidence=7200
REGISTER id=clip_03 lang=fr cues=90 offset=0 confidence=4300
REGISTER id=clip_04 lang=de cues=41000 offset=-8500 confidence=5800
FILTER lang=en
FILTER min_conf=6000 max_conf=8000
FILTER min_offset=-5000 max_offset=100
FILTER id=clip_03
REPORT"""),
    case("04_func_update_lifecycle", "functional", "Update every mutable field and re-rank updated entities.", """REGISTER id=sub_a lang=en cues=40 offset=0 confidence=5500
REGISTER id=sub_b lang=es cues=1200 offset=1400 confidence=8700
UPDATE id=sub_a lang=fr cues=5000 offset=-300 confidence=9000
UPDATE id=sub_b offset=-75
UPDATE id=sub_a confidence=4800
LEADERBOARD metric=score limit=2
FILTER lang=fr
REPORT"""),
    case("05_func_remove_order", "functional", "Removal ordering, remaining counts, and identifier-sorted filters.", """REGISTER id=zeta lang=en cues=700 offset=0 confidence=6000
REGISTER id=alpha lang=en cues=900 offset=-350 confidence=7300
REGISTER id=beta lang=fr cues=1200 offset=100 confidence=8100
REGISTER id=gamma lang=de cues=20 offset=-5000 confidence=4200
REMOVE id=beta
FILTER lang=en
FILTER min_conf=0 max_conf=10000
REMOVE id=gamma
REMOVE id=alpha
FILTER id=zeta
REPORT"""),
    case("06_func_rollback_chain", "functional", "Multi-step rollback replay and a second rollback to empty state.", """REGISTER id=alpha lang=en cues=100 offset=0 confidence=7000
REGISTER id=beta lang=en cues=300 offset=-100 confidence=8200
UPDATE id=alpha offset=4000
REGISTER id=gamma lang=en cues=50 offset=20 confidence=4500
ROLLBACK steps=3
FILTER lang=en
ROLLBACK steps=1
REPORT"""),
    case("07_func_filter_ranges", "functional", "Inclusive ranges, combined predicates, empty match and bad range.", """REGISTER id=r1 lang=en cues=100 offset=-4000 confidence=6900
REGISTER id=r2 lang=en cues=300 offset=250 confidence=7100
REGISTER id=r3 lang=fr cues=900 offset=0 confidence=8800
REGISTER id=r4 lang=de cues=2000 offset=-100 confidence=5500
REGISTER id=r5 lang=de cues=7000 offset=1800 confidence=9400
FILTER min_offset=-4000 max_offset=250
FILTER min_conf=7000 max_conf=9000 lang=en
FILTER id=no_such
FILTER min_conf=9000 max_conf=7000
REPORT"""),
    case("08_func_leaderboard_metrics", "functional", "All rank metrics, language scope, limits and id tie-breaks.", """REGISTER id=a lang=en cues=100 offset=0 confidence=7000
REGISTER id=b lang=en cues=100 offset=0 confidence=7000
REGISTER id=c lang=en cues=300 offset=0 confidence=7000
REGISTER id=d lang=fr cues=1 offset=100 confidence=9000
LEADERBOARD metric=score limit=2
LEADERBOARD metric=confidence limit=3
LEADERBOARD metric=offset limit=3
LEADERBOARD metric=score limit=2 lang=en
REPORT"""),
    case("09_func_report_stats", "functional", "Even-count median, lower-index P90 and score-clamp statistics.", """REGISTER id=s00 lang=en cues=1 offset=200000 confidence=0
REGISTER id=s01 lang=en cues=1 offset=0 confidence=4999
REGISTER id=s02 lang=en cues=1 offset=0 confidence=5000
REGISTER id=s03 lang=en cues=1 offset=0 confidence=7000
REGISTER id=s04 lang=en cues=1 offset=0 confidence=8000
REGISTER id=s05 lang=en cues=50000 offset=0 confidence=10000
REPORT"""),
    case("10_func_cross_state", "functional", "Cross-command state with language update, remove and chained rollback.", """REGISTER id=a lang=en cues=200 offset=10 confidence=7600
REGISTER id=b lang=fr cues=400 offset=-30 confidence=8200
UPDATE id=a lang=fr cues=2000
REMOVE id=b
LEADERBOARD lang=fr limit=1 metric=score
ROLLBACK steps=2
FILTER lang=fr
ROLLBACK steps=1
REPORT"""),
    case("11_edge_empty", "boundary", "Empty repository report plus missing-argument and depth errors.", """REPORT
FILTER
LEADERBOARD metric=score
ROLLBACK steps=1
REGISTER id=empty_case lang=en cues=1 offset=0 confidence=5000
FILTER id=empty_case
EXIT"""),
    case("12_edge_thresholds", "boundary", "Exact status thresholds, inclusive filters and extreme bounds.", """REGISTER id=limit_hi lang=en cues=50000 offset=200000 confidence=10000
REGISTER id=exact_8000 lang=en cues=1 offset=0 confidence=8000
REGISTER id=just_7999 lang=en cues=1 offset=0 confidence=7999
REGISTER id=exact_5000 lang=en cues=1 offset=0 confidence=5000
REGISTER id=just_4999 lang=en cues=1 offset=0 confidence=4999
REGISTER id=zero_score lang=en cues=1 offset=200000 confidence=0
FILTER min_conf=5000 max_conf=8000
FILTER min_offset=200000 max_offset=200000
FILTER id=exact_8000
REPORT"""),
    case("13_edge_zero_neg_extremes", "boundary", "Negative extrema, negative zero, clamps and zero-score rollup.", """REGISTER id=neg lang=en cues=1 offset=-200000 confidence=10000
REGISTER id=max lang=de cues=50000 offset=200000 confidence=10000
REGISTER id=zero lang=fr cues=1 offset=-0 confidence=0
FILTER min_offset=-200000 max_offset=-200000
FILTER min_conf=0 max_conf=0
UPDATE id=max offset=-200000 confidence=0 cues=1
REPORT"""),
    case("14_edge_single_and_ties", "boundary", "Single-record filters and equal-metric leaderboard tie ordering.", """REGISTER id=solo lang=en cues=100 offset=100 confidence=9000
FILTER id=solo
REGISTER id=tie_b lang=fr cues=500 offset=0 confidence=8000
REGISTER id=tie_a lang=fr cues=500 offset=0 confidence=8000
LEADERBOARD metric=score limit=3
LEADERBOARD metric=confidence limit=2 lang=fr
REPORT"""),
    case("15_cf_early_exits", "control_flow", "Invalid exit argument, then a valid register and QUIT short-circuit.", """EXIT now
REGISTER id=after_bad_exit lang=en cues=10 offset=0 confidence=6000
QUIT
REGISTER id=ignored lang=en cues=10 offset=0 confidence=6000"""),
    case("16_cf_loop_continue_break", "control_flow", "Blank and malformed inputs continue the loop before a normal EXIT.", """   
REGISTER id=loop_a lang=en cues=100 offset=0 confidence=5000
bad-token
FILTER id=loop_a
rollback steps=1
UPDATE id=loop_a confidence=9000
ROLLBACK steps=1
FILTER id=loop_a
EXIT"""),
    case("17_err_syntax_args", "error_handling", "Syntax, duplicate, unknown-key, type and extra-argument failures.", """register id=x lang=en cues=1 offset=0 confidence=0
REGISTER id
REGISTER id=a id=b
REGISTER id=a lang=en cues=1 offset=0 confidence=0 extra=1
REGISTER id=a lang=en
REGISTER id=a lang=en cues=abc offset=0 confidence=0
BOGUS id=a
REPORT mode=fast
REGISTER id=valid_after_syntax lang=en cues=5 offset=0 confidence=7000
EXIT"""),
    case("18_err_domain_recovery", "error_handling", "Domain conflicts, bounds, types and ranks followed by valid recovery.", """REGISTER id=dup lang=en cues=100 offset=0 confidence=6000
REGISTER id=dup lang=en cues=100 offset=0 confidence=6000
UPDATE id=missing offset=10
UPDATE id=dup cues=50001
UPDATE id=dup cues=abc
UPDATE id=dup lang=EN
REMOVE id=missing
FILTER min_conf=7000 max_conf=6000
LEADERBOARD metric=velocity limit=2
REGISTER id=recover lang=en cues=900 offset=-50 confidence=8500
UPDATE id=recover offset=25
FILTER id=recover
REPORT"""),
    case("19_stress_scale", "stress", "Seeded 630-command register/update/query/remove/rollback scale run.", "\n".join(stress_scale()), 4000),
    case("20_stress_adversarial_churn", "stress", "Forty interleaved create/update/query/remove/rollback cycles.", "\n".join(adversarial_churn()), 4000),
]


def main():
    """Write inputs and the schema-2.0 manifest."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p065_videosubtitlesync",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in CASES:
        name = item["id"]
        in_file = CASES_DIR / f"{name}.in"
        in_file.write_text("\n".join(item["lines"]) + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": name,
            "tag": item["tag"],
            "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out",
            "expected_exit_code": 0,
            "timeout_ms": item["timeout_ms"],
            "description": item["description"],
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(CASES)} cases")


if __name__ == "__main__":
    main()
