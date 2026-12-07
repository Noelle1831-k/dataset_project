"""Deterministic generator for the Model-B space catalogue test corpus."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
KINDS = ("STAR", "PLANET", "MOON", "COMET", "ASTEROID", "DWARF")


def reg(body_id, name, kind, orbit, mass, hazard):
    """Render one REGISTER line."""
    return "REGISTER %s %s %s %d %d %d" % (body_id, name, kind, orbit, mass, hazard)


def catalogue():
    """Return the canonical fixture catalogue used by functional cases."""
    return [
        reg("SUN", "Sol", "STAR", 0, 1000000, 92),
        reg("TERRA", "Earth", "PLANET", 100, 10000, 45),
        reg("MARS", "Ares", "PLANET", 152, 1070, 38),
        reg("LUNA", "Moon", "MOON", 100, 1200, 10),
        reg("EUROPA", "Europa", "MOON", 520, 800, 12),
        reg("TITAN", "Titan", "MOON", 900, 1350, 22),
        reg("CERES", "Ceres", "DWARF", 277, 160, 5),
        reg("PLUTO", "Pluto", "DWARF", 3950, 220, 7),
        reg("HALE", "Bopp", "COMET", 24000, 30, 68),
        reg("VESTA", "Vesta", "ASTEROID", 221, 260, 18),
        reg("APOPH", "Apophis", "ASTEROID", 92, 45, 82),
        reg("ENCEL", "Enceladus", "MOON", 900, 110, 9),
    ]


def tie_catalogue():
    """Return bodies sharing orbit, mass and hazard for tie-break sweeps."""
    return [
        reg("TIE_A", "Alpha", "PLANET", 500, 1000, 50),
        reg("TIE_B", "Beta", "PLANET", 500, 1000, 50),
        reg("TIE_C", "Gamma", "PLANET", 500, 1000, 50),
        reg("TIE_D", "Delta", "MOON", 500, 1000, 50),
    ]


def case_smoke_basic():
    return catalogue() + [
        "REPORT",
        "INSPECT TERRA",
        "FILTER kind=PLANET",
        "LEADERBOARD 3",
        "EXIT",
    ]


def case_smoke_workflow():
    return catalogue() + [
        "QUIZ TERRA 8 10",
        "UPDATE APOPH hazard 95",
        "PROBE APOPH HALE",
        "LEADERBOARD 2 kind=COMET",
        "REMOVE CERES",
        "ROLLBACK 1",
        "REPORT",
        "QUIT",
    ]


def case_func_register_probe():
    return catalogue() + [
        "REGISTER NIBIRU Nibiru DWARF 12000 90 30",
        "PROBE NIBIRU SUN TERRA",
        "INSPECT NIBIRU",
        "PROBE NIBIRU NIBIRU",
        "REPORT",
        "EXIT",
    ]


def case_func_update_channels():
    return catalogue() + [
        "UPDATE LUNA name Selene",
        "UPDATE LUNA kind DWARF",
        "UPDATE LUNA orbit 101",
        "UPDATE LUNA mass 999999",
        "UPDATE LUNA hazard 100",
        "INSPECT LUNA",
        "FILTER kind=DWARF sort=mass desc=1",
        "REPORT",
        "EXIT",
    ]


def case_func_remove_counts():
    return catalogue() + [
        "REMOVE MARS",
        "REMOVE VESTA",
        "REMOVE HALE",
        "FILTER sort=id",
        "REPORT",
        "INSPECT MARS",
        "EXIT",
    ]


def case_func_filter_sort():
    return catalogue() + [
        "FILTER kind=MOON sort=orbit desc=0 limit=2",
        "FILTER kind=PLANET min_hazard=40 sort=mass",
        "FILTER min_orbit=200 max_orbit=1000 sort=hazard desc=1",
        "FILTER sort=id limit=50",
        "FILTER kind=ASTEROID sort=orbit desc=1 limit=1",
        "EXIT",
    ]


def case_func_leaderboard_ties():
    return tie_catalogue() + [
        "LEADERBOARD 4",
        "LEADERBOARD 2 kind=PLANET",
        "LEADERBOARD 10",
        "UPDATE TIE_C mass 20000",
        "LEADERBOARD 4",
        "EXIT",
    ]


def case_func_quiz_bands():
    return catalogue() + [
        "QUIZ SUN 10 10",
        "QUIZ TERRA 9 10",
        "QUIZ TERRA 7 10",
        "QUIZ TERRA 5 10",
        "QUIZ TERRA 4 10",
        "QUIZ LUNA 0 1",
        "QUIZ LUNA 1 3",
        "QUIZ HALE 2 3",
        "EXIT",
    ]


def case_func_rollback_chain():
    return [
        "REGISTER AA_1 First PLANET 1 1 1",
        "REGISTER BB_2 Second MOON 2 2 2",
        "UPDATE AA_1 hazard 55",
        "UPDATE BB_2 orbit 444",
        "REMOVE AA_1",
        "REPORT",
        "ROLLBACK 1",
        "INSPECT AA_1",
        "ROLLBACK 1",
        "INSPECT BB_2",
        "ROLLBACK 1",
        "INSPECT BB_2",
        "ROLLBACK 5",
        "REPORT",
        "EXIT",
    ]


def case_func_cross_state():
    return catalogue() + [
        "UPDATE TERRA hazard 90",
        "QUIZ TERRA 9 10",
        "LEADERBOARD 5 kind=PLANET",
        "FILTER kind=PLANET min_hazard=90 sort=id",
        "REMOVE SUN",
        "LEADERBOARD 3",
        "REPORT",
        "ROLLBACK 2",
        "INSPECT SUN",
        "EXIT",
    ]


def case_edge_empty():
    return [
        "REPORT",
        "FILTER",
        "LEADERBOARD 5",
        "ROLLBACK 1",
        "INSPECT SUN",
        "PROBE SUN",
        "EXIT",
    ]


def case_edge_thresholds():
    lines = [
        reg("H014", "Low14", "ASTEROID", 1, 1, 14),
        reg("H015", "Low15", "ASTEROID", 2, 1, 15),
        reg("H039", "Mid39", "ASTEROID", 3, 1, 39),
        reg("H040", "Mid40", "ASTEROID", 4, 1, 40),
        reg("H074", "High74", "ASTEROID", 5, 1, 74),
        reg("H075", "High75", "ASTEROID", 6, 1, 75),
        reg("H100", "Max100", "ASTEROID", 7, 1, 100),
    ]
    lines += [
        "PROBE H014 H015 H039 H040",
        "PROBE H074 H075 H100",
        "FILTER min_hazard=15 sort=hazard",
        "FILTER min_hazard=40 max_orbit=4",
        "FILTER kind=ASTEROID limit=0",
        "QUIZ H100 9 10",
        "QUIZ H100 7 10",
        "QUIZ H100 5 10",
        "QUIZ H100 499 1000",
        "REPORT",
        "EXIT",
    ]
    return lines


def case_edge_zero_neg_extremes():
    return [
        reg("ZERO", "Zero", "COMET", 0, 1, 0),
        reg("FULL", "Full", "STAR", 100000, 1000000, 100),
        "FILTER min_orbit=0 max_orbit=0 sort=id",
        "PROBE ZERO FULL",
        "UPDATE ZERO orbit -1",
        "UPDATE ZERO mass 0",
        "UPDATE ZERO hazard 101",
        "UPDATE ZERO orbit 007",
        "UPDATE ZERO orbit 000",
        "UPDATE FULL mass 1000001",
        "QUIZ ZERO 0 1",
        "LEADERBOARD 2",
        "REPORT",
        "ROLLBACK 0",
        "ROLLBACK 999",
        "EXIT",
    ]


def case_edge_single_and_ties():
    return [
        reg("ONE", "Only", "MOON", 12, 7, 33),
        "PROBE ONE",
        "INSPECT ONE",
        "REPORT",
    ] + tie_catalogue() + [
        "FILTER sort=orbit",
        "FILTER sort=hazard desc=1",
        "LEADERBOARD 3",
        "REMOVE ONE",
        "PROBE ONE",
        "EXIT",
    ]


def case_cf_early_exits():
    return [
        "REPORT",
        "",
        "EXIT",
        "REGISTER LATE Late PLANET 9 9 9",
        "QUIT",
        "REGISTER LATE2 Late2 PLANET 9 9 9",
        "FILTER sort=id",
    ]


def case_cf_loop_continue_break():
    return catalogue() + [
        "PROBE SUN BAD1 TERRA NOPE",
        "PROBE LOWER CASE IDS",
        "UPDATE LUNA name Selene",
        "UPDATE LUNA hazard 74",
        "UPDATE LUNA hazard 75",
        "FILTER min_hazard=75 sort=id limit=2",
        "LEADERBOARD 1 kind=MOON",
        "EXIT",
        "REPORT",
    ]


def case_err_syntax_args():
    return catalogue() + [
        "REGISTER",
        "REGISTER A",
        "REGISTER OK Name PLANET",
        "UPDATE TERRA",
        "UPDATE TERRA hazard",
        "QUIZ TERRA 5",
        "QUIZ TERRA five 10",
        "FILTER sort",
        "FILTER kind",
        "FILTER sort=weights",
        "LEADERBOARD",
        "LEADERBOARD 0",
        "LEADERBOARD 26",
        "LEADERBOARD 2 kind=",
        "ROLLBACK",
        "ROLLBACK 0",
        "REPORT extra",
        "inspect TERRA",
        "EXIT",
    ]


def case_err_domain_recovery():
    return catalogue() + [
        "REGISTER SUN Twin STAR 5 5 5",
        "UPDATE NOPE hazard 50",
        "UPDATE TERRA strength 50",
        "UPDATE TERRA hazard 101",
        "REGISTER bad Bad PLANET 1 1 1",
        "REGISTER TERRA Earth PLANET 100 10000 45",
        "REGISTER PLUTO Pluto PLANET 3950 220 7",
        "REGISTER OK_B Body PLANET 10 10 10",
        "QUIZ OK_B 3 2",
        "QUIZ NOPE 1 1",
        "REGISTER MARS Ares MOON 152 1070 38",
        "UPDATE TERRA hazard 88",
        "FILTER kind=PLANET sort=mass",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ]


def case_stress_scale(rng):
    lines = []
    for i in range(120):
        body_id = "S%03d" % i
        kind = KINDS[i % len(KINDS)]
        lines.append(reg(body_id, "Name%d" % i, kind,
                         rng.randint(0, 100000), rng.randint(1, 1000000),
                         rng.randint(0, 100)))
    for i in range(480):
        body_id = "S%03d" % rng.randint(0, 119)
        phase = i % 8
        if phase == 0:
            lines.append("UPDATE %s hazard %d" % (body_id, rng.randint(0, 100)))
        elif phase == 1:
            lines.append("INSPECT %s" % body_id)
        elif phase == 2:
            lines.append("QUIZ %s %d %d" % (body_id, rng.randint(0, 900), 900))
        elif phase == 3:
            lines.append("FILTER kind=%s sort=hazard desc=1 limit=5"
                         % KINDS[rng.randint(0, 5)])
        elif phase == 4:
            lines.append("LEADERBOARD 7")
        elif phase == 5:
            lines.append("REPORT")
        elif phase == 6:
            lines.append("ROLLBACK %d" % rng.randint(1, 3))
        else:
            lines.append("PROBE %s S%03d" % (body_id, rng.randint(0, 119)))
    lines.append("EXIT")
    return lines


def case_stress_churn(rng):
    lines = []
    for i in range(40):
        body_id = "C%03d" % i
        lines.append(reg(body_id, "Churn%d" % i, KINDS[i % 6],
                         rng.randint(0, 50000), rng.randint(1, 500000),
                         rng.randint(0, 100)))
    for i in range(460):
        body_id = "C%03d" % rng.randint(0, 39)
        phase = i % 6
        if phase == 0:
            lines.append("UPDATE %s orbit %d" % (body_id, rng.randint(0, 100000)))
        elif phase == 1:
            lines.append("REMOVE %s" % body_id)
        elif phase == 2:
            lines.append("ROLLBACK %d" % rng.randint(1, 2))
        elif phase == 3:
            lines.append(reg("N%03d" % (i % 20), "New%d" % (i % 20),
                             KINDS[rng.randint(0, 5)], rng.randint(0, 30000),
                             rng.randint(1, 300000), rng.randint(0, 100)))
        elif phase == 4:
            lines.append("FILTER kind=%s sort=mass limit=3" % KINDS[rng.randint(0, 5)])
        else:
            lines.append("LEADERBOARD %d" % rng.randint(1, 10))
    lines.append("EXIT")
    return lines


CASES_SPEC = [
    ("01_smoke_basic", "smoke", case_smoke_basic, "Basic register, report, inspect, filter."),
    ("02_smoke_workflow", "smoke", case_smoke_workflow, "Quiz, update, probe, remove, rollback."),
    ("03_func_register_probe", "functional", case_func_register_probe, "Register plus probe/inspect depth."),
    ("04_func_update_channels", "functional", case_func_update_channels, "All five mutable update channels."),
    ("05_func_remove_counts", "functional", case_func_remove_counts, "Remove and aggregate counter decay."),
    ("06_func_filter_sort", "functional", case_func_filter_sort, "Filter predicates and sort directions."),
    ("07_func_leaderboard_ties", "functional", case_func_leaderboard_ties, "Leaderboard score ties and id break."),
    ("08_func_quiz_bands", "functional", case_func_quiz_bands, "Quiz basis-points across grade bands."),
    ("09_func_rollback_chain", "functional", case_func_rollback_chain, "Layered rollback of add/update/delete."),
    ("10_func_cross_state", "functional", case_func_cross_state, "Cross-command state coherence."),
    ("11_edge_empty", "boundary", case_edge_empty, "Empty catalogue queries and empty rollback."),
    ("12_edge_thresholds", "boundary", case_edge_thresholds, "Exact < vs <= vs == tier sweeps."),
    ("13_edge_zero_neg_extremes", "boundary", case_edge_zero_neg_extremes, "Zero, negative and max extremes."),
    ("14_edge_single_and_ties", "boundary", case_edge_single_and_ties, "Single member and tie-break ordering."),
    ("15_cf_early_exits", "control_flow", case_cf_early_exits, "EXIT/QUIT short circuit mid stream."),
    ("16_cf_loop_continue_break", "control_flow", case_cf_loop_continue_break, "Per-token continue after bad ids."),
    ("17_err_syntax_args", "error_handling", case_err_syntax_args, "Arity, type and range rejections."),
    ("18_err_domain_recovery", "error_handling", case_err_domain_recovery, "Domain errors then valid recovery."),
    ("19_stress_scale", "stress", "scale", "600 deterministic commands over 120 bodies."),
    ("20_stress_adversarial_churn", "stress", "churn", "500 interleaved churn and rollback cycles."),
]


def build_case(name, factory, rng):
    """Build one case input text from a factory callable or tag string."""
    if factory == "scale":
        lines = case_stress_scale(rng)
    elif factory == "churn":
        lines = case_stress_churn(rng)
    else:
        lines = factory()
    return "\n".join(lines) + "\n"


def main():
    """Write every case input plus the manifest JSON."""
    rng = random.Random(7777)
    os.makedirs(CASES, exist_ok=True)
    cases = []
    for cid, tag, factory, desc in CASES_SPEC:
        text = build_case(cid, factory, rng)
        path = os.path.join(CASES, cid + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        cases.append({
            "id": cid,
            "tag": tag,
            "in_file": "cases/" + cid + ".in",
            "out_file": "cases/" + cid + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": desc,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p250_space_explorator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
