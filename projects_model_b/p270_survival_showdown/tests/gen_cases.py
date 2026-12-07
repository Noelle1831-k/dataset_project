"""Deterministic generator for the Survival Showdown protocol suite."""
import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")
SEED = 7777

CURATED = [
    ("01_smoke_basic", "smoke",
     "Initialize, spawn one enemy, inspect state and summary.",
     """# opening comment

INIT hp=100 ammo=30 armor=10 sector=2 wave=1
SPAWN id=e1 kind=grunt hp=40 threat=3 sector=3
REPORT mode=state
REPORT mode=summary
EXIT
""" ),
    ("02_smoke_workflow", "smoke",
     "Full kill, retaliation, supply purchase and summary flow.",
     """INIT hp=120 ammo=40 armor=12 sector=4 wave=1
SPAWN id=e1 kind=grunt hp=20 threat=2 sector=4
ENGAGE id=e1 weapon=rifle power=6
SPAWN id=e2 kind=brute hp=60 threat=5 sector=5
ENGAGE id=e2 weapon=pistol power=1
SUPPLY kind=medkit amount=2
REPORT mode=summary
EXIT
""" ),
    ("03_func_spawn_engage", "functional",
     "Three enemy kinds, all weapon shapes and a range rejection.",
     """INIT hp=150 ammo=60 armor=20 sector=0 wave=2
SPAWN id=a1 kind=grunt hp=30 threat=2 sector=2
SPAWN id=b2 kind=brute hp=90 threat=7 sector=3
SPAWN id=c3 kind=stalker hp=50 threat=4 sector=1
ENGAGE id=a1 weapon=pistol power=6
ENGAGE id=c3 weapon=smg power=3
ENGAGE id=b2 weapon=shotgun power=2
ENGAGE id=b2 weapon=rifle power=4
REPORT mode=filter key=kind value=brute sort=hp order=desc
REPORT mode=state
EXIT
""" ),
    ("04_func_supply_economy", "functional",
     "Score earnings gate medkit, ammo and armor purchases.",
     """INIT hp=50 ammo=1 armor=0 sector=5 wave=1
SPAWN id=w1 kind=grunt hp=1 threat=1 sector=5
ENGAGE id=w1 weapon=pistol power=1
SUPPLY kind=ammo amount=50
SUPPLY kind=medkit amount=4
SUPPLY kind=ammo amount=7
SUPPLY kind=armor amount=1
SUPPLY kind=medkit amount=1
REPORT mode=state
EXIT
""" ),
    ("05_func_rollback_chain", "functional",
     "Deep rollback, journal truncation and repeated range checks.",
     """INIT hp=90 ammo=20 armor=5 sector=1 wave=1
SPAWN id=a kind=grunt hp=10 threat=1 sector=1
SPAWN id=b kind=brute hp=80 threat=6 sector=2
ENGAGE id=a weapon=rifle power=3
REPORT mode=state
ROLLBACK steps=3
REPORT mode=state
SPAWN id=c kind=stalker hp=40 threat=3 sector=0
ROLLBACK steps=1
ROLLBACK steps=1
SPAWN id=d kind=grunt hp=15 threat=2 sector=1
ROLLBACK steps=2
ROLLBACK steps=10
REPORT mode=summary
EXIT
""" ),
    ("06_func_filter_kind", "functional",
     "Kind predicates and down-state filtering after a kill.",
     """INIT hp=200 ammo=100 armor=30 sector=0 wave=3
SPAWN id=k1 kind=stalker hp=20 threat=9 sector=0
SPAWN id=k2 kind=grunt hp=50 threat=3 sector=1
SPAWN id=k3 kind=stalker hp=70 threat=5 sector=2
SPAWN id=k4 kind=brute hp=30 threat=8 sector=3
SPAWN id=k5 kind=stalker hp=10 threat=7 sector=4
ENGAGE id=k1 weapon=rifle power=9
REPORT mode=filter key=kind value=stalker sort=threat order=desc
REPORT mode=filter key=state value=down
REPORT mode=filter key=kind value=grunt
EXIT
""" ),
    ("07_func_filter_sort_desc", "functional",
     "Primary hp sorting with id-ascending tie resolution.",
     """INIT hp=180 ammo=80 armor=15 sector=0 wave=1
SPAWN id=t1 kind=grunt hp=40 threat=2 sector=1
SPAWN id=t2 kind=brute hp=40 threat=7 sector=2
SPAWN id=t3 kind=stalker hp=40 threat=4 sector=3
SPAWN id=t4 kind=grunt hp=60 threat=5 sector=4
SPAWN id=t5 kind=brute hp=20 threat=9 sector=5
SPAWN id=t6 kind=stalker hp=40 threat=6 sector=6
REPORT mode=filter key=state value=active sort=hp order=desc limit=3
REPORT mode=filter key=state value=active sort=id order=desc limit=4
REPORT mode=summary
EXIT
""" ),
    ("08_func_filter_sectors", "functional",
     "Sector scans, top-K limits and sector ordering.",
     """INIT hp=160 ammo=70 armor=10 sector=0 wave=2
SPAWN id=s0 kind=grunt hp=25 threat=2 sector=0
SPAWN id=s3 kind=brute hp=55 threat=6 sector=3
SPAWN id=s9 kind=stalker hp=45 threat=8 sector=9
SPAWN id=s3b kind=grunt hp=35 threat=4 sector=3
SPAWN id=s7 kind=brute hp=65 threat=3 sector=7
REPORT mode=filter key=sector value=3
REPORT mode=filter key=sector value=9 limit=1
REPORT mode=filter key=kind value=grunt sort=sector order=desc limit=2
REPORT mode=filter key=sector value=8
EXIT
""" ),
    ("09_func_summary_stats", "functional",
     "Integer mean, upper median, p90 and threat leader.",
     """INIT hp=200 ammo=120 armor=40 sector=0 wave=4
SPAWN id=m1 kind=grunt hp=20 threat=1 sector=0
SPAWN id=m2 kind=brute hp=40 threat=5 sector=1
SPAWN id=m3 kind=stalker hp=60 threat=9 sector=2
SPAWN id=m4 kind=grunt hp=80 threat=13 sector=3
SPAWN id=m5 kind=brute hp=100 threat=17 sector=4
SPAWN id=m6 kind=stalker hp=30 threat=20 sector=5
ENGAGE id=m1 weapon=smg power=4
ENGAGE id=m2 weapon=rifle power=9
ENGAGE id=m3 weapon=pistol power=2
ENGAGE id=m4 weapon=shotgun power=9
ENGAGE id=m5 weapon=rifle power=6
REPORT mode=summary
REPORT mode=filter key=state value=active sort=threat order=desc limit=2
EXIT
""" ),
    ("10_func_lifecycle", "functional",
     "Lethal retaliation, dead-state guards and rollback revival.",
     """INIT hp=1 ammo=10 armor=0 sector=0 wave=1
SPAWN id=big kind=brute hp=100 threat=20 sector=0
ENGAGE id=big weapon=pistol power=1
REPORT mode=state
ENGAGE id=big weapon=pistol power=2
SUPPLY kind=medkit amount=1
ROLLBACK steps=1
REPORT mode=state
ENGAGE id=big weapon=rifle power=2
REPORT mode=summary
EXIT
""" ),
    ("11_edge_empty", "boundary",
     "Blank lines and comments only; EOF terminates with no output.",
     """

# only comments here
    # indented comment
""" ),
    ("12_edge_thresholds", "boundary",
     "Exact caps, max stats, boundary powers and step limits.",
     """INIT hp=200 ammo=300 armor=100 sector=9 wave=9
SPAWN id=cap kind=brute hp=200 threat=20 sector=9
ENGAGE id=cap weapon=rifle power=9
SUPPLY kind=medkit amount=50
SUPPLY kind=ammo amount=50
SUPPLY kind=armor amount=50
ENGAGE id=cap weapon=shotgun power=9
SPAWN id=bad1 kind=grunt hp=201 threat=1 sector=0
SPAWN id=bad2 kind=grunt hp=10 threat=21 sector=0
SPAWN id=bad3 kind=grunt hp=10 threat=1 sector=10
ENGAGE id=cap weapon=rifle power=10
ROLLBACK steps=10
REPORT mode=state
EXIT
""" ),
    ("13_edge_zero_neg_extremes", "boundary",
     "Zero ammo, signed values, oversized integers and minimum hp.",
     """INIT hp=-5 ammo=30 armor=0 sector=0 wave=1
INIT hp=99999999999999999999 ammo=30 armor=0 sector=0 wave=1
INIT hp=1 ammo=0 armor=0 sector=0 wave=1
SPAWN id=z1 kind=grunt hp=0 threat=1 sector=0
SPAWN id=z2 kind=grunt hp=1 threat=1 sector=0
ENGAGE id=z2 weapon=pistol power=1
SUPPLY kind=ammo amount=0
SUPPLY kind=ammo amount=1
ENGAGE id=z2 weapon=pistol power=0
REPORT mode=state
EXIT
""" ),
    ("14_edge_single_and_ties", "boundary",
     "Single-entity statistics plus tied primary sort keys.",
     """INIT hp=100 ammo=50 armor=10 sector=2 wave=1
SPAWN id=only kind=stalker hp=50 threat=6 sector=2
REPORT mode=summary
REPORT mode=filter key=state value=active limit=1
SPAWN id=tie1 kind=grunt hp=50 threat=6 sector=3
SPAWN id=tie2 kind=brute hp=50 threat=6 sector=3
SPAWN id=tie0 kind=stalker hp=50 threat=6 sector=3
REPORT mode=filter key=kind value=grunt sort=hp order=desc
REPORT mode=filter key=state value=active sort=threat order=desc limit=5
EXIT
""" ),
]

