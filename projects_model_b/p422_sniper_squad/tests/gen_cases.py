"""Deterministic case generator for the Sniper Squad command engine."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)


def add_case(case_id, tag, body, description):
    return {
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
        "body": body.strip("\n") + "\n",
    }


def threshold_body():
    return """
INIT budget=1000
RECRUIT id=s01 skill=50 stealth=40 weapon=light
MISSION id=eq threat=126 difficulty=3 reward=100
MISSION id=under threat=125 difficulty=3 reward=100
MISSION id=over threat=127 difficulty=3 reward=100
ASSIGN sniper=s01 mission=eq
FIRE mission=eq
ASSIGN sniper=s01 mission=under
FIRE mission=under
ASSIGN sniper=s01 mission=over
FIRE mission=over
REPORT
"""


def empty_body():
    return """
INIT budget=0
REPORT
REPORT mode=filter field=skill min=0 max=100 order=asc limit=5
REPORT mode=leaderboard field=cleared limit=3
REPORT mode=mission id=missing
"""


def syntax_body():
    return """
INIT budget=600
RECRUIT id=s1 skill=50 stealth=50
BADCOMMAND thing=1
RECRUIT id=s1 skill=50 stealth=50 weapon=medium
RECRUIT id=s1 skill=50 stealth=50 weapon=light extra=1
RECRUIT id=s1 id=s2 skill=50 stealth=50 weapon=light
RECRUIT id=waytoolongidentifier skill=50 stealth=50 weapon=light
RECRUIT id=s2 skill=+50 stealth=50 weapon=light
MISSION id=m1 threat=10 difficulty=1 reward=1001
REPORT mode=nonsense
REPORT mode=filter field=skill min=90 max=10 order=desc limit=2
RECRUIT id=s3 skill=60 stealth=60 weapon=light
REPORT mode=query id=s3
"""


def domain_body():
    return """
INIT budget=300
RECRUIT id=s1 skill=40 stealth=30 weapon=light
RECRUIT id=s1 skill=40 stealth=30 weapon=light
RECRUIT id=s9 skill=100 stealth=100 weapon=heavy
MISSION id=m1 threat=70 difficulty=2 reward=100
ASSIGN sniper=s1 mission=m2
ASSIGN sniper=s9 mission=m1
ASSIGN sniper=s1 mission=m1
FIRE mission=m1
ASSIGN sniper=s1 mission=m1
FIRE mission=m2
ROLLBACK steps=99
ROLLBACK steps=0
ROLLBACK steps=1
REPORT mode=query id=s9
RECRUIT id=s2 skill=30 stealth=20 weapon=light
MISSION id=m2 threat=40 difficulty=1 reward=50
ASSIGN sniper=s2 mission=m2
FIRE mission=m2
REPORT mode=mission id=m2
"""


def stress_scale():
    lines = ["INIT budget=1000000"]
    for index in range(40):
        skill = (index * 13 + 7) % 101
        stealth = (index * 17 + 11) % 101
        weapon = "heavy" if index % 2 else "light"
        lines.append(f"RECRUIT id=s{index:02d} skill={skill} stealth={stealth} weapon={weapon}")
    for index in range(30):
        threat = 20 + (index * 7) % 200
        difficulty = 1 + index % 5
        reward = 50 + (index * 10) % 400
        lines.append(f"MISSION id=m{index:02d} threat={threat} difficulty={difficulty} reward={reward}")
    for index in range(30):
        lines.append(f"ASSIGN sniper=s{index:02d} mission=m{index:02d}")
        lines.append(f"FIRE mission=m{index:02d}")
    for index in range(400):
        lines.append(f"REPORT mode=query id=s{(index * 3) % 40:02d}")
    for index in range(100):
        low = (index * 5) % 100
        high = min(100, low + 30)
        order = "asc" if index % 2 else "desc"
        limit = 1 + index % 5
        lines.append(f"REPORT mode=filter field=skill min={low} max={high} order={order} limit={limit}")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


def stress_churn():
    lines = ["INIT budget=500000"]
    for index in range(80):
        skill = (index * 11 + 5) % 101
        stealth = (index * 19 + 9) % 101
        weapon = "heavy" if index % 3 == 0 else "light"
        threat = 20 + (index * 3) % 220
        difficulty = 1 + index % 5
        reward = 40 + (index * 9) % 300
        lines.append(f"RECRUIT id=c{index:02d} skill={skill} stealth={stealth} weapon={weapon}")
        lines.append(f"MISSION id=t{index:02d} threat={threat} difficulty={difficulty} reward={reward}")
        lines.append(f"ASSIGN sniper=c{index:02d} mission=t{index:02d}")
        lines.append(f"FIRE mission=t{index:02d}")
        lines.append(f"REPORT mode=query id=c{index:02d}")
        lines.append("ROLLBACK steps=2")
        lines.append(f"REPORT mode=mission id=t{index:02d}")
    lines.append("REPORT")
    lines.append("QUIT")
    return "\n".join(lines)


def build_cases():
    cases = []
    cases.append(add_case("01_smoke_basic", "smoke", """
