"""Generate the deterministic Strategic Domination semantic test corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, body, description):
    lines = body if isinstance(body, list) else body.splitlines()
    CASES.append({
        "id": case_id,
        "tag": tag,
        "body": "\n".join(lines).strip("\n") + "\n",
        "description": description,
    })


add("01_smoke_basic", "smoke", """
INIT 5
STATS
QUERY ID 1
QUERY OWNER P
QUERY TERRAIN HILL
RANK 2
QUIT
""", "Initialize a small world and exercise the read-only surface.")

add("02_smoke_workflow", "smoke", """
INIT 8
RECRUIT 1 5
FORTIFY 1 4
ATTACK 1 2 10
QUERY ID 2
UNDO
STATS
QUIT
""", "Recruit, fortify, attack and roll back one complete turn.")

add("03_func_recruit", "functional", """
INIT 10
RECRUIT 1 6
RECRUIT 1 3
QUERY ID 1
RECRUIT 3 2
STATS
UNDO
QUERY ID 1
UNDO
STATS
""", "Recruitment costs, ownership guards and repeated undo.")

add("04_func_capture", "functional", """
INIT 12
RECRUIT 1 12
ATTACK 1 2 19
QUERY ID 2
QUERY OWNER P
RANK 5
STATS
""", "A decisive attack captures a hill province and changes rankings.")

add("05_func_attrition", "functional", """
INIT 10
RECRUIT 1 14
ATTACK 1 2 4
ATTACK 1 2 5
QUERY ID 2
FORTIFY 1 8
ATTACK 1 3 6
STATS
""", "Failed attacks inflict deterministic attrition while forts persist.")

add("06_func_fortify", "functional", """
INIT 5
FORTIFY 1 20
FORTIFY 1 20
FORTIFY 1 20
FORTIFY 1 20
FORTIFY 1 20
FORTIFY 1 1
QUERY ID 1
STATS
UNDO
""", "Fortification spending, the 100-point cap and rollback.")

add("07_func_undo_chain", "functional", """
INIT 7
RECRUIT 1 3
RECRUIT 1 3
FORTIFY 3 2
FORTIFY 1 2
ATTACK 1 2 9
UNDO
UNDO
STATS
QUERY ID 1
UNDO
UNDO
UNDO
STATS
""", "Nested snapshots replay state in strict reverse order.")

add("08_func_queries", "functional", """
INIT 9
QUERY ID 4
QUERY TERRAIN PLAIN
QUERY TERRAIN FOREST
QUERY OWNER E
QUERY OWNER P
QUERY ID 0
QUERY ID 10
QUERY OWNER X
QUERY TERRAIN LAVA
QUERY NOPE 1
STATS
""", "All query modes plus invalid filters and missing ids.")

add("09_func_ranking", "functional", """
INIT 8
RANK 8
RANK 20
RANK 0
RANK -1
RECRUIT 1 7
RANK 4
QUERY ID 1
""", "Ranking ties, top-k clamping and invalid k values.")

add("10_func_cross_state", "functional", """
INIT 15
RECRUIT 1 15
ATTACK 1 2 20
FORTIFY 2 5
RECRUIT 2 4
QUERY OWNER P
QUERY ID 2
RANK 6
STATS
UNDO
STATS
""", "Captured provinces accept later commands and participate in stats.")

add("11_edge_empty", "boundary", """
   
\t
QUIT
""", "Whitespace-only stdin exits without producing output.")

add("12_edge_thresholds", "boundary", """
INIT 3
RECRUIT 1 0
RECRUIT 1 1
RECRUIT 1 33
RECRUIT 1 1
FORTIFY 1 100
FORTIFY 1 99
FORTIFY 1 1
FORTIFY 1 1
QUERY ID 1
STATS
""", "Exact capacity and fortification boundaries on both sides.")

add("13_edge_zero_neg", "boundary", """
STATS
INIT 0
INIT 201
INIT -2
INIT 2
RECRUIT 1 0
RECRUIT 0 1
ATTACK 1 2 0
FORTIFY 1 0
RANK 0
QUERY ID 0
STATS
""", "Pre-initialization guards, zeros, negatives and out-of-range ids.")

add("14_edge_single", "boundary", """
INIT 1
ATTACK 1 1 1
QUERY OWNER P
QUERY OWNER E
RANK 5
STATS
INIT 3
RANK 10
QUERY TERRAIN PLAIN
""", "Single-province world, self attack and empty owner result.")

add("15_cf_early_exits", "control_flow", """
INIT 1
INIT
RECRUIT 1
ATTACK 1
STATS x
QUERY
UNDO
RANK 2
FORTIFY 99 2
RECRUIT 1 5
QUIT
STATS
NEVER
""", "Guard clauses and QUIT termination skip all trailing input.")

add("16_cf_loop_recovery", "control_flow", """
INIT 12
RECRUIT 1 20
ATTACK 1 2 15
RECRUIT 2 5
ATTACK 2 3 4
ATTACK 2 3 8
QUERY OWNER P
UNDO
QUERY OWNER P
STATS
""", "Alternating success and failure paths followed by recovery.")

add("17_err_syntax", "error_handling", """
STATS
INIT
INIT 4 extra
INIT abc
RECRUIT
RECRUIT 1
FORTIFY 1
ATTACK 1 2
QUERY 1
RANK
RANK 1 2
UNDO x
UNKNOWN 9
INIT 4
STATS
""", "Malformed arities, unknown commands and invalid numeric tokens.")

add("18_err_domain", "error_handling", """
INIT 6
RECRUIT x 2
RECRUIT 1 -5
ATTACK 1 2 0
FORTIFY 1 0
RANK x
QUERY ID x
UNDO
RECRUIT 1 2
ATTACK 1 2 5
UNDO
STATS
QUIT
""", "Domain errors are followed by valid recovery and undo.")

scale = ["INIT 40"]
for i in range(160):
    scale.append("RECRUIT 1 3")
    scale.append("ATTACK 1 {} {}".format((i % 20) + 2, (i % 5) + 2))
    scale.append("FORTIFY 1 1" if i % 4 == 0 else "QUERY ID 1")
    if i % 10 == 0:
        scale.append("STATS")
    if i % 15 == 0:
        scale.append("RANK 3")
add("19_stress_scale", "stress", scale,
    "Five hundred plus deterministic recruit, attack and reporting commands.")

randomizer = random.Random(2026)
churn = ["INIT 24"]
for _ in range(500):
    pick = randomizer.randrange(8)
    province = randomizer.randrange(1, 25)
    if pick == 0:
        churn.append("RECRUIT 1 {}".format(randomizer.randrange(1, 8)))
    elif pick == 1:
        churn.append("ATTACK 1 {} {}".format(randomizer.randrange(2, 25),
                                           randomizer.randrange(1, 12)))
    elif pick == 2:
        churn.append("FORTIFY 1 {}".format(randomizer.randrange(1, 8)))
    elif pick == 3:
        churn.append("UNDO")
    elif pick == 4:
        churn.append("QUERY ID {}".format(province))
    elif pick == 5:
        churn.append("QUERY OWNER {}".format(randomizer.choice(["P", "E"])))
    elif pick == 6:
        churn.append("RANK {}".format(randomizer.randrange(0, 30)))
    else:
        churn.append("STATS")
add("20_stress_adversarial_churn", "stress", churn,
    "Five hundred randomized but seeded interleaved state transitions.")


def main():
    """Write all inputs and the versioned manifest atomically enough for CI."""
    (ROOT / "cases").mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        name = case["id"] + ".in"
        path = ROOT / "cases" / name
        path.write_text(case["body"], encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p033_strategic_domination",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
