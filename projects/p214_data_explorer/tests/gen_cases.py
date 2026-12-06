"""Deterministic case generator for the Data Explorer test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
MANIFEST = os.path.join(BASE, "manifest.json")
COL3 = "c0,c1,c2"
COLS = ["c0", "c1", "c2"]


def build_cases():
    rng = random.Random(2026)
    cases = []

    def add(cid, tag, desc, lines):
        cases.append({"id": cid, "tag": tag, "description": desc, "lines": lines})

    add("01_smoke_basic", "smoke", "create, insert, filter and list tables",
        ["CREATE people name,age",
         "INSERT people 1 alice,30",
         "INSERT people 2 bob,25",
         "INSERT people 3 carol,35",
         "FILTER people age ge 30",
         "TABLES",
         "QUIT"])

    add("02_smoke_workflow", "smoke", "small end-to-end analytics workflow",
        ["CREATE sales qty,price",
         "INSERT sales 10 4,250",
         "INSERT sales 11 2,900",
         "INSERT sales 12 9,100",
         "UPDATE sales 11 qty 5",
         "SORT sales price desc 5",
         "STATS sales qty",
         "TOP sales price 2",
         "UNDO",
         "DELETE sales 10",
         "STATS sales qty",
         "QUIT"])

    add("03_func_create_insert", "functional", "several tables and duplicate id guards",
        ["CREATE a x,y",
         "CREATE b p,q,r",
         "INSERT a 0 1,2",
         "INSERT a 5 -3,4",
         "INSERT a 5 9,9",
         "INSERT b 1 7,-7,0",
         "INSERT b 2 8,8,8",
         "INSERT a 9 10,-10",
         "TABLES"])

    add("04_func_update_delete", "functional", "update/delete transitions and re-insert",
        ["CREATE inv sku,qty",
         "INSERT inv 1 100,5",
         "INSERT inv 2 200,0",
         "INSERT inv 3 300,7",
         "UPDATE inv 2 qty 12",
         "UPDATE inv 2 sku 250",
         "DELETE inv 1",
         "DELETE inv 1",
         "UPDATE inv 1 qty 1",
         "INSERT inv 1 100,6",
         "FILTER inv qty gt 0",
         "TABLES"])

    add("05_func_filter_ops", "functional", "all comparison operators",
        ["CREATE n v",
         "INSERT n 1 -5",
         "INSERT n 2 0",
         "INSERT n 3 5",
         "INSERT n 4 10",
         "FILTER n v eq 5",
         "FILTER n v ne 5",
         "FILTER n v lt 0",
         "FILTER n v le 0",
         "FILTER n v gt 5",
         "FILTER n v ge 5"])

    add("06_func_sort_ties", "functional", "sort direction, ties and limits",
        ["CREATE r id,score",
         "INSERT r 1 10,50",
         "INSERT r 2 20,50",
         "INSERT r 3 30,70",
         "INSERT r 4 40,50",
         "INSERT r 5 50,70",
         "SORT r score asc 10",
         "SORT r score desc 3",
         "SORT r id desc 2",
         "SORT r score asc 0"])

    add("07_func_group_aggs", "functional", "group rollups with every aggregate",
        ["CREATE g grp,val",
         "INSERT g 1 2,10",
         "INSERT g 2 2,20",
         "INSERT g 3 3,-5",
         "INSERT g 4 4,-21",
         "INSERT g 5 4,10",
         "GROUP g grp val sum",
         "GROUP g grp val avg",
         "GROUP g grp val min",
         "GROUP g grp val max",
         "GROUP g grp val count"])

    add("08_func_topk", "functional", "top-k ranking variants",
        ["CREATE t v,w",
         "INSERT t 1 9,1",
         "INSERT t 2 9,2",
         "INSERT t 3 -4,3",
         "INSERT t 4 0,4",
         "TOP t v 0",
         "TOP t v 1",
         "TOP t v 3",
         "TOP t v 99",
         "TOP t w 2"])

    add("09_func_stats", "functional", "statistics with truncating means",
        ["CREATE s a,b",
         "INSERT s 1 1,-7",
         "INSERT s 2 2,-8",
         "INSERT s 3 4,-9",
         "STATS s a",
         "STATS s b",
         "STATS s missing"])

    add("10_func_undo_chain", "functional", "snapshot undo across every mutation kind",
        ["CREATE u x,y",
         "INSERT u 1 10,20",
         "INSERT u 2 30,40",
         "UPDATE u 1 x 99",
         "DELETE u 2",
         "UNDO",
         "UNDO",
         "UNDO",
         "FILTER u x ge 10",
         "UNDO",
         "TABLES",
         "UNDO",
         "UNDO",
         "UNDO"])

    add("11_func_cross_command", "functional", "interleaved commands over two datasets",
        ["CREATE left a,b",
         "CREATE right c,d",
         "INSERT left 1 5,5",
         "INSERT right 1 5,7",
         "DELETE left 1",
         "INSERT left 2 -5,6",
         "UPDATE left 2 a 0",
         "SORT left a asc 5",
         "GROUP right c d sum",
         "STATS left b",
         "TOP right d 1",
         "UNDO",
         "TABLES"])

    add("12_edge_empty", "boundary", "whitespace-only input and empty table scans",
        ["", "   ", "\t", "CREATE e a,b", "FILTER e a eq 0", "SORT e a asc 5",
         "GROUP e a b sum", "TOP e a 3", "STATS e a", "TABLES"])

    add("13_edge_thresholds", "boundary", "inclusive/exclusive boundaries at the integer rails",
        ["CREATE b v",
         "INSERT b 1 -1000000000",
         "INSERT b 2 -999999999",
         "INSERT b 3 0",
         "INSERT b 4 999999999",
         "INSERT b 5 1000000000",
         "FILTER b v le -999999999",
         "FILTER b v ge 999999999",
         "FILTER b v lt -1000000000",
         "FILTER b v gt 1000000000",
         "STATS b v"])

    add("14_edge_zero_neg_extremes", "boundary", "zeros, negatives and extreme sums",
        ["CREATE z a,b",
         "INSERT z 1 -1000000000,-1000000000",
         "INSERT z 2 1000000000,1000000000",
         "INSERT z 3 0,0",
         "INSERT z 4 -3,3",
         "STATS z a",
         "STATS z b",
         "GROUP z b a avg",
         "SORT z a asc 4",
         "TOP z a 2"])

    add("15_edge_single_and_ties", "boundary", "single row tables and all-equal keys",
        ["CREATE one k,v",
         "CREATE tie k,v",
         "INSERT one 7 1,42",
         "INSERT tie 1 5,5",
         "INSERT tie 2 5,5",
         "INSERT tie 3 5,5",
         "SORT tie v asc 9",
         "SORT tie v desc 2",
         "TOP tie v 2",
         "GROUP tie k v avg",
         "STATS one k"])

    add("16_edge_limits", "boundary", "column count, name length and zero limits",
        ["CREATE wide a,b,c,d,e,f,g,h",
         "INSERT wide 1 1,2,3,4,5,6,7,8",
         "CREATE too a,b,c,d,e,f,g,h,i",
         "CREATE abcdefghijklmno x",
         "CREATE abcdefghijklmnop x",
         "CREATE wide2 x",
         "INSERT wide 2 1,2,3,4,5,6,7",
         "SORT wide a desc 0",
         "TOP wide h 0"])

    add("17_cf_early_exits", "control_flow", "QUIT terminates the stream before trailing junk",
        ["CREATE q a",
         "INSERT q 1 5",
         "UNDO",
         "QUIT",
         "CREATE never a",
         "INSERT never 1 1"])

    add("18_cf_loop_continue_break", "control_flow", "repeated scans that skip non-matching rows",
        ["CREATE f v,w",
         "INSERT f 1 1,0",
         "INSERT f 2 -1,0",
         "INSERT f 3 1,0",
         "INSERT f 4 -1,0",
         "INSERT f 5 1,0",
         "FILTER f v eq 1",
         "FILTER f v lt 0",
         "GROUP f v w count",
         "SORT f v desc 4"])

    add("19_cf_guard_matrix", "control_flow", "guard order: arity before name before state",
        ["FILTER nope a eq 1",
         "CREATE bad! x",
         "CREATE dup x,y",
         "CREATE dup x,y",
         "INSERT dup 1 1",
         "UPDATE dup 9 x 1",
         "UPDATE dup 9 z 1",
         "DELETE dup 1",
         "INSERT dup -1 1,1",
         "INSERT dup x 1,1"])

    add("20_err_syntax_args", "error_handling", "malformed tokens followed by recovery",
        ["CREATE",
         "CREATE onlyname",
         "insert t 1 1",
         "BOGUS",
         "CREATE t a,b",
         "INSERT t abc 1,2",
         "INSERT t 1 1,2,3",
         "INSERT t 1 1,x",
         "INSERT t 1.5 1,2",
         "INSERT t 1 1,2",
         "FILTER t a xx 1"])

    add("21_err_domain_recovery", "error_handling", "domain errors then a successful recovery run",
        ["CREATE r a,b",
         "INSERT r 1 1,1",
         "INSERT r 1 2,2",
         "UPDATE r 1 zz 5",
         "DELETE r 4",
         "FILTER r zz eq 1",
         "UNDO",
         "UNDO",
         "INSERT r 2 3,3",
         "STATS r b",
         "TABLES"])

    add("22_err_types_and_names", "error_handling", "bad names, duplicate and excess columns",
        ["CREATE ok a,a",
         "CREATE a-b x",
         "CREATE  x",
         "CREATE cap a,b,c,d,e,f,g,h",
         "CREATE cap2 a,b,c,d,e,f,g,h,i",
         "INSERT cap 1 1,2,3,4,5,6,7,8",
         "GROUP cap a b median",
         "FILTER cap a eq 1000000001",
         "TOP cap a -1",
         "SORT cap a up 3"])

    add("23_stress_scale", "stress", "620 generated commands over three datasets",
        build_scale(rng))

    add("24_stress_adversarial_churn", "stress", "interleaved add/update/delete/undo/scan churn",
        build_churn(rng))

    return cases


def build_scale(rng):
    lines = []
    for t in range(3):
        lines.append("CREATE t" + str(t) + " " + COL3)
    while len(lines) < 620:
        choice = rng.randint(0, 9)
        table = "t" + str(rng.randint(0, 2))
        rid = rng.randint(0, 120)
        col = "c" + str(rng.randint(0, 2))
        if choice <= 4:
            values = [rng.randint(-5000, 5000) for _ in range(3)]
            lines.append("INSERT " + table + " " + str(rid) + " " +
                         str(values[0]) + "," + str(values[1]) + "," + str(values[2]))
        elif choice == 5:
            lines.append("UPDATE " + table + " " + str(rid) + " " + col +
                         " " + str(rng.randint(-5000, 5000)))
        elif choice == 6:
            lines.append("DELETE " + table + " " + str(rid))
        elif choice == 7:
            lines.append("FILTER " + table + " " + col + " " +
                         rng.choice(["eq", "ne", "lt", "le", "gt", "ge"]) +
                         " " + str(rng.randint(-5000, 5000)))
        elif choice == 8:
            lines.append("SORT " + table + " " + col + " " +
                         rng.choice(["asc", "desc"]) + " " + str(rng.randint(0, 12)))
        else:
            lines.append("GROUP " + table + " c0 " + col + " " +
                         rng.choice(["sum", "avg", "min", "max", "count"]))
    lines.append("STATS t0 c1")
    lines.append("TABLES")
    lines.append("QUIT")
    return lines


def build_churn(rng):
    lines = ["CREATE log k,v", "CREATE aux x,y"]
    for step in range(560):
        pick = rng.randint(0, 11)
        table = "log" if pick % 2 == 0 else "aux"
        rid = rng.randint(0, 40)
        if pick <= 3:
            lines.append("INSERT " + table + " " + str(rid) + " " +
                         str(rng.randint(-900, 900)) + "," + str(rng.randint(-900, 900)))
        elif pick == 4:
            lines.append("UPDATE " + table + " " + str(rid) + " v " + str(rng.randint(-900, 900)))
        elif pick == 5:
            lines.append("DELETE " + table + " " + str(rid))
        elif pick == 6:
            lines.append("UNDO")
        elif pick == 7:
            lines.append("FILTER " + table + " v ge " + str(rng.randint(-900, 900)))
        elif pick == 8:
            lines.append("TOP " + table + " v " + str(rng.randint(0, 6)))
        elif pick == 9:
            lines.append("STATS " + table + " " + rng.choice(["k", "v"]))
        elif pick == 10:
            lines.append("GROUP " + table + " k v " +
                         rng.choice(["sum", "avg", "min", "max", "count"]))
        else:
            lines.append("SORT " + table + " k " + rng.choice(["asc", "desc"]) +
                         " " + str(rng.randint(0, 10)))
    lines.append("TABLES")
    return lines


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest_cases = []
    for item in cases:
        in_path = item["id"] + ".in"
        with open(os.path.join(CASES, in_path), "w") as handle:
            handle.write("\n".join(item["lines"]) + "\n")
        manifest_cases.append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_path,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p214_data_explorer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    with open(MANIFEST, "w") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated " + str(len(manifest_cases)) + " cases")


if __name__ == "__main__":
    main()
