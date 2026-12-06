"""Deterministic generator for the Culture Journey Planner test corpus."""

import json
import os
import random

TASK_ID = "p485_culture_journey_planner"
COUNTRIES = ["JP", "FR", "IT", "US"]
KINDS = ["landmark", "museum", "festival", "event"]
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")

CASES = []


def add(case_id, tag, description, lines):
    text = "\n".join(lines)
    if text and not text.endswith("\n"):
        text += "\n"
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "description": description,
            "text": text,
        }
    )


def site_lines(prefix, country, ratings, kind_cycle=None, fee_step=250, dur_step=30):
    out = []
    for index, rating in enumerate(ratings):
        kind = KINDS[index % 4] if kind_cycle is None else kind_cycle[index % len(kind_cycle)]
        fee = index * fee_step
        duration = 40 + index * dur_step
        out.append(
            "ADD_SITE %s%d %s %s %d %d %d"
            % (prefix, index, country, kind, rating, fee, duration)
        )
    return out


# 01 smoke: basic catalog plus one itinerary.
add(
    "01_smoke_basic",
    "smoke",
    "Register two sites, one trip, plan a visit and read it back.",
    [
        "ADD_SITE S1 JP museum 8400 1200 90",
        "ADD_SITE S2 JP landmark 9100 0 60",
        "ADD_TRIP T1 JP 10 5 50000",
        "PLAN T1 S1 0",
        "PLAN T1 S2 1",
        "QUERY T1",
        "STATS JP",
        "TOP 2",
        "UNDO",
        "QUERY T1",
    ],
)

# 02 smoke: full workflow with rate, unplan and undo.
add(
    "02_smoke_workflow",
    "smoke",
    "Complete workflow: add, plan, rate, unplan, undo, list and aggregate.",
    [
        "ADD_SITE A1 FR museum 8000 900 75",
        "ADD_SITE A2 FR festival 7300 400 120",
        "ADD_SITE A3 FR landmark 9500 0 45",
        "ADD_TRIP W1 FR 3 4 30000",
        "PLAN W1 A3 0",
        "PLAN W1 A1 1",
        "PLAN W1 A2 2",
        "RATE A3 8800",
        "QUERY W1",
        "STATS FR",
        "UNPLAN W1 A1",
        "UNDO",
        "TOP 3 FR",
        "QUERY W1",
    ],
)

# 03 functional: catalog CRUD and rating updates.
add(
    "03_func_catalog_crud",
    "functional",
    "Catalog create, duplicate rejection, rating update and undo.",
    [
        "ADD_SITE L1 JP landmark 8800 0 45",
        "ADD_SITE M1 JP museum 9200 1500 120",
        "ADD_SITE F1 JP festival 7600 900 180",
        "ADD_SITE L1 JP landmark 5000 0 45",
        "RATE M1 9750",
        "RATE M1 12000",
        "RATE ZZ 8000",
        "TOP 3 JP",
        "UNDO",
        "TOP 3 JP",
        "STATS",
        "UNDO",
        "STATS",
    ],
)

# 04 functional: budget and daily load guards.
add(
    "04_func_trip_budget",
    "functional",
    "Budget ceiling, daily 480 minute ceiling and unplan freed capacity.",
    [
        "ADD_SITE A1 IT museum 8000 2500 100",
        "ADD_SITE A2 IT landmark 8500 1000 70",
        "ADD_SITE A3 IT festival 7800 4000 200",
        "ADD_TRIP IT1 IT 0 4 8000",
        "PLAN IT1 A1 0",
        "PLAN IT1 A2 0",
        "PLAN IT1 A3 0",
        "UNPLAN IT1 A2",
        "PLAN IT1 A3 1",
        "PLAN IT1 A3 0",
        "ADD_TRIP IT2 IT 1 2 1000",
        "PLAN IT2 A2 0",
        "PLAN IT2 A1 0",
        "QUERY IT2",
        "STATS IT",
    ],
)

# 05 functional: itinerary ordering by day, rating, id.
add(
    "05_func_itinerary_order",
    "functional",
    "Visits are ordered by day, then rating descending, then site id.",
    [
        "ADD_SITE P1 FR landmark 7000 0 30",
        "ADD_SITE P2 FR museum 9500 800 40",
        "ADD_SITE P3 FR event 8200 200 50",
        "ADD_SITE P4 FR festival 9500 100 60",
        "ADD_TRIP RT FR 5 3 90000",
        "PLAN RT P3 2",
        "PLAN RT P1 0",
        "PLAN RT P2 2",
        "PLAN RT P4 0",
        "QUERY RT",
        "UNPLAN RT P3",
        "QUERY RT",
    ],
)

