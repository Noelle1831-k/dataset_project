"""Deterministic case generator for the character builder contract."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, description, lines):
    """Register one stdin fixture and its canonical manifest row."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
        "text": "\n".join(lines).rstrip() + "\n",
    })


def static_cases():
    """Register the eighteen hand-shaped functional and edge fixtures."""
    add("01_smoke_basic", "smoke", "Create, inspect and exit",
        ["CREATE id=hero name=Aria race=ELF class=MAGE",
         "INSPECT id=hero", "EXIT"])
    add("02_smoke_workflow", "smoke", "Level, equip and rank one hero",
        ["CREATE id=hero name=Aria race=ELF class=MAGE",
         "TRAIN id=hero xp=120", "EQUIP id=hero slot=WEAPON item=STAFF",
         "REPORT sort=score", "EXIT"])
    add("03_func_create_inspect", "functional", "All races and classes inspect cleanly",
        ["CREATE id=war name=Bran race=HUMAN class=WARRIOR",
         "CREATE id=elf name=Lyra race=ELF class=MAGE",
         "CREATE id=dwf name=Torin race=DWARF class=CLERIC",
         "CREATE id=orc name=Grunt race=ORC class=ROGUE",
         "INSPECT id=war", "INSPECT id=elf", "INSPECT id=dwf", "INSPECT id=orc"])
    add("04_func_train_points", "functional", "Spend points, preserve remaining and recovery",
        ["CREATE id=rogue name=Shade race=ORC class=ROGUE",
         "TRAIN id=rogue stat=AGI points=1",
         "TRAIN id=rogue stat=STR points=2",
         "INSPECT id=rogue",
         "TRAIN id=rogue stat=VIT points=1", "INSPECT id=rogue"])
    add("05_func_train_levels", "functional", "Cross repeated level thresholds",
        ["CREATE id=mage name=Nim race=ELF class=MAGE",
         "TRAIN id=mage xp=99", "TRAIN id=mage xp=1",
         "TRAIN id=mage xp=200", "TRAIN id=mage xp=500",
         "TRAIN id=mage xp=1000", "INSPECT id=mage",
         "REPORT sort=score"])
    add("06_func_equip_swap", "functional", "Replace and clear equipment with stat deltas",
        ["CREATE id=war name=Bran race=HUMAN class=WARRIOR",
         "EQUIP id=war slot=WEAPON item=SWORD",
         "EQUIP id=war slot=WEAPON item=BOW",
         "EQUIP id=war slot=ARMOR item=SHIELD",
         "EQUIP id=war slot=TRINKET item=AMULET",
         "INSPECT id=war",
         "EQUIP id=war slot=WEAPON item=NONE", "INSPECT id=war"])
    add("07_func_remove_rollback", "functional", "Deletion is recoverable through history",
        ["CREATE id=a name=Alpha race=HUMAN class=WARRIOR",
         "CREATE id=b name=Beta race=ELF class=MAGE",
         "CREATE id=c name=Gamma race=ORC class=ROGUE",
         "REMOVE id=b", "REPORT sort=name",
         "ROLLBACK n=1", "INSPECT id=b", "REPORT sort=name"])
    add("08_func_report_filters", "functional", "Combined class, race and level predicates",
        ["CREATE id=a name=Alpha race=ELF class=MAGE",
         "CREATE id=b name=Beta race=ELF class=MAGE",
         "CREATE id=c name=Gamma race=ELF class=ROGUE",
         "CREATE id=d name=Delta race=ORC class=WARRIOR",
         "CREATE id=e name=Echo race=HUMAN class=WARRIOR",
         "TRAIN id=b xp=100", "TRAIN id=e xp=350",
         "REPORT race=ELF class=MAGE",
         "REPORT race=ELF min_level=2",
         "REPORT min_level=1 max_level=2 sort=level order=asc",
         "REPORT class=WARRIOR sort=score top=1"])
    add("09_func_report_sorting", "functional", "Every sort key and both directions",
        ["CREATE id=z name=Zed race=ORC class=WARRIOR",
         "CREATE id=a name=Amy race=HUMAN class=MAGE",
         "CREATE id=m name=Mia race=ELF class=ROGUE",
         "TRAIN id=a xp=120", "TRAIN id=m xp=240",
         "REPORT sort=name order=asc",
         "REPORT sort=name order=desc",
         "REPORT sort=level order=desc",
         "REPORT sort=xp order=asc top=2",
         "REPORT sort=points order=desc top=2",
         "REPORT sort=score order=asc"])
    add("10_func_rollback_chain", "functional", "Deep rollback chain with state checks",
        ["CREATE id=a name=Alpha race=HUMAN class=WARRIOR",
         "CREATE id=b name=Beta race=ELF class=MAGE",
         "TRAIN id=a xp=250", "EQUIP id=b slot=WEAPON item=STAFF",
         "TRAIN id=b stat=INT points=2", "REPORT",
         "ROLLBACK n=2", "INSPECT id=b",
         "ROLLBACK n=2", "REPORT", "ROLLBACK n=2", "REPORT"])
    add("11_edge_empty", "boundary", "Blank lines, comments and empty aggregate report",
        ["", "# empty registry", "   ", "REPORT", "REPORT race=ELF top=3", ""])
    add("12_edge_thresholds", "boundary", "Exact experience and point boundaries",
        ["CREATE id=t name=Edge race=HUMAN class=WARRIOR",
         "TRAIN id=t xp=99", "TRAIN id=t xp=1", "INSPECT id=t",
         "TRAIN id=t xp=200", "TRAIN id=t xp=299", "TRAIN id=t xp=1",
         "INSPECT id=t", "TRAIN id=t stat=VIT points=7",
         "TRAIN id=t stat=VIT points=1", "INSPECT id=t"])
    add("13_edge_zero_neg_extremes", "boundary", "Zero, negative and oversized arguments",
        ["CREATE id=a name=A race=HUMAN class=WARRIOR",
         "TRAIN id=a xp=0", "TRAIN id=a xp=-1",
         "TRAIN id=a stat=STR points=0", "TRAIN id=a stat=STR points=-2",
         "REPORT min_level=-1", "REPORT top=0", "ROLLBACK n=0",
         "ROLLBACK n=99", "CREATE id=b name=B race=HUMAN class=WARRIOR",
         "REPORT top=1000", "INSPECT id=a"])
    add("14_edge_single_and_ties", "boundary", "Equal keys exercise ascending-id ties",
        ["CREATE id=y name=Same race=ELF class=MAGE",
         "CREATE id=x name=Same race=ELF class=MAGE",
         "CREATE id=z name=Same race=ELF class=MAGE",
         "REPORT sort=name order=asc top=2",
         "REPORT sort=name order=desc top=2",
         "REPORT sort=score order=desc top=2",
         "TRAIN id=y stat=INT points=1", "REPORT sort=score order=asc"])
    add("15_cf_early_exits", "control_flow", "EXIT and QUIT stop the stream immediately",
        ["BOGUS id=a", "CREATE id=a name=A race=ELF class=MAGE",
         "EXIT", "CREATE id=after name=No race=ORC class=ROGUE"])
    add("16_cf_loop_continue_break", "control_flow", "Blank/comment skipping and guarded branches",
        ["", "CREATE id=a name=A race=HUMAN class=CLERIC", "# skip me",
         "TRAIN id=a stat=INT points=9", "", "INSPECT id=a",
         "TRAIN id=a xp=100", "TRAIN id=a stat=VIT points=2",
         "REPORT race=HUMAN sort=level order=asc", "QUIT"])
    add("17_err_syntax_args", "error_handling", "Syntax and argument-shape failures recover",
        ["CREATE", "CREATE id", "CREATE id=a id=b name=A race=ELF class=MAGE",
         "CREATE id=a name=A race=ELF class=MAGE extra=1", "NOPE x=1",
         "=bad", "REPORT sort=bogus", "CREATE id=a name=A race=ELF class=MAGE",
         "REPORT"])
    add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid commands",
        ["CREATE id=a name=A race=ELF class=MAGE",
         "CREATE id=a name=Again race=HUMAN class=WARRIOR",
         "INSPECT id=missing", "TRAIN id=a stat=AGI points=9",
         "EQUIP id=a slot=ARMOR item=SWORD", "ROLLBACK n=5",
         "TRAIN id=a xp=50", "EQUIP id=a slot=WEAPON item=STAFF",
         "REPORT sort=score", "ROLLBACK n=2", "INSPECT id=a"])


