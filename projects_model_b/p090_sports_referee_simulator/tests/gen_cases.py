"""Deterministic generator for the Model-B referee simulator test corpus."""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
ROOT = os.path.dirname(HERE)
TEAMS = ["st1", "st2"]
KINDS = ["FOUL", "OFFSIDE", "CARD", "TIME", "GOAL"]


def case(cid, tag, description, lines):
    """Bundle one case record with its normalised line list."""
    return {"id": cid, "tag": tag, "description": description, "lines": lines}


def build_functional():
    """Eight functional scenarios covering every command and branch."""
    cases = []
    cases.append(case("03_func_step_pressure", "functional",
        "LENIENT stepping accumulates alternating incident pressure",
        ["INIT home=alpha away=beta mode=LENIENT", "STEP n=2", "STEP n=3",
         "STATE", "STATS", "STEP n=50", "STATE"]))
    cases.append(case("04_func_flag_kinds", "functional",
        "All five flag kinds mutate distinct counters",
        ["INIT home=h1 away=a1 mode=STANDARD", "FLAG team=h1 kind=FOUL",
         "FLAG team=h1 kind=OFFSIDE", "FLAG team=a1 kind=TIME",
         "FLAG team=a1 kind=CARD", "FLAG team=h1 kind=GOAL", "STATE", "STATS"]))
    cases.append(case("05_func_card_escalation", "functional",
        "Every third CARD adds the escalation surcharge",
        ["INIT home=ref1 away=ref2 mode=LENIENT"] +
        ["FLAG team=ref1 kind=CARD"] * 6 + ["STATS", "STATE"]))
    cases.append(case("06_func_goal_tracking", "functional",
        "Goal awards accumulate per team and in the match total",
        ["INIT home=tigers away=lions mode=STANDARD",
         "FLAG team=tigers kind=GOAL", "FLAG team=tigers kind=GOAL",
         "FLAG team=lions kind=GOAL", "STATE", "STATS",
         "QUERY filter=team value=lions"]))
    cases.append(case("07_func_undo_chain", "functional",
        "Nested UNDO restores snapshots then reports an empty journal",
        ["INIT home=aa away=bb mode=STRICT", "STEP n=2",
         "FLAG team=aa kind=FOUL", "UNDO", "UNDO", "STATE", "STEP n=1",
         "FLAG team=bb kind=CARD", "UNDO", "UNDO", "UNDO", "STATE"]))
    cases.append(case("08_func_query_filters", "functional",
        "Journal predicates over kind, team and mode",
        ["INIT home=x1 away=y1 mode=STRICT", "STEP n=2",
         "FLAG team=x1 kind=FOUL", "FLAG team=y1 kind=CARD", "STEP n=1",
         "QUERY filter=kind value=FLAG", "QUERY filter=kind value=STEP",
         "QUERY filter=team value=x1", "QUERY filter=mode value=STRICT",
         "QUERY filter=kind value=UNDO"]))
    cases.append(case("09_func_stats_rollup", "functional",
        "Rollup mean/median/max track discipline growth",
        ["INIT home=mmm away=nnn mode=STANDARD", "STEP n=10",
         "FLAG team=mmm kind=FOUL", "FLAG team=nnn kind=CARD", "STATS",
         "QUERY filter=team value=mmm", "STATS"]))
    cases.append(case("10_func_state_matrix", "functional",
        "Interleaved decisions keep STATE consistent at every tick",
        ["INIT home=k1 away=k2 mode=STRICT", "STEP n=1", "STATE",
         "FLAG team=k1 kind=TIME", "STATE", "FLAG team=k2 kind=OFFSIDE",
         "STATE", "STEP n=3", "STATE"]))
    return cases


def build_edges():
    """Boundary sweeps: empty stream, thresholds, extremes and ties."""
    return [
        case("11_edge_empty", "boundary",
             "Blank lines only then EXIT produces no output",
             ["", "   ", "", "EXIT"]),
        case("12_edge_thresholds", "boundary",
             "STEP bounds 1/50 valid and 0/51 rejected plus CARD threshold",
             ["INIT home=t1 away=t2 mode=STANDARD", "STEP n=1", "STEP n=50",
              "STEP n=0", "STEP n=51", "FLAG team=t1 kind=CARD",
              "FLAG team=t1 kind=CARD", "FLAG team=t1 kind=CARD", "STATS"]),
        case("13_edge_zero_neg_extremes", "boundary",
             "Discipline saturates at 10000 under repeated severity",
             ["INIT home=big away=neg mode=STRICT"] +
             ["FLAG team=big kind=CARD"] * 9 + ["STATE", "STEP n=50", "STATE", "STATS"]),
        case("14_edge_single_and_ties", "boundary",
             "Equal discipline resolves top by lexicographic identifier",
             ["INIT home=aaa away=zzz mode=LENIENT", "FLAG team=aaa kind=FOUL",
              "FLAG team=zzz kind=FOUL", "STATS", "STATE", "STEP n=1", "STATS"]),
    ]