# 06 functional: ranking ties resolved by fee then id.
add(
    "06_func_ranking_ties",
    "functional",
    "Composite ranking value with fee and id tie-break plus filters.",
    [
        "ADD_SITE R1 FR landmark 5000 300 50",
        "ADD_SITE R2 FR museum 10000 100 150",
        "ADD_SITE R3 FR festival 10000 100 150",
        "ADD_SITE R4 FR event 6000 250 55",
        "TOP 4",
        "TOP 2 FR",
        "TOP 2 JP",
        "TOP 1 FR museum",
        "STATS FR",
    ],
)

# 07 functional: FIND predicate filtering.
add(
    "07_func_filter_find",
    "functional",
    "Wildcard and typed filters with fee and rating thresholds.",
    [
        "ADD_SITE F1 JP landmark 4000 0 20",
        "ADD_SITE F2 JP museum 9000 1200 60",
        "ADD_SITE F3 JP festival 9000 400 90",
        "ADD_SITE F4 FR landmark 8500 800 45",
        "ADD_SITE F5 FR event 5000 100 30",
        "FIND JP * 100000 0",
        "FIND JP museum 2000 0",
        "FIND JP * 500 0",
        "FIND JP * 100000 9000",
        "FIND FR * 0 0",
        "FIND US * 1000 0",
    ],
)

# 08 functional: statistics with odd and even medians.
add(
    "08_func_stats_median",
    "functional",
    "Floor mean, lower median, spread and etiquette index over five and six sites.",
    [
        "ADD_SITE G1 US landmark 5000 100 20",
        "ADD_SITE G2 US museum 7000 200 30",
        "ADD_SITE G3 US festival 7000 300 40",
        "ADD_SITE G4 US event 9000 400 50",
        "ADD_SITE G5 US landmark 10000 500 60",
        "STATS US",
        "ADD_SITE G6 US museum 0 0 10",
        "STATS US",
        "STATS",
        "STATS JP",
    ],
)

# 09 functional: undo chain across every mutation kind.
add(
    "09_func_undo_chain",
    "functional",
    "Undo stack replays add, plan, unplan and rate in reverse order.",
    [
        "ADD_SITE U1 IT museum 7000 600 80",
        "ADD_TRIP U1T IT 2 3 20000",
        "PLAN U1T U1 0",
        "UNPLAN U1T U1",
        "PLAN U1T U1 1",
        "RATE U1 9100",
        "QUERY U1T",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY U1T",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS IT",
    ],
)

# 10 functional: cross command state and id namespaces.
add(
    "10_func_cross_command",
    "functional",
    "Site and trip id namespaces are independent and state survives queries.",
    [
        "ADD_SITE X1 JP museum 8000 500 70",
        "ADD_TRIP X1 JP 0 2 9000",
        "PLAN X1 X1 0",
        "QUERY X1",
        "RATE X1 9900",
        "QUERY X1",
        "STATS JP",
        "TOP 1 JP museum",
        "UNPLAN X1 X1",
        "PLAN X1 X1 1",
        "QUERY X1",
        "UNDO",
        "UNDO",
        "QUERY X1",
    ],
)

# 11 boundary: empty and whitespace only input.
add(
    "11_edge_empty",
    "boundary",
    "Whitespace-only input produces no output and a clean exit.",
    ["", "   ", "\t", "", "  \t  "],
)

# 12 boundary: accepted and rejected threshold values.
add(
    "12_edge_thresholds",
    "boundary",
    "Exact bounds accepted, one past the bound rejected.",
    [
        "ADD_SITE B1 JP landmark 0 0 1",
        "ADD_SITE B2 JP museum 10000 1000000 100000",
        "ADD_SITE B3 JP event 10001 0 10",
        "ADD_SITE B4 JP event 0 1000001 10",
        "ADD_SITE B5 JP event 0 0 0",
        "ADD_TRIP BT JP 0 1 0",
        "PLAN BT B1 0",
        "PLAN BT B2 0",
        "ADD_TRIP BT2 JP 0 61 1000",
        "ADD_TRIP BT3 JP 36500 60 100000000",
        "TOP 1",
        "TOP 100",
        "TOP 101",
        "TOP 0",
        "STATS JP",
    ],
)

