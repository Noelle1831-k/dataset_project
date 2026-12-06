import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASES_DIR = os.path.join(HERE, "cases")
CASES = []


def add_case(case_id, tag, description, text):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "description": description,
        "text": text.rstrip() + "\n" if text.strip() else text,
    })


def build_cases():
    add_case("01_smoke_basic", "smoke", "Add one entry and inspect it.",
             "ADD c01 Street_Food Taiwan food 80 75 500\n"
             "LIST Taiwan * 0 5\n"
             "STATS Taiwan *\n")
    add_case("02_smoke_workflow", "smoke", "A short add-update-rank-undo workflow.",
             "ADD c02 Flamenco Spain music 88 70 1200\n"
             "ADD c03 Kimono Japan fashion 84 90 700\n"
             "UPDATE c02 popularity 95\n"
             "RANK 2 * *\n"
             "UNDO\n"
             "LIST * * 0 10\n")

    add_case("03_func_add_list", "functional", "Filtered listing across regions and kinds.",
             "ADD f01 Sushi_Story Japan food 92 80 1200\n"
             "ADD f02 Silk_Road Italy fashion 78 96 800\n"
             "ADD f03 Drum_Circle Ghana music 85 70 450\n"
             "ADD f04 Lantern_Festival China tradition 92 88 2000\n"
             "ADD f05 Tango_Hall Argentina music 70 65 150\n"
             "LIST Japan * 0 10\n"
             "LIST * music 0 10\n"
             "LIST * * 85 2\n"
             "RANK 4 * *\n"
             "STATS * *\n")
    add_case("04_func_update_undo", "functional", "Field updates and exact inverse replay.",
             "ADD u01 Harbor_Tea Portugal food 55 40 100\n"
             "UPDATE u01 quality 100\n"
             "UPDATE u01 title Golden_Harbor\n"
             "UPDATE u01 visits 0\n"
             "LIST * * 0 10\n"
             "UPDATE u01 region north!\n"
             "UNDO\n"
             "STATS * *\n")
    add_case("05_func_delete_restore", "functional", "Delete followed by undo restoration.",
             "ADD d01 Cedar_Dance Lebanon tradition 68 50 220\n"
             "ADD d02 Mosaic_Table Morocco food 74 60 310\n"
             "ADD d03 Indigo_Cloth Nigeria fashion 81 55 180\n"
             "DELETE d01\n"
             "LIST * * 0 10\n"
             "UNDO\n"
             "LIST * * 0 10\n"
             "STATS * *\n")
    add_case("06_func_rank_ties", "functional", "Composite score and three tie breakers.",
             "ADD r1 Score_Top Peru food 90 0 5\n"
             "ADD r2 Score_Second Peru food 89 100 999\n"
             "ADD r3 Score_Visit_Low Chile music 80 50 10\n"
             "ADD r4 Score_Visit_High Chile music 80 50 20\n"
             "ADD r5 Score_Id_Tie Chile music 80 50 20\n"
             "RANK 5 * *\n"
             "RANK 2 * music\n"
             "LIST * * 0 5\n")
    add_case("07_func_stats_aggregates", "functional", "Integer averages, medians, and regions.",
             "ADD s1 Rice_Bowl Vietnam food 10 10 5\n"
             "ADD s2 Tea_Ceremony Japan tradition 25 20 7\n"
             "ADD s3 Spice_Market India food 80 30 13\n"
             "ADD s4 Brass_Band Mexico music 40 40 20\n"
             "ADD s5 Opera_Mask China music 60 50 31\n"
             "STATS * *\n"
             "STATS * food\n"
             "STATS * music\n"
             "STATS Mars *\n")
    add_case("08_func_wildcards", "functional", "Wildcard filters and result limits.",
             "ADD w1 Nordic_Rye Denmark food 62 70 12\n"
             "ADD w2 Nordic_Wool Norway fashion 88 77 44\n"
             "ADD w3 River_Song Hungary music 71 91 33\n"
             "ADD w4 River_Festival Hungary tradition 95 20 90\n"
             "LIST Nordic * 0 2\n"
             "LIST North * 0 0\n"
             "RANK 2 * food\n"
             "STATS Nordic *\n"
             "STATS * tradition\n")
    add_case("09_func_cross_state", "functional", "Interleaved mutation and rollback state.",
             "ADD x1 Clay_Story Portugal tradition 45 30 90\n"
             "ADD x2 Clay_Song Portugal music 66 60 120\n"
             "UPDATE x1 quality 77\n"
             "DELETE x2\n"
             "UPDATE x1 title Fado_Clay\n"
             "UNDO\n"
             "UNDO\n"
             "UNDO\n"
             "LIST * * 0 10\n"
             "STATS * *\n")
    add_case("10_func_history_chain", "functional", "Five inverse steps and an empty-stack error.",
             "ADD h1 Silk_Weaver China tradition 30 30 300\n"
             "UPDATE h1 quality 20\n"
             "UPDATE h1 quality 30\n"
             "UPDATE h1 popularity 40\n"
             "DELETE h1\n"
             "UNDO\n"
             "UNDO\n"
             "UNDO\n"
             "UNDO\n"
             "UNDO\n"
             "UNDO\n"
             "STATS * *\n")

    add_case("11_edge_empty", "boundary", "Whitespace-only input before termination.",
             "\n   \n\t\nQUIT\n")
    add_case("12_edge_thresholds", "boundary", "Exact zero, maximum, and limit boundaries.",
             "ADD t1 Frozen_North Iceland tradition 0 0 0\n"
             "ADD t2 Full_Score Iceland music 100 100 1000000000\n"
             "ADD t3 Edge_One Iceland food 100 0 1\n"
             "LIST * * 100 5\n"
             "LIST * * 0 0\n"
             "RANK 0 * *\n"
             "RANK 2 * *\n"
             "STATS Iceland *\n")
    add_case("13_edge_zero_neg_extremes", "boundary", "Invalid negatives and range extremes.",
             "ADD z1 Zero_Base Portugal food 0 0 0\n"
             "ADD z2 Bad_Negative Portugal food -1 0 0\n"
             "ADD z3 Bad_High Portugal food 101 0 0\n"
             "ADD z4 Bad_Visits Portugal food 1 1 1000000001\n"
             "ADD z5 Bad_Popularity Portugal food 1 -2 1\n"
             "LIST * * -1 10\n"
             "RANK -1 * *\n"
             "STATS * *\n"
             "ADD z6 Plus_Value Portugal food +100 +100 +9\n"
             "STATS * *\n")
    add_case("14_edge_single_and_ties", "boundary", "Single-entry ties, zero K, and removal.",
             "ADD e1 Solo_Exhibit Benin tradition 50 50 50\n"
             "RANK 10 * *\n"
             "RANK 1 * *\n"
             "LIST * * 50 10\n"
             "STATS * *\n"
             "DELETE e1\n"
             "STATS * *\n"
             "UNDO\n"
             "RANK 1 * *\n")

    add_case("15_cf_early_exits", "control_flow", "Guard clauses, quit handling, and recovery.",
             "QUIT extra\n"
             "UPDATE missing quality 10\n"
             "RANK 1 missing *\n"
             "ADD g1 Early_Bird Australia music 33 22 11\n"
             "LIST * * 0 1\n"
             "QUIT\n"
             "ADD never Neptune food 1 1 1\n"
             "STATS * *\n")
    add_case("16_cf_loop_continue_break", "control_flow", "Blank records, bad records, and repeated scans.",
             "\nADD l1 Loop_A Ghana music 60 20 3\n"
             "\nBOGUS data\n"
             "LIST * * 0 100\n"
             "\nUPDATE l1 visits 9\n"
             "UPDATE nope visits 4\n"
             "DELETE l1\n"
             "ADD l2 Loop_B Ghana music 60 20 4\n"
             "RANK 1 * music\n"
             "UNDO\n"
             "UNDO\n"
             "STATS Ghana music\n")

    add_case("17_err_syntax_args", "error_handling", "Malformed arity followed by valid recovery.",
             "ADD\n"
             "ADD short only_three\n"
             "UPDATE u only\n"
             "DELETE\n"
             "LIST *\n"
             "RANK 1 2 3 4\n"
             "STATS *\n"
             "NOPE\n"
             "ADD ok1 Good_Record Peru food 40 50 60\n"
             "LIST * * 0 5\n")
    add_case("18_err_domain_recovery", "error_handling", "Domain errors followed by valid commands.",
             "ADD q1 First Peru food 10 10 10\n"
             "ADD q1 Duplicate Peru food 10 10 10\n"
             "UPDATE absent quality 20\n"
             "UPDATE q1 colour blue\n"
             "UPDATE q1 kind opera\n"
             "UPDATE q1 quality 120\n"
             "ADD q2 Bad_Kind Peru opera 10 10 10\n"
             "ADD q3 Bad_Region b@d food 20 20 20\n"
             "UPDATE q1 title Second\n"
             "ADD q2 Good_Second Chile fashion 30 40 50\n"
             "LIST * * 0 5\n"
             "STATS * *\n")


