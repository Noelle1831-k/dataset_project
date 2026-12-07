"""Generate the deterministic SportsTeamStats case corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)

CASES.mkdir(parents=True, exist_ok=True)


def write_case(case_id, tag, text, description):
    """Write one input file and return its manifest entry."""
    clean = text.strip("\n") + "\n"
    path = CASES / (case_id + ".in")
    path.write_text(clean, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def register(team_id, name=None):
    return "REGISTER id=" + team_id + " name=" + (name or team_id.title())


def record(team_id, goals, assists, shots, possession):
    return ("RECORD team=" + team_id + " goals=" + str(goals) + " assists=" +
            str(assists) + " shots=" + str(shots) + " possession=" + str(possession))


entries = []

entries.append(write_case(
    "01_smoke_basic", "smoke",
    "\n".join([
        register("alpha", "Alpha"), record("alpha", 2, 1, 5, 60),
        "REPORT team=alpha", "RANK metric=score top=3", "EXIT",
        "REPORT team=alpha",
    ]),
    "Register, record, detailed report, ranking, and clean exit."))

entries.append(write_case(
    "02_smoke_workflow", "smoke",
    "\n".join([
        register("north", "North"), register("south", "South"),
        record("north", 3, 2, 8, 62), record("south", 1, 3, 6, 54),
        "UPDATE team=north game=1 field=assists value=4",
        "REPORT", "RANK metric=assists top=2", "ROLLBACK steps=1",
        "REPORT team=north", "QUIT",
    ]),
    "Two-team workflow with update, all-team report, rank, and rollback."))

entries.append(write_case(
    "03_func_register_record", "functional",
    "\n".join([
        register("red", "Reds"), register("blue", "Blues"),
        record("red", 4, 2, 9, 65), record("red", 1, 0, 3, 48),
        record("blue", 0, 1, 2, 52), record("blue", 2, 3, 7, 58),
        "REPORT team=red", "REPORT team=blue", "REPORT", "EXIT",
    ]),
    "Exercise registration, repeated game appends, and both report forms."))

entries.append(write_case(
    "04_func_update_remove", "functional",
    "\n".join([
        register("city", "City"), record("city", 1, 1, 4, 51),
        record("city", 2, 0, 5, 57), record("city", 3, 2, 6, 61),
        "UPDATE team=city game=2 field=goals value=4",
        "UPDATE team=city game=2 field=shots value=8",
        "UPDATE team=city game=3 field=possession value=70",
        "REMOVE team=city game=1", "REPORT team=city",
        "RANK metric=shots top=1", "REMOVE team=city game=99",
        "REPORT team=city", "EXIT",
    ]),
    "Update all mutable fields, remove games, preserve IDs, and recover from missing IDs."))

entries.append(write_case(
    "05_func_rollback", "functional",
    "\n".join([
        register("one", "One"), record("one", 1, 1, 3, 50),
        record("one", 2, 2, 6, 60),
        "UPDATE team=one game=1 field=goals value=3",
        "REMOVE team=one game=2", "REPORT team=one",
        "ROLLBACK steps=1", "REPORT team=one",
        "ROLLBACK steps=2", "REPORT team=one",
        "ROLLBACK steps=3", "REPORT teams=0", "EXIT",
    ]),
    "Nested rollback chain across record, update, and remove mutations."))

entries.append(write_case(
    "06_func_report_all", "functional",
    "\n".join([
        register("zeta", "Zeta"), register("alpha", "Alpha"),
        register("mike", "Mike"),
        record("zeta", 2, 1, 4, 55), record("alpha", 0, 0, 0, 40),
        record("mike", 5, 3, 9, 62), record("alpha", 1, 2, 3, 51),
        "REPORT", "REPORT team=alpha", "REPORT team=zeta",
        "ROLLBACK steps=1", "REPORT", "EXIT",
    ]),
    "Canonical ID ordering, zero-stat teams, and multi-team report state."))

entries.append(write_case(
    "07_func_report_team", "functional",
    "\n".join([
        register("precision", "Precision"),
        record("precision", 3, 2, 5, 70), record("precision", 2, 1, 8, 66),
        record("precision", 4, 4, 6, 75),
        "REPORT team=precision", "RANK metric=accuracy top=1",
        "RANK metric=possession top=2", "RANK metric=score top=2", "EXIT",
    ]),
    "Detailed arithmetic, accuracy, trend, insight, and three rank metrics."))

entries.append(write_case(
    "08_func_rank_basic", "functional",
    "\n".join([
        register("b", "Bravo"), register("a", "Alpha"), register("c", "Charlie"),
        record("b", 2, 1, 5, 50), record("a", 2, 1, 5, 50),
        record("c", 3, 0, 7, 50), record("a", 1, 0, 2, 70),
        "RANK metric=goals top=10", "RANK metric=score top=10",
        "RANK metric=assists top=3", "RANK metric=accuracy top=3",
        "EXIT",
    ]),
    "Metric ordering with exact ties broken by score and team identifier."))

entries.append(write_case(
    "09_func_rank_filters", "functional",
    "\n".join([
        register("g0", "G0"), register("g1", "G1"), register("g2", "G2"),
        record("g1", 1, 0, 3, 49),
        record("g2", 2, 1, 4, 51), record("g2", 0, 0, 1, 50),
        record("g0", 4, 3, 8, 90),
        "RANK metric=goals min_games=1 top=100",
        "RANK metric=goals min_games=2 top=10",
        "RANK metric=possession min_possession=50 top=2",
        "RANK metric=score min_games=2 min_possession=51",
        "RANK metric=shots min_games=9", "EXIT",
    ]),
    "Inclusive game and possession filters plus empty top-K results."))

entries.append(write_case(
    "10_func_cross_state", "functional",
    "\n".join([
        register("x", "Xray"), register("y", "Yankee"),
        record("x", 1, 0, 2, 45), record("y", 2, 2, 5, 60),
        "UPDATE team=x game=1 field=shots value=6",
        "UPDATE team=x game=1 field=goals value=3",
        "RANK metric=score top=5", "ROLLBACK steps=2",
        "RANK metric=score top=5", "REMOVE team=y game=1",
        "REPORT", "ROLLBACK steps=3", "REPORT", "EXIT",
    ]),
    "Cross-command state: ranks after updates, removals, and multi-step rollback."))

entries.append(write_case(
    "11_edge_empty", "boundary",
    """

