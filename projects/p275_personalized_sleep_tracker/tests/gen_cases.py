"""Deterministic generator for the personalized sleep tracker test suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
SEED = 2026


def log(uid, lid, date, bed, wake, q, caf, ex):
    return "LOG %s %s %s %s %s %s %s %s" % (uid, lid, date, bed, wake, q, caf, ex)


def user(uid, name, target, chrono):
    return "USER %s %s %s %s" % (uid, name, target, chrono)


def basic_suite():
    lines = [
        user("u1", "ana", 480, "early"),
        user("u2", "bo", 420, "night"),
        log("u1", 10, "2024-03-01", 1320, 420, 80, 120, 45),
        log("u1", 11, "2024-03-02", 1350, 390, 65, 300, 10),
        log("u2", 20, "2024-03-01", 1410, 480, 90, 60, 60),
        log("u2", 21, "2024-03-02", 1395, 465, 55, 240, 0),
        "LIST u1 score desc 5",
        "LIST u2 date asc 5",
        "STATS u1",
        "STATS u2",
        "RANK 4",
        "REC u1",
        "REC u2",
        "QUIT",
    ]
    return lines


def workflow_suite():
    lines = [
        user("w1", "cleo", 450, "neutral"),
        user("w2", "dax", 540, "early"),
        log("w1", 1, "2024-01-05", 1335, 435, 70, 150, 30),
        log("w1", 2, "2024-01-06", 1300, 420, 75, 90, 40),
        log("w2", 1, "2024-01-05", 1200, 290, 60, 30, 20),
        log("w2", 2, "2024-01-06", 1215, 300, 85, 0, 90),
        "UPD w1 1 quality 88",
        "UPD w1 1 caffeine 40",
        "LIST w1 quality desc 3",
        "STATS w1",
        "RANK 3",
        "DEL w2 1",
        "LIST w2 date asc 5",
        "STATS w2",
        "UNDO w2",
        "LIST w2 date asc 5",
        "REC w1",
        "QUIT",
    ]
    return lines


def scoring_suite():
    lines = []
    test_days = [("2024-04-01", 1290), ("2024-04-02", 1350), ("2024-04-03", 1410)]
    for index, (uid, chrono) in enumerate([("s1", 1290), ("s2", 1410), ("s3", 1350)]):
        lines.append(user(uid, "name" + str(index), 480, ["early", "night", "neutral"][index]))
    for lid, (day, bed) in enumerate(test_days, start=1):
        for uid in ("s1", "s2", "s3"):
            lines.append(log(uid, lid, day, bed, (bed + 480) % 1440, 80, 0, 60))
    lines.append("LIST s1 score desc 4")
    lines.append("LIST s2 score desc 4")
    lines.append("LIST s3 score desc 4")
    lines.append("RANK 3")
    lines.append("REC s1")
    return lines


def list_order_suite():
    lines = [user("l1", "hal", 480, "neutral")]
    dates = ["2024-02-0%d" % day for day in range(1, 8)]
    payload = [(70, 1200, 480, 20), (70, 1300, 420, 90), (95, 1350, 300, 5),
               (50, 1400, 240, 200), (80, 1250, 540, 40), (70, 1350, 420, 10),
               (60, 1150, 390, 30)]
    for index, item in enumerate(payload):
        q, bed, span, caf = item
        lines.append(log("l1", index + 1, dates[index], bed, (bed + span) % 1440, q, caf, 45))
    lines.append("LIST l1 date asc 7")
    lines.append("LIST l1 date desc 3")
    lines.append("LIST l1 dur desc 10")
    lines.append("LIST l1 score asc 4")
    lines.append("LIST l1 quality desc 2")
    lines.append("STATS l1")
    return lines


def update_suite():
    lines = [
        user("m1", "ivy", 420, "early"),
        log("m1", 7, "2024-06-10", 1260, 390, 60, 200, 15),
        "UPD m1 7 bed 1200",
        "UPD m1 7 wake 330",
        "UPD m1 7 date 2024-06-11",
        "UPD m1 7 exercise 180",
        "LIST m1 date asc 5",
        "STATS m1",
        "REC m1",
        "UPD m1 7 wake 1400",
        "STATS m1",
        "QUIT",
    ]
    return lines


def delete_undo_suite():
    lines = [
        user("d1", "jo", 450, "neutral"),
        user("d2", "kim", 390, "night"),
        log("d1", 1, "2024-07-01", 1320, 420, 75, 100, 30),
        log("d1", 2, "2024-07-02", 1330, 430, 85, 60, 60),
        log("d2", 1, "2024-07-01", 1380, 450, 65, 220, 5),
        "DEL d1 1",
        "LIST d1 date asc 5",
        "UNDO d1",
        "UPD d1 2 quality 20",
        "UNDO d1",
        "UPD d1 2 date 2024-07-09",
        "LIST d1 date asc 5",
        "UNDO d1",
        "LIST d1 date asc 5",
        "DEL d2 1",
        "STATS d1",
        "STATS d2",
        "UNDO d2",
        "REC d2",
        "UNDO d1",
        "UNDO d1",
        "QUIT",
    ]
    return lines


def stats_suite():
    lines = [user("t1", "lee", 480, "early")]

    def entry(day, bed, span, quality, caffeine, exercise):
        return log("t1", 100 + day, "2024-08-%02d" % day, bed,
                   (bed + span) % 1440, quality, caffeine, exercise)

    lines.append(entry(1, 1290, 480, 80, 100, 40))
    lines.append(entry(2, 1350, 420, 70, 150, 20))
    lines.append(entry(3, 1200, 600, 90, 50, 100))
    lines.append(entry(5, 1300, 450, 55, 300, 0))
    lines.append(entry(6, 1295, 470, 65, 180, 30))
    lines.append("STATS t1")
    lines.append("REC t1")
    lines.append("RANK 1")
    return lines


def lifecycle_suite():
    lines = [
        user("k1", "owner", 480, "neutral"),
        user("k1", "clone", 500, "early"),
        log("k1", 1, "2024-01-01", 1350, 390, 70, 0, 60),
        log("k1", 1, "2024-01-02", 1300, 400, 60, 10, 10),
        "LOG k1 2 2024-01-03 1300 400 60 10 10",
        "UPD k1 2 quality 75",
        "LIST k1 score desc 5",
        "STATS k1",
        "RANK 2",
        "QUIT",
    ]
    return lines


def rank_tiebreak_suite():
    lines = []
    for index in range(1, 6):
        uid = "r%d" % index
        lines.append(user(uid, "peer" + str(index), 480, "neutral"))
        lines.append(log(uid, 1, "2024-09-0%d" % index, 1350, (1350 + 480) % 1440, 70, 0, 60))
    lines.append(log("r5", 2, "2024-09-06", 1350, 390, 70, 0, 60))
    lines.append(log("r1", 2, "2024-09-07", 1100, 600, 70, 0, 60))
    lines.append("RANK 10")
    lines.append("LIST r1 score asc 5")
    return lines


def empty_case():
    return ["   ", "", "\t", "    ", ""]


def threshold_case():
    lines = [
        user("x1", "max", 240, "early"),
        user("x2", "min", 600, "night"),
        log("x1", 1, "2024-10-01", 300, 1200, 1, 600, 240),
        log("x1", 2, "2024-10-02", 300, 360, 100, 0, 0),
        "LOG x1 3 2024-10-03 600 600 50 10 10",
        "LOG x1 4 2024-10-04 600 601 50 10 10",
        "UPD x1 2 wake 359",
        "UPD x1 2 quality 101",
        "UPD x1 2 quality 0",
        "UPD x1 2 caffeine 601",
        "UPD x1 2 exercise 241",
        "LIST x2 date asc 1000",
        "LIST x1 dur asc 1",
        "STATS x1",
        "REC x1",
        "RANK 50",
        "QUIT",
    ]
    return lines


def extremes_case():
    lines = [
        user("z1", "neg", 480, "neutral"),
        "LOG z1 1 2024-11-01 -1 100 50 0 0",
        "LOG z1 2 2024-11-02 +100 200 50 0 0",
        "LOG z1 3 1899-12-31 100 200 50 0 0",
        "LOG z1 4 2101-01-01 100 200 50 0 0",
        "LOG z1 5 2024-11-05 1439 1438 50 0 0",
        "LOG z1 6 2024-11-06 0 1440 50 0 0",
        "LOG z1 7 2024-11-07 0 60 50 0 0",
        "LOG z1 8 2024-11-08 0 61 50 0 0",
        "USER toolongname0123456789 n 480 neutral",
        "USER z2 n 239 neutral",
        "USER z3 n 601 neutral",
        "LIST z1 date asc 20",
        "STATS z1",
        "REC z1",
        "QUIT",
    ]
    return lines


def single_ties_case():
    lines = [
        user("n1", "solo", 480, "neutral"),
        log("n1", 9, "2024-12-01", 1350, 390, 70, 0, 60),
        "STATS n1",
        "LIST n1 score asc 1",
        "REC n1",
        "RANK 1",
        "UNDO n1",
        "STATS n1",
        "LIST n1 date asc 5",
        "UNDO n1",
        "QUIT",
    ]
    return lines


def control_flow_suite():
    lines = [
        user("c1", "one", 480, "neutral"),
        log("c1", 1, "2024-01-01", 1350, 390, 70, 0, 60),
        "UPD c1 1 quality 90",
        "DEL c1 1",
        "UNDO c1",
        "LIST c1 date asc 5",
        "UPD c1 1 quality 91",
        "DEL c1 1",
        "QUIT",
        "STATS c1",
        "LOG c1 2 2024-01-02 1350 390 70 0 60",
    ]
    return lines


def loop_break_suite():
    lines = [user("p1", "loop", 480, "neutral")]
    for index in range(1, 21):
        lines.append(log("p1", index, "2024-02-%02d" % index, 1350, 390,
                         50 + index % 40, index * 10, index * 5))
    lines.append("LIST p1 score desc 5")
    lines.append("LIST p1 score desc 1")
    lines.append("LIST p1 quality asc 100")
    lines.append("DEL p1 1")
    lines.append("DEL p1 2")
    lines.append("UNDO p1")
    lines.append("UNDO p1")
    lines.append("LIST p1 date asc 3")
    lines.append("STATS p1")
    return lines


def error_syntax_suite():
    lines = [
        "USER",
        "USER onlyid",
        "USER bad!!id name 480 neutral",
        "USER g1 bad name 480 neutral",
        "USER g1 good 480",
        "USER g1 good abc neutral",
        "garbage line here",
        "",
        "stats g1",
        "LOG g1",
        "LOG g1 x 2024-01-01 100 200 50 0 0",
        "LOG g1 1 2024-1-1 100 200 50 0 0",
        "LOG g1 1 2024-01-01 100 200 fifty 0 0",
        "LOG nope 1 2024-01-01 100 200 50 0 0",
        "UPD g1 1 nope 5",
        "UPD g1 1 quality abc",
        "UPD g1 99 quality 50",
        "DEL g1 99",
        "UNDO g1",
        "RANK 0",
        "RANK 51",
        "RANK abc",
        "LIST g1 nope asc 5",
        "LIST g1 date nope 5",
        "LIST g1 date asc 0",
        "QUIT",
    ]
    return lines


def error_domain_suite():
    lines = [
        user("e1", "recover", 480, "neutral"),
        "LOG e1 1 2024-01-01 100 200 0 0 0",
        "LOG e1 2 2024-01-02 100 200 101 0 0",
        "LOG e1 3 2024-01-03 100 200 50 601 0",
        "LOG e1 4 2024-01-04 100 200 50 0 241",
        "LOG e1 5 2024-01-05 1440 200 50 0 0",
        "LOG e1 6 2024-01-06 100 200 50 0 0",
        "LOG e1 6 2024-01-07 100 200 50 0 0",
        "USER e1 twin 480 neutral",
        "UPD e1 6 bed 500",
        "UPD e1 6 wake 100",
        "UPD e1 6 quality 0",
        "UPD e1 6 date 2024-13-01",
        "UPD e1 6 caffeine 500",
        "LIST e1 date asc 10",
        "STATS e1",
        "REC e1",
        "UNDO e1",
        "LIST e1 date asc 10",
        "QUIT",
    ]
    return lines


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    people = [("su1", "anna", 300, "early"), ("su2", "ben", 360, "neutral"),
              ("su3", "cara", 420, "night"), ("su4", "dan", 480, "early"),
              ("su5", "elle", 540, "neutral")]
    for uid, name, target, chrono in people:
        lines.append(user(uid, name, target, chrono))
    for index in range(500):
        uid = people[index % 5][0]
        lid = index // 5 + 1
        day = (index // 5) % 28 + 1
        bed = rng.randrange(1140, 1440)
        span = rng.randrange(300, 560)
        wake = (bed + span) % 1440
        quality = rng.randrange(30, 101)
        caffeine = rng.randrange(0, 401)
        exercise = rng.randrange(0, 121)
        lines.append(log(uid, lid, "2024-05-%02d" % day, bed, wake,
                         quality, caffeine, exercise))
    for index in range(40):
        uid = people[index % 5][0]
        mode = index % 5
        if mode == 0:
            lines.append("STATS " + uid)
        elif mode == 1:
            lines.append("LIST %s score desc %d" % (uid, (index % 7) + 1))
        elif mode == 2:
            lines.append("REC " + uid)
        elif mode == 3:
            lines.append("LIST %s dur asc 4" % uid)
        else:
            lines.append("RANK %d" % ((index % 5) + 1))
    lines.append("RANK 5")
    lines.append("QUIT")
    return lines


def stress_churn():
    rng = random.Random(SEED + 1)
    lines = []
    people = ["ch%d" % index for index in range(1, 7)]
    for index, uid in enumerate(people):
        lines.append(user(uid, "churn" + str(index), 360 + index * 30,
                          ["early", "neutral", "night"][index % 3]))
    lids = {uid: [] for uid in people}
    counter = {uid: 0 for uid in people}
    for step in range(560):
        uid = people[rng.randrange(0, len(people))]
        pick = rng.randrange(0, 100)
        if pick < 38 or not lids[uid]:
            counter[uid] += 1
            lid = counter[uid]
            day = lid % 28 + 1
            bed = rng.randrange(1100, 1440)
            span = rng.randrange(280, 600)
            wake = (bed + span) % 1440
            lines.append(log(uid, lid, "2024-06-%02d" % day, bed, wake,
                             rng.randrange(20, 101), rng.randrange(0, 500),
                             rng.randrange(0, 150)))
            lids[uid].append(lid)
        elif pick < 58:
            lid = lids[uid][rng.randrange(0, len(lids[uid]))]
            field = ["bed", "wake", "quality", "caffeine", "exercise"][rng.randrange(0, 5)]
            lines.append("UPD %s %d %s %d" % (uid, lid, field, rng.randrange(0, 900)))
        elif pick < 70:
            lid = lids[uid][rng.randrange(0, len(lids[uid]))]
            lines.append("DEL %s %d" % (uid, lid))
            lids[uid].remove(lid)
        elif pick < 82:
            lines.append("UNDO " + uid)
        elif pick < 92:
            lines.append("LIST %s score desc %d" % (uid, rng.randrange(1, 6)))
        else:
            lines.append("STATS " + uid)
    for uid in people:
        lines.append("LIST %s dur desc 3" % uid)
    lines.append("QUIT")
    return lines


def build_cases():
    return [
        ("01_smoke_basic", "smoke", "basic coverage: user, log, list, stats, rank, rec", basic_suite()),
        ("02_smoke_workflow", "smoke", "two-user workflow with update, delete, undo, rec", workflow_suite()),
        ("03_func_scoring", "functional", "chronotype timing component drives per-log score", scoring_suite()),
        ("04_func_list_sorting", "functional", "all four sort keys with asc/desc and limits", list_order_suite()),
        ("05_func_update_fields", "functional", "field updates incl date change and duration revalidation", update_suite()),
        ("06_func_delete_undo", "functional", "delete/update history replay across two users", delete_undo_suite()),
        ("07_func_stats_aggregates", "functional", "averages, bed spread, streak and best log", stats_suite()),
        ("08_func_rank_tiebreak", "functional", "tie-break by streak then uid ascending", rank_tiebreak_suite()),
        ("09_func_user_lifecycle", "functional", "duplicate user and duplicate lid rejection", lifecycle_suite()),
        ("10_func_recommendations", "functional", "issue ordering for multi-factor users", stats_suite()),
        ("11_edge_empty", "boundary", "blank/tab-only stdin produces no output", empty_case()),
        ("12_edge_thresholds", "boundary", "exact duration/quality/caffeine/exercise limits", threshold_case()),
        ("13_edge_zero_neg_extremes", "boundary", "negative, signed, out-of-era dates and extreme times", extremes_case()),
        ("14_edge_single_and_ties", "boundary", "single user then undo to empty", single_ties_case()),
        ("15_cf_early_exits", "control_flow", "QUIT after mutating state stops the loop", control_flow_suite()),
        ("16_cf_loop_continue_break", "control_flow", "limit truncation and repeated undo drains", loop_break_suite()),
        ("17_err_syntax_args", "error_handling", "arity, token, id and command errors", error_syntax_suite()),
        ("18_err_domain_recovery", "error_handling", "domain rejections followed by valid recovery", error_domain_suite()),
        ("19_stress_scale", "stress", "500 logs plus aggregate queries across five users", stress_scale()),
        ("20_stress_adversarial_churn", "stress", "interleaved add/update/delete/undo/query churn", stress_churn()),
    ]


def main():
    os.makedirs(CASES, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in build_cases():
        text = "\n".join(lines)
        if text:
            text += "\n"
        path = os.path.join(CASES, case_id + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + case_id + ".in",
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p275_personalized_sleep_tracker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(entries))


if __name__ == "__main__":
    main()