# 13 boundary: zero, signed and extreme tokens.
add(
    "13_edge_zero_neg_extremes",
    "boundary",
    "Zero fees, explicit plus signs, negatives and oversized numbers.",
    [
        "ADD_SITE Z1 JP landmark 0 0 1",
        "ADD_SITE Z2 JP museum +10000 +0 +100",
        "ADD_SITE Z3 JP event -1 0 10",
        "ADD_SITE Z4 JP event 0 -5 10",
        "ADD_TRIP ZT JP -1 2 0",
        "ADD_TRIP ZT JP 0 2 +0",
        "PLAN ZT Z2 0",
        "PLAN ZT Z2 1",
        "PLAN ZT Z2 2",
        "PLAN ZT Z1 0",
        "RATE Z2 -3",
        "RATE Z2 0",
        "STATS JP",
        "QUERY ZT",
    ],
)

# 14 boundary: single entity and full ties.
add(
    "14_edge_single_and_ties",
    "boundary",
    "Single site and trip plus identical ratings ranking by id and fee.",
    [
        "ADD_SITE Q1 US event 5000 0 50",
        "ADD_TRIP QT US 0 1 0",
        "PLAN QT Q1 0",
        "QUERY QT",
        "STATS US",
        "ADD_SITE Q2 US landmark 5000 0 100",
        "ADD_SITE Q3 US museum 5000 0 10",
        "TOP 3 US",
        "FIND US * 0 5000",
    ],
)

# 15 control flow: early exit and guards.
add(
    "15_cf_early_exits",
    "control_flow",
    "QUIT stops the loop immediately; guard clauses reject before mutating.",
    [
        "",
        "ADD_SITE C1 FR landmark 6000 0 30",
        "QUERY NOPE",
        "PLAN NOPE C1 0",
        "RATE C1 7000",
        "QUERY NOPE",
        "STATS FR",
        "QUIT",
        "ADD_SITE C2 FR museum 9000 100 40",
        "STATS FR",
    ],
)

# 16 control flow: continue/break style recovery loops.
add(
    "16_cf_loop_continue_break",
    "control_flow",
    "Rejected attempts are skipped and later commands still apply.",
    [
        "ADD_SITE D1 JP museum 5000 100 120",
        "ADD_SITE D2 JP museum 5000 100 120",
        "ADD_SITE D3 JP museum 5000 100 120",
        "ADD_SITE D4 JP museum 5000 100 120",
        "ADD_TRIP DT JP 0 2 250",
        "PLAN DT D1 0",
        "PLAN DT D2 0",
        "PLAN DT D3 0",
        "PLAN DT D4 0",
        "PLAN DT D1 1",
        "PLAN DT D2 1",
        "PLAN DT D3 1",
        "QUERY DT",
        "UNDO",
        "UNDO",
        "UNDO",
        "QUERY DT",
        "STATS JP",
        "TOP 4 JP",
    ],
)

# 17 error handling: wrong arity for every command.
add(
    "17_err_syntax_args",
    "error_handling",
    "Every command rejects missing and surplus arguments without crashing.",
    [
        "ADD_SITE",
        "ADD_SITE S1",
        "ADD_SITE S1 JP museum 8000 100 60 extra",
        "ADD_TRIP",
        "ADD_TRIP T1 JP 0 2",
        "PLAN",
        "PLAN T1",
        "UNPLAN",
        "RATE",
        "RATE S1",
        "UNDO now",
        "QUERY",
        "QUERY T1 extra",
        "TOP",
        "STATS JP extra",
        "FIND JP",
        "FIND JP * 0 0 extra",
        "ADD_SITE S1 JP museum 8000 100 60",
        "ADD_TRIP T1 JP 0 2 5000",
        "STATS",
    ],
)

# 18 error handling: domain failures followed by recovery.
add(
    "18_err_domain_recovery",
    "error_handling",
    "Unknown kinds, duplicate ids, missing entities and range errors recover.",
    [
        "ADD_SITE E1 JP castle 8000 100 60",
        "ADD_SITE E1 JP museum 8000 100 60",
        "ADD_SITE E1 JP museum 8000 100 60",
        "RATE MISSING 5000",
        "PLAN E1 E1 0",
        "ADD_TRIP E1T FR 0 2 1000",
        "PLAN E1T E1 0",
        "ADD_TRIP E1T FR 0 2 1000",
        "ADD_TRIP ET2 JP 0 2 100",
        "PLAN ET2 E1 0",
        "UNPLAN ET2 E1",
        "UNDO",
        "UNPLAN ET2 E1",
        "QUERY ET2",
        "FIND JP castle 0 0",
        "TOP 0 JP",
        "ADD_SITE E2 JP festival 9000 0 30",
        "PLAN ET2 E2 0",
        "QUERY ET2",
        "STATS JP",
    ],
)