INIT budget=500
RECRUIT id=s01 skill=80 stealth=70 weapon=heavy
MISSION id=m01 threat=100 difficulty=3 reward=200
ASSIGN sniper=s01 mission=m01
FIRE mission=m01
REPORT
REPORT mode=query id=s01
EXIT
""", "single successful strike and summary report"))
    cases.append(add_case("02_smoke_workflow", "smoke", """
INIT budget=900
RECRUIT id=s01 skill=70 stealth=60 weapon=heavy
RECRUIT id=s02 skill=90 stealth=40 weapon=light
MISSION id=m01 threat=80 difficulty=2 reward=120
MISSION id=m02 threat=150 difficulty=4 reward=220
ASSIGN sniper=s02 mission=m01
FIRE mission=m01
ASSIGN sniper=s01 mission=m02
FIRE mission=m02
REPORT
""", "two-sniper planning and resolution workflow"))
    cases.append(add_case("03_func_recruit", "functional", """
INIT budget=1000
RECRUIT id=a1 skill=0 stealth=0 weapon=light
RECRUIT id=a2 skill=100 stealth=100 weapon=heavy
REPORT mode=query id=a1
REPORT mode=query id=a2
REPORT
""", "recruit cost extremes and entity queries"))
    cases.append(add_case("04_func_mission", "functional", """
INIT budget=1000
RECRUIT id=s01 skill=60 stealth=60 weapon=heavy
MISSION id=m01 threat=30 difficulty=1 reward=10
MISSION id=m02 threat=90 difficulty=3 reward=80
MISSION id=m03 threat=200 difficulty=5 reward=300
REPORT mode=mission id=m01
REPORT mode=mission id=m03
REPORT
""", "mission construction, target derivation and lookup"))
    cases.append(add_case("05_func_assign", "functional", """
INIT budget=800
RECRUIT id=s01 skill=55 stealth=45 weapon=light
RECRUIT id=s02 skill=75 stealth=65 weapon=heavy
MISSION id=m01 threat=50 difficulty=2 reward=100
MISSION id=m02 threat=90 difficulty=3 reward=150
ASSIGN sniper=s01 mission=m01
ASSIGN sniper=s02 mission=m02
REPORT mode=query id=s01
REPORT mode=mission id=m01
REPORT mode=mission id=m02
""", "parallel assignments and paired state visibility"))
    cases.append(add_case("06_func_fire_success", "functional", """
INIT budget=400
RECRUIT id=s01 skill=65 stealth=35 weapon=heavy
MISSION id=m01 threat=90 difficulty=2 reward=180
ASSIGN sniper=s01 mission=m01
FIRE mission=m01
REPORT mode=mission id=m01
REPORT mode=query id=s01
REPORT
""", "successful shot updates budget, mission and sniper"))
    cases.append(add_case("07_func_fire_failure", "functional", """
INIT budget=300
RECRUIT id=s01 skill=20 stealth=10 weapon=light
MISSION id=m01 threat=180 difficulty=4 reward=250
ASSIGN sniper=s01 mission=m01
FIRE mission=m01
REPORT mode=mission id=m01
REPORT mode=query id=s01
REPORT
""", "failed shot applies penalty and terminal mission status"))
    cases.append(add_case("08_func_rollback", "functional", """
INIT budget=1000
RECRUIT id=s01 skill=70 stealth=50 weapon=light
MISSION id=m01 threat=80 difficulty=2 reward=120
ASSIGN sniper=s01 mission=m01
REPORT
ROLLBACK steps=1
REPORT mode=mission id=m01
ROLLBACK steps=2
REPORT
ROLLBACK steps=9
""", "layered rollback restores assignment and history boundaries"))
    cases.append(add_case("09_func_filter_sort", "functional", """