def build_stress():
    rng = random.Random(2026)
    lines = []
    for i in range(1, 361):
        item_id = "s{:04d}".format(i)
        region = ["north", "south", "east", "west", "central"][i % 5]
        kind = ["food", "fashion", "tradition", "music"][i % 4]
        quality = (i * 17) % 101
        popularity = (i * 29) % 101
        visits = (i * 7919) % 1000000001
        lines.append("ADD {} Title_{} {} {} {} {} {}".format(
            item_id, i, region, kind, quality, popularity, visits))
    for i in range(80):
        item_id = "s{:04d}".format(1 + (i * 7) % 360)
        field = ["quality", "popularity", "visits", "title"][i % 4]
        if field == "quality":
            value = str((i * 13) % 101)
        elif field == "popularity":
            value = str((i * 31) % 101)
        elif field == "visits":
            value = str((i * 104729) % 1000000001)
        else:
            value = "Edited_{}".format(i)
        lines.append("UPDATE {} {} {}".format(item_id, field, value))
    for i in range(80):
        if i % 4 == 0:
            lines.append("LIST {} * {} {}".format(
                ["*", "north", "east"][i % 3], (i * 7) % 101, 12))
        elif i % 4 == 1:
            lines.append("RANK {} {} {}".format(
                10, ["*", "south", "west"][i % 3],
                ["*", "music", "food"][i % 3]))
        elif i % 4 == 2:
            lines.append("STATS {} {}".format(
                ["*", "north", "central"][i % 3],
                ["*", "tradition", "fashion"][i % 3]))
        else:
            lines.append("DELETE s{:04d}".format(1 + (i * 11) % 360))
    for i in range(80):
        lines.append("UNDO" if i % 2 == 0 else "STATS * *")
    add_case("19_stress_scale", "stress", "Six hundred deterministic catalog commands.",
             "\n".join(lines))

    rng = random.Random(2026)
    lines = []
    next_id = 1
    active = []
    for i in range(80):
        item_id = "a{:04d}".format(next_id)
        next_id += 1
        active.append(item_id)
        lines.append("ADD {} Churn_{} {} {} {} {} {}".format(
            item_id, i, ["north", "south", "east"][i % 3],
            ["food", "music", "fashion"][i % 3],
            (i * 9) % 101, (i * 23) % 101, (i * 997) % 1000000))
    for step in range(440):
        mode = rng.randrange(100)
        target = active[0] if active else "a0001"
        if mode < 28 and len(active) < 180:
            item_id = "a{:04d}".format(next_id)
            next_id += 1
            active.append(item_id)
            lines.append("ADD {} Churn_{} north food {} {} {}".format(
                item_id, step, rng.randrange(101), rng.randrange(101),
                rng.randrange(1000000001)))
        elif mode < 52:
            target = active[rng.randrange(len(active))] if active else target
            field = ["quality", "popularity", "visits", "title"][step % 4]
            if field == "quality":
                value = str(rng.randrange(101))
            elif field == "popularity":
                value = str(rng.randrange(101))
            elif field == "visits":
                value = str(rng.randrange(1000000001))
            else:
                value = "Fresh_{}".format(step)
            lines.append("UPDATE {} {} {}".format(target, field, value))
        elif mode < 67:
            if active:
                target = active[rng.randrange(len(active))]
                lines.append("DELETE " + target)
                active.remove(target)
            else:
                lines.append("DELETE a0001")
        elif mode < 79:
            lines.append("UNDO")
        elif mode < 89:
            lines.append("RANK {} {} {}".format(
                rng.randrange(0, 13), ["*", "north"] [step % 2],
                ["*", "food", "music"][step % 3]))
        else:
            lines.append("LIST * * {} {}".format(
                rng.randrange(101), rng.randrange(0, 16)))
    add_case("20_stress_adversarial_churn", "stress",
             "Five hundred twenty interleaved add, update, delete, undo, and scans.",
             "\n".join(lines))


def write_outputs():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        path = os.path.join(CASES_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p475_culture_discovery",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    path = os.path.join(HERE, "manifest.json")
    with open(path, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    build_cases()
    build_stress()
    write_outputs()
    print("generated", len(CASES), "cases")
