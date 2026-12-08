"""Deterministic generator for the Kingdom Chronicles CLI test corpus."""
import json
import os
import random

SEED = 7777
BASE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(BASE, "cases")
CASES = []

ASSETS = ("farm", "barracks", "market", "wall")
FIELDS = ("score", "troops", "gold")


def render(text):
    """Normalise a command block or line list into a trailing-newline payload."""
    rows = text.splitlines() if isinstance(text, str) else list(text)
    return "\n".join(rows) + "\n"


def add(cid, tag, description, text):
    """Register one case; `text` is normalised stdin content."""
    CASES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/%s.in" % cid,
        "out_file": "cases/%s.out" % cid,
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "text": render(text),
    })


def stress_scale(rng):
    """760 interleaved commands over forty realms."""
    lines = []
    kings = []
    for index in range(1, 41):
        kid = "k%03d" % index
        kings.append(kid)
        lines.append("FOUND id=%s house=H%d gold=%d grain=%d"
                     % (kid, index % 9, 400 + (index % 7) * 50, 300 + (index % 5) * 40))
    while len(lines) < 760:
        kid = rng.choice(kings)
        roll = rng.randint(0, 4)
        if roll == 0:
            lines.append("DEVELOP id=%s asset=%s" % (kid, rng.choice(ASSETS)))
        elif roll == 1:
            lines.append("RECRUIT id=%s troops=%d" % (kid, rng.randint(1, 120)))
        elif roll == 2:
            lines.append("MARCH id=%s target=T%d troops=%d"
                         % (kid, rng.randint(1, 9), rng.randint(100, 400)))
        elif roll == 3:
            lines.append("RANK k=%d by=%s"
                         % (rng.randint(1, 10), rng.choice(FIELDS)))
        else:
            lines.append("REPORT id=%s" % kid)
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def stress_churn(rng):
    """Twenty churn cycles mixing creation, mutation, rollback and queries."""
    lines = []
    for cycle in range(1, 21):
        first = "c%02da" % cycle
        second = "c%02db" % cycle
        lines.append("FOUND id=%s house=Churn%d gold=%d grain=%d"
                     % (first, cycle, 300 + cycle * 10, 250 + cycle * 5))
        lines.append("FOUND id=%s house=Churn%d gold=%d grain=%d"
                     % (second, cycle, 200 + cycle * 8, 150 + cycle * 6))
        lines.append("DEVELOP id=%s asset=%s" % (first, rng.choice(ASSETS)))
        lines.append("RECRUIT id=%s troops=%d" % (second, rng.randint(1, 90)))
        lines.append("MARCH id=%s target=T%d troops=%d"
                     % (first, rng.randint(1, 6), rng.randint(100, 140)))
        lines.append("ROLLBACK steps=%d" % rng.randint(1, 3))
        lines.append("RANK k=%d by=%s" % (rng.randint(1, 5), rng.choice(FIELDS)))
        if cycle % 4 == 0:
            lines.append("ROLLBACK steps=99")
            lines.append("REPORT")
        else:
            lines.append("REPORT id=%s" % first)
    lines.append("REPORT")
    lines.append("EXIT")
    return lines


