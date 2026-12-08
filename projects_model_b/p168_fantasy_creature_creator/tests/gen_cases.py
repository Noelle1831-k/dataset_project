"""Deterministic case generator for the Fantasy Creature Creator protocol."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)
SPECIES = ("dragon", "sylph", "kraken", "wyrm", "sprite")
PARTS = ("head", "body", "wings", "tail")
SORTS = ("score", "rarity", "gen")
ENTRIES = []


def add(name, tag, lines, description, timeout=2000):
    """Write one .in case and register its manifest entry."""
    os.makedirs(CASES, exist_ok=True)
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    ENTRIES.append({
        "id": name,
        "tag": tag,
        "in_file": "cases/%s.in" % name,
        "out_file": "cases/%s.out" % name,
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    })


def create(cid, species, hue=0, head=1, body=1, wings=1, tail=1, pattern=0, name=None):
    """Render one CREATE command line."""
    return ("CREATE id=%s name=%s species=%s head=%d body=%d wings=%d tail=%d "
            "pattern=%d hue=%d" % (cid, name or cid, species, head, body, wings,
                                   tail, pattern, hue))


def population(prefix, count, start=0):
    """Render a varied, deterministic population of CREATE lines."""
    lines = []
    for i in range(count):
        idx = start + i
        lines.append(create("%s%02d" % (prefix, idx), SPECIES[idx % 5],
                            (idx * 37) % 360, 1 + idx % 9, 1 + (idx * 2) % 9,
                            1 + (idx * 3) % 9, 1 + (idx * 5) % 9, idx % 6))
    return lines


def tie_population():
    """Three creatures sharing parts but differing in name and id ordering."""
    return [
        create("t2", "kraken", 200, 4, 4, 4, 4, 2, name="bramble"),
        create("t1", "kraken", 200, 4, 4, 4, 4, 2, name="alder"),
        create("t3", "kraken", 200, 4, 4, 4, 4, 2, name="cedar"),
    ]


def case_smoke():
    add("01_smoke_basic", "smoke", [
        create("s1", "dragon", 12, 3, 4, 2, 5, 1),
        create("s2", "sylph", 118, 2, 3, 5, 1, 2),
        create("s3", "kraken", 201, 5, 6, 1, 2, 3),
        "FILTER", "STATS", "LEADERBOARD k=3", "EXIT",
    ], "Create three creatures then dump, score and rank them.")
    add("02_smoke_workflow", "smoke", [
        create("w1", "wyrm", 302, 2, 3, 4, 5, 1),
        "EVOLVE id=w1 part=tail", "EVOLVE id=w1 part=wings",
        "FILTER id=w1", "STATS", "ROLLBACK steps=1", "FILTER id=w1",
        "EXIT",
    ], "Create, evolve twice, inspect, roll back one step, re-inspect.")


def case_functional():
    add("03_func_create_evolve", "functional", [
        create("f1", "dragon", 5, 1, 2, 3, 4, 0),
        "EVOLVE id=f1 part=head", "EVOLVE id=f1 part=body",
        "EVOLVE id=f1 part=wings", "EVOLVE id=f1 part=tail",
        "FILTER id=f1", "STATS", "EXIT",
    ], "Evolve all four parts of one creature and verify playout.")
    add("04_func_remove_readd", "functional", [
        create("r1", "sprite", 91, 2, 2, 2, 2, 4),
        create("r2", "dragon", 1, 7, 3, 1, 8, 5),
        create("r3", "kraken", 205, 3, 8, 2, 4, 1),
        "REMOVE id=r2", "FILTER", "REMOVE id=r1",
        create("r2", "wyrm", 299, 1, 1, 9, 1, 2), "STATS",
        "LEADERBOARD k=4", "EXIT",
    ], "Remove, re-create under the same id and re-rank.")
    add("05_func_rollback_chain", "functional", [
        create("b1", "wyrm", 40, 3, 3, 3, 3, 0),
        create("b2", "wyrm", 41, 4, 4, 4, 4, 1),
        "EVOLVE id=b1 part=head", "REMOVE id=b2",
        "EVOLVE id=b1 part=body", "ROLLBACK steps=1", "FILTER",
        "ROLLBACK steps=2", "FILTER", "ROLLBACK steps=10", "STATS",
        "EXIT",
    ], "Charge the journal then unwind it in decreasing chunks.")
    add("06_func_filter_predicates", "functional", population("p", 8) + [
        "FILTER species=sylph", "FILTER min_score=9000",
        "FILTER max_score=12000", "FILTER species=dragon min_score=8000",
        "FILTER id=p03", "FILTER species=kraken id=p02",
        "STATS species=wyrm", "EXIT",
    ], "Every predicate dimension including impossible conjunctions.")
    add("07_func_filter_sort_limit", "functional", population("q", 7) + [
        "FILTER sort=rarity order=asc", "FILTER sort=gen order=desc limit=3",
        "FILTER sort=score order=asc", "FILTER sort=rarity order=desc limit=2",
        "FILTER limit=100", "EXIT",
    ], "Sort keys, both orders and limit caps.")
    add("08_func_leaderboard_ties", "functional", tie_population() + [
        "LEADERBOARD k=1", "LEADERBOARD k=3", "LEADERBOARD k=50",
        "FILTER sort=score order=desc", "EXIT",
    ], "Leaderboard tie-breaks, k boundaries and full ordering.")
    add("09_func_stats_distribution", "functional", population("m", 9) + [
        "STATS", "STATS species=dragon", "STATS species=sprite",
        "STATS species=wyrm", "EXIT",
    ], "Odd-count median, p90 and species-scoped rollups.")
    even_pop = [create("e%02d" % i, SPECIES[i % 5], i * 11, 1 + i % 9,
                       1 + (i * 4) % 9, 1 + (i * 7) % 9, 1 + (i * 2) % 9, i % 6)
                for i in range(6)]
    add("10_func_cross_command_state", "functional", even_pop + [
        "EVOLVE id=e00 part=head", "EVOLVE id=e01 part=tail",
        "REMOVE id=e02", "STATS", "LEADERBOARD k=2", "ROLLBACK steps=3",
        "STATS", "LEADERBOARD k=2", "FILTER limit=2", "EXIT",
    ], "Even-count median across a mixed create/evolve/remove/undo sequence.")


def case_boundary():
    add("11_edge_empty", "boundary", [
        "", "   ", "", "FILTER", "STATS", "LEADERBOARD k=2",
        "ROLLBACK steps=1", "FILTER limit=5", "", "EXIT",
    ], "Queries against an empty registry and blank-line tolerance.")
    add("12_edge_thresholds", "boundary", [
        create("h0", "dragon", 0, 1, 1, 1, 1, 0),
        create("h9", "dragon", 359, 9, 9, 9, 9, 5),
        create("hz", "dragon", 360, 1, 1, 1, 1, 0),
        create("hb", "dragon", 180, 1, 1, 1, 1, 6),
        "EVOLVE id=h9 part=head", "EVOLVE id=h0 part=pattern",
        "FILTER id=h9 sort=gen", "STATS", "EXIT",
    ], "Colour, tier and pattern bounds with off-by-one violations.")
    add("13_edge_zero_neg_extremes", "boundary", [
        create("n1", "sprite", -1, 1, 1, 1, 1, 0),
        create("n2", "sprite", 0, -3, 1, 1, 1, 0),
        create("n3", "sprite", 0, 3, 3, 3, 3, -1),
        create("n4", "sprite", 0, 3, 4, 4, 4, 1),
        create("n5", "sprite", 0, 999999999999, 1, 1, 1, 0),
        create("n6", "sprite", 0, 1, 1, 1, 1, 0, name=""),
        "ROLLBACK steps=0", "ROLLBACK steps=-1", "ROLLBACK steps=65",
        "LEADERBOARD k=0", "FILTER limit=-1", "FILTER min_score=99999999999",
        "FILTER", "EXIT",
    ], "Negative, zero, signed and extreme numeric arguments.")
    add("14_edge_single_and_ties", "boundary", tie_population() + [
        "FILTER limit=1", "FILTER limit=2", "FILTER sort=gen order=asc",
        "STATS", "LEADERBOARD k=2", "EXIT",
    ], "Identical scores resolved strictly by name then id.")
    add("15_edge_journal_cap", "boundary", population("j", 4) + [
        "EVOLVE id=j00 part=head", "ROLLBACK steps=64",
        "STATS", "CREATE id=j99 name=j99 species=dragon head=2 body=2 wings=2 tail=2 pattern=2 hue=2",
        "ROLLBACK steps=1", "ROLLBACK steps=1", "STATS", "EXIT",
    ], "Rollback larger than the journal depth is clamped, not failed.")


def case_control_flow():
    add("16_cf_early_exits", "control_flow", [
        "STATS", "BOGUS", "CREATE id=x1 name=x1 species=dragon head=1 body=1 wings=1 tail=1 pattern=0 hue=0",
        "FILTER id=x1", "EXIT", "STATS", "LEADERBOARD k=3",
    ], "Explicit EXIT stops the loop before trailing commands run.")
    add("17_cf_loop_continue_break", "control_flow", [
        "", "FILTER", "   ", "STATS", "LEADERBOARD k=1", "",
        create("k1", "kraken", 7, 1, 1, 1, 1, 0), "", "EVOLVE id=k1 part=tail",
        "REMOVE id=k1", "", "STATS", "FILTER id=k1", "QUIT",
        create("k2", "sylph", 8, 1, 1, 1, 1, 0), "STATS",
    ], "Blank lines, QUIT short-circuit and trailing commands after QUIT.")
    add("18_cf_error_recovery", "control_flow", [
        "CREATE", "EVOLVE id=zz part=head", "REMOVE id=zz",
        "ROLLBACK steps=abc", "FILTER sort=bogus", "LEADERBOARD k=99",
        create("c1", "dragon", 2, 2, 2, 2, 2, 1), "EVOLVE id=c1 part=head",
        "STATS", "FILTER id=c1", "EXIT",
    ], "Alternating failures and successes keep the engine alive.")


def case_errors():
    add("19_err_syntax_args", "error_handling", [
        "CREATE id=z name=z species=dragon head=1 body=1 wings=1 tail=1 pattern=0",
        "CREATE id=z name=z species=dragon head=1 body=1 wings=1 tail=1 pattern=0 hue=0 extra=7",
        "CREATE id=z name=z species=dragon head=one body=1 wings=1 tail=1 pattern=0 hue=0",
        "CREATE id=z name=z species=dragon head=1 head=2 body=1 wings=1 tail=1 pattern=0 hue=0",
        "CREATE id=z name=z species=elf head=1 body=1 wings=1 tail=1 pattern=0 hue=0",
        "EVOLVE id=z part=neck", "EVOLVE id=z part=head extra=1",
        "FILTER species=", "FILTER sort=rank order=desc",
        "STATS species=elf", "LEADERBOARD", "ROLLBACK",
        create("ok1", "dragon", 0, 1, 1, 1, 1, 0), "STATS", "EXIT",
    ], "Malformed tokens, unknown keys, bad types and odd species.")
    add("20_err_domain_recovery", "error_handling", [
        "EVOLVE id=ghost part=head", "REMOVE id=ghost",
        create("d1", "sprite", 90, 9, 9, 9, 9, 5),
        "EVOLVE id=d1 part=head", create("d1", "sprite", 90, 1, 1, 1, 1, 0),
        "EVOLVE id=d1 part=body", "ROLLBACK steps=1", "FILTER id=d1",
        "STATS", "EXIT",
    ], "NOT_FOUND, RANGE and duplicate id errors followed by valid recovery.")


def stress_scale():
    lines = []
    pool = []
    for i in range(300):
        cid = "c%03d" % i
        lines.append(create(cid, SPECIES[i % 5], RNG.randrange(0, 360),
                            RNG.randrange(1, 10), RNG.randrange(1, 10),
                            RNG.randrange(1, 10), RNG.randrange(1, 10),
                            RNG.randrange(0, 6)))
        pool.append(cid)
    for i in range(150):
        lines.append("EVOLVE id=%s part=%s" % (pool[RNG.randrange(len(pool))], PARTS[i % 4]))
    for i in range(50):
        lines.append("FILTER species=%s sort=%s order=%s limit=%d"
                     % (SPECIES[i % 5], SORTS[i % 3], ("asc", "desc")[i % 2], i % 12))
    for i in range(50):
        lines.append("LEADERBOARD k=%d" % (1 + i % 20))
    for i in range(30):
        lines.append("STATS species=%s" % SPECIES[i % 5])
    for i in range(20):
        lines.append("REMOVE id=%s" % pool[i * 7])
    lines.append("EXIT")
    add("21_stress_scale", "stress", lines,
        "600 deterministic commands across every verb.", 8000)


def stress_churn():
    lines = []
    live = []
    sequence = 0
    for cycle in range(40):
        for step in range(9):
            if step in (0, 1) or not live:
                cid = "g%04d" % sequence
                sequence += 1
                lines.append(create(cid, SPECIES[sequence % 5], RNG.randrange(0, 360),
                                    RNG.randrange(1, 10), RNG.randrange(1, 10),
                                    RNG.randrange(1, 10), RNG.randrange(1, 10),
                                    RNG.randrange(0, 6)))
                live.append(cid)
            elif step == 2:
                lines.append("EVOLVE id=%s part=%s" % (RNG.choice(live), RNG.choice(PARTS)))
            elif step == 3:
                victim = RNG.choice(live)
                lines.append("REMOVE id=%s" % victim)
                live.remove(victim)
            elif step == 4:
                lines.append("ROLLBACK steps=%d" % RNG.choice((1, 1, 2, 3, 5)))
            elif step == 5:
                lines.append("FILTER sort=%s order=%s limit=%d"
                             % (RNG.choice(SORTS), RNG.choice(("asc", "desc")),
                                RNG.randrange(0, 6)))
            elif step == 6:
                lines.append("LEADERBOARD k=%d" % RNG.randrange(1, 8))
            elif step == 7:
                lines.append("STATS")
            else:
                lines.append("FILTER id=%s" % RNG.choice(live))
    lines.append("EXIT")
    add("22_stress_adversarial_churn", "stress", lines,
        "Interleaved create/evolve/remove/undo/query churn cycles.", 8000)


def main():
    """Generate every case file plus the manifest."""
    case_smoke()
    case_functional()
    case_boundary()
    case_control_flow()
    case_errors()
    stress_scale()
    stress_churn()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p168_fantasy_creature_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": ENTRIES,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(ENTRIES))


if __name__ == "__main__":
    main()
