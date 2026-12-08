"""Deterministic case generator for the party formation CLI (seed 7777)."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
ROLES = ("TANK", "HEALER", "DPS", "SUPPORT")
ENTRIES = []


def add(cid, tag, desc, lines):
    ENTRIES.append({"id": cid, "tag": tag, "desc": desc, "text": "\n".join(lines) + "\n"})


def reg(cid, role, power, synergy, tier):
    return "REGISTER cid=%s role=%s power=%d synergy=%d tier=%d" % (cid, role, power, synergy, tier)


def form(pid, members):
    return "FORM pid=%s members=%s" % (pid, ",".join(members))


def build_01():
    return [reg("aria", "HEALER", 320, 410, 2), reg("brann", "TANK", 610, 280, 3),
            form("alpha", ["aria", "brann"]), "EVAL pid=alpha", "LEADERBOARD k=2", "EVAL", "EXIT"]


def build_02():
    lines = [reg("tov", "TANK", 700, 200, 4), reg("lyn", "HEALER", 380, 520, 2),
             reg("kaz", "DPS", 820, 300, 5), reg("mira", "SUPPORT", 410, 640, 3)]
    lines += [form("vanguard", ["tov", "lyn", "kaz"]), form("skirmish", ["kaz", "mira"]),
              "EVAL pid=vanguard", "EVAL pid=skirmish", "LEADERBOARD k=4",
              "UPDATE cid=lyn field=synergy value=800", "EVAL",
              "REMOVE cid=mira", "LEADERBOARD k=4", "ROLLBACK n=2", "ROLLBACK n=1", "EVAL"]
    return lines


def build_03():
    lines = [reg("u1", "TANK", 0, 0, 1), reg("u2", "HEALER", 1000, 1000, 5),
             reg("u3", "DPS", 500, 500, 3), reg("u4", "SUPPORT", 250, 900, 2)]
    lines += [reg("u1", "DPS", 10, 10, 2), reg("u5", "ROGUE", 10, 10, 2),
              reg("u6", "TANK", 10, 10, 2), reg("u6", "TANK", 11, 11, 3), "EVAL"]
    return lines


def build_04():
    lines = [reg("p1", "TANK", 300, 300, 1), reg("p2", "DPS", 700, 400, 4)]
    lines += [form("duo", ["p1", "p2"]), "EVAL pid=duo",
              "UPDATE cid=p2 field=power value=900", "EVAL pid=duo",
              "UPDATE cid=p1 field=tier value=5", "UPDATE cid=p1 field=synergy value=900", "EVAL pid=duo",
              "UPDATE cid=p1 field=power value=-5", "UPDATE cid=p1 field=tier value=9",
              "UPDATE cid=p1 field=role value=1", "UPDATE cid=ghost field=power value=10"]
    return lines


def build_05():
    lines = [reg("a", "TANK", 600, 300, 3), reg("b", "HEALER", 300, 600, 3),
             reg("c", "DPS", 700, 200, 3)]
    lines += [form("trio", ["a", "b", "c"]), form("pair", ["a", "c"]),
              "EVAL pid=trio", "REMOVE cid=b", "EVAL pid=trio",
              "REMOVE cid=a", "REMOVE cid=c", "EVAL pid=pair", "LEADERBOARD k=2",
              "ROLLBACK n=3", "LEADERBOARD k=2", "REMOVE cid=c"]
    return lines


def build_06():
    lines = [reg("m1", "TANK", 500, 400, 2), reg("m2", "HEALER", 400, 500, 2),
             reg("m3", "DPS", 600, 300, 2), reg("m4", "SUPPORT", 350, 600, 2),
             reg("m5", "DPS", 650, 350, 2)]
    lines += [form("solo", ["m1"]), form("duo", ["m1", "m2"]), form("tri", ["m1", "m2", "m3"]),
              form("quad", ["m1", "m2", "m3", "m4"]), form("full", ["m1", "m2", "m3", "m4", "m5"]),
              "EVAL pid=full", form("full", ["m1"]), form("bad", ["m1", "m1"]),
              form("bad", ["m1", "ghost"]), form("bad", ["m1", "m2", "m3", "m4", "m5", "m1"]),
              "LEADERBOARD k=8"]
    return lines


def build_07():
    lines = [reg("w1", "TANK", 100, 100, 1), reg("w2", "DPS", 120, 420, 1),
             reg("w3", "TANK", 800, 800, 4), reg("w4", "TANK", 900, 900, 4),
             reg("w5", "DPS", 700, 150, 3), reg("w6", "HEALER", 700, 160, 3),
             reg("w7", "SUPPORT", 700, 170, 3)]
    lines += [form("weak", ["w1", "w2"]), "EVAL pid=weak",
              form("clone", ["w3", "w4"]), "EVAL pid=clone",
              form("lopsided", ["w5", "w6", "w7"]), "EVAL pid=lopsided",
              form("rich", ["w5", "w6", "w7", "w1"]), "EVAL pid=rich"]
    return lines


def build_08():
    lines = [reg("x1", "TANK", 500, 250, 2), reg("x2", "DPS", 500, 350, 2),
             reg("y1", "TANK", 520, 150, 2), reg("y2", "DPS", 520, 450, 2),
             reg("z1", "TANK", 400, 250, 2), reg("z2", "DPS", 400, 350, 2),
             reg("z3", "HEALER", 500, 200, 2), reg("z4", "HEALER", 500, 300, 2)]
    lines += [form("t1", ["x1", "x2"]), form("t2", ["x1", "x2"]),
              form("t3", ["y1", "y2"]), form("t4", ["z1", "z2"]),
              form("t5", ["z3", "z4"]), "LEADERBOARD k=10",
              "EVAL pid=t1", "EVAL pid=t3", "EVAL pid=t4", "EVAL pid=t5"]
    return lines


def build_09():
    lines = [reg("r1", "TANK", 500, 300, 2), reg("r2", "DPS", 600, 400, 3)]
    lines += [form("keep", ["r1", "r2"]), "EVAL pid=keep",
              "UPDATE cid=r1 field=power value=900", "EVAL pid=keep",
              "ROLLBACK n=1", "EVAL pid=keep",
              "REMOVE cid=r2", "ROLLBACK n=2", "EVAL pid=keep", "LEADERBOARD k=3",
              "ROLLBACK n=9", "EVAL", "ROLLBACK n=1"]
    return lines


def build_10():
    lines = [reg("s1", "TANK", 200, 100, 1), reg("s2", "DPS", 400, 300, 2),
             reg("s3", "HEALER", 600, 500, 3), reg("s4", "SUPPORT", 800, 700, 4),
             reg("s5", "DPS", 1000, 900, 5)]
    lines += ["EVAL", form("first", ["s1", "s2", "s3"]), form("second", ["s4", "s5"]),
              "EVAL", "EVAL pid=first", "UPDATE cid=s5 field=power value=0",
              "EVAL", "LEADERBOARD k=2", "REMOVE cid=s4", "EVAL"]
    return lines


def build_11():
    return ["", "   ", "EVAL", "LEADERBOARD k=1", "ROLLBACK n=1", "EVAL pid=none",
            "REMOVE cid=none", "LEADERBOARD k=0", "ROLLBACK n=0", ""]


def build_12():
    lines = [reg("h1", "TANK", 299, 400, 2), reg("h2", "TANK", 300, 400, 2),
             reg("h3", "TANK", 301, 400, 2), reg("h4", "TANK", 600, 200, 3),
             reg("h5", "DPS", 600, 400, 3), reg("h6", "DPS", 600, 401, 3),
             reg("h7", "HEALER", 600, 300, 3), reg("h8", "SUPPORT", 600, 310, 3)]
    lines += [form("a299", ["h1"]), "EVAL pid=a299", form("a300", ["h2"]), "EVAL pid=a300",
              form("a301", ["h3"]), "EVAL pid=a301", form("span200", ["h4", "h5"]), "EVAL pid=span200",
              form("span201", ["h4", "h6"]), "EVAL pid=span201",
              form("roles2", ["h4", "h7"]), "EVAL pid=roles2",
              form("roles3", ["h4", "h7", "h8"]), "EVAL pid=roles3"]
    return lines


def build_13():
    lines = [reg("e1", "TANK", 0, 0, 1), reg("e2", "SUPPORT", 1000, 1000, 5),
             reg("e3", "DPS", -1, 10, 2), reg("e4", "DPS", 10, -1, 2),
             reg("e5", "DPS", 1001, 10, 2), reg("e6", "DPS", 10, 1001, 2),
             reg("e7", "DPS", 10, 10, 0), reg("e8", "DPS", 10, 10, 6),
             "REGISTER cid=e9 role=DPS power=007 synergy=10 tier=2",
              "REGISTER cid=e10 role=DPS power=+5 synergy=10 tier=2"]
    lines += [form("zeros", ["e1"]), "EVAL pid=zeros", form("maxed", ["e2"]), "EVAL pid=maxed",
              "LEADERBOARD k=128", "REGISTER cid=" + "q" * 17 + " role=TANK power=1 synergy=1 tier=1"]
    return lines


def build_14():
    lines = [reg("one1", "TANK", 550, 550, 3), reg("one2", "TANK", 550, 550, 3),
             reg("one3", "TANK", 550, 550, 3), reg("one4", "DPS", 550, 550, 3)]
    lines += [form("p1", ["one1"]), form("p2", ["one2"]), form("p3", ["one3"]),
              form("p4", ["one4"]), form("p5", ["one1"]), "LEADERBOARD k=128",
              "LEADERBOARD k=2", "LEADERBOARD k=1", "EVAL pid=p1"]
    return lines


def build_15():
    return [reg("q1", "TANK", 500, 400, 2), "EVAL pid=missing", "LEADERBOARD k=1",
            "QUIT", reg("q2", "DPS", 1, 1, 1), "EVAL"]


def build_16():
    lines = [reg("c1", "TANK", 500, 300, 2), "   ", "BOGUS", "c1 power=5",
             reg("c2", "HEALER", 400, 500, 2), "FORM pid=cp members=c1,c2",
             "EVAL pid=cp", "EVAL pid=cp", "UPDATE cid=c2 field=power value=-3",
             "UPDATE cid=c2 field=power value=600", "EVAL pid=cp",
             "ROLLBACK n=1", "EVAL pid=cp", "LEADERBOARD k=1", "QUIT"]
    return lines


def build_17():
    lines = ["REGISTER", "REGISTER cid=z1 role=TANK power=1 synergy=1",
             "REGISTER cid=z2 role=TANK power=1 synergy=1 tier=1 extra=9",
             "REGISTER cid=z3 role=TANK power=abc synergy=1 tier=1",
             "REGISTER cid=z4 role=TANK power=1.5 synergy=1 tier=1",
             "REGISTER cid=z5 role=TANK power=+7 synergy=1 tier=1",
             "REGISTER cid=z6 role=TANK power=1 synergy=1 tier=1 tier=2",
             "REGISTER cid= role=TANK power=1 synergy=1 tier=1",
             "=TANK role=TANK power=1 synergy=1 tier=1",
             reg("z7", "TANK", 400, 300, 2), "EVAL pid=z7", "LEADERBOARD k=1"]
    return lines


def build_18():
    lines = [reg("d1", "TANK", 500, 300, 2), reg("d2", "DPS", 600, 400, 3),
             "UPDATE cid=ghost field=power value=10", "REMOVE cid=ghost",
             form("dp", ["d1", "d2"]), form("dp", ["d1"]),
             form("dx", ["d1", "d1"]), form("dx", ["d1", "ghost"]),
             form("dx", ["d1", "d2", "d1", "d2", "d1", "d2"]),
             "LEADERBOARD k=999", "ROLLBACK n=999", "ROLLBACK n=-2",
             "EVAL pid=ghost", "FORM pid=", "EVAL", "LEADERBOARD k=2", "EVAL pid=dp"]
    return lines


def build_19():
    lines = []
    for i in range(240):
        lines.append(reg("c%03d" % i, ROLES[i % 4], RNG.randint(0, 1000), RNG.randint(0, 1000), RNG.randint(1, 5)))
    pool = ["c%03d" % i for i in range(240)]
    for i in range(120):
        size = RNG.randint(2, 5)
        lines.append(form("p%03d" % i, RNG.sample(pool, size)))
    for i in range(100):
        cid = RNG.choice(pool)
        field = RNG.choice(("power", "synergy", "tier"))
        value = RNG.randint(1, 5) if field == "tier" else RNG.randint(0, 1000)
        lines.append("UPDATE cid=%s field=%s value=%d" % (cid, field, value))
    for i in range(100):
        lines.append("EVAL pid=p%03d" % RNG.randint(0, 119))
    for i in range(60):
        lines.append("LEADERBOARD k=%d" % RNG.randint(1, 10))
    for i in range(10):
        lines.append("ROLLBACK n=%d" % RNG.randint(1, 3))
    for i in range(10):
        lines.append("EVAL")
    return lines


def build_20():
    lines = []
    for cycle in range(60):
        a, b = "u%02da" % cycle, "u%02db" % cycle
        lines.append(reg(a, "TANK", 400 + cycle, 200 + cycle, 2))
        lines.append(reg(b, "DPS", 500 + cycle, 300 + cycle, 3))
        lines.append(form("q%02d" % cycle, [a, b]))
        lines.append("EVAL pid=q%02d" % cycle)
        lines.append("UPDATE cid=%s field=power value=%d" % (b, 600 + cycle))
        lines.append("REMOVE cid=%s" % a)
        lines.append("ROLLBACK n=2")
        lines.append("LEADERBOARD k=3")
        lines.append("LEADERBOARD k=999")
        lines.append("EVAL pid=q%02d" % cycle)
    return lines


BUILDERS = [
    ("01_smoke_basic", "smoke", "register two heroes, form and evaluate one party", build_01),
    ("02_smoke_workflow", "smoke", "full workflow with update, remove and chained rollback", build_02),
    ("03_func_register", "functional", "every role plus stat boundaries and duplicate id handling", build_03),
    ("04_func_update", "functional", "field updates shift party score and invalid fields recover", build_04),
    ("05_func_remove", "functional", "removal detaches members, empties parties and rolls back", build_05),
    ("06_func_form", "functional", "party sizes one through five plus duplicate party and member errors", build_06),
    ("07_func_eval_alerts", "functional", "alert thresholds LOW_POWER, ROLE_IMBALANCE and NO_SYNERGY", build_07),
    ("08_func_leaderboard_ties", "functional", "score, harmony and pid tie-break ordering", build_08),
    ("09_func_rollback_chain", "functional", "single, double and clamped rollback replay", build_09),
    ("10_func_stats_cross", "functional", "aggregate stats after mutation and removal", build_10),
    ("11_edge_empty", "boundary", "empty roster queries and zero-sized arguments", build_11),
    ("12_edge_thresholds", "boundary", "exact 299/300/301, 200/201 and role-count sweeps", build_12),
    ("13_edge_zero_neg_extremes", "boundary", "zero, maxed and negative statistic extremes", build_13),
    ("14_edge_single_and_ties", "boundary", "single-member parties, ties and top-K truncation", build_14),
    ("15_cf_early_exits", "control_flow", "QUIT terminates mid-stream and trailing commands are ignored", build_15),
    ("16_cf_loop_continue_break", "control_flow", "blank, unknown and invalid lines never break the loop", build_16),
    ("17_err_syntax_args", "error_handling", "missing keys, decimals, signs and duplicate tokens", build_17),
    ("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery commands", build_18),
    ("19_stress_scale", "stress", "640 commands over 240 characters and 120 parties", build_19),
    ("20_stress_adversarial_churn", "stress", "600 interleaved create/update/remove/rollback cycles", build_20),
]


def main():
    os.makedirs(CASES, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p405_party_formation_assistant",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for cid, tag, desc, builder in BUILDERS:
        text = "\n".join(builder()) + "\n"
        with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({"id": cid, "tag": tag, "in_file": "cases/%s.in" % cid,
                                  "out_file": "cases/%s.out" % cid, "expected_exit_code": 0,
                                  "timeout_ms": 2000, "description": desc})
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=False)
        handle.write("\n")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