def build_static():
    add("01_smoke_basic", "smoke",
        "Two realms, one construction step, a single sheet and a ranking.", """
FOUND id=north house=Northgate gold=800 grain=600
FOUND id=vale house=Valebright gold=300 grain=500
DEVELOP id=north asset=farm
REPORT id=north
RANK k=2
EXIT
""")
    add("02_smoke_workflow", "smoke",
        "Full cycle: build, recruit, march, roll back and summarise.", """
FOUND id=crown house=Crownlands gold=1500 grain=1200
DEVELOP id=crown asset=barracks
DEVELOP id=crown asset=farm
RECRUIT id=crown troops=200
MARCH id=crown target=T3 troops=200
ROLLBACK steps=1
REPORT id=crown
REPORT
QUIT
""")
    add("03_func_develop_chain", "functional",
        "Sequential construction costs, zero balance and level growth.", """
FOUND id=stone house=Stonehold gold=1000 grain=900
DEVELOP id=stone asset=farm
DEVELOP id=stone asset=farm
DEVELOP id=stone asset=market
DEVELOP id=stone asset=barracks
REPORT id=stone
DEVELOP id=stone asset=wall
DEVELOP id=stone asset=wall
REPORT id=stone
EXIT
""")
    add("04_func_recruit_batch", "functional",
        "Recruitment batches exhaust gold and grain in order.", """
FOUND id=levy house=Levy gold=1000 grain=1000
RECRUIT id=levy troops=10
RECRUIT id=levy troops=50
RECRUIT id=levy troops=200
RECRUIT id=levy troops=300
REPORT id=levy
RECRUIT id=levy troops=9999
RECRUIT id=levy troops=1
REPORT id=levy
EXIT
""")
    add("05_func_march_victory", "functional",
        "Barracks and wall power carry three victorious marches.", """
FOUND id=war house=Warcamp gold=2000 grain=2000
DEVELOP id=war asset=barracks
DEVELOP id=war asset=barracks
DEVELOP id=war asset=barracks
RECRUIT id=war troops=400
MARCH id=war target=T1 troops=400
MARCH id=war target=T1 troops=300
MARCH id=war target=T9 troops=225
REPORT id=war
RANK k=1
EXIT
""")
    add("06_func_march_defeat", "functional",
        "Underpowered armies lose troops and gain no territory.", """
FOUND id=weak house=Weakhold gold=400 grain=400
RECRUIT id=weak troops=100
MARCH id=weak target=T6 troops=100
MARCH id=weak target=T6 troops=50
MARCH id=weak target=T1 troops=40
REPORT id=weak
EXIT
""")
    add("07_func_rollback_chain", "functional",
        "Journal replay across one, two and ninety-nine steps.", """
FOUND id=hist house=Historia gold=2000 grain=2000
FOUND id=keep house=Keeper gold=500 grain=500
DEVELOP id=hist asset=farm
RECRUIT id=hist troops=150
MARCH id=hist target=T5 troops=150
ROLLBACK steps=1
REPORT id=hist
ROLLBACK steps=2
REPORT id=hist
ROLLBACK steps=99
REPORT
EXIT
""")
    add("08_func_rank_sorting", "functional",
        "Score ties break on ascending id and alternate sort keys hold.", """
FOUND id=zeta house=Zeta gold=500 grain=500
FOUND id=alpha house=Alpha gold=500 grain=500
FOUND id=mid house=Mid gold=400 grain=500
RECRUIT id=mid troops=30
RANK k=3
RANK k=2 by=troops
RANK k=3 by=gold
RANK k=5 by=score min=0 max=1000
EXIT
""")
    add("09_func_filter_range", "functional",
        "Inclusive min/max windows select and reject realms.", """
FOUND id=low house=Low gold=100 grain=0
FOUND id=mid house=Mid gold=500 grain=0
FOUND id=high house=High gold=900 grain=0
FOUND id=top house=Top gold=1500 grain=0
RANK k=5 min=500 max=1000
RANK k=2 min=0 max=200
RANK k=5 min=1001
RANK k=3 by=gold min=400
RANK k=5 min=200 max=100
EXIT
""")
    add("10_func_report_stats", "functional",
        "Global distribution over six realms with mixed development.", """
FOUND id=r1 house=One gold=100 grain=100
FOUND id=r2 house=Two gold=300 grain=200
FOUND id=r3 house=Three gold=600 grain=400
FOUND id=r4 house=Four gold=900 grain=700
FOUND id=r5 house=Five gold=1200 grain=900
FOUND id=r6 house=Six gold=1500 grain=1200
DEVELOP id=r1 asset=farm
DEVELOP id=r2 asset=market
DEVELOP id=r3 asset=barracks
RECRUIT id=r4 troops=50
RECRUIT id=r5 troops=120
MARCH id=r6 target=T4 troops=100
REPORT
RANK k=6
REPORT id=r6
EXIT
""")
    add("11_edge_empty", "boundary",
        "Empty registry queries, blank lines and an empty journal.", """

REPORT
RANK k=3
ROLLBACK steps=1
REPORT id=ghost
  


EXIT
""")
    add("12_edge_thresholds", "boundary",
        "Exact cost, capacity, garrison-equality and minimum-army thresholds.", """
FOUND id=t1 house=Tier gold=40 grain=0
DEVELOP id=t1 asset=farm
DEVELOP id=t1 asset=farm
FOUND id=t2 house=Tier gold=100 grain=0
DEVELOP id=t2 asset=wall
DEVELOP id=t2 asset=wall
FOUND id=t3 house=Tier gold=1000 grain=1000
DEVELOP id=t3 asset=barracks
DEVELOP id=t3 asset=barracks
DEVELOP id=t3 asset=barracks
DEVELOP id=t3 asset=barracks
RECRUIT id=t3 troops=50000
RECRUIT id=t3 troops=49999
MARCH id=t3 target=T4 troops=100
MARCH id=t3 target=T4 troops=100
FOUND id=t4 house=Tier gold=300 grain=200
RECRUIT id=t4 troops=100
MARCH id=t4 target=T4 troops=100
MARCH id=t4 target=T4 troops=50
REPORT id=t4
EXIT
""")
    add("13_edge_zero_neg_extremes", "boundary",
        "Zero treasuries, negative decimals, resource ceilings and level caps.", """
FOUND id=zero house=Zero gold=0 grain=0
REPORT id=zero
DEVELOP id=zero asset=farm
RECRUIT id=zero troops=1
FOUND id=big house=Big gold=1000000 grain=1000000
RECRUIT id=big troops=50000
RECRUIT id=big troops=1
MARCH id=big target=T99 troops=50000
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
DEVELOP id=big asset=farm
RECRUIT id=big troops=-5
FOUND id=neg house=Neg gold=-1 grain=0
FOUND id=neg2 house=Neg gold=0 grain=1000001
REPORT id=big
REPORT
EXIT
""")
    add("14_edge_single_and_ties", "boundary",
        "Single realm, over-sized K, identical scores and exact-window ties.", """
FOUND id=solo house=Solo gold=250 grain=250
RANK k=5
RANK k=1 by=troops
REPORT
FOUND id=twinb house=Twin gold=500 grain=0
FOUND id=twin_a house=Twin gold=500 grain=0
RANK k=3
RANK k=2 min=500 max=500
REPORT
EXIT
""")
    add("15_cf_early_exits", "control_flow",
        "EXIT with arguments errors, QUIT with arguments errors, then clean EXIT.", """
FOUND id=cf house=Control gold=100 grain=100
EXIT extra=1
QUIT now
FOUND id=cf2 house=ControlTwo gold=50 grain=50
DEVELOP id=cf2 asset=farm

REPORT
EXIT
FOUND id=after house=After gold=1 grain=1
DEVELOP id=after asset=farm
""")
    add("16_cf_loop_continue_break", "control_flow",
        "Invalid lines are skipped and the loop keeps applying valid work.", """
BADCMD
FOUND id=loop1 house=Loop gold=100 grain=100
FOUND id=loop1 house=Dup gold=0 grain=0
DEVELOP id=missing asset=farm
DEVELOP id=loop1 asset=castle
RECRUIT id=loop1 troops=0
MARCH id=loop1 target=T0 troops=100
MARCH id=loop1 target=TX troops=100
RANK k=0
ROLLBACK steps=0
REPORT bogus
FOUND id=loop2 house=Loop gold=100 grain=100
DEVELOP id=loop2 asset=farm
RECRUIT id=loop2 troops=30
MARCH id=loop2 target=T2 troops=100
MARCH id=loop2 target=T2 troops=30
REPORT
EXIT
""")
    add("17_err_syntax_args", "error_handling",
        "Malformed tokens, missing keys, duplicates, types and bounds.", """
FOUND
FOUND id=x house=Y gold=abc grain=1
FOUND id=x house=Y gold=10 grain=10 extra=1
FOUND id=x id=z house=Y gold=1 grain=1
DEVELOP id=x
DEVELOP id=x asset=gold
DEVELOP id=x asset=gold extra=1
RANK k=abc
RANK k=-3
MARCH id=x target=Q7 troops=100
ROLLBACK steps=1.5
REPORT =
FOUND id=x house=Y gold=1 grain=1
REPORT id=x
EXIT
""")
    add("18_err_domain_recovery", "error_handling",
        "Funds, limits and duplicates followed by successful recovery.", """
FOUND id=rec house=Recovery gold=100 grain=100
DEVELOP id=rec asset=farm
DEVELOP id=rec asset=farm
RECRUIT id=rec troops=1000
DEVELOP id=rec asset=barracks
MARCH id=rec target=T9 troops=100
FOUND id=rec house=Dup gold=1 grain=1
FOUND id=reb house=Rebuild gold=400 grain=400
RECRUIT id=reb troops=100
MARCH id=reb target=T2 troops=100
ROLLBACK steps=1
REPORT id=reb
ROLLBACK steps=0
REPORT
EXIT
""")


def main():
    """Emit every `.in` payload and the manifest that references them."""
    rng = random.Random(SEED)
    build_static()
    add("19_stress_scale", "stress",
        "760 deterministic commands spanning forty realms.", stress_scale(rng))
    add("20_stress_adversarial_churn", "stress",
        "Interleaved creation, mutation, rollback and query cycles.", stress_churn(rng))
    os.makedirs(CASES_DIR, exist_ok=True)
    for case in CASES:
        with open(os.path.join(CASES_DIR, case["id"] + ".in"), "w") as handle:
            handle.write(case["text"])
    manifest = {
        "schema_version": "2.0",
        "task_id": "p051_kingdom_chronicles",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [{key: value for key, value in case.items() if key != "text"}
                  for case in CASES],
    }
    with open(os.path.join(BASE, "manifest.json"), "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
