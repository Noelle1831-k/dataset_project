"""Generate the deterministic Model-B semantic case corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
BODIES = ["MERCURY", "VENUS", "EARTH", "MOON", "MARS", "JUPITER",
          "IO", "EUROPA", "SATURN", "TITAN", "URANUS", "NEPTUNE"]
MODES = ["ORBIT", "LAND", "DEEP"]
CASES_META = []

def emit(case_id, tag, description, lines):
    """Write one stdin case and append its manifest descriptor."""
    (CASES / f"{case_id}.in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    CASES_META.append({
        "id": case_id, "tag": tag, "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })

emit("01_smoke_basic", "smoke", "Create one explorer, inspect it and exit.",
     ["INIT id=ODY fuel=120 hull=100 credits=500 at=EARTH",
      "REPORT id=ODY", "EXIT"])
emit("02_smoke_workflow", "smoke", "Travel, scan, rank and undo once.",
     ["INIT id=ODY fuel=120 hull=100 credits=500 at=EARTH",
      "MOVE id=ODY to=MARS", "SCAN id=ODY mode=LAND",
      "REPORT sort=SCIENCE order=DESC top=2", "ROLLBACK n=1",
      "REPORT id=ODY", "EXIT"])
emit("03_func_init_move", "functional", "Duplicate init, route costs and cross-body travel.",
     ["INIT id=A fuel=80 hull=90 credits=300 at=EARTH",
      "INIT id=A fuel=10 hull=10 credits=0 at=MOON",
      "MOVE id=A to=JUPITER", "MOVE id=A to=EARTH",
      "REPORT id=A", "EXIT"])
emit("04_func_scan_modes", "functional", "All scan modes plus laboratory bonus.",
     ["INIT id=LAB fuel=150 hull=100 credits=500 at=JUPITER",
      "UPGRADE id=LAB module=LAB", "SCAN id=LAB mode=ORBIT",
      "SCAN id=LAB mode=LAND", "SCAN id=LAB mode=DEEP",
      "REPORT id=LAB", "EXIT"])
emit("05_func_upgrades", "functional", "Fuel upgrades change capacity before long routes.",
     ["INIT id=VOY fuel=100 hull=70 credits=500 at=EARTH",
      "UPGRADE id=VOY module=FUEL", "UPGRADE id=VOY module=FUEL",
      "MOVE id=VOY to=NEPTUNE", "MOVE id=VOY to=MERCURY",
      "REPORT id=VOY", "EXIT"])
emit("06_func_ranking_ties", "functional", "Science ties resolve by ID; explicit order sweeps.",
     ["INIT id=B fuel=100 hull=100 credits=500 at=EARTH",
      "INIT id=A fuel=100 hull=100 credits=500 at=EARTH",
      "INIT id=C fuel=100 hull=100 credits=500 at=MARS",
      "SCAN id=A mode=LAND", "SCAN id=B mode=LAND", "SCAN id=C mode=LAND",
      "REPORT sort=SCIENCE order=DESC top=3",
      "REPORT sort=SCIENCE order=ASC top=2",
      "REPORT sort=ID order=DESC top=2", "EXIT"])
emit("07_func_body_filter", "functional", "Body predicate and filtered aggregate metrics.",
     ["INIT id=E1 fuel=120 hull=100 credits=600 at=EARTH",
      "INIT id=E2 fuel=120 hull=100 credits=600 at=EARTH",
      "INIT id=J1 fuel=120 hull=100 credits=600 at=JUPITER",
      "SCAN id=E1 mode=ORBIT", "SCAN id=E2 mode=LAND",
      "SCAN id=J1 mode=DEEP", "MOVE id=E1 to=JUPITER",
      "REPORT body=JUPITER sort=FUEL order=ASC top=5",
      "REPORT body=MOON", "EXIT"])
emit("08_func_rollback_chain", "functional", "Three-step rollback and an exhausted undo stack.",
     ["INIT id=R1 fuel=120 hull=100 credits=500 at=EARTH",
      "MOVE id=R1 to=MARS", "SCAN id=R1 mode=LAND",
      "UPGRADE id=R1 module=LAB", "ROLLBACK n=3",
      "REPORT id=R1", "ROLLBACK n=1", "MOVE id=R1 to=MOON",
      "ROLLBACK n=1", "REPORT id=R1", "EXIT"])
emit("09_func_cross_command", "functional", "Upgrade, scan, rollback two and rescan.",
     ["INIT id=X9 fuel=90 hull=100 credits=700 at=SATURN",
      "SCAN id=X9 mode=ORBIT", "UPGRADE id=X9 module=LAB",
      "SCAN id=X9 mode=LAND", "REPORT id=X9", "ROLLBACK n=2",
      "REPORT id=X9", "SCAN id=X9 mode=ORBIT", "REPORT id=X9", "EXIT"])
emit("10_func_default_report", "functional", "Default report plus ascending hull ordering.",
     ["INIT id=D1 fuel=100 hull=100 credits=100 at=EARTH",
      "INIT id=D2 fuel=40 hull=80 credits=100 at=MARS",
      "INIT id=D3 fuel=20 hull=60 credits=100 at=MOON",
      "SCAN id=D1 mode=ORBIT", "SCAN id=D2 mode=LAND",
      "REPORT", "REPORT sort=HULL order=ASC top=50", "EXIT"])
emit("11_edge_empty", "boundary", "Blank input lines and empty-world report.",
     ["", "   ", "REPORT", "REPORT top=1", "EXIT"])
emit("12_edge_thresholds", "boundary", "Exact low-fuel and low-hull reserve boundaries.",
     ["INIT id=T fuel=33 hull=20 credits=0 at=EARTH",
      "MOVE id=T to=JUPITER", "SCAN id=T mode=DEEP",
      "REPORT id=T", "EXIT"])
emit("13_edge_zero_neg_extremes", "boundary", "Zero fuel/credits and invalid negative bounds.",
     ["INIT id=ZERO fuel=0 hull=1 credits=0 at=EARTH",
      "MOVE id=ZERO to=MOON", "SCAN id=ZERO mode=DEEP",
      "UPGRADE id=ZERO module=FUEL", "ROLLBACK n=0", "ROLLBACK n=101",
      "INIT id=MAX fuel=400 hull=100 credits=5000 at=NEPTUNE",
      "REPORT id=MAX", "REPORT sort=SCIENCE order=ASC top=5", "EXIT"])
emit("14_edge_single_and_ties", "boundary", "Single mission, zero-science ties and even median.",
     ["INIT id=ONE fuel=50 hull=100 credits=100 at=MOON", "REPORT",
      "REPORT sort=ID order=ASC top=1", "INIT id=TWO fuel=50 hull=100 credits=100 at=MOON",
      "REPORT sort=SCIENCE order=ASC top=2", "REPORT sort=SCIENCE order=DESC top=2", "EXIT"])
emit("15_cf_early_exits", "control_flow", "Invalid EXIT arguments followed by guarded exit.",
     ["INIT id=Q fuel=40 hull=100 credits=100 at=EARTH", "EXIT extra=1",
      "REPORT id=Q", "EXIT", "MOVE id=Q to=MARS"])
emit("16_cf_loop_continue_break", "control_flow", "Error guards, blank continuation and recovery.",
     ["", "UNKNOWN", "INIT id=L fuel=80 hull=100 credits=300 at=EARTH",
      "MOVE id=L to=NOPE", "SCAN id=L mode=LAND", "MOVE id=L to=MARS",
      "SCAN id=L mode=DEEP", "REPORT top=2", "EXIT"])
emit("17_err_syntax_args", "error_handling", "Syntax, type, option and ID validation followed by recovery.",
     ["INIT id=A", "INIT id=A fuel=x hull=100 credits=10 at=EARTH",
      "TELEPORT id=A", "MOVE id=A to=EARTH stray", "REPORT top=0",
      "INIT id=a-b fuel=50 hull=50 credits=50 at=EARTH",
      "INIT id=OK fuel=50 hull=50 credits=50 at=EARTH", "REPORT id=OK", "EXIT"])
emit("18_err_domain_recovery", "error_handling", "Domain errors then valid mutation and report recovery.",
     ["INIT id=G fuel=10 hull=100 credits=50 at=EARTH",
      "INIT id=G fuel=100 hull=100 credits=100 at=MARS",
      "MOVE id=NO to=MARS", "MOVE id=G to=NEPTUNE", "SCAN id=G mode=DEEP",
      "UPGRADE id=G module=LAB", "ROLLBACK n=99",
      "UPGRADE id=G module=LAB", "SCAN id=G mode=ORBIT", "REPORT id=G", "EXIT"])

stress = ["INIT id=S%02d fuel=%d hull=100 credits=500 at=%s" %
          (i, 80 + i * 7, BODIES[i % len(BODIES)]) for i in range(8)]
ids = ["S%02d" % i for i in range(8)]
for step in range(592):
    mid = RNG.choice(ids)
    choice = RNG.randrange(6)
    if choice == 0:
        stress.append("MOVE id=%s to=%s" % (mid, RNG.choice(BODIES)))
    elif choice == 1:
        stress.append("SCAN id=%s mode=%s" % (mid, RNG.choice(MODES)))
    elif choice == 2:
        stress.append("UPGRADE id=%s module=%s" % (mid, RNG.choice(["FUEL", "HULL", "LAB"])))
    elif choice == 3:
        stress.append("REPORT sort=%s order=%s top=%d" %
                      (RNG.choice(["SCIENCE", "FUEL", "HULL", "ID"]),
                       RNG.choice(["ASC", "DESC"]), RNG.randint(1, 6)))
    elif choice == 4:
        stress.append("ROLLBACK n=%d" % RNG.randint(1, 4))
    else:
        stress.append("REPORT body=%s sort=SCIENCE top=3" % RNG.choice(BODIES))
emit("19_stress_scale", "stress", "Eight explorers over 592 interleaved deterministic operations.",
     stress)

churn = ["INIT id=C%02d fuel=120 hull=100 credits=800 at=%s" %
         (i, BODIES[(i * 2) % len(BODIES)]) for i in range(8)]
cids = ["C%02d" % i for i in range(8)]
for cycle in range(30):
    mid = cids[(cycle * 3) % len(cids)]
    churn.append("MOVE id=%s to=%s" % (mid, BODIES[(cycle + 4) % len(BODIES)]))
    churn.append("SCAN id=%s mode=%s" % (mid, MODES[cycle % len(MODES)]))
    churn.append("UPGRADE id=%s module=%s" % (cids[(cycle + 1) % 8], ["LAB", "FUEL", "HULL"][cycle % 3]))
    churn.append("ROLLBACK n=%d" % (1 + cycle % 3))
    churn.append("REPORT sort=ID order=ASC top=4")
churn.append("REPORT sort=SCIENCE order=DESC top=8")
churn.append("EXIT")
emit("20_stress_adversarial_churn", "stress", "Create/update/remove-history/query churn cycles.",
     churn)

manifest = {"schema_version": "2.0", "task_id": "p052_solar_system_explorer",
            "default_timeout_ms": 2000, "float_tol": None, "cases": CASES_META}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(CASES_META), "cases")
