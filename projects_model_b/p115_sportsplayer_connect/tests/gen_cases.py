"""Deterministic protocol corpus generator for SportsPlayer Connect."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
SPORTS = ["basketball", "cycling", "running", "soccer", "tennis"]
NAMES = ["alice", "bob", "cara", "dane", "erin", "finn", "gwen", "hugo"]


def register(aid, name, sport, skill, avail):
    return "REGISTER %d %s %s %d %d" % (aid, name, sport, skill, avail)


def build_cases():
    cases = []
    cases.append(("01_smoke_basic", "smoke", "Minimal registration, inspect, and clean exit.", "\n".join([
        register(1, "alice", "tennis", 5, 10), register(2, "bob", "tennis", 6, 12),
        "INSPECT 1", "STATS", "EXIT"])))
    cases.append(("02_smoke_workflow", "smoke", "Register, match, update, and rollback.", "\n".join([
        register(1, "alice", "tennis", 5, 10), register(2, "bob", "tennis", 6, 12),
        register(3, "cara", "soccer", 4, 8), "MATCH 1", "UPDATE 2 skill=8",
        "MATCH 1", "STATS", "ROLLBACK 2", "INSPECT 2", "EXIT"])))
    cases.append(("03_func_register_inspect", "functional", "Profile creation and canonical inspection.", "\n".join([
        register(10, "dane", "cycling", 1, 1), register(11, "erin", "cycling", 10, 40),
        register(12, "finn", "running", 7, 14), "INSPECT 10", "INSPECT 11", "INSPECT 12", "EXIT"])))
    cases.append(("04_func_update_fields", "functional", "Every mutable field and post-update query.", "\n".join([
        register(20, "gwen", "tennis", 3, 5), "UPDATE 20 name=hugo", "UPDATE 20 sport=soccer",
        "UPDATE 20 skill=9", "UPDATE 20 avail=21", "INSPECT 20",
        "FILTER sport=soccer skill_min=9 sort=avail", "EXIT"])))
    cases.append(("05_func_remove_lookup", "functional", "Removal, absent lookups, and filter shrinkage.", "\n".join([
        register(30, "alice", "running", 2, 4), register(31, "bob", "running", 8, 9),
        "REMOVE 30", "INSPECT 30", "FILTER sport=running", "STATS", "EXIT"])))
    cases.append(("06_func_match_selection", "functional", "Availability gap dominates partner selection.", "\n".join([
        register(40, "alice", "tennis", 5, 10), register(41, "bob", "tennis", 8, 12),
        register(42, "cara", "tennis", 5, 13), register(43, "dane", "tennis", 1, 10),
        "MATCH 40", "MATCH 41", "MATCH 42", "FILTER sport=tennis sort=id", "EXIT"])))
    cases.append(("07_func_filter_sort", "functional", "Predicate combinations and descending sorts.", "\n".join([
        register(50, "alice", "tennis", 7, 8), register(51, "bob", "tennis", 7, 20),
        register(52, "cara", "tennis", 9, 12), register(53, "dane", "soccer", 7, 18),
        "FILTER sport=tennis skill_min=7 sort=skill limit=2",
        "FILTER avail_min=12 avail_max=20 sort=avail", "FILTER sort=id limit=3", "EXIT"])))
    cases.append(("08_func_rollback_chain", "functional", "Nested rollback steps restore snapshots exactly.", "\n".join([
        register(60, "alice", "cycling", 4, 6), register(61, "bob", "cycling", 7, 8),
        "UPDATE 60 skill=9", "REMOVE 61", "MATCH 60", "STATS",
        "ROLLBACK 1", "ROLLBACK 2", "INSPECT 60", "INSPECT 61", "STATS", "EXIT"])))
    cases.append(("09_func_stats_leader", "functional", "Median, percentile, outliers, and leader ties.", "\n".join([
        register(70, "alice", "tennis", 1, 5), register(71, "bob", "tennis", 4, 6),
        register(72, "cara", "soccer", 7, 7), register(73, "dane", "running", 10, 8),
        "MATCH 70", "MATCH 72", "MATCH 72", "STATS", "EXIT"])))
    cases.append(("10_func_cross_state", "functional", "Interleaved mutations share repository state.", "\n".join([
        register(80, "alice", "soccer", 5, 10), register(81, "bob", "soccer", 5, 10),
        "MATCH 80", "UPDATE 81 sport=running", "FILTER sport=soccer", "MATCH 80",
        "ROLLBACK 1", "FILTER sport=soccer", "UPDATE 80 avail=11", "STATS", "EXIT"])))
    cases.append(("11_edge_empty", "boundary", "Empty registry and blank lines remain safe.", "\n\n".join([
        "", "STATS", "FILTER", "INSPECT 1", "MATCH 1", "ROLLBACK 1", "", "EXIT"])))
    cases.append(("12_edge_thresholds", "boundary", "Inclusive minimum and maximum boundaries.", "\n".join([
        register(90, "alice", "running", 1, 1), register(91, "bob", "running", 10, 40),
        register(92, "cara", "running", 5, 40), "FILTER skill_min=1 avail_max=1",
        "FILTER skill_min=10", "FILTER avail_min=40", "UPDATE 90 skill=10",
        "FILTER skill_min=10", "UPDATE 91 avail=1", "FILTER avail_max=1", "EXIT"])))
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Zero, signed, and oversized numerics.", "\n".join([
        "REGISTER 0 alice tennis 5 10", "REGISTER -1 bob tennis 5 10",
        "REGISTER +2 cara tennis 5 10", "REGISTER 3 dane tennis 0 10",
        "REGISTER 4 erin tennis 11 10", "REGISTER 5 finn tennis 5 0",
        "REGISTER 6 gwen tennis 5 41", "UPDATE 99999 skill=5", "FILTER limit=0",
        "FILTER limit=51", "STATS", "EXIT"])))
    cases.append(("14_edge_single_and_ties", "boundary", "Single athlete, equal ranks, and id tie-breaks.", "\n".join([
        register(100, "alice", "tennis", 5, 10), "MATCH 100", "STATS",
        register(101, "bob", "tennis", 5, 10), register(102, "cara", "tennis", 5, 10),
        "MATCH 100", "MATCH 101", "FILTER sport=tennis sort=skill", "EXIT"])))
    cases.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits all following lines.", "\n".join([
        register(110, "alice", "soccer", 5, 10), "EXIT", "REGISTER 111 bob soccer 5 10",
        "STATS", "REMOVE 110"])))
    cases.append(("16_cf_loop_continue_break", "control_flow", "Invalid and blank turns do not stop the loop.", "\n".join([
        "", "BOGUS", "REGISTER 120 alice tennis 5 10", "", "UPDATE 120 x=9",
        "FILTER sport=tennis", "UPDATE 120 skill=6", "INSPECT 120", "STATS", "QUIT",
        register(121, "bob", "tennis", 6, 10)])))
    cases.append(("17_err_syntax_args", "error_handling", "Arity, token type, and filter-key failures.", "\n".join([
        "REGISTER 1 alice tennis 5", "REGISTER x alice tennis 5 10",
        "REGISTER 2 alice tennis five 10", "UPDATE", "UPDATE 2 name",
        "UPDATE 2 height=5", "FILTER sport=chess", "FILTER limit=no",
        "FILTER skill_min=4 skill_min=5", "INSPECT", "STATS extra", "EXIT"])))
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors followed by successful recovery.", "\n".join([
        "REGISTER 130 alice tennis 5 10", "REGISTER 130 bob tennis 6 11",
        "UPDATE 131 skill=8", "REMOVE 131", "MATCH 131", "ROLLBACK 2",
        "UPDATE 130 skill=9", "REGISTER 131 bob tennis 9 11", "MATCH 130",
        "ROLLBACK 1", "INSPECT 130", "STATS", "EXIT"])))
    cases.append(("19_stress_scale", "stress", "650 generated commands over an evolving roster.", stress_scale()))
    cases.append(("20_stress_adversarial_churn", "stress", "Repeated create, mutate, rollback, and query cycles.", stress_churn()))
    return cases


def stress_scale():
    lines = []
    for aid in range(1, 51):
        lines.append(register(aid, NAMES[aid % len(NAMES)], SPORTS[aid % 5],
                             (aid % 10) + 1, (aid % 40) + 1))
    next_id = 51
    for step in range(600):
        op = RNG.randrange(10)
        aid = RNG.randint(1, 80)
        if op < 4:
            lines.append(register(next_id, NAMES[next_id % len(NAMES)],
                                 SPORTS[next_id % 5], (next_id % 10) + 1,
                                 (next_id % 40) + 1))
            next_id += 1
        elif op < 6:
            field = ["skill", "avail", "sport", "name"][step % 4]
            if field == "skill":
                value = str((step % 10) + 1)
            elif field == "avail":
                value = str((step % 40) + 1)
            elif field == "sport":
                value = SPORTS[step % 5]
            else:
                value = NAMES[step % len(NAMES)]
            lines.append("UPDATE %d %s=%s" % (aid, field, value))
        elif op < 8:
            lines.append("MATCH %d" % aid)
        elif op < 9:
            lines.append("FILTER sport=%s skill_min=%d sort=skill limit=5" % (
                SPORTS[step % 5], (step % 5) + 1))
        else:
            lines.append("INSPECT %d" % aid)
    lines.extend(["STATS", "EXIT"])
    return "\n".join(lines)


def stress_churn():
    lines = []
    for aid in range(1, 31):
        lines.append(register(aid, NAMES[aid % len(NAMES)], SPORTS[aid % 5],
                             (aid % 8) + 2, (aid % 20) + 3))
    for cycle in range(30):
        aid = (cycle % 30) + 1
        lines.append("UPDATE %d skill=%d" % (aid, (cycle % 10) + 1))
        lines.append("MATCH %d" % aid)
        lines.append("FILTER sport=%s sort=avail limit=4" % SPORTS[cycle % 5])
        lines.append("INSPECT %d" % aid)
        lines.append("ROLLBACK 1")
        lines.append("REMOVE %d" % ((cycle % 30) + 1))
        lines.append("REGISTER %d %s %s %d %d" % (
            200 + cycle, NAMES[cycle % len(NAMES)], SPORTS[cycle % 5],
            (cycle % 10) + 1, (cycle % 40) + 1))
        lines.append("STATS")
        lines.append("ROLLBACK 2")
    lines.append("EXIT")
    return "\n".join(lines)


def write_corpus():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p115_sportsplayer_connect",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for case_id, tag, description, body in build_cases():
        in_name = "cases/%s.in" % case_id
        out_name = "cases/%s.out" % case_id
        (ROOT / in_name).write_text(body + "\n", encoding="utf-8")
        manifest["cases"].append({
            "id": case_id, "tag": tag, "in_file": in_name, "out_file": out_name,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description})
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    return len(manifest["cases"])


if __name__ == "__main__":
    print("generated", write_corpus(), "cases")
