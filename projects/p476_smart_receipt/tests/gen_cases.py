"""Deterministic generator for the Smart Receipt semantic test suite."""
import json
import os
import random
from datetime import date, timedelta

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = []


def case(cid, tag, description, lines):
    CASES.append({"id": cid, "tag": tag, "description": description,
                  "lines": list(lines)})


def add(rid, day, merchant, amount, category):
    return "ADD %s %s %s %d %s" % (rid, day, merchant, amount, category)


def upd(rid, field, value):
    return "UPD %s %s %s" % (rid, field, value)


def day(offset):
    base = date(2025, 1, 1) + timedelta(days=offset)
    return int(base.strftime("%Y%m%d"))


CATS = ["food", "travel", "tech", "home"]
MERS = ["Alpha", "Bravo", "Cedar", "Delta", "Echo"]

case("01_smoke_basic", "smoke", "Add two receipts, inspect one and list all.",
     [add("r1", 20250105, "CornerShop", 1299, "food"),
      add("r2", 20250106, "MetroBooks", 4500, "home"),
      "GET r1", "LIST * 0 100000", "STAT * 19700101 21001231", "QUIT"])

case("02_smoke_workflow", "smoke", "Full CRUD plus ranking, stats and undo.",
     [add("w1", 20250301, "Alpha", 2500, "food"),
      add("w2", 20250302, "Bravo", 9900, "tech"),
      add("w3", 20250303, "Cedar", 2500, "travel"),
      upd("w2", "amount", "12000"), "TOP 2 * 19700101 21001231",
      "STAT * 19700101 21001231", "DEL w1", "UNDO", "GET w1", "QUIT"])

case("03_func_add_get", "functional", "Create receipts and read them back.",
     [add("a1", 20250401, "Alpha", 700, "food"),
      add("a2", 20250402, "Bravo", 700, "tech"),
      add("a3", 20250403, "Cedar", 900, "home"),
      "GET a1", "GET a3", add("a1", 20250404, "Dup", 100, "food"),
      "GET a2", "QUIT"])

case("04_func_update_fields", "functional", "Update every mutable field.",
     [add("u1", 20250501, "Alpha", 1000, "food"),
      upd("u1", "amount", "2500"), "GET u1",
      upd("u1", "merchant", "Bravo"), "GET u1",
      upd("u1", "category", "travel"), "GET u1",
      upd("u1", "date", "20251231"), "GET u1",
      upd("u1", "amount", "0"), "GET u1"])

case("05_func_delete_undo", "functional", "Delete then restore via undo.",
     [add("d1", 20250601, "Alpha", 111, "food"),
      add("d2", 20250602, "Bravo", 222, "tech"),
      "DEL d1", "LIST * 0 100000", "UNDO", "LIST * 0 100000",
      "DEL d2", "DEL d1", "UNDO", "UNDO", "GET d2", "GET d1"])

case("06_func_list_filter", "functional", "Category and amount window filters.",
     [add("f1", 20250701, "Alpha", 500, "food"),
      add("f2", 20250702, "Bravo", 1500, "food"),
      add("f3", 20250703, "Cedar", 2500, "travel"),
      add("f4", 20250704, "Delta", 3500, "tech"),
      "LIST food 0 2000", "LIST travel 0 100000", "LIST * 1500 2500",
      "LIST * 1501 2499", "LIST home 0 100000", "LIST * 2500 1500"])

case("07_func_top_ranking", "functional", "Ordering, ties and k truncation.",
     [add("t1", 20250801, "Alpha", 800, "food"),
      add("t2", 20250802, "Bravo", 800, "tech"),
      add("t3", 20250803, "Cedar", 5000, "travel"),
      add("t4", 20250804, "Delta", 800, "home"),
      "TOP 2 * 19700101 21001231", "TOP 4 * 19700101 21001231",
      "TOP 100 * 19700101 21001231", "TOP 1 travel 19700101 21001231",
      "TOP 2 food 19700101 21001231"])

case("08_func_stat_aggregates", "functional", "Integer mean and median paths.",
     [add("s1", 20250901, "Alpha", 100, "food"),
      add("s2", 20250902, "Bravo", 200, "food"),
      add("s3", 20250903, "Cedar", 301, "food"),
      "STAT food 19700101 21001231", "STAT * 19700101 21001231",
      "DEL s3", "STAT food 19700101 21001231", "STAT food 20250902 20250902"])