def stress_scale():
    rng = random.Random(SEED)
    ids = ["e%02d" % n for n in range(1, 61)]
    lines = ["INIT hp=150 ammo=120 armor=30 sector=4 wave=2"]
    for _ in range(620):
        pick = rng.randint(0, 99)
        if pick < 44:
            lines.append("SPAWN id=%s kind=%s hp=%d threat=%d sector=%d" % (
                rng.choice(ids), rng.choice(["grunt", "brute", "stalker"]),
                rng.randint(1, 120), rng.randint(1, 20), rng.randint(0, 9)))
        elif pick < 74:
            lines.append("ENGAGE id=%s weapon=%s power=%d" % (
                rng.choice(ids), rng.choice(["pistol", "rifle", "smg", "shotgun"]),
                rng.randint(1, 9)))
        elif pick < 84:
            lines.append("SUPPLY kind=%s amount=%d" % (
                rng.choice(["medkit", "ammo", "armor"]), rng.randint(1, 50)))
        elif pick < 94:
            mode = rng.choice(["state", "summary"])
            lines.append("REPORT mode=" + mode)
        elif pick < 98:
            lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
        else:
            lines.append("SPAWN id=%s kind=grunt" % rng.choice(ids))
    lines.append("REPORT mode=summary")
    lines.append("EXIT")
    return "\n".join(lines) + "\n"