def build_control():
    """Control-flow probes: early exit and interleaved guards."""
    return [
        case("15_cf_early_exits", "control_flow",
             "EXIT stops the loop and later lines are never executed",
             ["INIT home=e1 away=e2 mode=STANDARD", "STATE", "EXIT",
              "STATE", "FLAG team=e1 kind=FOUL", "STATS"]),
        case("16_cf_loop_continue_break", "control_flow",
             "Blank lines continue, alternating branches break on QUIT",
             ["", "INIT home=l1 away=l2 mode=STRICT", "", "STEP n=2",
              "FLAG team=l1 kind=OFFSIDE", "", "UNDO",
              "QUERY filter=kind value=UNDO", "FLAG team=l2 kind=GOAL",
              "STEP n=1", "UNDO", "STATE", "QUIT"]),
    ]


def build_errors():
    """Syntax/argument failures immediately followed by recovery."""
    return [
        case("17_err_syntax_args", "error_handling",
             "Bad kinds, missing fields, bad integers and stray extras",
             ["INIT home=a1 away=b1 mode=STANDARD", "FLAG team=a1 kind=WAVE",
              "FLAG team=a1", "FLAG team=a1 kind", "STEP n=abc", "STEP n=-3",
              "STEP", "STEP n=7 extra=1", "INIT home=a1",
              "QUERY filter=bogus value=a1", "QUERY filter=kind",
              "QUERY value=FLAG", "STATE"]),
        case("18_err_domain_recovery", "error_handling",
             "Domain errors (STATE, DUP, ARG, NOTFOUND) then valid recovery",
             ["STATE", "STATS", "STEP n=1", "INIT home=home1 away=home1 mode=STANDARD",
              "INIT home=home1 away=away1 mode=CHAOS",
              "INIT home=home1 away=away1 mode=STANDARD",
              "FLAG team=ghost kind=FOUL", "FLAG team=home1 kind=GOAL",
              "UNDO", "STATE", "QUERY filter=team value=ghost",
              "QUERY filter=kind value=flagg", "STATS"]),
    ]


def build_stress(rng):
    """Two long deterministic workloads: scale and adversarial churn."""
    scale = ["INIT home=st1 away=st2 mode=STRICT"]
    for _ in range(600):
        roll = rng.randint(0, 99)
        if roll < 45:
            scale.append("STEP n=%d" % rng.randint(1, 5))
        elif roll < 80:
            scale.append("FLAG team=%s kind=%s" % (TEAMS[rng.randint(0, 1)],
                                                  KINDS[rng.randint(0, 4)]))
        elif roll < 88:
            scale.append("UNDO")
        elif roll < 94:
            scale.append("QUERY filter=kind value=STEP")
        elif roll < 98:
            scale.append("STATE")
        else:
            scale.append("STATS")
    scale.append("EXIT")
    churn = ["INIT home=c1 away=c2 mode=LENIENT"]
    for cycle in range(40):
        churn.append("FLAG team=c1 kind=CARD")
        churn.append("STEP n=%d" % ((cycle % 4) + 1))
        churn.append("FLAG team=c2 kind=GOAL")
        churn.append("UNDO")
        churn.append("QUERY filter=team value=c1")
        if cycle % 5 == 0:
            churn.append("STATS")
        if cycle % 7 == 0:
            churn.append("UNDO")
    churn.append("EXIT")
    return [
        case("19_stress_scale", "stress",
             "600 mixed commands against a STRICT match", scale),
        case("20_stress_adversarial_churn", "stress",
             "Interleaved create/flag/undo/query cycles", churn),
    ]


def build_smoke():
    """Two minimal happy-path transcripts."""
    return [
        case("01_smoke_basic", "smoke",
             "INIT, STATE, STATS, EXIT",
             ["INIT home=north away=south mode=STANDARD", "STATE", "STATS", "EXIT"]),
        case("02_smoke_workflow", "smoke",
             "Full short workflow from kickoff to query",
             ["INIT home=red away=blue mode=STRICT", "STEP n=4",
              "FLAG team=red kind=FOUL", "FLAG team=blue kind=GOAL",
              "FLAG team=red kind=CARD", "STATE", "STATS",
              "QUERY filter=team value=red", "EXIT"]),
    ]


def emit(cases):
    """Write .in files and the manifest; return the manifest payload."""
    os.makedirs(CASES_DIR, exist_ok=True)
    entries = []
    for item in cases:
        in_name = "cases/%s.in" % item["id"]
        with open(os.path.join(HERE, in_name), "w", encoding="utf-8") as handle:
            body = "\n".join(item["lines"]) + "\n"
            handle.write(body)
        entries.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": in_name,
            "out_file": "cases/%s.out" % item["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {"schema_version": "2.0", "task_id": os.path.basename(ROOT),
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    return manifest


def main():
    """Assemble every tagged case group and persist the corpus."""
    rng = random.Random(SEED)
    cases = build_smoke() + build_functional() + build_edges() + build_control()
    cases += build_errors() + build_stress(rng)
    manifest = emit(cases)
    kinds = {}
    for entry in manifest["cases"]:
        kinds[entry["tag"]] = kinds.get(entry["tag"], 0) + 1
    print("cases=%d tags=%s" % (len(manifest["cases"]), json.dumps(kinds, sort_keys=True)))


if __name__ == "__main__":
    main()
