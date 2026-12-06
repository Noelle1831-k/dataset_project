"""Generate 23 deterministic Warlords semantic-preservation cases."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASES_DIR = os.path.join(HERE, "cases")
CASES = []
RNG = random.Random(2026)


def add_case(case_id, tag, text, description):
    """Register one input payload for later oracle recording."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "text": text if text.endswith("\n") else text + "\n",
        "description": description,
    })


add_case("01_smoke_basic", "smoke", """INIT
ADD 1 Alder crown plains 1200 400
ADD 2 Brine crown hills 800 200
QUERY crown
RANK 2
BUILD 1 5
QUIT
""", "Initialize, create two provinces, filter, rank and recruit.")
add_case("02_smoke_workflow", "smoke", """INIT
ADD 10 RedKeep red capital 1000 300
ADD 11 GreenField green plains 500 100
ADD 12 Watch green hills 220 40
BUILD 10 100
BUILD 11 20
QUERY green
RANK 2 green
RAID 10 11 300
RAID 10 12 100
QUERY red
UNDO 1
RANK 3
QUIT
""", "Full add-build-raid-query-undo gameplay path.")
add_case("03_func_create_and_query", "functional", """INIT
ADD 1 Alder a plains 0 120
ADD 2 Birch b forest 250 10
ADD 3 Cinder a hills 400 5
QUERY a
QUERY b forest
RANK 2 a
UNDO 1
QUERY a
QUIT
""", "Creation, owner and terrain filtering, ranking and one undo.")
add_case("04_func_build_partial", "functional", """INIT
ADD 1 limit a plains 4998 10
BUILD 1 10
BUILD 1 1
ADD 2 poor b hills 10 2
BUILD 2 5
ADD 3 rich c forest 0 25
BUILD 3 100
BUILD 3 2
ADD 4 cap d capital 7990 30
BUILD 4 20
QUIT
""", "Recruit bounded by capacity, treasury and exact remaining room.")
add_case("05_func_raid_capture", "functional", """INIT
ADD 1 red a plains 600 30
ADD 2 blue b hills 100 200
RAID 1 2 300
QUERY a
QUERY b
RANK 3
QUIT
""", "Successful capture transfers owner, survivors and all gold.")
add_case("06_func_raid_loss", "functional", """INIT
ADD 1 red a plains 50 0
ADD 2 blue b capital 900 50
RAID 1 2 50
QUERY a
QUERY b
BUILD 2 10
QUIT
""", "Failed raid destroys sent troops and applies integer defender losses.")
add_case("07_func_query_terrain", "functional", """INIT
ADD 1 n1 a plains 1 1
ADD 2 n2 a forest 2 2
ADD 3 n3 a hills 3 3
ADD 4 n4 b capital 4 4
QUERY a forest
QUERY a capital
QUERY c
RANK 2
QUIT
""", "Terrain-filtered listings and absent-owner empty result.")
add_case("08_func_rank_tie", "functional", """INIT
ADD 1 a red plains 10 5
ADD 2 b red plains 10 5
ADD 3 c red forest 0 80
ADD 4 d red hills 0 55
ADD 5 e red capital 0 5
ADD 6 f blue plains 10 6
RANK 4
RANK 3 red
QUERY red
QUIT
""", "Five-way integer score tie resolved by ascending id.")
add_case("09_func_undo_single", "functional", """INIT
ADD 1 a a plains 10 10
BUILD 1 3
UNDO 1
QUERY a
ADD 2 b b hills 50 50
RAID 1 2 50
UNDO 1
QUERY b
QUIT
""", "Single-step undo restores recruits and failed raid losses.")
add_case("10_func_undo_chain", "functional", """INIT
ADD 1 a a plains 100 50
ADD 2 b b hills 100 50
ADD 3 c b forest 100 50
BUILD 1 2
RAID 1 2 100
UNDO 2
QUERY b
UNDO 2
QUERY a
RANK 2
QUIT
""", "Multi-step snapshot replay removes build, raid and later entities.")
add_case("11_func_cross_command", "functional", """INIT
ADD 1 a a capital 100 10
ADD 2 b b forest 300 80
ADD 3 c b plains 50 0
BUILD 1 5
RAID 1 2 50
RAID 3 1 50
QUERY b
BUILD 2 10
QUERY a
UNDO 1
RANK 2 b
QUIT
""", "Cross-command state carries through failed raids, builds and undo.")
add_case("12_func_owner_filters", "functional", """INIT
ADD 1 one red hills 100 10
ADD 2 two blue plains 50 5
ADD 3 three red forest 25 0
ADD 4 four blue capital 500 100
QUERY red
QUERY blue plains
QUERY nobody
RANK 2 blue
UNDO 1
QUERY blue
QUIT
""", "Owner filters, terrain intersection and owner-scoped statistics.")
add_case("13_edge_empty", "boundary", " \n\n\t\n  \n", "Whitespace-only stdin produces no output.")
add_case("14_edge_thresholds", "boundary", """INIT
ADD 1 edge a plains 4997 9
BUILD 1 3
BUILD 1 1
ADD 2 hill a hills 3999 3
BUILD 2 1
ADD 3 gold a forest 0 2
BUILD 3 1
ADD 4 max b capital 8000 1
BUILD 4 1
ADD 5 tie a capital 45 0
ADD 6 wall b hills 10 0
RAID 5 6 45
QUIT
""", "Exact capacity, exact treasury and attack equal to defense.")
add_case("15_edge_zero_neg_extremes", "boundary", """INIT
ADD 1 zero z plains 0 0
BUILD 1 1
ADD 2 neg z plains -1 0
ADD 3 badgold z forest 0 -5
ADD 0 zero z hills 0 0
ADD 1000001 x z plains 0 0
QUERY z
RANK 1
RANK 0
UNDO -1
BUILD 999 1
QUIT
""", "Zero resources, signed extremes, id limits and recovery.")
add_case("16_edge_single_and_ties", "boundary", """INIT
ADD 7 only solo capital 0 0
QUERY solo
QUERY solo plains
RANK 1
RANK 5
UNDO 1
QUERY solo
RANK 1
QUIT
""", "Single entity, empty filters, oversized top-k and empty stats.")
add_case("17_edge_capacity_duplicate", "boundary", """INIT
ADD 1 dup a plains 0 0
ADD 1 dup2 b hills 0 0
ADD 0 x a
ADD 1000001 x a
""" + "\n".join("ADD %d bulk%d bulk plains 0 0" % (i, i) for i in range(2, 257)) + """
ADD 257 extra a plains 0 0
QUIT
""", "Duplicate ids, id bounds and the hard 256-province capacity.")
add_case("18_cf_early_exits", "control_flow", """INIT
ADD
ADD 1
ADD 1 only
ADD 1 valid a nope 0 0
ADD 1 valid a plains x 0
ADD 1 valid a plains 0 y
BUILD 99 5
RAID 1 1 1
RAID 1 2 1
ADD 2 same a plains 10 10
RAID 1 2 1
RAID 2 1 20
ADD 3 b b plains 5 1
RAID 1 3 1
QUERY b
QUIT
""", "Guard clauses reject malformed commands before state changes.")
add_case("19_cf_loop_continue_break", "control_flow", """INIT
""" + "\n".join("ADD %d p%d %s %s %d %d" % (
    i, i, "alpha" if i % 3 == 0 else "beta",
    ("plains", "hills", "forest", "capital")[i % 4], i * 7, i) for i in range(1, 31)) + """
QUERY alpha forest
BOGUS sample
QUERY beta hills
RANK 5 alpha
QUERY nobody capital
RANK 2 beta
QUERY alpha
QUIT
ADD 99 never never plains 1 1
QUERY never
""", "Filter loops, continue paths and QUIT breaking the input loop.")
add_case("20_err_syntax_args", "error_handling", """INIT 1
ADD 1
BUILD
BUILD 1
RAID 1 2
UNDO
QUERY
RANK
BOGUS now
add 1 name owner plains 1 1
QUIT now
QUIT
""", "Wrong arity and unknown commands followed by a clean quit.")
add_case("21_err_domain_recovery", "error_handling", """INIT
ADD 1 a a plains 10 10
ADD 1 b b hills 0 0
ADD 2 b b hills 10 0
BUILD 3 1
RAID 1 2 11
RAID 1 1 1
UNDO 5
QUERY a
BUILD 1 1
RAID 1 2 9
QUERY b
QUIT
""", "Domain errors do not corrupt state and valid commands recover.")
add_case("22_stress_scale", "stress", """INIT
""" + "\n".join("ADD %d p%d %s %s %d %d" % (
    i, i, ("red", "blue", "green", "gold")[i % 4],
    ("plains", "hills", "forest", "capital")[i % 4],
    (i * 13) % 900, (i * 17) % 400) for i in range(1, 161)) + """
""" + "\n".join("BUILD %d %d" % (
    RNG.randint(1, 160), RNG.choice([1, 3, 7, 20, 50, 250, 4000]))
    for _ in range(180)) + """
""" + "\n".join("RAID %d %d %d" % (
    RNG.randint(1, 160), RNG.randint(1, 160),
    RNG.choice([1, 5, 20, 80, 300, 900])) for _ in range(150)) + """
""" + "\n".join("UNDO %d" % RNG.randint(1, 5) for _ in range(80)) + """
""" + "\n".join(
    ("RANK %d %s" % (RNG.randint(1, 8), RNG.choice(["red", "blue", "green", "gold"])))
    if i % 2 == 0 else
    ("QUERY %s %s" % (RNG.choice(["red", "blue", "green", "gold"]),
     RNG.choice(["plains", "hills", "forest", "capital"])))
    for i in range(60)) + """
QUIT
""", "700 deterministic commands exercising scale and snapshot bounds.")