def stress_churn():
    rng = random.Random(SEED)
    lines = ["INIT hp=180 ammo=150 armor=25 sector=1 wave=3"]
    weapons = ["pistol", "rifle", "smg", "shotgun"]
    for cycle in range(12):
        for slot in range(3):
            ident = "c%d_%d" % (cycle, slot)
            lines.append("SPAWN id=%s kind=%s hp=%d threat=%d sector=%d" % (
                ident, rng.choice(["grunt", "brute", "stalker"]),
                rng.randint(5, 90), rng.randint(1, 18), rng.randint(0, 9)))
            lines.append("ENGAGE id=%s weapon=%s power=%d" % (
                ident, rng.choice(weapons), rng.randint(1, 9)))
        lines.append("REPORT mode=summary")
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 5))
        lines.append("REPORT mode=filter key=state value=active sort=threat order=desc limit=4")
        lines.append("SPAWN id=r%d kind=brute hp=%d threat=%d sector=%d" % (
            cycle, rng.randint(10, 120), rng.randint(1, 20), rng.randint(0, 9)))
        lines.append("ENGAGE id=r%d weapon=%s power=%d" % (
            cycle, rng.choice(weapons), rng.randint(1, 9)))
        lines.append("SUPPLY kind=%s amount=%d" % (
            rng.choice(["medkit", "ammo", "armor"]), rng.randint(1, 12)))
        lines.append("REPORT mode=state")
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 2))
        lines.append("# churn cycle %d" % cycle)
    lines.append("EXIT")
    return "\n".join(lines) + "\n"

