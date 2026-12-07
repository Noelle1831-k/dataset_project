"""Deterministic case generator for p343_sniper_squad_showdown (Model B).

Emits tests/cases/*.in plus tests/manifest.json. Seeded with 7777 so the
same 20 cases are reproduced on every machine.
"""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
MANIFEST_PATH = os.path.join(HERE, "manifest.json")
TASK_ID = "p343_sniper_squad_showdown"

RIFLES = ("M24", "AWM", "SR25", "TAC50")


def enlist(ident, rifle, skill, stealth, rng):
    return "ENLIST id=%s rifle=%s skill=%d stealth=%d range=%d" % (
        ident, rifle, skill, stealth, rng)


def engage(ident, distance):
    return "ENGAGE id=%s distance=%d" % (ident, distance)


def loadout(ident, **kwargs):
    parts = ["LOADOUT", "id=%s" % ident]
    for key in ("rifle", "skill", "stealth", "range"):
        if key in kwargs:
            parts.append("%s=%s" % (key, kwargs[key]))
    return " ".join(parts)


def filter_cmd(status, **kwargs):
    parts = ["FILTER", "status=%s" % status]
    for key in ("min_skill", "sort", "limit"):
        if key in kwargs:
            parts.append("%s=%s" % (key, kwargs[key]))
    return " ".join(parts)


def join(lines):
    return "\n".join(lines) + "\n"


