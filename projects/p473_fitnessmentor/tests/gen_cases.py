"""Deterministic semantic-preservation case generator for p473_fitnessmentor."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")

CASES = []


def add_case(cid, tag, desc, lines):
    """Register one text case built from the given command lines."""
    if isinstance(lines, str):
        body = lines
    else:
        body = "\n".join(lines)
        if body:
            body += "\n"
    CASES.append({
        "id": cid,
        "tag": tag,
        "description": desc,
        "body": body,
    })


def build_manual_cases():
    """Hand authored cases covering every command and every guard."""
    add_case("01_smoke_basic", "smoke", "library plus plan on one member", [
        "ADD E1 Press push none 20 3",
        "ADD E2 Row pull dumbbell 30 2",
        "ADD E3 Plank core none 15 2",
        "USER U1 Ana strength 2 dumbbell",
        "AVAIL U1 60",
        "PLAN U1",
        "STATS U1",
    ])
    add_case("02_smoke_workflow", "smoke", "two members log rank stats workflow", [
        "ADD E1 Press push none 20 3",
        "ADD E2 Row pull dumbbell 30 2",
        "ADD E3 Jog cardio none 40 2",
        "USER U1 Ana endurance 2 dumbbell",
        "USER U2 Bo strength 4 none",
        "AVAIL U1 90",
        "AVAIL U2 45",
        "PLAN U1",
        "PLAN U2",
        "LOG U1 E3 40 5",
        "LOG U1 E1 20 7",
        "LOG U2 E2 30 4",
        "STATS U1",
        "RANK U1 3",
        "STATS *",
    ])
    add_case("03_func_add_del", "functional", "create duplicate delete and in-use guard", [
        "ADD E1 Squat legs none 30 4",
        "ADD E1 Duplicate legs none 20 3",
        "ADD E2 Plank core none 15 2",
        "ADD E3 Sprint cardio none 25 4",
        "DEL E3",
        "DEL E3",
        "DEL E9",
        "USER U1 Ana strength 3 none",
        "LOG U1 E1 30 7",
        "DEL E1",
        "DEL E2",
        "STATS *",
    ])
    add_case("04_func_user_avail", "functional", "member creation and budget updates", [
        "USER U1 Ana strength 3 none",
        "USER U2 Bo endurance 2 dumbbell,band",
        "USER U1 Dup strength 1 none",
        "AVAIL U1 30",
        "AVAIL U1 60",
        "AVAIL U9 30",
        "AVAIL U1 4",
        "AVAIL U1 241",
        "USER U3 Cy weightloss 6 none",
        "USER U4 Di mobility 1 machine,none",
        "PLAN U1",
        "STATS U4",
    ])
    add_case("05_func_plan_diversity", "functional", "diversity pass then fill pass", [
        "ADD A1 Bench push dumbbell 25 3",
        "ADD A2 Fly push band 20 2",
        "ADD A3 Row pull dumbbell 30 3",
        "ADD A4 Curl pull band 15 2",
        "ADD A5 Squat legs none 40 4",
        "ADD A6 Plank core none 12 2",
        "ADD A7 Jog cardio none 35 2",
        "USER U1 Ana strength 3 dumbbell",
        "AVAIL U1 200",
        "PLAN U1",
        "RANK U1 7",
    ])
    add_case("06_func_plan_budget", "functional", "small budget truncates the plan", [
        "ADD A1 Bench push dumbbell 25 3",
        "ADD A2 Row pull dumbbell 30 3",
        "ADD A3 Squat legs none 40 4",
        "ADD A4 Plank core none 12 2",
        "USER U1 Ana strength 3 dumbbell",
        "AVAIL U1 60",
        "PLAN U1",
        "AVAIL U1 120",
        "PLAN U1",
        "AVAIL U1 5",
        "PLAN U1",
    ])
    add_case("07_func_log_stats", "functional", "aggregate totals averages and top muscle", [
        "ADD E1 Bench push none 20 3",
        "ADD E2 Row pull none 30 2",
        "ADD E3 Plank core none 10 1",
        "ADD E4 Jog cardio none 45 3",
        "USER U1 Ana strength 2 none",
        "USER U2 Bo mobility 3 none",
        "LOG U1 E1 20 6",
        "LOG U1 E1 25 8",
        "LOG U1 E2 30 5",
        "LOG U1 E3 10 9",
        "LOG U2 E4 45 4",
        "LOG U2 E3 12 6",
        "LOG U2 E2 28 3",
        "STATS U1",
        "STATS U2",
        "STATS *",
    ])
    add_case("08_func_rank_ties", "functional", "score ties resolve by ascending id", [
        "ADD B2 Press push none 20 2",
        "ADD B1 Press push none 20 2",
        "ADD B3 Press push none 20 2",
        "ADD B4 Row pull none 20 3",
        "ADD B5 Legs legs band 20 2",
        "USER U1 Ana strength 2 none",
        "RANK U1 20",
        "RANK U1 2",
        "RANK U1 0",
    ])
    add_case("09_func_undo_chain", "functional", "four mutations rolled back in order", [
        "ADD E1 Press push none 20 3",
        "USER U1 Ana strength 2 none",
        "AVAIL U1 90",
        "LOG U1 E1 20 6",
        "STATS U1",
        "UNDO",
        "STATS U1",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "STATS *",
    ])
    add_case("10_func_cross_state", "functional", "delete guard interacts with undo", [
        "ADD E1 Press push none 20 3",
        "ADD E2 Row pull none 30 2",
        "USER U1 Ana strength 2 none",
        "LOG U1 E1 20 6",
        "DEL E1",
        "UNDO",
        "DEL E1",
        "UNDO",
        "UNDO",
        "STATS *",
        "DEL E2",
        "ADD E3 Plank core none 15 1",
        "STATS *",
    ])
    add_case("11_edge_empty", "boundary", "empty and whitespace only input", "\n   \n\t\n \n\n")
    add_case("12_edge_thresholds", "boundary", "exact inclusive range boundaries", [
        "ADD T1 Low legs none 4 1",
        "ADD T2 Low legs none 5 1",
        "ADD T3 High legs none 90 5",
        "ADD T4 High legs none 91 5",
        "ADD T5 Zero legs none 20 0",
        "ADD T6 One legs none 20 1",
        "ADD T7 Five legs none 20 5",
        "ADD T8 Six legs none 20 6",
        "USER U1 Ana strength 0 none",
        "USER U2 Ana strength 1 none",
        "USER U3 Ana strength 5 none",
        "USER U4 Ana strength 6 none",
        "AVAIL U2 4",
        "AVAIL U2 5",
        "AVAIL U2 240",
        "AVAIL U2 241",
        "LOG U2 T2 0 5",
        "LOG U2 T2 1 1",
        "LOG U2 T2 180 10",
        "LOG U2 T2 181 11",
        "LOG U2 T2 180 0",
        "RANK U2 0",
        "RANK U2 1",
        "RANK U2 20",
        "RANK U2 21",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "signed zero and oversized numbers", [
        "ADD Z1 A legs none 0 0",
        "ADD Z2 A legs none -5 -1",
        "ADD Z3 A legs none +5 +1",
        "ADD Z4 A legs none 00030 0003",
        "ADD Z5 A legs none 999999999999 1",
        "ADD Z6 A legs none - 1",
        "ADD Z7 A legs none 5 x",
        "USER U1 Ana strength -2 none",
        "USER U2 Ana strength +3 none",
        "USER U3 Ana strength 999999999999 none",
        "LOG U2 Z3 -1 3",
        "LOG U2 Z3 10 -3",
        "STATS U2",
        "STATS *",
    ])
    add_case("14_edge_single_and_ties", "boundary", "single entity library and exact budget", [
        "ADD S1 Solo push none 5 1",
        "USER U1 Ana strength 1 none",
        "AVAIL U1 5",
        "PLAN U1",
        "RANK U1 20",
        "STATS U1",
        "LOG U1 S1 1 1",
        "STATS U1",
        "AVAIL U1 4",
        "PLAN U1",
    ])
    add_case("15_cf_early_exits", "control_flow", "guard clauses and QUIT short circuit", [
        "BOGUS one two",
        "ADD",
        "ADD E1 Press push none 20 3",
        "STATS *",
        "QUIT",
        "ADD E2 Row pull none 30 2",
        "STATS *",
        "UNDO",
    ])
    add_case("16_cf_loop_continue_break", "control_flow", "fill loop stops when nothing fits", [
        "USER U1 Ana strength 2 none",
        "AVAIL U1 240",
        "PLAN U1",
        "ADD L1 A push none 90 3",
        "ADD L2 B pull none 90 3",
        "ADD L3 C legs none 90 3",
        "ADD L4 D core none 90 3",
        "ADD L5 E cardio none 90 3",
        "ADD L6 F push none 10 3",
        "AVAIL U1 5",
        "PLAN U1",
        "AVAIL U1 240",
        "PLAN U1",
        "AVAIL U1 190",
        "PLAN U1",
        "RANK U1 3",
    ])
    add_case("17_err_syntax_args", "error_handling", "arity errors followed by recovery", [
        "ADD E1 Press push none 20",
        "ADD E1 Press push none 20 3 extra",
        "USER U1 Ana strength",
        "USER U1 Ana strength 2 none extra",
        "AVAIL U1",
        "AVAIL U1 30 4",
        "LOG U1 E1 20",
        "LOG U1 E1 20 5 6",
        "RANK U1",
        "STATS",
        "STATS U1 extra",
        "UNDO now",
        "ADD E1 Press push none 20 3",
        "USER U1 Ana strength 2 none",
        "AVAIL U1 30",
        "LOG U1 E1 20 5",
        "STATS U1",
    ])
    add_case("18_err_domain_recovery", "error_handling", "bad domains then valid recovery", [
        "ADD X1 Nam arm none 20 3",
        "ADD X2 Nam push bar 20 3",
        "ADD X3 Nam push none 20 3",
        "ADD X3 Other push none 20 3",
        "USER Q1 Ana bulk 3 none",
        "USER Q1 Ana strength 9 none",
        "USER Q1 Ana strength 3 none",
        "USER Q1 Ana strength 3 none",
        "USER Q2 Bo strength 2 none,none",
        "USER Q2 Bo strength 2 dumbbell,band",
        "AVAIL Q9 30",
        "AVAIL Q2 30",
        "LOG Q9 X3 10 5",
        "LOG Q2 X9 10 5",
        "LOG Q2 X3 10 5",
        "PLAN Q1",
        "PLAN Q2",
        "RANK Q2 5",
        "STATS Q2",
    ])
    add_case("21_func_global_stats", "functional", "global counters with rollback", [
        "ADD G1 A push none 20 3",
        "ADD G2 B pull none 30 4",
        "USER U1 Ana strength 2 none",
        "USER U2 Bo endurance 3 none",
        "LOG U1 G1 20 5",
        "LOG U2 G2 30 6",
        "LOG U2 G1 15 8",
        "STATS *",
        "DEL G1",
        "UNDO",
        "DEL G2",
        "STATS *",
        "UNDO",
        "UNDO",
        "STATS *",
        "STATS U2",
    ])
    add_case("22_edge_equip_lists", "boundary", "equipment list grammar variants", [
        "USER A1 Ana strength 2 none",
        "USER A2 Bo strength 2 dumbbell,band",
        "USER A3 Cy strength 2 machine,none",
        "USER A4 Di strength 2 dumbbell,dumbbell",
        "USER A5 Ed strength 2 dumbbell,machine,band",
        "USER A6 Fi strength 2 /",
        "USER A7 Gi strength 2 dumbbell,,",
        "ADD Q1 Press push dumbbell 20 2",
        "ADD Q2 Row pull band 20 2",
        "ADD Q3 Leg legs machine 20 2",
        "ADD Q4 Core core none 20 2",
        "RANK A2 4",
        "RANK A3 4",
        "RANK A4 4",
        "PLAN A2",
        "STATS A2",
    ])


def stress_scale(seed):
    """620 mixed valid and invalid commands exercising every verb."""
    rnd = random.Random(seed)
    lines = []
    muscles = ["push", "pull", "legs", "core", "cardio"]
    equips = ["none", "dumbbell", "band", "machine"]
    goals = ["strength", "endurance", "weightloss", "mobility"]
    ex_ids = []
    for i in range(60):
        ex_id = "X%03d" % (i + 1)
        ex_ids.append(ex_id)
        minutes = 5 + (i * 7) % 86
        lines.append("ADD %s N%d %s %s %d %d" % (
            ex_id, i % 9, muscles[i % 5], equips[i % 4], minutes, 1 + i % 5))
    members = []
    for i in range(8):
        member_id = "M%02d" % (i + 1)
        members.append(member_id)
        gear = equips[i % 4]
        if i % 3 == 0:
            gear = "dumbbell,band"
        lines.append("USER %s P%d %s %d %s" % (
            member_id, i, goals[i % 4], 1 + i % 5, gear))
        lines.append("AVAIL %s %d" % (member_id, 30 + (i * 37) % 200))
    while len(lines) < 620:
        roll = rnd.randint(0, 11)
        member_id = members[rnd.randint(0, len(members) - 1)]
        ex_id = ex_ids[rnd.randint(0, len(ex_ids) - 1)]
        if roll == 0:
            lines.append("LOG %s %s %d %d" % (
                member_id, ex_id, 1 + rnd.randint(0, 179), 1 + rnd.randint(0, 9)))
        elif roll == 1:
            lines.append("PLAN %s" % member_id)
        elif roll == 2:
            lines.append("RANK %s %d" % (member_id, 1 + rnd.randint(0, 20)))
        elif roll == 3:
            lines.append("STATS %s" % member_id)
        elif roll == 4:
            lines.append("STATS *")
        elif roll == 5:
            lines.append("DEL %s" % ex_id)
        elif roll == 6:
            lines.append("UNDO")
        elif roll == 7:
            lines.append("AVAIL %s %d" % (member_id, 5 + rnd.randint(0, 235)))
        elif roll == 8:
            lines.append("ADD Y%03d Dyn%d %s %s %d %d" % (
                rnd.randint(0, 40), rnd.randint(0, 40), muscles[rnd.randint(0, 4)],
                equips[rnd.randint(0, 3)], 5 + rnd.randint(0, 85), 1 + rnd.randint(0, 4)))
        elif roll == 9:
            lines.append("LOG %s %s %d %d" % (member_id, ex_ids[rnd.randint(0, 5)], 300, 20))
        elif roll == 10:
            lines.append("BOGUS %d" % rnd.randint(0, 9))
        else:
            lines.append("RANK %s %d" % (member_id, rnd.randint(0, 30)))
    lines.append("STATS *")
    return lines


def stress_churn(seed):
    """Interleaved add/update/log/delete/undo churn on a tiny library."""
    rnd = random.Random(seed)
    lines = [
        "ADD C1 Press push none 20 3",
        "ADD C2 Row pull dumbbell 30 2",
        "ADD C3 Squat legs band 40 4",
        "ADD C4 Plank core none 15 2",
        "ADD C5 Jog cardio machine 25 3",
        "USER U1 Ana strength 3 dumbbell,band",
        "USER U2 Bo weightloss 2 none",
        "AVAIL U1 120",
        "AVAIL U2 60",
    ]
    ex_ids = ["C1", "C2", "C3", "C4", "C5"]
    members = ["U1", "U2"]
    counter = 0
    while len(lines) < 380:
        roll = rnd.randint(0, 9)
        ex_id = ex_ids[rnd.randint(0, len(ex_ids) - 1)]
        member_id = members[rnd.randint(0, len(members) - 1)]
        if roll == 0:
            counter += 1
            new_id = "D%02d" % counter
            ex_ids.append(new_id)
            lines.append("ADD %s T%d %s none %d %d" % (
                new_id, counter, ["push", "pull", "legs", "core", "cardio"][counter % 5],
                10 + counter % 70, 1 + counter % 5))
        elif roll == 1:
            lines.append("LOG %s %s %d %d" % (member_id, ex_id, 5 + rnd.randint(0, 60), 1 + rnd.randint(0, 9)))
        elif roll == 2:
            lines.append("UNDO")
        elif roll == 3:
            lines.append("DEL %s" % ex_id)
        elif roll == 4:
            lines.append("PLAN %s" % member_id)
        elif roll == 5:
            lines.append("STATS %s" % member_id)
        elif roll == 6:
            lines.append("RANK %s %d" % (member_id, 1 + rnd.randint(0, 8)))
        elif roll == 7:
            lines.append("AVAIL %s %d" % (member_id, 5 + rnd.randint(0, 235)))
        elif roll == 8:
            lines.append("LOG %s ZZ 10 5" % member_id)
        else:
            lines.append("DEL D%02d" % rnd.randint(1, counter + 1))
    lines.append("STATS *")
    return lines


def write_all():
    """Emit every .in file and the manifest."""
    build_manual_cases()
    add_case("19_stress_scale", "stress", "620 command scale sweep", stress_scale(2026))
    add_case("20_stress_adversarial_churn", "stress", "interleaved churn with rollbacks", stress_churn(473))
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for case in CASES:
        in_name = case["id"] + ".in"
        in_path = os.path.join(CASES_DIR, in_name)
        with open(in_path, "w") as handle:
            handle.write(case["body"])
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p473_fitnessmentor",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(MANIFEST, "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return len(entries)


if __name__ == "__main__":
    total = write_all()
    print("generated %d cases" % total)
