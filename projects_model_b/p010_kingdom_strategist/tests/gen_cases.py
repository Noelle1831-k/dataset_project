"""Deterministic generator for the 20-case Kingdom Strategist suite."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
OUT = HERE / "manifest.json"
RNG = random.Random(7777)


def emit(cid, tag, lines, description, timeout=2000):
    """Write one input file and append its manifest record."""
    path = CASES / (cid + ".in")
    text = "\n".join(lines)
    if lines:
        text += "\n"
    path.write_text(text, encoding="utf-8")
    return {
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


def build_stress_scale():
    """Create 500+ deterministic mixed commands over forty kingdoms."""
    lines = []
    terrains = ("PLAINS", "FOREST", "HILLS", "COAST")
    for i in range(40):
        kid = "k%02d" % i
        lines.append(
            "FOUND id=%s name=K%s terrain=%s grain=500 gold=400 troops=100" %
            (kid, kid, terrains[i % 4]))
    sectors = ("farm", "mine", "barracks", "walls")
    for i in range(480):
        kid = "k%02d" % (i % 40)
        mode = i % 6
        if mode == 0:
            lines.append("DEVELOP id=%s sector=%s amount=1" % (kid, sectors[i % 4]))
        elif mode == 1:
            lines.append("RECRUIT id=%s amount=2" % kid)
        elif mode == 2:
            lines.append("STATUS id=%s" % kid)
        elif mode == 3:
            other = "k%02d" % ((i + 7) % 40)
            lines.append("MARCH attacker=%s defender=%s troops=30" % (kid, other))
        elif mode == 4:
            lines.append("REPORT sort=score limit=8")
        else:
            lines.append("REPORT sort=troops limit=5")
    lines.extend(["REPORT sort=id limit=50", "ROLLBACK steps=2", "EXIT"])
    return lines


def build_churn():
    """Interleave creation, mutation, rollback and inspection in cycles."""
    lines = []
    for i in range(8):
        lines.append("FOUND id=k%d name=K%d terrain=HILLS grain=200 gold=150 troops=50" % (i, i))
    sectors = ("farm", "mine", "barracks", "walls")
    for i in range(360):
        mode = i % 10
        kid = "k%d" % (i % 8)
        if mode == 0:
            lines.append("FOUND id=c%d name=C%d terrain=COAST grain=100 gold=80 troops=20" % (i, i))
        elif mode == 1:
            lines.append("DEVELOP id=%s sector=%s amount=1" % (kid, sectors[i % 4]))
        elif mode == 2:
            lines.append("RECRUIT id=%s amount=3" % kid)
        elif mode == 3:
            lines.append("MARCH attacker=%s defender=%s troops=12" % (kid, "k%d" % ((i + 3) % 8)))
        elif mode == 4:
            lines.append("ROLLBACK steps=1")
        elif mode == 5:
            lines.append("STATUS id=%s" % kid)
        elif mode == 6:
            lines.append("REPORT sort=score limit=4")
        elif mode == 7:
            lines.append("FOUND id=k%d name=duplicate terrain=PLAINS grain=1 gold=1 troops=1" % (i % 8))
        elif mode == 8:
            lines.append("ROLLBACK steps=3")
        else:
            lines.append("STATUS id=c%d" % ((i - 1) if i else 0))
    lines.extend(["REPORT sort=id limit=50", "EXIT"])
    return lines


def main():
    """Generate all inputs and the manifest, replacing prior case files."""
    CASES.mkdir(parents=True, exist_ok=True)
    for old in CASES.glob("*.in"):
        old.unlink()
    records = []

    records.append(emit("01_smoke_basic", "smoke", [
        "FOUND id=albion name=Albion terrain=PLAINS grain=300 gold=200 troops=80",
        "FOUND id=wales name=Wales terrain=HILLS grain=200 gold=150 troops=60",
        "STATUS id=albion",
        "REPORT",
        "EXIT",
    ], "Create two kingdoms, inspect state and default leaderboard."))
    records.append(emit("02_smoke_workflow", "smoke", [
        "FOUND id=albion name=Albion terrain=PLAINS grain=500 gold=400 troops=100",
        "DEVELOP id=albion sector=farm amount=2",
        "RECRUIT id=albion amount=10",
        "MARCH attacker=albion defender=vale troops=50",
        "STATUS id=albion",
        "EXIT",
    ], "Smoke economy, recruitment and a not-found battle recovery."))

    records.append(emit("03_func_found_status", "functional", [
        "FOUND id=p1 name=Plain terrain=PLAINS grain=100 gold=50 troops=20",
        "FOUND id=f1 name=Wood terrain=FOREST grain=100 gold=50 troops=20",
        "FOUND id=h1 name=Hill terrain=HILLS grain=100 gold=50 troops=20",
        "FOUND id=c1 name=Shore terrain=COAST grain=100 gold=50 troops=20",
        "STATUS id=p1", "STATUS id=f1", "STATUS id=h1", "STATUS id=c1",
        "REPORT sort=id limit=10", "EXIT",
    ], "All four terrains, canonical status output and id ordering."))
    records.append(emit("04_func_develop", "functional", [
        "FOUND id=d1 name=Builder terrain=HILLS grain=500 gold=500 troops=30",
        "DEVELOP id=d1 sector=farm amount=2",
        "DEVELOP id=d1 sector=mine amount=3",
        "DEVELOP id=d1 sector=barracks amount=1",
        "DEVELOP id=d1 sector=walls amount=4",
        "STATUS id=d1", "REPORT sort=score limit=1", "EXIT",
    ], "Every development sector and compound score increase."))
    records.append(emit("05_func_recruit", "functional", [
        "FOUND id=r1 name=Recruiter terrain=FOREST grain=1000 gold=1000 troops=10",
        "RECRUIT id=r1 amount=50",
        "RECRUIT id=r1 amount=50",
        "RECRUIT id=r1 amount=1",
        "STATUS id=r1", "EXIT",
    ], "Recruitment bounds and repeated troop accumulation."))
    records.append(emit("06_func_march_win", "functional", [
        "FOUND id=a1 name=Aggressor terrain=PLAINS grain=200 gold=200 troops=200",
        "FOUND id=v1 name=Valley terrain=FOREST grain=300 gold=240 troops=40",
        "MARCH attacker=a1 defender=v1 troops=150",
        "STATUS id=a1", "STATUS id=v1", "REPORT sort=score limit=3", "EXIT",
    ], "Deterministic winning battle, loot transfer and morale change."))
    records.append(emit("07_func_march_loss", "functional", [
        "FOUND id=a1 name=Aggressor terrain=COAST grain=50 gold=40 troops=20",
        "FOUND id=v1 name=Valley terrain=HILLS grain=200 gold=200 troops=180",
        "MARCH attacker=a1 defender=v1 troops=20",
        "STATUS id=a1", "STATUS id=v1", "EXIT",
    ], "Defender-favoured battle with survival losses and no loot."))
    records.append(emit("08_func_report_troops", "functional", [
        "FOUND id=r1 name=Red terrain=PLAINS grain=50 gold=50 troops=90",
        "FOUND id=b1 name=Blue terrain=PLAINS grain=50 gold=50 troops=120",
        "FOUND id=g1 name=Green terrain=PLAINS grain=50 gold=50 troops=120",
        "REPORT sort=troops limit=2",
        "REPORT sort=score limit=3", "EXIT",
    ], "Leaderboard sorting by troops with an id tie-break."))
    records.append(emit("09_func_report_id", "functional", [
        "FOUND id=z9 name=Zed terrain=PLAINS grain=10 gold=10 troops=10",
        "FOUND id=a2 name=Alpha terrain=PLAINS grain=10 gold=10 troops=10",
        "FOUND id=m5 name=Mid terrain=PLAINS grain=10 gold=10 troops=10",
        "REPORT sort=id limit=3",
        "REPORT sort=id limit=1", "EXIT",
    ], "Ascending id report and limit truncation."))
    records.append(emit("10_func_rollback_chain", "functional", [
        "FOUND id=rb name=Rollback terrain=PLAINS grain=400 gold=400 troops=40",
        "DEVELOP id=rb sector=farm amount=2",
        "RECRUIT id=rb amount=10",
        "MARCH attacker=rb defender=ghost troops=10",
        "STATUS id=rb",
        "ROLLBACK steps=2",
        "STATUS id=rb",
        "ROLLBACK steps=1",
        "STATUS id=rb", "EXIT",
    ], "Nested rollback chain restores exact prior resources and levels."))

    records.append(emit("11_edge_empty", "boundary", [
        "REPORT", "ROLLBACK steps=1", "EXIT",
    ], "Queries against an empty registry return valid zero/range results."))
    records.append(emit("12_edge_thresholds", "boundary", [
        "FOUND id=ex name=Exact terrain=PLAINS grain=10 gold=25 troops=5",
        "DEVELOP id=ex sector=farm amount=1",
        "FOUND id=ng name=NoGold terrain=PLAINS grain=10 gold=24 troops=5",
        "DEVELOP id=ng sector=farm amount=1",
        "FOUND id=big name=Big terrain=PLAINS grain=1000 gold=1000 troops=5",
        "DEVELOP id=big sector=mine amount=10",
        "DEVELOP id=big sector=mine amount=11",
        "RECRUIT id=big amount=50",
        "RECRUIT id=big amount=51",
        "STATUS id=big", "EXIT",
    ], "Exact cost boundary success/failure and amount upper bounds."))
    records.append(emit("13_edge_zero_neg_extremes", "boundary", [
        "FOUND id=z name=Zero terrain=PLAINS grain=0 gold=0 troops=1",
        "RECRUIT id=z amount=1",
        "MARCH attacker=z defender=z troops=0",
        "FOUND id=n name=Negative terrain=PLAINS grain=-5 gold=10 troops=2",
        "DEVELOP id=z sector=farm amount=-1",
        "STATUS id=z", "EXIT",
    ], "Zero resources, negative numerics and zero-troop rejection."))
    records.append(emit("14_edge_single_and_ties", "boundary", [
        "FOUND id=e2 name=Echo terrain=PLAINS grain=100 gold=100 troops=50",
        "FOUND id=e1 name=Echo terrain=PLAINS grain=100 gold=100 troops=50",
        "STATUS id=e1",
        "REPORT sort=score limit=5",
        "REPORT sort=troops limit=5", "EXIT",
    ], "Equal scores and troops resolve deterministically by id."))

    records.append(emit("15_cf_early_exits", "control_flow", [
        "FOUND id=x name=Stop terrain=PLAINS grain=50 gold=50 troops=10",
        "EXIT",
        "STATUS id=x",
        "REPORT",
        "QUIT",
    ], "EXIT short-circuits the input loop before trailing commands."))
    records.append(emit("16_cf_loop_continue_break", "control_flow", [
        "", "   ",
        "FOUND id=x name=Loop terrain=PLAINS grain=50 gold=50 troops=10",
        "",
        "DEVELOP id=x sector=walls amount=1",
        "BOGUS",
        "REPORT sort=score limit=1",
        "",
        "STATUS id=x", "QUIT",
    ], "Blank lines continue, an unknown command recovers and QUIT breaks."))

    records.append(emit("17_err_syntax_args", "error_handling", [
        "GO",
        "FOUND id=x name=X terrain=PLAINS grain=1 gold=2",
        "FOUND id=x name=X terrain=PLAINS grain=abc gold=2 troops=3",
        "FOUND id=x id=x name=X terrain=PLAINS grain=1 gold=2 troops=3",
        "STATUS",
        "REPORT sort=bogus",
        "REPORT limit=0",
        "ROLLBACK steps=-1",
        "FOUND id=ok name=Okay terrain=PLAINS grain=20 gold=30 troops=4",
        "STATUS id=ok", "EXIT",
    ], "Malformed tokens and invalid numerics are followed by valid recovery."))
    records.append(emit("18_err_domain_recovery", "error_handling", [
        "FOUND id=d name=Domain terrain=PLAINS grain=10 gold=10 troops=2",
        "FOUND id=d name=Again terrain=PLAINS grain=10 gold=10 troops=2",
        "DEVELOP id=missing sector=farm amount=1",
        "DEVELOP id=d sector=market amount=1",
        "DEVELOP id=d sector=farm amount=1",
        "RECRUIT id=d amount=9",
        "MARCH attacker=d defender=none troops=2",
        "MARCH attacker=d defender=d troops=2",
        "ROLLBACK steps=99",
        "RECRUIT id=d amount=1",
        "STATUS id=d", "EXIT",
    ], "Domain errors do not mutate or journal, then valid commands recover."))

    records.append(emit("19_stress_scale", "stress", build_stress_scale(),
                       "Forty kingdoms and 480 mixed operations exercise scale.", 4000))
    records.append(emit("20_stress_adversarial_churn", "stress", build_churn(),
                       "Creation, mutation, rollback and queries churn in cycles.", 4000))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p010_kingdom_strategist",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": records,
    }
    OUT.write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated", len(records), "cases")


if __name__ == "__main__":
    main()
