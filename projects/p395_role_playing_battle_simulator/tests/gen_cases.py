"""Generate the deterministic semantic-preservation suite and its manifest."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASE_DIR = HERE / "cases"
TASK_ID = "p395_role_playing_battle_simulator"


def join_lines(lines):
    return "\n".join(lines).rstrip("\n") + "\n"


def stress_commands(rng, count, prefix):
    lines = [
        "ADD %s0 A 220 31 11 21" % prefix,
        "ADD %s1 B 210 29 9 25" % prefix,
        "ADD %s2 A 140 44 7 17" % prefix,
        "ADD %s3 B 180 26 13 14" % prefix,
    ]
    ids = ["%s%d" % (prefix, i) for i in range(4)]
    total = count - len(lines)
    for index in range(total):
        roll = rng.randrange(100)
        if roll < 18 and len(ids) < 56:
            ident = "%s%d" % (prefix, index + 4)
            team = "A" if rng.randrange(2) == 0 else "B"
            hp = rng.randint(20, 360)
            atk = rng.randint(5, 70)
            deff = rng.randint(0, 30)
            spd = rng.randint(1, 40)
            lines.append("ADD %s %s %d %d %d %d" % (ident, team, hp, atk, deff, spd))
            ids.append(ident)
        elif roll < 42 and ids:
            ident = ids[rng.randrange(len(ids))]
            field = ("hp", "atk", "def", "spd", "team")[rng.randrange(5)]
            if field == "hp":
                value = str(rng.randint(1, 400))
            elif field == "team":
                value = "A" if rng.randrange(2) == 0 else "B"
            else:
                value = str(rng.randint(0, 80))
            lines.append("UPDATE %s %s %s" % (ident, field, value))
        elif roll < 57:
            lines.append("STEP")
        elif roll < 69:
            team = ("A", "B", "ALL")[rng.randrange(3)]
            status = ("ALIVE", "DEAD", "ALL")[rng.randrange(3)]
            lines.append("QUERY %s %s" % (team, status))
        elif roll < 77:
            lines.append("RANK %d" % rng.randint(1, 12))
        elif roll < 85:
            lines.append("STATS %s" % ("A", "B", "ALL")[rng.randrange(3)])
        elif roll < 93 and len(ids) > 6:
            ident = ids.pop(rng.randrange(len(ids)))
            lines.append("DELETE " + ident)
        else:
            lines.append("UNDO")
        if index % 37 == 0:
            lines.append("")
    return lines


def main():
    rng = random.Random(2026)
    CASES = []

    def add(case_id, tag, body, description):
        CASES.append((case_id, tag, body, description))

    add("01_smoke_basic", "smoke", join_lines([
        "ADD a A 100 20 5 10",
        "ADD b B 90 18 4 12",
        "QUERY ALL ALL",
        "STATS ALL",
        "RANK 2",
        "STEP",
        "QUERY ALL ALL",
        "QUIT",
    ]), "Basic roster creation, reporting, and one round.")

    add("02_smoke_workflow", "smoke", join_lines([
        "ADD tank A 240 22 18 8",
        "ADD scout B 120 19 6 22",
        "UPDATE tank def 24",
        "STEP",
        "STEP",
        "QUERY ALL ALL",
        "UNDO",
        "STATS ALL",
    ]), "Two-round workflow with an update and rollback.")

    add("03_func_add_update", "functional", join_lines([
        "ADD alpha A 80 12 4 9",
        "ADD beta B 95 15 5 7",
        "UPDATE alpha hp 140",
        "UPDATE alpha team B",
        "UPDATE beta spd 11",
        "QUERY B ALL",
        "STATS B",
        "RANK 4",
    ]), "Create/edit commands across teams and fields.")

    add("04_func_delete_undo", "functional", join_lines([
        "ADD red A 100 10 10 10",
        "ADD blue A 90 11 8 12",
        "ADD foe B 120 14 9 13",
        "DELETE blue",
        "QUERY A ALL",
        "UNDO",
        "QUERY A ALL",
        "DELETE foe",
        "STATS ALL",
        "UNDO",
        "QUERY B ALL",
    ]), "Deletion followed by restoration of deleted entities.")

    add("05_func_step_battle", "functional", join_lines([
        "ADD knight A 120 30 10 20",
        "ADD mage A 60 45 4 12",
        "ADD brute B 150 25 12 18",
        "ADD rogue B 70 20 6 24",
        "STEP",
        "QUERY ALL ALL",
        "STEP",
        "QUERY ALL ALL",
        "RANK 3",
    ]), "Actors, target choice, damage, and knockout transitions.")

    add("06_func_ranking_ties", "functional", join_lines([
        "ADD z A 100 20 10 10",
        "ADD a A 100 20 10 10",
        "ADD b B 120 20 10 5",
        "RANK 3",
        "UPDATE a hp 110",
        "RANK 3",
        "STATS ALL",
    ]), "Power ordering and deterministic id tie breaks.")

    add("07_func_query_filters", "functional", join_lines([
        "ADD p1 A 100 20 5 10",
        "ADD p2 A 60 30 2 15",
        "ADD e1 B 80 18 7 9",
        "ADD e2 B 40 22 3 13",
        "UPDATE p2 hp 0",
        "UPDATE e1 hp 0",
        "QUERY A ALIVE",
        "QUERY A DEAD",
        "QUERY B DEAD",
        "QUERY ALL ALIVE",
        "QUERY ALL ALL",
    ]), "Team and alive/dead filtering with id ordering.")

    add("08_func_stats_aggregates", "functional", join_lines([
        "ADD x A 101 13 7 5",
        "ADD y A 202 21 9 8",
        "ADD u B 303 31 11 13",
        "UPDATE y hp 0",
        "STATS A",
        "STATS B",
        "STATS ALL",
        "RANK 2",
    ]), "Integer floor means, counts, totals, and best unit.")

    add("09_func_history_rollback", "functional", join_lines([
        "ADD hero A 200 24 12 16",
        "ADD rival B 180 28 10 15",
        "UPDATE hero hp 90",
        "STEP",
        "STATS ALL",
        "UNDO",
        "STATS ALL",
        "UNDO",
        "STATS ALL",
        "UNDO",
        "STATS ALL",
        "UNDO",
        "STATS ALL",
    ]), "Layered snapshot rollback across update and step.")

    add("10_func_cross_state", "functional", join_lines([
        "ADD solo A 70 16 6 14",
        "ADD duo B 130 12 9 8",
        "UPDATE solo team B",
        "UPDATE duo hp 60",
        "ADD third B 45 8 4 19",
        "STEP",
        "QUERY B ALL",
        "STEP",
        "STATS B",
        "RANK 4",
        "UNDO",
        "QUERY ALL ALL",
    ]), "Team changes, kills, ranking, and state continuity.")

    add("11_edge_empty", "boundary", "\n   \n\t\n\nQUIT\n", "Whitespace and empty stdin produce no output.")

    add("12_edge_thresholds", "boundary", join_lines([
        "ADD min A 1 0 1000 0",
        "ADD max B 5000 1000 0 1000",
        "STEP",
        "UPDATE min hp 0",
        "UPDATE min hp 1",
        "UPDATE max atk 1001",
        "UPDATE max spd 1000",
        "UPDATE max def 999",
        "RANK 64",
        "QUERY ALL ALL",
        "STATS ALL",
    ]), "Exact validation limits and minimum-damage combat.")

    add("13_edge_zero_neg_extremes", "boundary", join_lines([
        "ADD zero A 10 0 0 0",
        "ADD neg B -1 5 5 5",
        "ADD negstat A 20 -1 0 0",
        "UPDATE zero atk -2",
        "UPDATE zero hp 0",
        "UPDATE zero hp 1",
        "QUERY ALL ALL",
        "STATS ALL",
        "RANK 1",
    ]), "Zero statistics, negative rejection, and recovery.")

    add("14_edge_single_and_ties", "boundary", join_lines([
        "ADD tie1 A 100 20 5 10",
        "ADD tie2 A 100 20 5 10",
        "RANK 64",
        "STATS A",
        "STEP",
        "STEP",
        "UNDO",
        "RANK 2",
        "DELETE tie1",
        "STATS A",
    ]), "Single-team battle rejection and duplicate stat ties.")

    add("15_cf_early_exits", "control_flow", join_lines([
        "ADD a A 80 20 5 10",
        "ADD b B 70 18 4 12",
        "QUIT now",
        "STEP extra",
        "UNDO extra",
        "QUERY A ALIVE",
        "UPDATE missing hp 1",
        "ADD a B 10 1 1 1",
        "STATS ALL",
        "QUIT",
        "ADD ignored A 1 1 1 1",
    ]), "Early returns, bad extra args, and continued execution.")

    add("16_cf_loop_continue_break", "control_flow", join_lines([
        "ADD a1 A 30 40 0 20",
        "ADD a2 A 50 30 5 15",
        "ADD a3 A 80 20 8 9",
        "ADD b1 B 25 35 2 19",
        "ADD b2 B 65 25 7 13",
        "ADD b3 B 90 15 9 8",
        "STEP",
        "STEP",
        "QUERY ALL DEAD",
        "STEP",
        "QUERY ALL ALIVE",
        "QUERY ALL DEAD",
        "STEP",
        "STATS ALL",
    ]), "Dead-actor skipping, target reselection, and battle exhaustion.")

    add("17_err_syntax_args", "error_handling", join_lines([
        "BOGUS",
        "ADD",
        "ADD onlyid A",
        "ADD bad! A 100 10 10 10",
        "ADD badteam C 100 10 10 10",
        "UPDATE noid",
        "UPDATE nope weird 3",
        "DELETE",
        "QUERY A",
        "RANK 0",
        "RANK 65",
        "STATS X",
        "UNDO",
        "QUIT",
    ]), "Syntax, arity, selector, and range diagnostics.")

    add("18_err_domain_recovery", "error_handling", join_lines([
        "ADD ok A 100 20 10 12",
        "ADD ok B 90 21 9 13",
        "ADD ok A 50 5 5 5",
        "UPDATE ghost hp 20",
        "DELETE ghost",
        "UPDATE ok team Q",
        "UPDATE ok hp -5",
        "STEP",
        "UNDO",
        "UNDO",
        "ADD late B 60 18 8 14",
        "QUERY ALL ALL",
        "STATS ALL",
        "QUIT",
    ]), "Domain conflicts followed by valid recovery commands.")

    lines = stress_commands(rng, 600, "s")
    add("19_stress_scale", "stress", join_lines(lines + ["QUIT"]),
        "Six hundred deterministic mixed commands at roster scale.")

    lines = stress_commands(rng, 180, "x")
    add("20_stress_adversarial_churn", "stress", join_lines(lines + ["QUIT"]),
        "Interleaved add/delete/update/step/query churn with rollback.")

    CASE_DIR.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, body, description in CASES:
        in_name = case_id + ".in"
        out_name = case_id + ".out"
        (CASE_DIR / in_name).write_text(body, encoding="utf-8")
        entries.append({
            "id": case_id,
            "tag": tag,
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": TASK_ID,
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": entries,
    }
    (HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                       encoding="utf-8")


if __name__ == "__main__":
    main()
