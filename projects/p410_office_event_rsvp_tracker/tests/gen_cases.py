#!/usr/bin/env python3
"""Deterministic generator for the 20-case RSVP semantic preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def add(case_id, tag, description, lines):
    CASES.append(
        {
            "id": case_id,
            "tag": tag,
            "in_file": "cases/%s.in" % case_id,
            "out_file": "cases/%s.out" % case_id,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
            "lines": lines,
        }
    )


def smoke_basic():
    lines = [
        "EVENT e1 launch 10 100",
        "INVITE e1 ada 1",
        "INVITE e1 ben 2",
        "INVITE e1 cy 3",
        "RSVP e1 ada YES 2 110",
        "RSVP e1 ben MAYBE 1 111",
        "LIST e1",
        "STATS e1",
        "RANK e1 2",
        "CAL 0 200",
        "QUIT",
    ]
    add("01_smoke_basic", "smoke", "Create event, invite, one RSVP each and report", lines)


def smoke_workflow():
    lines = [
        "EVENT kickoff kickoff 12 400",
        "EVENT retro retro 6 700",
        "INVITE kickoff anna 1",
        "INVITE kickoff brad 2",
        "INVITE kickoff chen 3",
        "INVITE retro anna 2",
        "RSVP kickoff anna YES 3 410",
        "RSVP kickoff brad YES 1 412",
        "RSVP kickoff chen NO 2 415",
        "RSVP retro anna MAYBE 2 705",
        "STATS kickoff",
        "RANK kickoff 5",
        "LIST kickoff YES",
        "UNDO 1",
        "STATS kickoff",
        "CAL 300 800",
        "QUIT",
    ]
    add("02_smoke_workflow", "smoke", "Two-event workflow with ranking and a single undo", lines)


def func_event_lifecycle():
    lines = [
        "EVENT ev_alpha offsite 12 300",
        "EVENT ev_alpha offsite2 8 350",
        "EVENT ev_beta party 0 300",
        "EVENT ev_beta party 501 300",
        "EVENT ev-beta party 5 300",
        "EVENT ev_beta all_hands 20 300",
        "EVENT ev_gamma g 5 1000001",
        "EVENT ev_delta d 5 999999",
        "EVENT ev_delta d2 6 999999",
        "CAL 0 1000000",
        "CAL 300 300",
        "CAL 301 998",
        "STATS ev_beta",
        "QUIT",
    ]
    add("03_func_event_lifecycle", "functional", "EVENT validation, duplicates and CAL ordering", lines)


def func_invite_roster():
    lines = [
        "EVENT team_all_hands allhands 30 500",
        "INVITE team_all_hands ada 1",
        "INVITE team_all_hands bob 2",
        "INVITE team_all_hands cy 3",
        "INVITE team_all_hands ada 1",
        "INVITE team_all_hands dee 0",
        "INVITE team_all_hands eve-bad 1",
        "INVITE no_such zed 2",
        "INVITE team_all_hands zed 2",
        "INVITE team_all_hands yan 4",
        "INVITE team_all_hands frank 1",
        "LIST team_all_hands",
        "LIST team_all_hands PENDING",
        "RSVP team_all_hands ada YES 2 510",
        "LIST team_all_hands PENDING",
        "QUIT",
    ]
    add("04_func_invite_roster", "functional", "Tier validation, duplicate roster entries, pending filter", lines)


def func_rsvp_transitions():
    lines = [
        "EVENT summit summit 8 100",
        "INVITE summit kim 1",
        "INVITE summit lee 2",
        "RSVP summit kim YES 2 110",
        "RSVP summit lee NO 3 111",
        "RSVP summit kim MAYBE 5 120",
        "RSVP summit kim NO 1 130",
        "RSVP summit lee YES 4 140",
        "LIST summit",
        "STATS summit",
        "RSVP summit kim YES 0 150",
        "RSVP summit kim YES 21 150",
        "RSVP summit kim ABSENT 2 150",
        "RSVP ghost x YES 1 150",
        "RSVP summit nobody YES 1 150",
        "RSVP summit lee YES 2 1000000",
        "STATS summit",
        "QUIT",
    ]
    add("05_func_rsvp_transitions", "functional", "Status overwrite chain, NO forces party zero, error guards", lines)


def func_undo_replay():
    lines = [
        "EVENT u1 u 10 10",
        "INVITE u1 a 1",
        "INVITE u1 b 2",
        "RSVP u1 a YES 3 20",
        "RSVP u1 b YES 2 21",
        "STATS u1",
        "UNDO 1",
        "STATS u1",
        "UNDO 2",
        "LIST u1",
        "UNDO 10",
        "CAL 0 100",
        "UNDO 1",
        "UNDO 0",
        "UNDO abc",
        "UNDO 51",
        "UNDO 2 3",
        "QUIT",
    ]
    add("06_func_undo_replay", "functional", "Journal rollback across RSVP, INVITE and EVENT actions", lines)


def func_list_filters():
    lines = [
        "EVENT mix mixer 20 50",
        "INVITE mix zed 3",
        "INVITE mix amy 1",
        "INVITE mix Bob 2",
        "INVITE mix b0b 1",
        "INVITE mix x_1 2",
        "INVITE mix g10 3",
        "INVITE mix g2 1",
        "RSVP mix zed YES 2 55",
        "RSVP mix amy NO 1 56",
        "RSVP mix Bob MAYBE 4 57",
        "RSVP mix b0b YES 1 58",
        "RSVP mix x_1 NO 3 59",
        "LIST mix",
        "LIST mix YES",
        "LIST mix NO",
        "LIST mix MAYBE",
        "LIST mix PENDING",
        "LIST mix BAD",
        "LIST mix YES extra",
        "QUIT",
    ]
    add("07_func_list_filters", "functional", "ASCII roster ordering and per-status filtering", lines)


def func_rank_ties():
    lines = [
        "EVENT r1 review 20 100",
        "INVITE r1 alex 1",
        "INVITE r1 bella 2",
        "INVITE r1 cara 3",
        "INVITE r1 dana 2",
        "INVITE r1 eli 1",
        "INVITE r1 fay 3",
        "RSVP r1 alex YES 3 101",
        "RSVP r1 bella YES 4 102",
        "RSVP r1 cara YES 4 103",
        "RSVP r1 dana YES 4 104",
        "RSVP r1 eli YES 2 105",
        "RSVP r1 fay YES 3 106",
        "RANK r1 50",
        "RANK r1 3",
        "RANK r1 1",
        "EVENT r2 empty 5 200",
        "RANK r2 5",
        "INVITE r2 gus 1",
        "RSVP r2 gus MAYBE 4 210",
        "RANK r2 2",
        "QUIT",
    ]
    add("08_func_rank_ties", "functional", "Multi-key ranking with party, tier and id tie breaks", lines)


def func_stats_aggregates():
    lines = [
        "EVENT s1 seven 7 100",
        "INVITE s1 a 1",
        "INVITE s1 b 2",
        "INVITE s1 c 3",
        "INVITE s1 d 1",
        "INVITE s1 e 2",
        "RSVP s1 a YES 4 110",
        "RSVP s1 b YES 4 111",
        "RSVP s1 c YES 2 112",
        "RSVP s1 d NO 5 113",
        "RSVP s1 e MAYBE 3 114",
        "STATS s1",
        "EVENT s2 big 500 300",
        "INVITE s2 lone 1",
        "RSVP s2 lone YES 1 310",
        "STATS s2",
        "EVENT s3 none 9 400",
        "STATS s3",
        "EVENT s4 exact 6 500",
        "INVITE s4 p 1",
        "INVITE s4 q 1",
        "RSVP s4 p YES 6 510",
        "RSVP s4 q YES 0 511",
        "STATS s4",
        "QUIT",
    ]
    add("09_func_stats_aggregates", "functional", "Floor basis-point math, empty stats and exact capacity", lines)


def func_calendar_window():
    lines = [
        "EVENT c_zero zero 4 0",
        "EVENT c_a alpha 5 50",
        "EVENT c_b beta 6 50",
        "EVENT c_c gamma 7 100",
        "EVENT c_z omega 3 1000000",
        "INVITE c_a g1 1",
        "RSVP c_a g1 YES 3 60",
        "INVITE c_b g2 2",
        "RSVP c_b g2 NO 1 70",
        "INVITE c_z g3 1",
        "RSVP c_z g3 YES 2 900",
        "CAL 0 0",
        "CAL 50 50",
        "CAL 49 50",
        "CAL 51 99",
        "CAL 0 1000000",
        "CAL 1000 999999",
        "CAL 50 49",
        "CAL -1 10",
        "QUIT",
    ]
    add("10_func_calendar_window", "functional", "Inclusive calendar windows, ties and empty results", lines)


def edge_empty():
    lines = ["", "   ", "\t", "   \r", "", "QUIT", "EVENT never x 1 0"]
    add("11_edge_empty", "boundary", "Blank and whitespace-only input before QUIT", lines)


def edge_thresholds():
    lines = [
        "EVENT t_min m 1 0",
        "EVENT t_max m 500 1000000",
        "EVENT t_bad0 m 0 0",
        "EVENT t_bad1 m 501 0",
        "EVENT t_bad2 m 5 1000001",
        "INVITE t_min a 1",
        "INVITE t_min b 3",
        "INVITE t_min c 0",
        "INVITE t_min d 4",
        "RSVP t_min a YES 1 0",
        "RSVP t_min b YES 20 1000000",
        "RSVP t_min a YES 0 1",
        "RSVP t_min a YES 21 1",
        "RANK t_min 1",
        "RANK t_min 50",
        "RANK t_min 0",
        "RANK t_min 51",
        "UNDO 1",
        "UNDO 50",
        "UNDO 0",
        "UNDO 51",
        "STATS t_min",
        "STATS t_max",
        "CAL 0 1000000",
        "QUIT",
    ]
    add("12_edge_thresholds", "boundary", "Inclusive and just-outside numeric thresholds", lines)


def edge_zero_neg():
    lines = [
        "EVENT z0 z 5 0",
        "EVENT z1 z 005 000",
        "EVENT z2 z -0 0",
        "EVENT z3 z -5 0",
        "EVENT z4 z +5 0",
        "INVITE z0 g 1",
        "RSVP z0 g YES 1 -0",
        "RSVP z0 g YES 1 -5",
        "RSVP z0 g YES 0 5",
        "RSVP z0 g YES -1 5",
        "RSVP z0 g NO 1 0",
        "STATS z0",
        "RSVP z0 g YES 2 999",
        "STATS z0",
        "LIST z0",
        "QUIT",
    ]
    add("13_edge_zero_neg_extremes", "boundary", "Signed zero, negative and leading-zero integer forms", lines)


def edge_single_ties():
    lines = [
        "EVENT one solo 1 7",
        "INVITE one only 1",
        "LIST one",
        "STATS one",
        "RANK one 1",
        "RSVP one only YES 1 8",
        "STATS one",
        "RANK one 1",
        "EVENT ties tied 10 9",
        "INVITE ties g1 2",
        "INVITE ties g2 2",
        "INVITE ties g3 2",
        "RSVP ties g1 YES 5 10",
        "RSVP ties g2 YES 5 10",
        "RSVP ties g3 YES 5 10",
        "RANK ties 2",
        "RANK ties 50",
        "LIST ties YES",
        "QUIT",
    ]
    add("14_edge_single_and_ties", "boundary", "Single guest event plus fully tied ranking", lines)


def cf_early_exits():
    lines = [
        "LIST missing",
        "STATS missing",
        "UNKNOWN thing",
        "EVENT q quick 4 10",
        "INVITE q a 1",
        "RSVP q a YES 2 20",
        "LIST q",
        "STATS q",
        "QUIT",
        "EVENT after_stop x 1 0",
        "BADLINE",
    ]
    add("15_cf_early_exits", "control_flow", "Guard clauses then QUIT short circuit of trailing lines", lines)


def cf_loop_continue_break():
    lines = [
        "EVENT l1 loop 9 10",
        "EVENT l2 loop 9 20",
        "EVENT l3 loop 9 30",
        "INVITE l1 a 1",
        "INVITE l1 bad-token 1",
        "INVITE l2 b 2",
        "INVITE l2 b 2",
        "INVITE l3 c 3",
        "INVITE l3 d 3",
        "RSVP l1 a YES 4 11",
        "RSVP l2 b NO 9 21",
        "RSVP l3 c MAYBE 2 31",
        "RSVP l3 d YES 7 32",
        "LIST l1 NO",
        "LIST l2 PENDING",
        "LIST l3 YES",
        "CAL 0 5",
        "CAL 25 35",
        "STATS l3",
        "UNDO 3",
        "LIST l3",
        "QUIT",
    ]
    add("16_cf_loop_continue_break", "control_flow", "Alternating guards, empty filters and mixed rollback", lines)


def err_syntax_args():
    lines = [
        "EVENT",
        "EVENT only_id",
        "EVENT e name 5",
        "EVENT e name 5 6 7",
        "INVITE e",
        "INVITE e g",
        "RSVP e g YES 1",
        "RSVP e g YES 1 2 3",
        "UNDO",
        "UNDO 1 2",
        "LIST",
        "RANK e",
        "RANK e 2 3",
        "STATS",
        "STATS e extra",
        "CAL 5",
        "CAL 5 6 7",
        "event e x 5 0",
        "Event e x 5 0",
        "HELLO",
        "QUIT",
    ]
    add("17_err_syntax_args", "error_handling", "Arity, unknown command and case-sensitive keyword errors", lines)


def err_domain_recovery():
    lines = [
        "RSVP nowhere g YES 1 1",
        "INVITE nowhere g 1",
        "EVENT d1 demo 3 10",
        "INVITE d1 g 1",
        "INVITE d1 g 2",
        "RSVP d1 ghost YES 1 11",
        "EVENT d1 demo2 3 12",
        "RSVP d1 g YES 2 13",
        "STATS d1",
        "UNDO 1",
        "STATS d1",
        "INVITE d1 h 3",
        "RSVP d1 h NO 5 14",
        "LIST d1",
        "UNDO 2",
        "LIST d1",
        "CAL 0 20",
        "QUIT",
    ]
    add("18_err_domain_recovery", "error_handling", "Domain errors followed by valid recovery commands", lines)


def stress_scale():
    rng = random.Random(2026)
    lines = []
    statuses = ["YES", "NO", "MAYBE"]
    for i in range(30):
        eid = "ev%02d" % i
        lines.append("EVENT %s meet_%d %d %d" % (eid, i, 6 + (i % 19), 100 + i * 7))
        lines.append("INVITE %s g00 1" % eid)
        for j in range(10):
            lines.append("INVITE %s g%02d %d" % (eid, j, 1 + (j % 3)))
    for i in range(30):
        eid = "ev%02d" % i
        for j in range(8):
            status = statuses[(i + j) % 3]
            lines.append(
                "RSVP %s g%02d %s %d %d"
                % (eid, j, status, 1 + rng.randrange(5), 100 + rng.randrange(400))
            )
    for i in range(30):
        eid = "ev%02d" % i
        lines.append("STATS %s" % eid)
        lines.append("LIST %s YES" % eid)
        lines.append("RANK %s %d" % (eid, 1 + (i % 5)))
    lines.append("CAL 0 1000000")
    lines.append("CAL 150 220")
    lines.append("CAL 500 1000")
    lines.append("UNDO 4")
    lines.append("STATS ev00")
    lines.append("QUIT")
    add("19_stress_scale", "stress", "Thirty events, 300 invites, 240 RSVPs and reports", lines)


def stress_adversarial_churn():
    rng = random.Random(2027)
    lines = []
    for i in range(12):
        lines.append("EVENT c%d churn_%d %d %d" % (i, i, 8 + i, 200 + i * 3))
        for j in range(8):
            lines.append("INVITE c%d u%02d %d" % (i, j, 1 + (j % 3)))
    for step in range(180):
        eid = "c%d" % (step % 12)
        gid = "u%02d" % rng.randrange(8)
        choice = rng.randrange(10)
        if choice < 5:
            status = ["YES", "NO", "MAYBE"][rng.randrange(3)]
            lines.append("RSVP %s %s %s %d %d" % (eid, gid, status, 1 + rng.randrange(6), 300 + step))
        elif choice < 7:
            lines.append("UNDO %d" % (1 + rng.randrange(3)))
        elif choice < 8:
            lines.append("LIST %s" % eid)
        elif choice < 9:
            lines.append("STATS %s" % eid)
        else:
            lines.append("RANK %s %d" % (eid, 1 + rng.randrange(6)))
        if step % 6 == 0:
            lines.append("CAL %d %d" % (200 + step, 420 + step))
        if step % 25 == 0:
            lines.append("EVENT %s churn_%d %d %d" % (eid, step, 9, 200 + step))
    lines.append("UNDO 50")
    lines.append("CAL 0 1000000")
    lines.append("QUIT")
    add("20_stress_adversarial_churn", "stress", "Interleaved RSVP, rollback, recreate and reporting churn", lines)


def main():
    smoke_basic()
    smoke_workflow()
    func_event_lifecycle()
    func_invite_roster()
    func_rsvp_transitions()
    func_undo_replay()
    func_list_filters()
    func_rank_ties()
    func_stats_aggregates()
    func_calendar_window()
    edge_empty()
    edge_thresholds()
    edge_zero_neg()
    edge_single_ties()
    cf_early_exits()
    cf_loop_continue_break()
    err_syntax_args()
    err_domain_recovery()
    stress_scale()
    stress_adversarial_churn()
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p410_office_event_rsvp_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    keep = ("id", "tag", "in_file", "out_file", "expected_exit_code", "timeout_ms", "description")
    for case in CASES:
        text = "\n".join(case["lines"]) + "\n"
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({key: case[key] for key in keep})
    out_path = os.path.join(HERE, "manifest.json")
    with open(out_path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(CASES))


if __name__ == "__main__":
    main()