INIT budget=1500
RECRUIT id=s03 skill=70 stealth=20 weapon=light
RECRUIT id=s01 skill=70 stealth=80 weapon=heavy
RECRUIT id=s02 skill=40 stealth=70 weapon=light
RECRUIT id=s04 skill=90 stealth=10 weapon=light
REPORT mode=filter field=skill min=50 max=90 order=asc limit=10
REPORT mode=filter field=stealth min=50 max=90 order=desc limit=2
""", "range predicates, sorting direction and id tie-breaks"))
    cases.append(add_case("10_func_leaderboard_query", "functional", """
INIT budget=1500
RECRUIT id=s01 skill=60 stealth=60 weapon=heavy
RECRUIT id=s02 skill=85 stealth=40 weapon=light
RECRUIT id=s03 skill=85 stealth=80 weapon=heavy
MISSION id=m01 threat=40 difficulty=1 reward=80
ASSIGN sniper=s02 mission=m01
FIRE mission=m01
REPORT mode=leaderboard field=skill limit=3
REPORT mode=leaderboard field=cleared limit=1
REPORT mode=query id=s02
""", "top-K leaderboards and cross-command cleared counters"))
    cases.append(add_case("11_edge_empty", "boundary", empty_body(), "empty registries and absent lookup"))
    cases.append(add_case("12_edge_thresholds", "boundary", threshold_body(), "power equality, one-under and one-over sweeps"))
    cases.append(add_case("13_edge_zero_neg_extremes", "boundary", """
INIT budget=50
RECRUIT id=s00 skill=0 stealth=0 weapon=heavy
MISSION id=m00 threat=10 difficulty=1 reward=0
ASSIGN sniper=s00 mission=m00
FIRE mission=m00
MISSION id=m01 threat=100 difficulty=3 reward=0
ASSIGN sniper=s00 mission=m01
FIRE mission=m01
REPORT
REPORT mode=filter field=skill min=0 max=0 order=asc limit=5
""", "minimum skill, zero reward and negative budget after penalty"))
    cases.append(add_case("14_edge_single_and_ties", "boundary", """
INIT budget=1200
RECRUIT id=t03 skill=75 stealth=40 weapon=light
RECRUIT id=t01 skill=75 stealth=40 weapon=light
RECRUIT id=t02 skill=75 stealth=40 weapon=light
RECRUIT id=z99 skill=99 stealth=1 weapon=heavy
REPORT mode=filter field=skill min=75 max=100 order=desc limit=10
REPORT mode=leaderboard field=skill limit=2
REPORT mode=query id=t02
""", "single dominant entity and equal-key canonical ties"))
    cases.append(add_case("15_cf_early_exits", "control_flow", """
INIT budget=200
RECRUIT id=s01 skill=50 stealth=50 weapon=light
REPORT
EXIT trailing=ignored
RECRUIT id=s02 skill=90 stealth=90 weapon=heavy
FIRE mission=none
""", "EXIT short-circuits the input loop"))
    cases.append(add_case("16_cf_loop_continue_break", "control_flow", """
INIT budget=700

RECRUIT id=s01 skill=30 stealth=20 weapon=light
MISSION id=m01 threat=250 difficulty=5 reward=200
ASSIGN sniper=s01 mission=m01
FIRE mission=m01
RECRUIT id=s02 skill=90 stealth=80 weapon=heavy
MISSION id=m02 threat=40 difficulty=1 reward=100
ASSIGN sniper=s02 mission=m02
FIRE mission=m02
RECRUIT id=s03 skill=65 stealth=55 weapon=light
MISSION id=m03 threat=120 difficulty=2 reward=110
ASSIGN sniper=s03 mission=m03
FIRE mission=m03
REPORT
QUIT
""", "blank lines, guarded branches, alternating outcomes and QUIT"))
    cases.append(add_case("17_err_syntax_args", "error_handling", syntax_body(), "malformed tokens followed by valid recovery"))
    cases.append(add_case("18_err_domain_recovery", "error_handling", domain_body(), "missing ids, duplicates and rollback errors then recovery"))
    cases.append(add_case("19_stress_scale", "stress", stress_scale(), "630+ deterministic recruit, mission and report operations"))
    cases.append(add_case("20_stress_adversarial_churn", "stress", stress_churn(), "interleaved commit, fire, query and double rollback cycles"))
    return cases


def main():
    cases = build_cases()
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p422_sniper_squad",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    random_probe = RNG.randint(1, 100)
    for case in cases:
        body = case.pop("body")
        (CASES / f"{case['id']}.in").write_text(body, encoding="utf-8")
        if case["tag"] == "stress":
            case["description"] = case["description"] + f" (seed probe {random_probe})"
        manifest["cases"].append(case)
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
