"""Generate the deterministic Arena Clash regression corpus (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CASES_DIR = ROOT / "tests" / "cases"
RNG = random.Random(7777)


def lines(*items):
    return "\n".join(items) + "\n"


def manifest_case(case_id, tag, description):
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    body = {}
    meta = []

    def add(case_id, tag, text, description):
        body[case_id] = text
        meta.append(manifest_case(case_id, tag, description))

    add("01_smoke_basic", "smoke", lines(
        "INIT mode=team limit=8",
        "REGISTER id=alpha hero=blade team=red atk=12 def=4",
        "REGISTER id=bravo hero=guard team=blue atk=9 def=7",
        "STATS",
        "LEADERBOARD",
        "EXIT"), "Two fighters and a baseline report")
    add("02_smoke_workflow", "smoke", lines(
        "INIT mode=duel limit=2",
        "REGISTER id=nova hero=blade team=red atk=15 def=3",
        "REGISTER id=vega hero=scout team=blue atk=10 def=5",
        "STRIKE attacker=nova target=vega power=8",
        "ROLLBACK steps=1",
        "LEADERBOARD sort=score",
        "STATS",
        "EXIT"), "Combat, rewind and ranking cross-command flow")
    add("03_func_combat", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=r1 hero=blade team=red atk=20 def=0",
        "REGISTER id=b1 hero=guard team=blue atk=1 def=2",
        "STRIKE attacker=r1 target=b1 power=20",
        "STRIKE attacker=r1 target=b1 power=20",
        "STRIKE attacker=r1 target=b1 power=20",
        "STRIKE attacker=r1 target=b1 power=20",
        "STRIKE attacker=r1 target=b1 power=20",
        "STATS",
        "LEADERBOARD sort=damage",
        "EXIT"), "Damage cap and knockout transition")
    add("04_func_heroes", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=r_blade hero=blade team=red atk=5 def=1",
        "REGISTER id=r_guard hero=guard team=red atk=5 def=1",
        "REGISTER id=b_scout hero=scout team=blue atk=5 def=1",
        "LEADERBOARD sort=id",
        "STRIKE attacker=r_blade target=b_scout power=3",
        "STRIKE attacker=b_scout target=r_guard power=3",
        "STATS",
        "EXIT"), "Hero attack, armor and hp modifiers")
    add("05_func_remove", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=x hero=blade team=red atk=10 def=2",
        "REGISTER id=y hero=guard team=blue atk=10 def=2",
        "REMOVE id=x",
        "LEADERBOARD",
        "REMOVE id=y",
        "STATS",
        "EXIT"), "Removal shrinks the roster and aggregates")
    add("06_func_rollback", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=a hero=scout team=red atk=8 def=3",
        "REGISTER id=b hero=blade team=blue atk=8 def=3",
        "STRIKE attacker=a target=b power=5",
        "STRIKE attacker=b target=a power=5",
        "REMOVE id=b",
        "ROLLBACK steps=2",
        "STATS",
        "ROLLBACK steps=1",
        "LEADERBOARD",
        "EXIT"), "Rewind chains restore players, counters and history")
    add("07_func_sorting", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=zeta hero=blade team=red atk=10 def=2",
        "REGISTER id=alpha hero=scout team=red atk=10 def=2",
        "REGISTER id=mid hero=guard team=blue atk=10 def=2",
        "STRIKE attacker=zeta target=mid power=4",
        "STRIKE attacker=alpha target=mid power=4",
        "LEADERBOARD sort=score limit=2",
        "LEADERBOARD sort=wins limit=3",
        "LEADERBOARD sort=damage",
        "LEADERBOARD sort=id",
        "EXIT"), "Every sort mode and top-K truncation")
    add("08_func_filters", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=ra hero=blade team=red atk=12 def=4",
        "REGISTER id=rb hero=guard team=red atk=8 def=9",
        "REGISTER id=ba hero=scout team=blue atk=11 def=2",
        "REGISTER id=bb hero=blade team=blue atk=4 def=12",
        "STRIKE attacker=ra target=ba power=20",
        "STRIKE attacker=ra target=ba power=20",
        "STRIKE attacker=rb target=bb power=1",
        "LEADERBOARD team=red status=active",
        "LEADERBOARD team=blue status=down",
        "LEADERBOARD team=all status=active limit=2",
        "EXIT"), "Team, status and combined predicate filters")
    add("09_func_stats", "functional", lines(
        "INIT mode=team limit=8",
        "REGISTER id=q1 hero=scout team=red atk=7 def=3",
        "REGISTER id=q2 hero=blade team=blue atk=7 def=3",
        "REGISTER id=q3 hero=guard team=red atk=7 def=3",
        "STRIKE attacker=q1 target=q2 power=2",
        "STRIKE attacker=q2 target=q3 power=17",
        "STATS",
        "LEADERBOARD sort=score",
        "STATS",
        "EXIT"), "Mean, median and score rollups")
    add("10_func_state", "functional", lines(
        "INIT mode=team limit=4",
        "REGISTER id=u1 hero=blade team=red atk=3 def=1",
        "REGISTER id=u2 hero=guard team=blue atk=3 def=1",
        "STRIKE attacker=u1 target=u2 power=3",
        "REMOVE id=u1",
        "ROLLBACK steps=2",
        "LEADERBOARD team=red",
        "REGISTER id=u3 hero=scout team=red atk=3 def=1",
        "STATS",
        "EXIT"), "State survives removal, rewind and re-registration")
    add("11_edge_empty", "boundary", "\n\n\n", "Blank input reaches EOF cleanly")
    add("12_edge_thresholds", "boundary", lines(
        "INIT mode=duel limit=2",
        "REGISTER id=a hero=blade team=red atk=20 def=0",
        "REGISTER id=b hero=guard team=blue atk=1 def=20",
        "STRIKE attacker=a target=b power=0",
        "STRIKE attacker=b target=a power=20",
        "STRIKE attacker=a target=b power=20",
        "LEADERBOARD limit=1",
        "EXIT"), "Exact minimum damage, cap and duel capacity")
    add("13_edge_extremes", "boundary", lines(
        "INIT mode=team limit=1",
        "REGISTER id=solo hero=scout team=red atk=1 def=0",
        "STRIKE attacker=solo target=solo power=0",
        "REGISTER id=zero hero=blade team=red atk=0 def=-1",
        "REGISTER id=cap hero=guard team=red atk=21 def=20",
        "ROLLBACK steps=0",
        "LEADERBOARD limit=20",
        "STATS",
        "EXIT"), "Zero, negative and above-range boundary guards")
    add("14_edge_ties", "boundary", lines(
        "INIT mode=team limit=8",
        "REGISTER id=tb hero=guard team=blue atk=5 def=5",
        "REGISTER id=ta hero=guard team=red atk=5 def=5",
        "REGISTER id=tc hero=guard team=red atk=5 def=5",
        "LEADERBOARD sort=score",
        "LEADERBOARD sort=wins limit=1",
        "STATS",
        "EXIT"), "Stable multi-key tie breaking by identifier")
    add("15_cf_early_exit", "control_flow", lines(
        "INIT mode=team limit=4",
        "REGISTER id=only hero=blade team=red atk=9 def=2",
        "EXIT",
        "REGISTER id=ignored hero=guard team=blue atk=9 def=2",
        "STATS"), "EXIT short-circuits the command stream")
    add("16_cf_loops", "control_flow", lines(
        "INIT mode=team limit=4",
        "",
        "REGISTER id=l1 hero=scout team=red atk=4 def=2",
        "",
        "REGISTER id=l2 hero=blade team=blue atk=4 def=2",
        "STRIKE attacker=l1 target=l2 power=5",
        "",
        "STRIKE attacker=l2 target=l1 power=5",
        "LEADERBOARD status=active limit=2",
        "STATS",
        "EXIT"), "Blank-line continue plus alternating combat guards")
    add("17_err_syntax", "error_handling", lines(
        "WARP",
        "REGISTER id=x hero=blade",
        "REGISTER id=x hero=blade team=red atk=one def=2",
        "STRIKE attacker=x target=x power=1",
        "LEADERBOARD sort=magic",
        "STATS extra=1",
        "EXIT"), "Malformed token and unknown argument diagnostics")
    add("18_err_recovery", "error_handling", lines(
        "INIT mode=team limit=2",
        "REGISTER id=a hero=blade team=red atk=8 def=2",
        "REGISTER id=b hero=guard team=blue atk=8 def=2",
        "REGISTER id=a hero=scout team=blue atk=8 def=2",
        "REGISTER id=c hero=blade team=red atk=8 def=2",
        "REMOVE id=missing",
        "STRIKE attacker=a target=a power=1",
        "STRIKE attacker=a target=b power=1",
        "STRIKE attacker=b target=c power=1",
        "STATS",
        "LEADERBOARD",
        "EXIT"), "Duplicate, capacity and domain errors followed by recovery")

    scale = ["INIT mode=team limit=64"]
    for i in range(40):
        team = "red" if i % 2 == 0 else "blue"
        hero = ("blade", "guard", "scout")[i % 3]
        scale.append("REGISTER id=s%02d hero=%s team=%s atk=%d def=%d" %
                     (i, hero, team, 3 + i % 18, i % 13))
    for i in range(540):
        left = (i * 7) % 20 * 2
        right = ((i * 11) % 20) * 2 + 1
        scale.append("STRIKE attacker=s%02d target=s%02d power=%d" %
                     (left, right, i % 21))
        if i % 90 == 0:
            scale.append("LEADERBOARD sort=score limit=5")
        if i % 180 == 0:
            scale.append("ROLLBACK steps=3")
    scale.extend(["STATS", "LEADERBOARD team=red status=active limit=10", "EXIT"])
    add("19_stress_scale", "stress", lines(*scale), "Large deterministic combat volume")

    churn = ["INIT mode=team limit=12"]
    for i in range(200):
        slot = i % 12
        if i % 7 == 0:
            churn.append("ROLLBACK steps=%d" % (1 + i % 3))
        elif i % 5 == 0:
            churn.append("REMOVE id=c%02d" % slot)
        elif i % 3 == 0:
            churn.append("LEADERBOARD team=%s status=active limit=4" %
                         ("red" if i % 2 else "blue"))
        else:
            churn.append("REGISTER id=c%02d hero=%s team=%s atk=%d def=%d" %
                         (slot, ("blade", "guard", "scout")[i % 3],
                          "red" if slot % 2 else "blue", 1 + i % 20, i % 10))
            if slot > 0 and i > 2:
                churn.append("STRIKE attacker=c%02d target=c%02d power=%d" %
                             (slot, (slot + 1) % 12, i % 20))
    churn.extend(["STATS", "EXIT"])
    add("20_stress_churn", "stress", lines(*churn), "Adversarial create/update/rewind churn")

    for case_id, text in body.items():
        (CASES_DIR / (case_id + ".in")).write_text(text, encoding="utf-8")
    manifest = {
        "schema_version": "2.0",
        "task_id": "p303_arena_clash",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": meta,
    }
    (ROOT / "tests" / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