def stress_cases():
    """Generate high-volume deterministic scale and churn fixtures."""
    scale = []
    races = ["HUMAN", "ELF", "DWARF", "ORC"]
    classes = ["WARRIOR", "MAGE", "ROGUE", "CLERIC"]
    items = ["SWORD", "BOW", "STAFF", "SHIELD", "ROBE", "CHARM", "AMULET"]
    for index in range(80):
        race = races[index % len(races)]
        klass = classes[(index * 3) % len(classes)]
        scale.append(f"CREATE id=c{index:03d} name=N{index:03d} race={race} class={klass}")
    for index in range(160):
        ident = f"c{RNG.randrange(80):03d}"
        scale.append(f"TRAIN id={ident} xp={RNG.choice([25, 50, 99, 100, 175, 300])}")
    for index in range(160):
        ident = f"c{RNG.randrange(80):03d}"
        if index % 3 == 0:
            scale.append(f"TRAIN id={ident} stat=STR points=1")
        else:
            slot = ["WEAPON", "ARMOR", "TRINKET"][index % 3]
            scale.append(f"EQUIP id={ident} slot={slot} item={RNG.choice(items)}")
    for index in range(120):
        sort = ["score", "name", "level", "xp", "points"][index % 5]
        scale.append(f"REPORT sort={sort} order=asc top=12")
    for index in range(40):
        scale.append(f"INSPECT id=c{index:03d}")
    scale.extend(["ROLLBACK n=40", "REPORT top=15", "ROLLBACK n=20", "REPORT sort=level"])
    scale.append("EXIT")
    add("19_stress_scale", "stress", "Eight hundred command scale run", scale)

    churn = []
    for cycle in range(60):
        ident = f"k{cycle:03d}"
        churn.append(f"CREATE id={ident} name=K{cycle:03d} race={RNG.choice(races)} "
                     f"class={RNG.choice(classes)}")
        churn.append(f"TRAIN id={ident} xp={RNG.choice([10, 100, 200, 450])}")
        churn.append(f"EQUIP id={ident} slot=WEAPON item={RNG.choice(items[:3])}")
        if cycle % 3 == 0:
            churn.append(f"REMOVE id=k{max(0, cycle - 2):03d}")
        if cycle % 4 == 0:
            churn.append("ROLLBACK n=1")
        if cycle % 5 == 0:
            churn.append("REPORT sort=score top=5")
        if cycle % 7 == 0:
            churn.append(f"INSPECT id={ident}")
    churn.extend(["REPORT sort=name", "ROLLBACK n=50", "REPORT", "EXIT"])
    add("20_stress_adversarial_churn", "stress", "Interleaved mutation and rollback cycles", churn)


def write_outputs():
    """Write all inputs plus the versioned manifest, keeping file order stable."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    for case in CASES:
        path = ROOT / case["in_file"]
        path.write_text(case["text"], encoding="utf-8")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p369_character_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [{key: case[key] for key in
                  ("id", "tag", "in_file", "out_file", "expected_exit_code",
                   "timeout_ms", "description")} for case in CASES],
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")


if __name__ == "__main__":
    static_cases()
    stress_cases()
    write_outputs()
    print(f"generated {len(CASES)} cases")