case("09_func_undo_layers", "functional", "Layered undo across all mutations.",
     [add("l1", 20251001, "Alpha", 100, "food"),
      upd("l1", "amount", "300"), "DEL l1",
      "LIST * 0 100000", "UNDO", "GET l1", "UNDO", "GET l1",
      "UNDO", "GET l1", "UNDO", "UNDO"])

case("10_func_sort_ties", "functional", "Lexicographic tie-break stability.",
     [add("b2", 20251101, "Alpha", 777, "food"),
      add("b1", 20251102, "Bravo", 777, "food"),
      add("b3", 20251103, "Cedar", 777, "tech"),
      add("a9", 20251104, "Delta", 778, "home"),
      "LIST * 0 100000", "TOP 3 * 19700101 21001231", "STAT * 19700101 21001231"])

case("11_edge_empty", "boundary", "Whitespace-only stream exits cleanly.",
     ["", "   ", "", "\t", ""])

case("12_edge_thresholds", "boundary", "Exact amount, date and limit edges.",
     [add("t1", 19700101, "A", 1, "x"), add("t2", 21001231, "B", 100000000, "x"),
      add("t3", 20240229, "C", 5, "x"),
      "LIST x 1 1", "LIST x 100000000 100000000", "TOP 1 * 19700101 19700101",
      "TOP 100 * 19700101 21001231", "STAT x 19700101 21001231",
      "STAT * 20240301 21001231", upd("t1", "amount", "100000000"),
      "LIST x 100000000 100000000", upd("t1", "amount", "100000001"),
      add("t4", 21000229, "D", 3, "x"), add("t5", 20241301, "E", 3, "x")])

case("13_edge_extremes", "boundary", "Zero windows, negatives and padded ints.",
     ["LIST * 0 0", "STAT * 19700101 21001231", "TOP 5 * 19700101 21001231",
      add("z1", 19700101, "M", 1, "a"), "LIST * 0 0", "LIST * 0 1",
      "DEL z1", "UNDO", "UNDO", add("z2", 19700101, "M", 5, "c"),
      add("z3", 19700101, "M", -5, "c"), add("z4", 19700101, "M", 5, "c"),
      "GET z2", "GET z3"])

case("14_edge_single", "boundary", "Single-record views before and after delete.",
     [add("one", 20250228, "Solo", 42, "food"),
      "GET one", "LIST * 0 100000", "TOP 1 * 19700101 21001231",
      "STAT * 19700101 21001231", "DEL one", "GET one", "LIST * 0 100000",
      "STAT * 19700101 21001231", "UNDO", "TOP 3 * 19700101 21001231"])

case("15_edge_ties_many", "boundary", "Many equal amounts force rid ordering.",
     [add("m5", 20250615, "Same", 300, "food"),
      add("m2", 20250615, "Same", 300, "food"),
      add("m4", 20250615, "Same", 300, "tech"),
      add("m1", 20250615, "Same", 300, "food"),
      add("m3", 20250615, "Same", 300, "home"),
      "LIST * 300 300", "TOP 4 * 19700101 21001231",
      "STAT * 20250615 20250615"])

case("16_cf_early_exits", "control_flow", "QUIT short-circuits remaining input.",
     [add("c1", 20250401, "Alpha", 900, "food"), "BADCMD",
      "GET", "QUIT", add("c2", 20250402, "Bravo", 900, "tech"),
      "LIST * 0 100000"])

case("17_cf_loop_guard", "control_flow", "Blank lines skipped, guards alternate.",
     ["", add("g1", 20250501, "Alpha", 100, "food"), "   ",
      "UPD g1 amount bad", "GET g1", "", "UPD g1 date 20251301",
      "UPD g1 category", add("g2", 20250502, "Bravo", 200, "food"),
      "LIST food 0 100000", "TOP 0 * 19700101 21001231", "",
      "STAT food 20250101 20251231"])

case("18_cf_alt_branches", "control_flow", "Interleaved failures and successes.",
     [add("h1", 20250601, "Alpha", 50, "a"),
      "DEL h1", "DEL h1", "UNDO", "UNDO", "UNDO",
      upd("h1", "merchant", "Bravo"), "GET h1", upd("h1", "bogus", "1"),
      add("h2", 20250602, "Cedar", 60, "b"), "TOP 2 * 19700101 21001231",
      "STAT * 20250601 20250602"])

