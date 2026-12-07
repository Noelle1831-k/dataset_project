"""Deterministic case generator for the Top Gear Challenge CLI (seed 7777)."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
RNG = random.Random(7777)
NAMES = ("alpha", "bravo", "charlie", "delta", "echo", "foxtrot",
         "golf", "hotel", "india", "juliet", "kilo", "lima")


def case_01_smoke_basic():
    return [
        "INIT track=silverstone laps=1 limit=600",
        "REGISTER id=t1 name=alpha speed=150 grip=70 fuel=120",
        "REGISTER id=t2 name=beta speed=180 grip=55 fuel=100",
        "MOVE id=t1 dist=250 mode=normal",
        "MOVE id=t2 dist=300 mode=eco",
        "SCORE id=t1",
        "STATE",
        "LEADERBOARD k=2",
        "EXIT",
    ]


def case_02_smoke_workflow():
    return [
        "INIT track=monza laps=2 limit=800",
        "REGISTER id=r01 name=red speed=210 grip=80 fuel=260",
        "REGISTER id=r02 name=blue speed=190 grip=90 fuel=240",
        "REGISTER id=r03 name=green speed=230 grip=60 fuel=300",
        "MOVE id=r01 dist=400 mode=push",
        "MOVE id=r02 dist=350 mode=normal",
        "MOVE id=r03 dist=300 mode=eco",
        "MOVE id=r01 dist=300 mode=normal",
        "SCORE id=r02",
        "LEADERBOARD k=3 sort=score",
        "UNDO n=1",
        "STATE",
        "QUIT",
    ]


def case_03_func_modes():
    lines = ["INIT track=spa laps=2 limit=1200"]
    for cid, mode in (("m1", "eco"), ("m2", "normal"), ("m3", "push")):
        lines.append("REGISTER id=%s name=%s speed=200 grip=60 fuel=400" % (cid, mode))
    lines.append("MOVE id=m1 dist=500 mode=eco")
    lines.append("MOVE id=m2 dist=500 mode=normal")
    lines.append("MOVE id=m3 dist=500 mode=push")
    lines.append("SCORE id=m1")
    lines.append("SCORE id=m2")
    lines.append("SCORE id=m3")
    lines.append("LEADERBOARD k=3 sort=dist")
    lines.append("EXIT")
    return lines


def case_04_func_fuel():
    return [
        "INIT track=suzuka laps=1 limit=900",
        "REGISTER id=f1 name=thirsty speed=300 grip=70 fuel=40",
        "REGISTER id=f2 name=saver speed=120 grip=80 fuel=90",
        "MOVE id=f1 dist=500 mode=push",
        "MOVE id=f1 dist=50 mode=normal",
        "MOVE id=f2 dist=500 mode=eco",
        "MOVE id=f2 dist=500 mode=eco",
        "MOVE id=f2 dist=500 mode=normal",
        "SCORE id=f2",
        "STATE",
        "EXIT",
    ]


def case_05_func_wear():
    return [
        "INIT track=daytona laps=3 limit=1500",
        "REGISTER id=w1 name=grinder speed=400 grip=100 fuel=999",
        "REGISTER id=w2 name=careful speed=140 grip=50 fuel=300",
        "MOVE id=w1 dist=500 mode=push",
        "MOVE id=w1 dist=500 mode=push",
        "MOVE id=w1 dist=500 mode=push",
        "MOVE id=w2 dist=500 mode=eco",
        "MOVE id=w2 dist=500 mode=normal",
        "LEADERBOARD k=2",
        "STATE",
        "EXIT",
    ]


def case_06_func_bonus_bands():
    return [
        "INIT track=brands laps=2 limit=1400",
        "REGISTER id=b1 name=bandit speed=100 grip=100 fuel=500",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "SCORE id=b1",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "MOVE id=b1 dist=60 mode=eco",
        "SCORE id=b1",
        "STATE",
        "EXIT",
    ]


def case_07_func_undo_chain():
    return [
        "INIT track=imola laps=1 limit=700",
        "REGISTER id=u1 name=rewind speed=160 grip=75 fuel=200",
        "MOVE id=u1 dist=120 mode=eco",
        "MOVE id=u1 dist=180 mode=normal",
        "MOVE id=u1 dist=240 mode=push",
        "MOVE id=u1 dist=90 mode=normal",
        "MOVE id=u1 dist=300 mode=push",
        "UNDO n=2",
        "STATE",
        "SCORE id=u1",
        "MOVE id=u1 dist=100 mode=normal",
        "UNDO n=1",
        "LEADERBOARD k=1",
        "EXIT",
    ]


def case_08_func_leaderboard_sort():
    return [
        "INIT track=interlagos laps=2 limit=1000",
        "REGISTER id=s1 name=quick speed=400 grip=90 fuel=400",
        "REGISTER id=s2 name=steady speed=180 grip=100 fuel=400",
        "REGISTER id=s3 name=wild speed=300 grip=20 fuel=400",
        "REGISTER id=s4 name=mild speed=140 grip=60 fuel=400",
        "MOVE id=s1 dist=420 mode=push",
        "MOVE id=s2 dist=300 mode=eco",
        "MOVE id=s3 dist=390 mode=push",
        "MOVE id=s4 dist=200 mode=normal",
        "MOVE id=s2 dist=100 mode=normal",
        "LEADERBOARD k=2 sort=score",
        "LEADERBOARD k=3 sort=time",
        "LEADERBOARD k=4 sort=dist",
        "EXIT",
    ]


def case_09_func_score_formula():
    return [
        "INIT track=hockenheim laps=1 limit=320",
        "REGISTER id=x1 name=closer speed=400 grip=100 fuel=600",
        "REGISTER id=x2 name=late speed=400 grip=0 fuel=600",
        "MOVE id=x1 dist=400 mode=normal",
        "MOVE id=x1 dist=400 mode=normal",
        "MOVE id=x1 dist=400 mode=normal",
        "MOVE id=x2 dist=400 mode=normal",
        "MOVE id=x2 dist=400 mode=normal",
        "MOVE id=x2 dist=400 mode=normal",
        "SCORE id=x1",
        "SCORE id=x2",
        "STATE",
        "EXIT",
    ]


def case_10_func_cross_state():
    return [
        "INIT track=estoril laps=2 limit=900",
        "REGISTER id=c1 name=first speed=200 grip=70 fuel=150",
        "MOVE id=c1 dist=400 mode=normal",
        "SCORE id=c1",
        "INIT track=jerez laps=1 limit=300",
        "REGISTER id=c1 name=second speed=120 grip=40 fuel=80",
        "MOVE id=c1 dist=100 mode=eco",
        "LEADERBOARD k=5 sort=time",
        "STATE",
        "EXIT",
    ]


def case_11_edge_empty():
    return [
        "",
        "   ",
        "# a comment line",
        "STATE",
        "LEADERBOARD k=1",
        "SCORE id=ghost",
        "UNDO",
        "",
        "EXIT",
    ]


def case_12_edge_thresholds():
    return [
        "INIT track=limits laps=9 limit=50",
        "REGISTER id=e1 name=slow speed=10 grip=0 fuel=10",
        "REGISTER id=e2 name=fast speed=400 grip=100 fuel=999",
        "MOVE id=e1 dist=1 mode=eco",
        "MOVE id=e1 dist=500 mode=eco",
        "MOVE id=e2 dist=500 mode=push",
        "MOVE id=e2 dist=1 mode=normal",
        "LEADERBOARD k=1 sort=score",
        "LEADERBOARD k=50 sort=time",
        "SCORE id=e1",
        "STATE",
        "EXIT",
    ]


def case_13_edge_zero_neg_extremes():
    return [
        "INIT track=void laps=1 limit=60",
        "REGISTER id=z1 name=zero speed=10 grip=0 fuel=10",
        "REGISTER id=z2 name=top speed=400 grip=100 fuel=999",
        "MOVE id=z1 dist=500 mode=push",
        "MOVE id=z2 dist=500 mode=eco",
        "MOVE id=z2 dist=-5 mode=eco",
        "MOVE id=z2 dist=0 mode=eco",
        "MOVE id=z2 dist=500 mode=unknown",
        "REGISTER id=z3 name=neg speed=-10 grip=-1 fuel=-5",
        "MOVE id=z1 dist=1 mode=normal",
        "SCORE id=z1",
        "LEADERBOARD k=1",
        "EXIT",
    ]


def case_14_edge_single_and_ties():
    return [
        "INIT track=tie laps=1 limit=700",
        "REGISTER id=a1 name=one speed=200 grip=50 fuel=200",
        "REGISTER id=a2 name=two speed=200 grip=50 fuel=200",
        "REGISTER id=a3 name=three speed=200 grip=50 fuel=200",
        "MOVE id=a3 dist=300 mode=normal",
        "MOVE id=a2 dist=300 mode=normal",
        "MOVE id=a1 dist=300 mode=normal",
        "LEADERBOARD k=3 sort=score",
        "LEADERBOARD k=2 sort=dist",
        "SCORE id=a2",
        "STATE",
        "EXIT",
    ]


def case_15_cf_early_exits():
    return [
        "INIT track=exits laps=1 limit=500",
        "REGISTER id=q1 name=one speed=150 grip=60 fuel=120",
        "MOVE id=q1 dist=200 mode=normal",
        "EXIT extra=1",
        "SCORE id=q1",
        "STATE",
        "QUIT",
        "MOVE id=q1 dist=100 mode=eco",
        "LEADERBOARD k=1",
    ]


def case_16_cf_loop_continue():
    lines = ["INIT track=loops laps=1 limit=800"]
    for i in range(1, 9):
        lines.append("REGISTER id=L%d name=%s speed=%d grip=%d fuel=200"
                     % (i, NAMES[i - 1], 100 + i * 20, 40 + i * 5))
        if i % 3 == 0:
            lines.append("MOVE id=L%d dist=%d mode=normal" % (i, i * 30))
            lines.append("BOGUS id=L%d" % i)
            lines.append("MOVE id=L%d dist=500 mode=eco" % i)
            lines.append("SCORE id=missing%d" % i)
    lines.append("UNDO n=1")
    lines.append("LEADERBOARD k=4")
    lines.append("EXIT")
    return lines


def case_17_err_syntax_args():
    return [
        "INIT",
        "MOVE id",
        "MOVE id= dist=10",
        "MOVE id=x id=y dist=10",
        "register id=ok name=nine speed=abc",
        "MOVE id=ok dist=10 mode=turbo",
        "NOPE id=ok",
        "REGISTER id=ok name=nine speed=10 grip=0 fuel=10 extra=1",
        "MOVE id=ok dist=10 dist=20",
        "INIT track=a track=b",
        "STATE",
        "EXIT",
    ]


def case_18_err_domain_recovery():
    return [
        "INIT track=recover laps=2 limit=900",
        "MOVE id=ghost dist=100 mode=normal",
        "SCORE id=ghost",
        "UNDO n=5",
        "REGISTER id=good name=steady speed=200 grip=70 fuel=180",
        "REGISTER id=good name=again speed=150 grip=60 fuel=140",
        "MOVE id=good dist=400 mode=push",
        "MOVE id=good dist=400 mode=push",
        "MOVE id=good dist=400 mode=push",
        "SCORE id=good",
        "UNDO n=1",
        "SCORE id=good",
        "LEADERBOARD k=1",
        "STATE",
        "EXIT",
    ]


def case_19_stress_scale():
    lines = ["INIT track=endurance laps=9 limit=20000"]
    ids = []
    for i in range(12):
        cid = "s%02d" % i
        ids.append(cid)
        lines.append("REGISTER id=%s name=%s speed=%d grip=%d fuel=800"
                     % (cid, NAMES[i], 110 + i * 12, 30 + i * 5))
    emitted = 0
    modes = ["eco", "normal", "push"]
    while emitted < 700:
        cid = RNG.choice(ids)
        roll = RNG.randrange(0, 100)
        if roll < 62:
            lines.append("MOVE id=%s dist=%d mode=%s"
                         % (cid, RNG.randrange(1, 501), modes[roll % 3]))
        elif roll < 76:
            lines.append("SCORE id=%s" % cid)
        elif roll < 86:
            lines.append("UNDO n=%d" % RNG.randrange(1, 4))
        elif roll < 96:
            lines.append("LEADERBOARD k=%d sort=%s"
                         % (RNG.randrange(1, 6), ("score", "time", "dist")[roll % 3]))
        else:
            lines.append("STATE")
        emitted += 1
    lines.append("LEADERBOARD k=5 sort=score")
    lines.append("STATE")
    lines.append("EXIT")
    return lines


def case_20_stress_adversarial_churn():
    lines = ["INIT track=churn laps=2 limit=1000"]
    ids = ["k1", "k2", "k3", "k4"]
    for i, cid in enumerate(ids):
        lines.append("REGISTER id=%s name=%s speed=%d grip=%d fuel=300"
                     % (cid, NAMES[i + 2], 160 + i * 40, 40 + i * 15))
    modes = ["eco", "normal", "push"]
    for cycle in range(28):
        cid = ids[cycle % 4]
        lines.append("MOVE id=%s dist=%d mode=%s"
                     % (cid, 80 + (cycle % 5) * 70, modes[cycle % 3]))
        lines.append("MOVE id=%s dist=%d mode=%s"
                     % (ids[(cycle + 1) % 4], 40 + (cycle % 4) * 60, modes[(cycle + 2) % 3]))
        lines.append("UNDO n=%d" % (1 + cycle % 3))
        lines.append("SCORE id=%s" % cid)
        lines.append("LEADERBOARD k=%d sort=%s" % (1 + cycle % 4, ["score", "time", "dist"][cycle % 3]))
        if cycle % 7 == 0:
            lines.append("STATE")
        if cycle == 14:
            lines.append("INIT track=churn2 laps=1 limit=400")
    lines.append("LEADERBOARD k=3 sort=score")
    lines.append("EXIT")
    return lines


CASES = [
    ("01_smoke_basic", "smoke", case_01_smoke_basic,
     "Basic INIT/REGISTER/MOVE/SCORE/STATE/LEADERBOARD path."),
    ("02_smoke_workflow", "smoke", case_02_smoke_workflow,
     "Three-car race workflow ending in UNDO and STATE."),
    ("03_func_modes", "functional", case_03_func_modes,
     "eco/normal/push mode multipliers compared side by side."),
    ("04_func_fuel", "functional", case_04_func_fuel,
     "Fuel consumption, starvation status and recovery on a second car."),
    ("05_func_wear", "functional", case_05_func_wear,
     "Tyre wear accumulation until the WORN failure path."),
    ("06_func_bonus_bands", "functional", case_06_func_bonus_bands,
     "Bonus accrual across perfect-move bonuses and 250-unit bands."),
    ("07_func_undo_chain", "functional", case_07_func_undo_chain,
     "Multi-step rollback chain followed by fresh moves and a second undo."),
    ("08_func_leaderboard_sort", "functional", case_08_func_leaderboard_sort,
     "Leaderboard ordering under score, time and distance keys."),
    ("09_func_score_formula", "functional", case_09_func_score_formula,
     "Finish vs timeout scoring with limit-based time credit."),
    ("10_func_cross_state", "functional", case_10_func_cross_state,
     "INIT reset semantics and identifier reuse across sessions."),
    ("11_edge_empty", "boundary", case_11_edge_empty,
     "Empty, blank and comment lines plus empty-state queries."),
    ("12_edge_thresholds", "boundary", case_12_edge_thresholds,
     "Minimum/maximum speed, grip, fuel, laps, limit, dist and k."),
    ("13_edge_zero_neg_extremes", "boundary", case_13_edge_zero_neg_extremes,
     "Zero and negative extremes rejected with RANGE/ARG codes."),
    ("14_edge_single_and_ties", "boundary", case_14_edge_single_and_ties,
     "Identical cars exercise deterministic id tie-breaking."),
    ("15_cf_early_exits", "control_flow", case_15_cf_early_exits,
     "EXIT with surplus tokens, QUIT, and ignored trailing commands."),
    ("16_cf_loop_continue", "control_flow", case_16_cf_loop_continue,
     "Interleaved failures continue the loop; guards and break paths."),
    ("17_err_syntax_args", "error_handling", case_17_err_syntax_args,
     "Malformed pairs, duplicate keys, bad types and unknown commands."),
    ("18_err_domain_recovery", "error_handling", case_18_err_domain_recovery,
     "Missing ids, duplicates, undo range and domain failures then recovery."),
    ("19_stress_scale", "stress", case_19_stress_scale,
     "700 deterministic mixed commands across twelve cars."),
    ("20_stress_adversarial_churn", "stress", case_20_stress_adversarial_churn,
     "Create/move/undo/query churn with a mid-stream INIT reset."),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p017_top_gear_challenge",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, builder, description in CASES:
        lines = builder()
        name = case_id + ".in"
        with open(os.path.join(CASES_DIR, name), "w", encoding="utf-8") as handle:
            handle.write("\n".join(lines) + "\n")
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + name,
            "out_file": "cases/" + case_id + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