def build_cases(rng):
    """Return the ordered list of (id, tag, description, body)."""
    cases = []

    cases.append((
        "01_smoke_basic", "smoke",
        "Single enlist, query, one shot, standdown and stats.",
        join([
            enlist("raven", "AWM", 80, 60, 900),
            "QUERY id=raven",
            engage("raven", 900),
            "STANDDOWN id=raven",
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "02_smoke_workflow", "smoke",
        "Two operatives, deployed filter and journal replay.",
        join([
            enlist("ghost", "M24", 70, 55, 600),
            enlist("hawk", "SR25", 65, 40, 1200),
            engage("ghost", 600),
            engage("hawk", 1400),
            filter_cmd("DEPLOYED", sort="score"),
            "STATS",
            "REPLAY steps=3",
            "EXIT",
        ])))

    cases.append((
        "03_func_enlist_loadout", "functional",
        "Full rifle catalogue plus loadout patching on READY operatives.",
        join([
            enlist("alpha", "M24", 50, 30, 400),
            enlist("bravo", "AWM", 60, 45, 700),
            enlist("charlie", "SR25", 55, 35, 1100),
            enlist("delta", "TAC50", 90, 70, 1800),
            loadout("alpha", rifle="TAC50", skill=75, range=1500),
            "QUERY id=alpha",
            loadout("bravo", stealth=80, range=250),
            "QUERY id=bravo",
            loadout("charlie", skill=1),
            "QUERY id=charlie",
            "FILTER status=READY sort=skill",
            "EXIT",
        ])))

    cases.append((
        "04_func_engage_hit_miss", "functional",
        "Hit and miss branches driven by skill, stealth and distance.",
        join([
            enlist("sniper", "AWM", 90, 60, 1000),
            engage("sniper", 1000),
            engage("sniper", 1200),
            engage("sniper", 1600),
            engage("sniper", 2400),
            "QUERY id=sniper",
            "STANDDOWN id=sniper",
            enlist("shadow", "M24", 95, 19, 800),
            engage("shadow", 800),
            "QUERY id=shadow",
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "05_func_standdown_cycle", "functional",
        "Three deploy/standdown cycles accumulate counters monotonically.",
        join([
            enlist("cycler", "SR25", 72, 44, 900),
            engage("cycler", 900),
            "STANDDOWN id=cycler",
            engage("cycler", 850),
            "STANDDOWN id=cycler",
            engage("cycler", 2600),
            "STANDDOWN id=cycler",
            "QUERY id=cycler",
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "06_func_query_missing", "functional",
        "QUERY against absent identifiers in several states.",
        join([
            "QUERY id=nobody",
            enlist("present", "M24", 33, 21, 300),
            "QUERY id=present",
            "QUERY id=Present",
            "QUERY id=nobody",
            loadout("nobody", skill=10),
            "STANDDOWN id=nobody",
            engage("nobody", 300),
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "07_func_filter_sort_skill", "functional",
        "Skill-descending ordering with identifier tie-breaks.",
        join([
            enlist("kilo", "M24", 50, 20, 500),
            enlist("juliet", "M24", 70, 20, 500),
            enlist("india", "M24", 70, 20, 500),
            enlist("hotel", "M24", 90, 20, 500),
            filter_cmd("ALL", sort="skill"),
            filter_cmd("READY", sort="skill", limit=2),
            filter_cmd("ALL", min_skill=70, sort="id"),
            "EXIT",
        ])))

    cases.append((
        "08_func_filter_sort_score_limit", "functional",
        "Score ordering after mixed engagement results, with limits.",
        join([
            enlist("one", "M24", 40, 30, 300),
            enlist("two", "AWM", 60, 30, 300),
            enlist("three", "TAC50", 80, 30, 300),
            enlist("four", "SR25", 20, 30, 300),
            engage("one", 300),
            engage("two", 300),
            engage("three", 300),
            engage("four", 300),
            engage("one", 900),
            filter_cmd("ALL", sort="score"),
            filter_cmd("ALL", sort="score", limit=2),
            filter_cmd("ALL", sort="score", min_skill=50),
            "EXIT",
        ])))

    cases.append((
        "09_func_replay_chain", "functional",
        "Journal accumulation across mixed accepted commands.",
        join([
            enlist("log1", "M24", 45, 25, 400),
            engage("log1", 400),
            "STANDDOWN id=log1",
            loadout("log1", rifle="AWM"),
            "QUERY id=log1",
            filter_cmd("ALL", sort="score"),
            "STATS",
            "REPLAY steps=2",
            "REPLAY steps=4",
            "REPLAY steps=100",
            "EXIT",
        ])))

    cases.append((
        "10_func_stats_rollup", "functional",
        "Multi-operative rollup verification of mean and median.",
        join([
            enlist("m1", "M24", 10, 50, 200),
            enlist("m2", "SR25", 30, 50, 200),
            enlist("m3", "AWM", 50, 50, 200),
            enlist("m4", "TAC50", 70, 50, 200),
            engage("m1", 200),
            engage("m3", 200),
            "STATS",
            "QUERY id=m2",
            "QUERY id=m4",
            "EXIT",
        ])))

    cases.append((
        "11_edge_empty", "boundary",
        "Empty registry behaviour with blank and whitespace-only lines.",
        join([
            "",
            "   ",
            "\t",
            "STATS",
            "REPLAY steps=1",
            filter_cmd("ALL", sort="id"),
            filter_cmd("KIA"),
            "QUERY id=ghost",
            "STANDDOWN id=ghost",
            "",
            "EXIT",
        ])))

    cases.append((
        "12_edge_thresholds", "boundary",
        "Exact bound sweeps for skill, stealth, range and distance.",
        join([
            enlist("lo", "M24", 1, 0, 100),
            enlist("hi", "TAC50", 100, 100, 2000),
            engage("lo", 50),
            engage("lo", 100),
            engage("hi", 50),
            engage("hi", 2000),
            engage("hi", 2050),
            enlist("edge", "M24", 35, 20, 1000),
            engage("edge", 1000),
            engage("edge", 1001),
            loadout("edge", skill=36),
            engage("edge", 1008),
            filter_cmd("ALL", min_skill=100, sort="skill"),
            filter_cmd("ALL", limit=1),
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "13_edge_zero_neg_extremes", "boundary",
        "Zero and negative literals rejected, extremes accepted.",
        join([
            enlist("zero", "M24", 0, 50, 500),
            enlist("neg", "M24", -5, 50, 500),
            enlist("plus", "M24", +5, +50, +500),
            enlist("maxed", "TAC50", 100, 100, 2000),
            "QUERY id=maxed",
            engage("plus", 50),
            engage("plus", 2500),
            filter_cmd("ALL", sort="score", limit=0),
            filter_cmd("ALL", sort="skill", limit=999),
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "14_edge_single_and_ties", "boundary",
        "Single operative plus identical-score identifier ties.",
        join([
            enlist("solo", "AWM", 65, 40, 500),
            "STATS",
            "FILTER status=READY sort=score",
            engage("solo", 500),
            "STATS",
            "FILTER status=DEPLOYED sort=score",
            enlist("tie_b", "M24", 50, 40, 400),
            enlist("tie_a", "M24", 50, 40, 400),
            enlist("tie_c", "M24", 50, 40, 400),
            engage("tie_b", 400),
            engage("tie_a", 400),
            engage("tie_c", 400),
            "FILTER status=DEPLOYED sort=score",
            "STATS",
            "EXIT",
        ])))

    cases.append((
        "15_cf_early_exits", "control_flow",
        "Terminator handling and unknown verbs before shutdown.",
        join([
            "STATS",
            "EXIT extra=1",
            "QUIT",
            "ENGAGE id=ghost distance=100",
            enlist("early", "M24", 40, 30, 300),
            "QUIT",
            "STATS",
            "",
            "EXIT",
        ])))

    cases.append((
        "16_cf_loop_continue_break", "control_flow",
        "Alternating valid and invalid lines with tab separators.",
        join([
            enlist("a1", "M24", 20, 25, 300),
            "bad_command",
            engage("a1", 300),
            "ENGAGE",
            "STANDDOWN id=a1",
            "STANDDOWN id=a1",
            enlist("a2", "AWM", 60, 25, 300),
            "\t",
            engage("a2", 300),
            "QUERY",
            "STATS extra=7",
            filter_cmd("ALL", sort="whatever"),
            "QUERY id=a2",
            "EXIT",
        ])))

    cases.append((
        "17_err_syntax_args", "error_handling",
        "Bare tokens, duplicate keys, missing keys and bad literals.",
        join([
            "ENLIST",
            "ENLIST id=raven rifle=AWM",
            "ENLIST id=raven id=hawk rifle=M24 skill=50 stealth=50 range=500",
            "ENLIST id=raven rifle=AWM skill=abc stealth=50 range=500",
            "ENLIST id=raven rifle=AWX skill=50 stealth=50 range=500",
            "ENLIST id=r rifle=M24 skill=50 stealth=50 range=500",
            "ENLIST id=raven! rifle=M24 skill=50 stealth=50 range=500",
            enlist("good", "M24", 50, 50, 500),
            "QUERY id=good extra=1",
            "REPLAY steps=0",
            "REPLAY steps=-3",
            "FILTER",
            "EXIT",
        ])))

    cases.append((
        "18_err_domain_recovery", "error_handling",
        "Domain errors followed by successful recovery commands.",
        join([
            "ENGAGE id=missing distance=100",
            "STANDDOWN id=missing",
            enlist("recover", "TAC50", 88, 66, 1200),
            enlist("recover", "M24", 10, 10, 100),
            engage("recover", 1200),
            loadout("recover", skill=95),
            "STANDDOWN id=recover",
            loadout("recover", rifle="AWM"),
            engage("recover", 1200),
            "QUERY id=recover",
            "STATS",
            "REPLAY steps=3",
            "EXIT",
        ])))

    used = []
    lines = []
    for idx in range(12):
        ident = "s%02d" % idx
        used.append(ident)
        lines.append(enlist(ident, rng.choice(RIFLES), rng.randint(30, 95),
                            rng.randint(25, 90), rng.randrange(100, 2001, 50)))
    for _ in range(560):
        roll = rng.randint(0, 99)
        target = rng.choice(used)
        if roll < 32:
            lines.append(engage(target, rng.randrange(50, 2501, 25)))
        elif roll < 48:
            lines.append("STANDDOWN id=%s" % target)
        elif roll < 62:
            lines.append(loadout(target, skill=rng.randint(1, 100),
                                 stealth=rng.randint(0, 100)))
        elif roll < 78:
            lines.append("QUERY id=%s" % target)
        elif roll < 88:
            lines.append(filter_cmd(rng.choice(("ALL", "READY", "DEPLOYED")),
                                    sort=rng.choice(("skill", "score", "id")),
                                    limit=rng.randint(1, 6)))
        elif roll < 94:
            lines.append("STATS")
        else:
            lines.append("REPLAY steps=%d" % rng.randint(1, 20))
    lines.append("STATS")
    lines.append("REPLAY steps=5")
    lines.append("EXIT")
    cases.append((
        "19_stress_scale", "stress",
        "Twelve operatives under 570 deterministic commands.",
        join(lines)))

    churn = []
    squad = ["c0", "c1", "c2", "c3", "c4", "c5"]
    churn.append(enlist(squad[0], "M24", 50, 50, 500))
    for step in range(300):
        target = squad[step % len(squad)]
        nxt = squad[(step + 1) % len(squad)]
        if step % 9 == 0:
            churn.append(enlist(nxt, rng.choice(RIFLES), rng.randint(5, 95),
                                rng.randint(0, 100),
                                rng.randrange(100, 2001, 100)))
        elif step % 9 == 1:
            churn.append(engage(target, rng.randrange(50, 2501, 25)))
        elif step % 9 == 2:
            churn.append("STANDDOWN id=%s" % target)
        elif step % 9 == 3:
            churn.append(loadout(target, rifle=rng.choice(RIFLES)))
        elif step % 9 == 4:
            churn.append("REPLAY steps=%d" % rng.randint(1, 8))
        elif step % 9 == 5:
            churn.append(filter_cmd("ALL", sort="score", limit=3))
        elif step % 9 == 6:
            churn.append("QUERY id=%s" % target)
        elif step % 9 == 7:
            churn.append("ENGAGE id=phantom%d distance=%d"
                         % (step, rng.randrange(50, 2501, 25)))
        else:
            churn.append("STATS")
    churn.append("REPLAY steps=6")
    churn.append("STATS")
    churn.append("EXIT")
    cases.append((
        "20_stress_adversarial_churn", "stress",
        "Interleaved create/update/remove/rollback/query churn cycles.",
        join(churn)))

    return cases


def main():
    """Materialise case inputs and the manifest."""
    rng = random.Random(7777)
    cases = build_cases(rng)
    if not os.path.isdir(CASES_DIR):
        os.makedirs(CASES_DIR)
    manifest_cases = []
    for case_id, tag, description, body in cases:
        in_path = os.path.join(CASES_DIR, case_id + ".in")
        with open(in_path, "w", encoding="utf-8") as handle:
            handle.write(body)
        manifest_cases.append({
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
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST_PATH, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))
    tags = {}
    for entry in manifest_cases:
        tags[entry["tag"]] = tags.get(entry["tag"], 0) + 1
    print("tags: %s" % tags)


if __name__ == "__main__":
    main()