def build():
    cases = list(CURATED)
    cases.append(("15_cf_early_exits", "control_flow",
                  "Pre-init guards, argument-bearing EXIT and QUIT stop.",
                  """SPAWN id=x kind=grunt hp=1 threat=1 sector=0
REPORT mode=state
INIT hp=80 ammo=20 armor=5 sector=1 wave=1
EXIT now
SPAWN id=y kind=stalker hp=30 threat=4 sector=1
QUIT
SPAWN id=never kind=grunt hp=1 threat=1 sector=0
""" ))
    cases.append(("16_cf_loop_continue_break", "control_flow",
                  "Blank/comment skips, malformed guards and recovery flow.",
                  """# preamble
   
not_a_command
INIT hp=70 ammo=25 armor=8 sector=2 wave=1

SPAWN id=g1 kind=grunt hp=25 threat=3 sector=2
badline token
SPAWN id=g2 kind=brute hp=45 threat=6 sector=3
SPAWN id=g2 kind=brute hp=45 threat=6 sector=3
ENGAGE id=g1 weapon=smg power=2
# mid comment
REPORT mode=filter key=kind value=grunt
REPORT mode=nope
REPORT mode=state
EXIT
""" ))
    cases.append(("17_err_syntax_args", "error_handling",
                  "Missing args, duplicates, types and unknown words.",
                  """INIT hp=100 ammo=20
INIT hp=100 ammo=20 armor=5 sector=1 wave=1 extra=9
INIT hp=100 ammo=20 armor=5 sector=1 wave=1
REPORT mode
REPORT mode=state extra=1
SPAWN id=x1 kind=Grunt hp=10 threat=1 sector=0
SPAWN id=x2 kind=grunt hp=10.5 threat=1 sector=0
SPAWN id=x3 kind=grunt hp=10 threat=1 sector=0
SUPPLY kind=ammo amount=1.5
FOO bar=1
SPAWN id=x1 kind=brute hp=10 threat=1 sector=0
REPORT mode=filter key=kind value=grunt sort=bogus
REPORT mode=filter key=kind value=grunt limit=0
REPORT mode=state
EXIT
""" ))
    cases.append(("18_err_domain_recovery", "error_handling",
                  "Domain rejections followed by successful recovery.",
                  """INIT hp=60 ammo=6 armor=4 sector=0 wave=1
SPAWN id=r1 kind=grunt hp=10 threat=5 sector=5
ENGAGE id=missing weapon=rifle power=1
ENGAGE id=r1 weapon=rifle power=1
SPAWN id=r2 kind=brute hp=9 threat=2 sector=0
ENGAGE id=r2 weapon=smg power=9
ENGAGE id=r2 weapon=smg power=9
SUPPLY kind=armor amount=50
ROLLBACK steps=10
REPORT mode=filter key=kind value=brute
SPAWN id=r3 kind=stalker hp=12 threat=3 sector=0
ENGAGE id=r3 weapon=pistol power=9
REPORT mode=state
REPORT mode=summary
EXIT
""" ))
    cases.append(("19_stress_scale", "stress",
                  "620 deterministic interleaved commands at scale.",
                  stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress",
                  "Recurring spawn/engage/rollback/query churn cycles.",
                  stress_churn()))
    return cases

def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build()
    manifest = {"schema_version": "2.0", "task_id": "p270_survival_showdown",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for ident, tag, desc, text in cases:
        path = os.path.join(CASES, ident + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": ident, "tag": tag,
            "in_file": "cases/%s.in" % ident,
            "out_file": "cases/%s.out" % ident,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": desc})
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(cases))

if __name__ == "__main__":
    main()
