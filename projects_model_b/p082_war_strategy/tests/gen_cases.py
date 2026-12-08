"""Generate deterministic Model-B war-strategy test corpus and manifest."""

import json
import random
from pathlib import Path

SEED = 7777
CASES = []
BASE = Path(__file__).resolve().parent
OUT = BASE / "cases"
TERRAINS = ["plains", "hills", "forest", "coast"]


def case(case_id, tag, description, lines):
    """Register one case and persist its newline-terminated input."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/{}.in".format(case_id),
        "out_file": "cases/{}.out".format(case_id),
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "_lines": lines,
    })


def smoke_cases():
    case("01_smoke_basic", "smoke", "Initialize, register, inspect, and summarize",
         ["INIT", "REGISTER id=KEEP owner=ALPHA terrain=plains",
          "INSPECT id=KEEP", "REPORT mode=stats", "EXIT"])
    case("02_smoke_workflow", "smoke", "Register, mobilize, attack, rank, rollback",
         ["INIT", "REGISTER id=A1 owner=BLUE terrain=plains troops=400 gold=9000",
          "REGISTER id=B1 owner=RED terrain=hills troops=120 defense=60 gold=2000",
          "MOBILIZE id=A1 mode=train troops=80",
          "MARCH from=A1 to=B1 troops=300",
          "REPORT mode=leaderboard k=2", "INSPECT id=B1",
          "ROLLBACK n=1", "REPORT mode=filter sort=id", "QUIT"])


def functional_cases():
    case("03_func_register", "functional", "Terrain defaults and optional fields",
         ["INIT", "REGISTER id=ALPHA owner=RED terrain=plains",
          "REGISTER id=BRAVO owner=BLUE terrain=hills income=250 troops=300 defense=120 fort=2 develop=1 gold=4000",
          "REGISTER id=CHARLIE owner=GREEN terrain=forest income=0 troops=0 defense=0 gold=0",
          "REGISTER id=DELTA owner=RED terrain=coast income=500 troops=50 defense=75 fort=1 develop=2 gold=20000",
          "INSPECT id=ALPHA", "INSPECT id=DELTA",
          "REPORT mode=filter sort=id", "REPORT mode=stats"])
    case("04_func_mobilize", "functional", "Train, fortify, and develop branches",
         ["INIT", "REGISTER id=PLAIN owner=A terrain=plains gold=5000 troops=10",
          "REGISTER id=HILL owner=B terrain=hills gold=6000 troops=10",
          "MOBILIZE id=PLAIN mode=train troops=120",
          "MOBILIZE id=PLAIN mode=fortify",
          "MOBILIZE id=PLAIN mode=develop",
          "MOBILIZE id=HILL mode=train troops=80",
          "MOBILIZE id=HILL mode=fortify",
          "MOBILIZE id=HILL mode=develop",
          "INSPECT id=PLAIN", "INSPECT id=HILL", "REPORT mode=stats"])
    case("05_func_march_win", "functional", "Successful capture, survivors, and turn income",
         ["INIT", "REGISTER id=HOME owner=A terrain=plains troops=500 gold=3000",
          "REGISTER id=FORT owner=B terrain=forest troops=100 defense=200 fort=1 gold=3000",
          "MARCH from=HOME to=FORT troops=500",
          "INSPECT id=HOME", "INSPECT id=FORT",
          "REPORT mode=leaderboard k=5", "REPORT mode=stats",
          "ROLLBACK n=1", "INSPECT id=FORT"])
    case("06_func_march_defeat", "functional", "Repelled assault and defender attrition",
         ["INIT", "REGISTER id=ATT owner=RAIDERS terrain=coast troops=300 gold=500",
          "REGISTER id=WALL owner=GUARD terrain=hills troops=300 defense=200 fort=2 gold=500",
          "MARCH from=ATT to=WALL troops=100",
          "INSPECT id=WALL", "INSPECT id=ATT",
          "MARCH from=ATT to=WALL troops=199",
          "REPORT mode=stats", "ROLLBACK n=1", "REPORT mode=filter owner=GUARD"])
    case("07_func_rollback", "functional", "Chained single and multi-frame restoration",
         ["INIT", "REGISTER id=R1 owner=A terrain=plains troops=100 gold=2000",
          "REGISTER id=R2 owner=B terrain=hills troops=100 gold=2000",
          "MOBILIZE id=R1 mode=train troops=40",
          "MARCH from=R1 to=R2 troops=120",
          "ROLLBACK n=1", "INSPECT id=R1", "INSPECT id=R2",
          "ROLLBACK n=2", "REPORT mode=filter sort=id",
          "ROLLBACK n=1", "REPORT mode=filter", "REPORT mode=stats"])
    case("08_func_report_filter_sort", "functional", "Predicates, directions, ties, and limits",
         ["INIT",
          "REGISTER id=F01 owner=A terrain=plains income=300 troops=80 defense=20",
          "REGISTER id=F02 owner=A terrain=hills income=100 troops=500 defense=80",
          "REGISTER id=F03 owner=B terrain=hills income=300 troops=40 defense=40",
          "REGISTER id=F04 owner=B terrain=forest income=450 troops=220 defense=60",
          "REGISTER id=F05 owner=C terrain=coast income=200 troops=120 defense=30",
          "REGISTER id=F06 owner=C terrain=plains income=50 troops=900 defense=10",
          "REPORT mode=filter owner=A sort=income dir=desc",
          "REPORT mode=filter terrain=hills sort=troops dir=asc",
          "REPORT mode=filter min_income=200 max_income=400 sort=troops dir=desc limit=2",
          "REPORT mode=filter sort=owner dir=desc",
          "REPORT mode=filter owner=Z",
          "REPORT mode=filter min_troops=500"])
    case("09_func_leaderboard", "functional", "Owner aggregation, score ordering, and top K",
         ["INIT",
          "REGISTER id=L01 owner=NORTH terrain=plains income=500 troops=400 defense=100 fort=2 gold=1000",
          "REGISTER id=L02 owner=NORTH terrain=hills income=200 troops=600 defense=200 fort=1 gold=500",
          "REGISTER id=L03 owner=SOUTH terrain=coast income=600 troops=200 defense=50 fort=4 gold=900",
          "REGISTER id=L04 owner=SOUTH terrain=forest income=100 troops=100 defense=80 fort=0 gold=100",
          "REGISTER id=L05 owner=EAST terrain=plains income=300 troops=500 defense=30 fort=1 gold=700",
          "REPORT mode=leaderboard k=2", "REPORT mode=leaderboard k=5",
          "REPORT mode=filter owner=SOUTH sort=income dir=desc",
          "REPORT mode=stats"])
    case("10_func_stats_inspect", "functional", "Median, p90, extrema, and empty summary",
         ["INIT",
          "REGISTER id=S1 owner=A terrain=plains income=100 troops=10 defense=10 gold=10",
          "REGISTER id=S2 owner=B terrain=plains income=200 troops=20 defense=20 gold=20",
          "REGISTER id=S3 owner=C terrain=plains income=300 troops=30 defense=30 gold=30",
          "REGISTER id=S4 owner=D terrain=plains income=400 troops=40 defense=40 gold=40",
          "INSPECT id=S3", "REPORT mode=stats",
          "REGISTER id=S5 owner=E terrain=plains income=900 troops=90 defense=90 gold=90",
          "REPORT mode=stats", "INIT", "REPORT mode=stats", "REPORT mode=filter"])


def boundary_cases():
    case("11_edge_empty", "boundary", "Empty world reports and blank-line handling",
         ["", "INIT", "   ", "REPORT mode=filter", "REPORT mode=leaderboard",
          "REPORT mode=stats", "\t", "EXIT", "REGISTER id=LATE owner=X terrain=plains"])
    case("12_edge_thresholds", "boundary", "Exact equality, range bounds, and caps",
         ["INIT",
          "REGISTER id=EQ owner=B terrain=plains troops=0 defense=10000",
          "REGISTER id=AT owner=A terrain=plains troops=200 defense=0",
          "REGISTER id=ATK owner=A terrain=plains troops=101 defense=0",
          "MARCH from=AT to=EQ troops=100",
          "MARCH from=ATK to=EQ troops=101",
          "REGISTER id=EDGE owner=E terrain=plains income=100",
          "REPORT mode=filter min_income=100 max_income=100 sort=income",
          "REPORT mode=filter min_troops=0 max_troops=0 limit=1",
          "REGISTER id=ZERO owner=Z terrain=coast income=0 troops=0 defense=0 gold=0",
          "MOBILIZE id=ZERO mode=train troops=1",
          "REPORT mode=stats"])
    case("13_edge_zero_neg_extremes", "boundary", "Zero records, negatives, overflow, and maximums",
         ["INIT",
          "REGISTER id=ZERO owner=Z terrain=coast income=0 troops=0 defense=0 fort=0 develop=0 gold=0",
          "INSPECT id=ZERO",
          "REGISTER id=MAX owner=Q terrain=plains income=10000 troops=1000000 defense=1000000 fort=5 develop=5 gold=100000000",
          "REPORT mode=stats",
          "MOBILIZE id=ZERO mode=train troops=-1",
          "REGISTER id=NEG owner=N terrain=plains income=-1",
          "REGISTER id=BIG owner=N terrain=plains gold=100000001",
          "REPORT mode=filter min_income=-5",
          "INSPECT id=MAX"])
    case("14_edge_single_and_ties", "boundary", "Single row, duplicate keys, and stable ties",
         ["INIT",
          "REGISTER id=TIE1 owner=B terrain=plains income=100 troops=50 gold=100",
          "REGISTER id=TIE2 owner=A terrain=hills income=100 troops=50 gold=100",
          "REGISTER id=TIE3 owner=A terrain=forest income=100 troops=50 gold=100",
          "REPORT mode=filter sort=income",
          "REPORT mode=filter sort=owner dir=desc",
          "REPORT mode=leaderboard k=1",
          "REPORT mode=filter limit=0",
          "INSPECT id=TIE2",
          "ROLLBACK n=1", "REPORT mode=filter sort=id"])


def control_flow_cases():
    case("15_cf_early_exits", "control_flow", "EXIT stops parsing before trailing junk",
         ["INIT", "REGISTER id=ONE owner=A terrain=plains",
          "REPORT mode=filter", "EXIT", "REGISTER id=TWO owner=A terrain=hills",
          "THIS_IS_NOT_A_COMMAND", "REPORT mode=stats"])
    case("16_cf_loop_continue_break", "control_flow", "Filter conjunction, mode guards, and recoveries",
         ["INIT",
          "REGISTER id=C01 owner=A terrain=plains income=50 troops=10",
          "REGISTER id=C02 owner=A terrain=hills income=150 troops=20",
          "REGISTER id=C03 owner=B terrain=hills income=250 troops=30",
          "REGISTER id=C04 owner=B terrain=forest income=350 troops=40",
          "REPORT mode=filter terrain=hills min_income=100 max_income=250 sort=income",
          "REPORT mode=filter owner=A min_troops=50",
          "MOBILIZE id=C01 mode=train troops=1",
          "MOBILIZE id=C01 mode=fortify troops=1",
          "ROLLBACK n=2", "REPORT mode=filter sort=id",
          "REPORT mode=leaderboard k=1", "QUIT"])


def error_cases():
    case("17_err_syntax_args", "error_handling", "Malformed tokens and types followed by recovery",
         ["INIT", "REGISTER", "REGISTER id", "REGISTER id=",
          "REGISTER id=X owner=A terrain=plains gold=abc",
          "REGISTER id=X owner=A terrain=plains gold=1.5",
          "REGISTER id=X owner=A terrain=plains extra=1",
          "REGISTER id=X id=Y owner=A terrain=plains",
          "REPORT mystery=1", "REPORT mode=wat",
          "REGISTER id=GOOD owner=A terrain=plains", "INSPECT id=GOOD",
          "REPORT mode=stats"])
    case("18_err_domain_recovery", "error_handling", "Domain conflicts and invalid policy states",
         ["INIT", "REGISTER id=D1 owner=A terrain=plains gold=100",
          "REGISTER id=D1 owner=B terrain=hills",
          "REGISTER id=D2 owner=A terrain=plains gold=100",
          "MARCH from=D1 to=D2 troops=1",
          "MARCH from=D1 to=D1 troops=1",
          "MARCH from=D1 to=MISSING troops=1",
          "MARCH from=D1 to=D2 troops=999",
          "MOBILIZE id=D1 mode=fortify", "MOBILIZE id=D1 mode=develop",
          "MOBILIZE id=D1 mode=invalid",
          "REGISTER id=BAD owner=A terrain=swamp",
          "ROLLBACK n=99", "INSPECT id=D2",
          "REPORT mode=filter", "REPORT mode=stats"])


def stress_cases():
    rng = random.Random(SEED)
    lines = ["INIT"]
    ids = []
    for index in range(60):
        tid = "T{:03d}".format(index)
        owner = "F{}".format(index % 5)
        terrain = TERRAINS[index % len(TERRAINS)]
        income = rng.randrange(0, 501)
        troops = rng.randrange(50, 501)
        defense = rng.randrange(0, 201)
        fort = rng.randrange(0, 4)
        develop = rng.randrange(0, 3)
        gold = rng.randrange(3000, 15001)
        lines.append("REGISTER id={} owner={} terrain={} income={} troops={} defense={} fort={} develop={} gold={}".format(
            tid, owner, terrain, income, troops, defense, fort, develop, gold))
        ids.append(tid)
    for step in range(470):
        pick = rng.random()
        tid = rng.choice(ids)
        if pick < 0.58:
            mode = rng.choice(["train", "fortify", "develop"])
            if mode == "train":
                lines.append("MOBILIZE id={} mode=train troops={}".format(
                    tid, rng.randrange(5, 81)))
            else:
                lines.append("MOBILIZE id={} mode={}".format(tid, mode))
        elif pick < 0.83:
            source = rng.choice(ids)
            target = rng.choice(ids)
            if source == target:
                target = ids[(ids.index(source) + 1) % len(ids)]
            lines.append("MARCH from={} to={} troops={}".format(
                source, target, rng.randrange(5, 121)))
        elif pick < 0.92:
            lines.append("REPORT mode=filter owner=F{} sort=income dir=desc limit=3".format(
                rng.randrange(0, 5)))
        elif pick < 0.97:
            lines.append("INSPECT id={}".format(tid))
        else:
            lines.append("REPORT mode=leaderboard k=3")
    lines.extend(["REPORT mode=stats", "REPORT mode=filter sort=troops dir=desc limit=5"])
    case("19_stress_scale", "stress", "Deterministic 60-province economy and battle workload", lines)

    rng = random.Random(SEED + 1)
    lines = ["INIT"]
    base = []
    for index in range(10):
        tid = "C{:03d}".format(index)
        lines.append("REGISTER id={} owner=O{} terrain={} troops={} gold=12000".format(
            tid, index % 3, TERRAINS[index % 4], 200 + index * 10))
        base.append(tid)
    next_id = 10
    for cycle in range(145):
        new_id = "N{:04d}".format(next_id)
        next_id += 1
        owner = "O{}".format(cycle % 3)
        lines.append("REGISTER id={} owner={} terrain={} troops=150 gold=8000".format(
            new_id, owner, TERRAINS[cycle % 4]))
        lines.append("MOBILIZE id={} mode={}".format(
            new_id, "train" if cycle % 2 == 0 else "develop"))
        if cycle % 3 == 0:
            source = base[cycle % len(base)]
            target = base[(cycle + 4) % len(base)]
            lines.append("MARCH from={} to={} troops={}".format(
                source, target, 40 + (cycle % 6) * 20))
        lines.append("REPORT mode=filter owner={} sort=income dir=desc limit=3".format(owner))
        if cycle % 4 == 0:
            lines.append("ROLLBACK n=2")
        else:
            lines.append("ROLLBACK n=1")
        if cycle % 25 == 0:
            lines.append("REPORT mode=leaderboard k=4")
            lines.append("REPORT mode=stats")
    lines.extend(["REPORT mode=leaderboard k=3", "REPORT mode=stats", "EXIT"])
    case("20_stress_adversarial_churn", "stress", "Interleaved create, update, battle, rollback, query churn", lines)


def write_all():
    """Materialize inputs and the strict manifest, removing stale inputs only."""
    OUT.mkdir(parents=True, exist_ok=True)
    for old in OUT.glob("*.in"):
        old.unlink()
    for item in CASES:
        destination = BASE / item["in_file"]
        destination.write_text("\n".join(item.pop("_lines")) + "\n", encoding="utf-8")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p082_war_strategy",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


def main():
    """Build every corpus case exactly once with seed 7777."""
    random.seed(SEED)
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_flow_cases()
    error_cases()
    stress_cases()
    write_all()
    print("generated {} cases".format(len(CASES)))


if __name__ == "__main__":
    main()