def churn_lines():
    """Build an adversarial add/build/raid/query/undo interleaving."""
    lines = ["INIT"]
    next_id = 1
    for step in range(34):
        if step < 30:
            owner = "red" if step % 2 == 0 else "blue"
            terrain = ("plains", "hills", "forest", "capital")[(step + 1) % 4]
            lines.append("ADD %d c%d %s %s %d %d" % (
                next_id, next_id, owner, terrain, (step * 29) % 700, step * 3))
            next_id += 1
        lines.append("BUILD %d %d" % (RNG.randint(1, next_id - 1),
                                      RNG.choice([1, 4, 12, 60, 900])))
        if step % 2 == 0:
            lines.append("RAID %d %d %d" % (
                RNG.randint(1, next_id - 1), RNG.randint(1, next_id - 1),
                RNG.choice([2, 10, 40, 200])))
        lines.append("QUERY %s" % RNG.choice(["red", "blue", "gold"]))
        lines.append("RANK %d %s" % (RNG.randint(1, 6),
                                     RNG.choice(["red", "blue"])))
        lines.append("UNDO %d" % RNG.randint(1, 3))
    lines.append("QUIT")
    return lines


add_case("23_stress_adversarial_churn", "stress", "\n".join(churn_lines()) + "\n",
         "Interleaved creation, recruiting, raids, listings and rollback.")


def main():
    """Write every input case and the complete manifest."""
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        name = case["id"] + ".in"
        path = os.path.join(CASES_DIR, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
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
        "task_id": "p009_warlords",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(manifest_cases))


if __name__ == "__main__":
    main()