case("19_err_syntax", "error_handling", "Arity violations across commands.",
     ["ADD onlyone", "ADD a b", "UPD x", "DEL a b", "GET", "LIST *",
      "TOP 1 *", "STAT *", "UNDO now", add("e1", 20250701, "Ok", 10, "x"),
      "GET e1", "UNDO"])

case("20_err_domain_recovery", "error_handling", "Domain errors then recovery.",
     [add("bad#id", 20250701, "M", 10, "x"), add("toolongidentifier", 20250701, "M", 10, "x"),
      add("k1", 20250230, "M", 10, "x"), add("k1", 20250701, "M", 0, "x"),
      add("k1", 20250701, "M", 10, "x"), "UPD nope amount 5",
      upd("k1", "nope", "5"), "UPD k1 amount -3", "TOP 101 * 19700101 21001231",
      "TOP 1 * 20250101 20241231", "LIST * 900 100", "STAT * 20250101 20241231",
      "UPD k1 amount 25", "GET k1", "STAT x 19700101 21001231"])


def build_stress_scale():
    rng = random.Random(2026)
    lines = []
    amounts = {}
    for i in range(240):
        rid = "s%03d" % i
        amount = rng.randint(1, 40000)
        amounts[rid] = amount
        lines.append(add(rid, day(rng.randint(0, 700)), rng.choice(MERS),
                         amount, CATS[i % 4]))
    ids = sorted(amounts.keys())
    for step in range(360):
        pick = rng.random()
        rid = ids[rng.randrange(len(ids))]
        if pick < 0.24:
            lines.append("GET " + rid)
        elif pick < 0.48:
            amounts[rid] = rng.randint(1, 40000)
            lines.append(upd(rid, "amount", str(amounts[rid])))
        elif pick < 0.62:
            low = amounts[rid]
            lines.append("LIST %s %d %d" % (CATS[step % 4], low, low + 2000))
        elif pick < 0.75:
            lines.append("TOP %d * 20240101 20261231" % rng.randint(1, 5))
        elif pick < 0.88:
            lines.append("STAT %s 20240101 20261231" % rng.choice(CATS))
        else:
            lines.append("DEL " + rid)
            lines.append("UNDO")
    lines.append("QUIT")
    return lines


def build_stress_churn():
    rng = random.Random(2026)
    lines = []
    for i in range(24):
        lines.append(add("c%02d" % i, day(i * 9), rng.choice(MERS),
                         rng.randint(500, 9000), CATS[i % 4]))
    for step in range(400):
        rid = "c%02d" % rng.randrange(24)
        pick = step % 10
        if pick == 0:
            lines.append(upd(rid, ["amount", "merchant", "date", "category"][step % 4],
                             str(rng.randint(100, 9000)) if step % 4 == 0 else rng.choice(MERS)))
        elif pick == 1:
            lines.append("DEL " + rid)
        elif pick == 2:
            lines.append("UNDO")
        elif pick == 3:
            lines.append("LIST %s 0 10000" % CATS[step % 4])
        elif pick == 4:
            lines.append("GET " + rid)
        elif pick == 5:
            lines.append("TOP 3 * 20240101 20261231")
        elif pick == 6:
            lines.append("STAT * 20250101 20260101")
        elif pick == 7:
            lines.append(add("n%03d" % step, 20250401 + step % 20, "Zed", 500, "food"))
        elif pick == 8:
            lines.append("LIST * 400 600")
        else:
            lines.append("DEL n%03d" % (step - 1))
    lines.append("QUIT")
    return lines


case("21_stress_scale", "stress", "600 deterministic mixed operations.",
     build_stress_scale())
case("22_stress_churn", "stress", "Adversarial add/update/delete/undo churn.",
     build_stress_churn())


def main():
    manifest = {"schema_version": "2.0", "task_id": "p476_smart_receipt",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    os.makedirs(os.path.join(BASE, "cases"), exist_ok=True)
    for entry in CASES:
        name = entry["id"] + ".in"
        path = os.path.join(BASE, "cases", name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(entry["lines"]) + "\n")
        manifest["cases"].append({
            "id": entry["id"], "tag": entry["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": entry["description"]})
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases:", len(manifest["cases"]))


if __name__ == "__main__":
    main()