def stress_scale():
    rng = random.Random(2026)
    lines = []
    sites = []
    for index in range(40):
        country = COUNTRIES[index % 3]
        kind = KINDS[index % 4]
        rating = rng.randint(0, 10000)
        fee = rng.randint(0, 3000)
        duration = rng.randint(20, 90)
        site_id = "K%d" % index
        sites.append((site_id, country))
        lines.append(
            "ADD_SITE %s %s %s %d %d %d"
            % (site_id, country, kind, rating, fee, duration)
        )
    trips = []
    for index in range(8):
        country = COUNTRIES[index % 3]
        trip_id = "J%d" % index
        trips.append((trip_id, country))
        lines.append("ADD_TRIP %s %s %d 20 500000" % (trip_id, country, index))
    per_country = {}
    for site_id, country in sites:
        per_country.setdefault(country, []).append(site_id)
    for step in range(80):
        trip_id, country = trips[step % len(trips)]
        pool = per_country[country]
        site_id = pool[step % len(pool)]
        day = step % 20
        lines.append("PLAN %s %s %d" % (trip_id, site_id, day))
        lines.append("RATE %s %d" % (site_id, rng.randint(0, 10000)))
        lines.append("QUERY %s" % trip_id)
        lines.append("STATS %s" % country)
        lines.append("TOP 3 %s" % country)
        lines.append("FIND %s * 5000 4000" % country)
        if step % 3 == 0:
            lines.append("UNDO")
    return lines, rng


STRESS_LINES, _ = stress_scale()
add(
    "19_stress_scale",
    "stress",
    "Six hundred deterministic mixed commands over forty sites and eight trips.",
    STRESS_LINES,
)


def stress_churn():
    rng = random.Random(2026)
    lines = []
    for index in range(30):
        country = COUNTRIES[index % 4]
        kind = KINDS[(index * 3) % 4]
        lines.append(
            "ADD_SITE H%d %s %s %d %d %d"
            % (
                index,
                country,
                kind,
                rng.randint(0, 10000),
                rng.randint(0, 5000),
                rng.randint(10, 120),
            )
        )
    for index in range(6):
        country = COUNTRIES[index % 4]
        lines.append("ADD_TRIP H%dT %s %d 6 %d" % (index, country, index, 40000))
    for step in range(190):
        pick = rng.randint(0, 9)
        site_id = "H%d" % rng.randint(0, 29)
        trip_id = "H%dT" % rng.randint(0, 5)
        if pick == 0:
            lines.append("PLAN %s %s %d" % (trip_id, site_id, rng.randint(0, 7)))
        elif pick == 1:
            lines.append("UNPLAN %s %s" % (trip_id, site_id))
        elif pick == 2:
            lines.append("RATE %s %d" % (site_id, rng.randint(0, 12000)))
        elif pick == 3:
            lines.append("UNDO")
        elif pick == 4:
            lines.append("QUERY %s" % trip_id)
        elif pick == 5:
            lines.append("STATS %s" % COUNTRIES[rng.randint(0, 3)])
        elif pick == 6:
            lines.append("TOP %d %s" % (rng.randint(1, 5), COUNTRIES[rng.randint(0, 3)]))
        elif pick == 7:
            lines.append("FIND %s * %d %d" % (COUNTRIES[rng.randint(0, 3)], rng.randint(0, 6000), rng.randint(0, 8000)))
        elif pick == 8:
            lines.append("ADD_SITE H%d %s %s %d %d %d" % (
                rng.randint(0, 29),
                COUNTRIES[rng.randint(0, 3)],
                KINDS[rng.randint(0, 3)],
                rng.randint(0, 10000),
                rng.randint(0, 5000),
                rng.randint(10, 120),
            ))
        else:
            lines.append("QUERY H%dT" % rng.randint(0, 5))
    lines.append("STATS")
    return lines


CHURN_LINES = stress_churn()
add(
    "20_stress_adversarial_churn",
    "stress",
    "Interleaved plan, unplan, rate, undo, query and duplicate adds with churn.",
    CHURN_LINES,
)


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in CASES:
        in_file = "cases/%s.in" % case["id"]
        path = os.path.join(BASE, in_file)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append(
            {
                "id": case["id"],
                "tag": case["tag"],
                "in_file": in_file,
                "out_file": "cases/%s.out" % case["id"],
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": case["description"],
            }
        )
    manifest_path = os.path.join(BASE, "manifest.json")
    with open(manifest_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