REPORT
RANK metric=score
ROLLBACK steps=1
REPORT team=missing
REMOVE team=missing game=1
REGISTER id=seed name=Seed
REPORT team=seed
RANK metric=accuracy top=1
EXIT
""",
    "Empty reads, empty registry queries, and recovery through first mutation."))

entries.append(write_case(
    "12_edge_thresholds", "boundary",
    "\n".join([
        register("pct0", "Pct0"), register("pct49", "Pct49"),
        register("pct50", "Pct50"), register("pct100", "Pct100"),
        record("pct0", 0, 0, 0, 0), record("pct49", 1, 0, 3, 49),
        record("pct50", 1, 0, 3, 50), record("pct100", 99, 99, 999, 100),
        "RANK metric=possession top=1",
        "RANK metric=possession min_possession=50 top=100",
        "RANK metric=score top=100",
        "RANK metric=accuracy min_games=1 top=2",
        "RANK metric=goals top=1 min_games=1 min_possession=100",
        "REPORT team=pct49", "REPORT team=pct50", "EXIT",
    ]),
    "Boundary sweeps for 0/49/50/100 possession, top 1/100, and grade bands."))

entries.append(write_case(
    "13_edge_zero_neg_extremes", "boundary",
    "\n".join([
        register("zero", "Zero"),
        "RECORD team=zero goals=-1 assists=0 shots=0 possession=0",
        "RECORD team=zero goals=100 assists=0 shots=100 possession=100",
        "RECORD team=zero goals=99 assists=99 shots=99 possession=100",
        "RECORD team=zero goals=0 assists=-5 shots=1 possession=101",
        "UPDATE team=zero game=1 field=possession value=-1",
        "UPDATE team=zero game=1 field=shots value=1000",
        "ROLLBACK steps=0", "ROLLBACK steps=-2",
        record("zero", 0, 0, 0, 100), "REPORT team=zero",
        "RANK metric=shots top=1", "EXIT",
    ]),
    "Zero values, negative inputs, maximum bounds, and post-error recovery."))

entries.append(write_case(
    "14_edge_single_and_ties", "boundary",
    "\n".join([
        register("tie_b", "TieB"), register("tie_a", "TieA"),
        register("solo", "Solo"),
        record("tie_b", 2, 2, 4, 50), record("tie_a", 2, 2, 4, 50),
        record("solo", 0, 0, 1, 0),
        "RANK metric=score top=2", "RANK metric=shots top=10",
        "RANK metric=goals top=10", "REPORT team=solo",
        "REPORT team=tie_a", "EXIT",
    ]),
    "Single-game trend behavior, zero accuracy, and exact multi-key ties."))

entries.append(write_case(
    "15_cf_early_exits", "control_flow",
    "\n".join([
        register("live", "Live"), record("live", 1, 1, 4, 55),
        "EXIT trailing",
        "REPORT team=live",
        "QUIT now",
        "REPORT team=live",
        "EXIT",
        "REGISTER id=dead name=Dead",
    ]),
    "Invalid early-exit arguments are rejected, then EXIT terminates before dead input."))

entries.append(write_case(
    "16_cf_loop_continue_break", "control_flow",
    "\n\n".join([
        "BOGUS one=two",
        register("loopy", "Loopy"),
        "",
        "RECORD team=loopy goals=2 assists=1 shots=4 possession=60",
        "UPDATE team=loopy game=1 field=bogus value=1",
        "RECORD team=loopy goals=1 assists=0 shots=2 possession=45",
        "RANK metric=score min_possession=50 top=1",
        "REMOVE team=loopy game=1",
        "ROLLBACK steps=1",
        "REPORT team=loopy",
        "EXIT",
    ]),
    "Blank lines and alternating errors exercise continue guards before a break."))

entries.append(write_case(
    "17_err_syntax_args", "error_handling",
    "\n".join([
        "register", "REGISTER", "REGISTER id=bad name=Bad extra=1",
        "REGISTER id=bad id=other name=Bad", "REGISTER id=bad name=",
        "REGISTER id=ok name=Ok", "REPORT team=ok extra=x",
        "RECORD team=ok goals=1 assists=1 shots=2",
        "UPDATE team=ok game=1 field=goals",
        "RANK metric=unknown", "RANK metric=goals top=0",
        "REPORT team=ok", "EXIT",
    ]),
    "Malformed commands, duplicate keys, missing/extra arguments, and recovery."))

entries.append(write_case(
    "18_err_domain_recovery", "error_handling",
    "\n".join([
        register("safe", "Safe"), "REGISTER id=safe name=Again",
        record("safe", 2, 0, 2, 55),
        "RECORD team=safe goals=3 assists=0 shots=1 possession=55",
        "UPDATE team=safe game=1 field=shots value=1",
        "REMOVE team=safe game=9",
        "ROLLBACK steps=99",
        "RECORD team=safe goals=1 assists=2 shots=4 possession=51",
        "UPDATE team=safe game=2 field=assists value=4",
        "REPORT team=safe", "RANK metric=goals top=3",
        "ROLLBACK steps=2", "REPORT team=safe", "EXIT",
    ]),
    "Domain conflicts, duplicate IDs, missing records, rollback exhaustion, then recovery."))

teams = ["t" + str(i) for i in range(6)]
stress = [register(team, "Team" + team[1:]) for team in teams]
for team in teams:
    for i in range(15):
        stress.append(record(team, RNG.randint(0, 9), RNG.randint(0, 9),
                             RNG.randint(10, 35), RNG.randint(35, 90)))
fields = ["possession", "assists"]
for _ in range(300):
    team = RNG.choice(teams)
    stress.append("UPDATE team=" + team + " game=" + str(RNG.randint(1, 20)) +
                  " field=" + RNG.choice(fields) + " value=" +
                  str(RNG.randint(20, 90)))
for i in range(90):
    stress.append("RANK metric=" + RNG.choice(["score", "goals", "assists", "possession"]) +
                  " top=" + str(RNG.randint(1, 10)))
for i in range(60):
    stress.append("REPORT" if i % 3 == 0 else "REPORT team=" + RNG.choice(teams))
for _ in range(35):
    stress.append("REMOVE team=" + RNG.choice(teams) + " game=" +
                  str(RNG.randint(1, 25)))
for _ in range(25):
    stress.append("ROLLBACK steps=" + str(RNG.randint(1, 4)))
for _ in range(30):
    stress.append("RANK metric=accuracy top=6")
stress.append("REPORT")
stress.append("EXIT")
assert 500 <= len(stress) <= 800, len(stress)
entries.append(write_case("19_stress_scale", "stress", "\n".join(stress),
                          "638 deterministic commands over six teams with mixed CRUD/query load."))

churn = [register("c0", "Churn0"), register("c1", "Churn1")]
for cycle in range(58):
    team = "c" + str(cycle % 2)
    churn.append(record(team, RNG.randint(0, 8), RNG.randint(0, 6),
                        RNG.randint(8, 30), RNG.randint(30, 80)))
    churn.append(record(team, RNG.randint(0, 8), RNG.randint(0, 6),
                        RNG.randint(8, 30), RNG.randint(30, 80)))
    churn.append("UPDATE team=" + team + " game=" + str(RNG.randint(1, 15)) +
                 " field=possession value=" + str(RNG.randint(25, 95)))
    churn.append("REMOVE team=" + team + " game=" + str(RNG.randint(1, 15)))
    churn.append("REPORT team=" + team)
    churn.append("RANK metric=" + RNG.choice(["score", "accuracy", "assists"]) +
                 " top=" + str(RNG.randint(1, 5)))
    churn.append("ROLLBACK steps=" + str(RNG.randint(1, 3)))
    if cycle % 5 == 0:
        churn.append(register("c" + str(2 + cycle // 5), "Extra"))
    if cycle % 7 == 0:
        churn.append("ROLLBACK steps=9")
churn.extend(["REPORT", "RANK metric=score top=100", "EXIT"])
assert 400 <= len(churn) <= 800, len(churn)
entries.append(write_case("20_stress_adversarial_churn", "stress", "\n".join(churn),
                          "Interleaved create/update/remove/rollback/query churn with stale IDs."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p406_sportsteamstats",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": entries,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(entries), "cases")
for entry in entries:
    print(entry["id"], entry["tag"], sum(1 for _ in open(CASES / (entry["id"] + ".in")))
    )
