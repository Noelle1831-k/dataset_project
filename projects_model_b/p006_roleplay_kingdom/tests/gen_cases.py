"""Generate the deterministic 20-case protocol suite and manifest."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
RNG = random.Random(7777)


def emit(cases, cid, tag, description, lines):
    """Write one input file and append manifest metadata."""
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    path = CASE_DIR / f"{cid}.in"
    path.write_text("\n".join(lines).rstrip("\n") + "\n", encoding="utf-8")
    cases.append({
        "id": cid,
        "tag": tag,
        "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
    })


def reg(kid, name, gold, food, troops, pop):
    """Canonical registration line."""
    return f"REGISTER id={kid} name={name} gold={gold} food={food} troops={troops} pop={pop}"


def build(kid, kind):
    return f"BUILD id={kid} type={kind}"


def act(kid, action, amount):
    return f"ACT id={kid} action={action} amount={amount}"


def dip(left, right, stance):
    return f"DIPLOMACY a={left} b={right} stance={stance}"


def stress_scale():
    """Build a 600-command deterministic economy workload."""
    lines = []
    ids = []
    for i in range(20):
        kid = f"k{i:02d}"
        ids.append(kid)
        lines.append(reg(kid, f"Realm{i:02d}", 5000 + i * 100, 5000, 200 + i, 300 + i))
    sorts = ("id", "name", "gold", "food", "troops", "power", "stability")
    metrics = ("gold", "food", "troops", "power", "stability")
    actions = ("harvest", "train", "trade", "patrol")
    kinds = ("farm", "barracks", "market", "wall")
    while len(lines) < 599:
        left, right = RNG.sample(ids, 2)
        choice = RNG.randrange(10)
        if choice == 0:
            lines.append(build(left, RNG.choice(kinds)))
        elif choice == 1:
            lines.append(act(left, RNG.choice(actions), RNG.randrange(1, 61)))
        elif choice == 2:
            lines.append("STEP ticks=1")
        elif choice == 3:
            lines.append(dip(left, right, RNG.choice(("neutral", "ally", "war"))))
        elif choice == 4:
            lines.append(f"QUERY mode=report id={left}")
        elif choice == 5:
            lines.append(f"QUERY mode=filter sort={RNG.choice(sorts)} "
                         f"order={RNG.choice(('asc', 'desc'))} limit=5 min_gold={RNG.choice((0, 100, 500))}")
        elif choice == 6:
            lines.append(f"QUERY mode=leaderboard metric={RNG.choice(metrics)} limit=5")
        elif choice == 7:
            lines.append("QUERY mode=metrics")
        elif choice == 8:
            lines.append("QUERY mode=state")
        else:
            lines.append(act(left, "harvest", RNG.randrange(1, 31)))
    lines.append("EXIT")
    return lines


def stress_churn():
    """Interleave creates, updates, queries and rollback cycles."""
    lines = []
    baseline = []
    for i in range(10):
        kid = f"base{i}"
        baseline.append(kid)
        lines.append(reg(kid, f"Base{i}", 3000, 3000, 80, 200))
    for i in range(489):
        left = RNG.choice(baseline)
        right = RNG.choice([x for x in baseline if x != left])
        choice = RNG.randrange(10)
        if choice < 3:
            lines.append(build(left, RNG.choice(("farm", "barracks", "market", "wall"))))
        elif choice < 5:
            lines.append(act(left, RNG.choice(("harvest", "train", "trade", "patrol")), RNG.randrange(1, 41)))
        elif choice == 5:
            lines.append("STEP ticks=1")
        elif choice == 6:
            lines.append(dip(left, right, RNG.choice(("neutral", "ally", "war"))))
        elif choice == 7:
            lines.append("ROLLBACK steps=1")
        elif choice == 8:
            lines.append(f"QUERY mode={RNG.choice(('state', 'metrics'))}")
        else:
            lines.append(reg(f"churn{i}", f"Churn{i}", 500, 500, 20, 60))
    lines.append("EXIT")
    return lines


def main():
    cases = []
    emit(cases, "01_smoke_basic", "smoke", "register, inspect and state",
         [reg("north", "North", 120, 60, 20, 200),
          "QUERY mode=report id=north", "QUERY mode=state", "EXIT"])
    emit(cases, "02_smoke_workflow", "smoke", "two kingdoms build, act, step and war",
         [reg("red", "RedKeep", 400, 200, 50, 300),
          reg("blue", "BlueVale", 300, 250, 80, 250),
          build("red", "farm"), act("red", "harvest", 40),
          act("blue", "train", 20), "STEP ticks=3",
          dip("red", "blue", "war"), "QUERY mode=filter sort=troops order=desc",
          "ROLLBACK steps=1", "QUERY mode=state", "EXIT"])
    emit(cases, "03_func_register_build", "functional", "all four structures and report",
         [reg("k1", "K1", 700, 300, 40, 120), build("k1", "farm"), build("k1", "barracks"),
          build("k1", "market"), build("k1", "wall"), "QUERY mode=report id=k1",
          reg("k2", "K2", 100, 100, 10, 80), build("k2", "farm"), "EXIT"])
    emit(cases, "04_func_actions", "functional", "each action branch and resource floors",
         [reg("worker", "Worker", 500, 500, 10, 100), build("worker", "farm"),
          act("worker", "harvest", 100), act("worker", "train", 30),
          act("worker", "trade", 50), act("worker", "patrol", 40),
          "QUERY mode=report id=worker", "QUERY mode=metrics", "EXIT"])
    emit(cases, "05_func_step_economy", "functional", "multi-tick production and upkeep",
         [reg("grain", "Grain", 300, 200, 60, 250), reg("forge", "Forge", 350, 180, 100, 180),
          build("grain", "farm"), build("grain", "market"), build("forge", "barracks"),
          "STEP ticks=5", "QUERY mode=state", "QUERY mode=report id=grain", "EXIT"])
    emit(cases, "06_func_diplomacy", "functional", "ally and war stances alter stability",
         [reg("a", "Aland", 200, 200, 30, 150), reg("b", "Bland", 180, 190, 40, 140),
          reg("c", "Cland", 210, 210, 20, 130), dip("a", "b", "ally"),
          dip("b", "c", "war"), "QUERY mode=report id=a", "QUERY mode=report id=b",
          "QUERY mode=report id=c", "QUERY mode=metrics", "EXIT"])
    emit(cases, "07_func_filter_sort", "functional", "range filters and multi-key sorting",
         [reg("zulu", "Zulu", 400, 100, 10, 100), reg("alpha", "Alpha", 150, 300, 50, 140),
          reg("mike", "Mike", 300, 200, 30, 180), reg("bravo", "Bravo", 100, 50, 80, 90),
          reg("echo", "Echo", 250, 250, 20, 160),
          "QUERY mode=filter min_gold=100 max_gold=400 sort=name order=desc limit=3",
          "QUERY mode=filter min_food=50 max_food=250 sort=gold order=asc limit=2",
          "QUERY mode=filter min_troops=30 max_power=200 sort=power order=desc",
          "QUERY mode=filter limit=50", "EXIT"])
    emit(cases, "08_func_leaderboard", "functional", "metric ranking with id tie-breaks",
         [reg("a1", "A1", 200, 100, 10, 80), reg("b2", "B2", 200, 100, 10, 80),
          reg("c3", "C3", 350, 50, 20, 90), reg("d4", "D4", 100, 180, 60, 120),
          reg("e5", "E5", 260, 150, 15, 100),
          "QUERY mode=leaderboard metric=gold limit=5",
          "QUERY mode=leaderboard metric=power limit=3",
          "QUERY mode=leaderboard metric=troops limit=2", "EXIT"])
    emit(cases, "09_func_report_state", "functional", "reports and totals after mutations",
         [reg("one", "One", 100, 100, 20, 100), reg("two", "Two", 200, 150, 40, 180),
          reg("three", "Three", 150, 120, 30, 140), build("one", "market"),
          dip("one", "two", "ally"), dip("two", "three", "war"), "STEP ticks=2",
          "QUERY mode=state", "QUERY mode=report id=two", "QUERY mode=metrics", "EXIT"])
    emit(cases, "10_func_rollback_chain", "functional", "nested snapshots restore in LIFO order",
         [reg("hist", "Hist", 500, 400, 30, 100), build("hist", "farm"),
          act("hist", "harvest", 100), "STEP ticks=2", "QUERY mode=state",
          "ROLLBACK steps=3", "QUERY mode=state", "QUERY mode=report id=hist",
          act("hist", "harvest", 10), "ROLLBACK steps=1", "QUERY mode=report id=hist", "EXIT"])
    emit(cases, "11_edge_empty", "boundary", "empty input and empty-table aggregates",
         ["", "   ", "QUERY mode=metrics", "QUERY mode=filter limit=50",
          "QUERY mode=state", "QUERY mode=leaderboard metric=gold limit=1", "EXIT"])
    emit(cases, "12_edge_thresholds", "boundary", "exact costs, amount and limit boundaries",
         [reg("cost", "Cost", 50, 20, 0, 1), build("cost", "farm"),
          "QUERY mode=report id=cost", act("cost", "harvest", 500),
          act("cost", "harvest", 501), act("cost", "patrol", 1),
          "QUERY mode=filter limit=50 min_gold=0 max_gold=2000000",
          "QUERY mode=leaderboard metric=stability limit=50", "EXIT"])
    emit(cases, "13_edge_zero_neg_extremes", "boundary", "zero and negative/high bounds",
         [reg("zero", "Zero", 0, 0, 0, 1), "STEP ticks=1", act("zero", "train", 1),
          act("zero", "harvest", 1), "QUERY mode=report id=zero",
          reg("bad", "Bad", -1, 0, 0, 1), reg("bad2", "Bad2", 2000001, 0, 0, 1),
          reg("bad3", "Bad3", 0, 0, 0, 0), "QUERY mode=filter min_gold=-5",
          "QUERY mode=filter limit=999", "EXIT"])
    emit(cases, "14_edge_single_and_ties", "boundary", "single entity and equal metric ties",
         [reg("solo", "Solo", 0, 0, 0, 1), "QUERY mode=filter limit=1",
          "QUERY mode=leaderboard metric=power limit=1",
          reg("t1", "T1", 200, 100, 10, 80), reg("t2", "T2", 200, 100, 10, 80),
          reg("t3", "T3", 200, 100, 10, 80),
          "QUERY mode=leaderboard metric=gold limit=3",
          "QUERY mode=filter sort=name order=asc limit=3", "EXIT"])
    emit(cases, "15_cf_early_exits", "control_flow", "EXIT stops before trailing commands",
         [reg("last", "Last", 100, 100, 10, 50), "QUERY mode=state", "EXIT",
          reg("ignored", "Ignored", 50, 50, 5, 20), "QUERY mode=state"])
    emit(cases, "16_cf_loop_continue_break", "control_flow", "blank and bad lines interleaved",
         ["", "NOPE", reg("keep", "Keep", 100, 100, 10, 50), "",
          reg("keep", "Again", 20, 20, 5, 30), build("keep", "farm"),
          build("keep", "barracks"), "QUERY mode=filter sort=gold order=desc limit=1",
          "BADCMD x=1", "QUERY mode=filter sort=name order=desc limit=2",
          "", "STEP ticks=1", "QUERY mode=metrics", "EXIT"])
    emit(cases, "17_err_syntax_args", "error_handling", "syntax waves followed by recovery",
         ["NOPE", "REGISTER id leak", "REGISTER id=a id=b name=A gold=1 food=1 troops=1 pop=1",
          "REGISTER id=a name=A gold=10 food=5 troops=2 pop=30 extra=1",
          "REGISTER id=a name=A gold=x food=5 troops=2 pop=30",
          reg("a", "A", 10, 5, 2, 30), reg("a", "Duplicate", 10, 5, 2, 30),
          build("a", "castle"), "QUERY mode=teleport", "QUERY mode=state", "EXIT"])
    emit(cases, "18_err_domain_recovery", "error_handling", "domain errors followed by valid ops",
         [reg("ok", "Ok", 100, 50, 10, 100), reg("ok", "Again", 20, 10, 5, 40),
          build("ghost", "farm"), act("ok", "nap", 1), act("ok", "train", 50),
          act("ok", "train", 1), dip("ok", "ok", "ally"), dip("ok", "ghost", "war"),
          "QUERY mode=report id=ghost", "ROLLBACK steps=0", "ROLLBACK steps=99",
          act("ok", "harvest", 5), "QUERY mode=state", "EXIT"])
    emit(cases, "19_stress_scale", "stress", "600 deterministic mixed economy commands", stress_scale())
    emit(cases, "20_stress_adversarial_churn", "stress", "500 interleaved create/update/rollback commands",
         stress_churn())
    manifest = {
        "schema_version": "2.0",
        "task_id": "p006_roleplay_kingdom",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
