"""Deterministic ShopSearch corpus generator (seed 7777, 20 cases)."""
import json
import os
import random

SEED = 7777
HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
MANIFEST = os.path.join(HERE, "manifest.json")


def case(cid, tag, description, lines):
    """Register one case and return its normalized input text."""
    text = "\n".join(lines).rstrip("\n") + "\n"
    return {
        "id": cid,
        "tag": tag,
        "description": description,
        "text": text,
        "lines": lines,
    }


def build_cases(rng):
    """Construct broad semantic coverage with fixed literal edge cases."""
    cases = []
    cases.append(case("01_smoke_basic", "smoke", "register, search and exit", [
        "REGISTER p001 Apple food 250 9 4700",
        "REGISTER p002 Desk home 10999 3 4300",
        "SEARCH",
        "EXIT",
    ]))
    cases.append(case("02_smoke_workflow", "smoke", "CRUD, report and ranking", [
        "REGISTER a1 Alpha tech 1200 5 4200",
        "REGISTER b2 Beta home 899 0 4500",
        "UPDATE a1 1100 7 4300",
        "REPORT",
        "LEADERBOARD k=3",
        "REMOVE b2",
        "ROLLBACK 1",
        "SEARCH category=home",
        "EXIT",
    ]))

    cases.append(case("03_func_price_sort", "functional", "price sort with tie-breaks", [
        "REGISTER x1 Zed misc 199 3 4100",
        "REGISTER x2 Alpha misc 199 8 4500",
        "REGISTER x3 Mid misc 199 2 4500",
        "REGISTER x4 Cheap misc 99 1 3500",
        "SEARCH sort=price limit=4",
        "EXIT",
    ]))
    cases.append(case("04_func_rating_sort", "functional", "rating descending scan", [
        "REGISTER r1 One toys 500 4 4800",
        "REGISTER r2 Two toys 900 1 4800",
        "REGISTER r3 Three toys 400 7 5000",
        "REGISTER r4 Four toys 300 0 0",
        "SEARCH sort=rating",
        "EXIT",
    ]))
    cases.append(case("05_func_name_id_sort", "functional", "name and id ordering branches", [
        "REGISTER n2 beta toys 700 2 4000",
        "REGISTER n1 Alpha toys 800 6 4000",
        "REGISTER n4 alpha toys 600 1 4000",
        "SEARCH sort=name",
        "SEARCH sort=id",
        "EXIT",
    ]))
    cases.append(case("06_func_filter_intersection", "functional", "category price rating intersection", [
        "REGISTER f1 Lamp home 2500 4 4400",
        "REGISTER f2 Sofa home 45000 2 4600",
        "REGISTER f3 Cable tech 300 20 3900",
        "REGISTER f4 Hub tech 1800 0 4100",
        "SEARCH category=home min_price=2000 max_price=30000",
        "SEARCH category=tech min_rating=4000 sort=price",
        "SEARCH max_price=1000 sort=rating",
        "EXIT",
    ]))
    cases.append(case("07_func_leaderboard_ties", "functional", "leaderboard tie and category branches", [
        "REGISTER l1 A home 100 5 4900",
        "REGISTER l2 B home 100 1 4900",
        "REGISTER l3 C home 80 2 5000",
        "REGISTER l4 D tech 60 3 5000",
        "REGISTER l5 E tech 200 0 4500",
        "LEADERBOARD k=10",
        "LEADERBOARD category=tech k=2",
        "EXIT",
    ]))
    cases.append(case("08_func_report_math", "functional", "odd median and p90 rollups", [
        "REGISTER m1 A cat 100 2 3000",
        "REGISTER m2 B cat 200 0 4100",
        "REGISTER m3 C cat 300 1 5000",
        "REGISTER m4 D cat 400 3 4200",
        "REGISTER m5 E cat 500 4 4400",
        "REPORT",
        "EXIT",
    ]))
    cases.append(case("09_func_rollback_chain", "functional", "multi-step rollback chain", [
        "REGISTER z1 A cat 100 1 4000",
        "REGISTER z2 B cat 200 2 4000",
        "REGISTER z3 C cat 300 3 4000",
        "UPDATE z1 500 9 4500",
        "REMOVE z2",
        "ROLLBACK 2",
        "SEARCH sort=id",
        "ROLLBACK 3",
        "REPORT",
        "EXIT",
    ]))
    cases.append(case("10_func_cross_state", "functional", "state survives query then rollback", [
        "REGISTER c1 Old cat 900 1 3900",
        "REGISTER c2 New cat 450 4 4800",
        "UPDATE c2 425 8 4900",
        "LEADERBOARD category=cat k=2",
        "ROLLBACK 1",
        "SEARCH category=cat sort=price",
        "UPDATE c1 800 2 4100",
        "REMOVE c2",
        "REPORT",
        "EXIT",
    ]))

    cases.append(case("11_edge_empty", "boundary", "empty catalog and empty history", [
        "",
        "   ",
        "REPORT",
        "SEARCH",
        "LEADERBOARD",
        "ROLLBACK",
        "SEARCH category=ghost",
        "EXIT",
    ]))
    cases.append(case("12_edge_thresholds", "boundary", "inclusive bounds and limit sweep", [
        "REGISTER t1 A cat 100 0 4000",
        "REGISTER t2 B cat 101 1 4001",
        "REGISTER t3 C cat 1 2 0",
        "REGISTER t4 D cat 100000000 3 50000",
        "SEARCH min_price=100 max_price=101 sort=price",
        "SEARCH min_price=100 max_price=100",
        "SEARCH min_rating=4000 max_price=101 sort=rating",
        "SEARCH limit=1 sort=id",
        "REPORT",
        "EXIT",
    ]))
    cases.append(case("13_edge_zero_neg_extremes", "boundary", "zero, negative and maximum rejected", [
        "REGISTER e0 Bad cat 0 1 4000",
        "REGISTER e1 Bad cat -10 1 4000",
        "REGISTER e2 Bad cat 100 -1 4000",
        "REGISTER e3 Bad cat 100 1 -1",
        "REGISTER e4 Bad cat 100 1 50001",
        "REGISTER e5 Good cat 1 0 0",
        "REGISTER e6 Good cat 100000000 10000000 50000",
        "UPDATE e5 100000001 0 0",
        "UPDATE e5 1 10000001 0",
        "SEARCH min_price=-1",
        "SEARCH min_price=0 max_price=100000000 sort=price",
        "REPORT",
        "EXIT",
    ]))
    cases.append(case("14_edge_single_and_ties", "boundary", "single row and maximal tie chains", [
        "REGISTER s1 Solo solo 777 0 3333",
        "SEARCH",
        "LEADERBOARD k=1",
        "REGISTER s2 Tie solo 777 5 3333",
        "REGISTER s3 Tie solo 777 0 3333",
        "LEADERBOARD k=3",
        "ROLLBACK 1",
        "SEARCH sort=price",
        "EXIT",
    ]))

    cases.append(case("15_cf_early_exits", "control_flow", "EXIT and QUIT stop immediately", [
        "REGISTER q1 Before cat 100 1 4000",
        "EXIT",
        "REGISTER q2 Never cat 200 2 4000",
        "QUIT now",
        "REPORT",
    ]))
    cases.append(case("16_cf_loop_continue_break", "control_flow", "blank lines, errors and branch recovery", [
        "",
        "   ",
        "REGISTER v1 A cat 100 3 3000",
        "BOGUS command here",
        "REGISTER v2 B cat 200 0 5000",
        "UPDATE v1 150 2 4800",
        "SEARCH category=cat sort=rating limit=2",
        "",
        "REGISTER v3 C cat 50 1 0",
        "SEARCH max_price=150 sort=name",
        "REPORT",
        "QUIT",
        "REMOVE v1",
    ]))

    cases.append(case("17_err_syntax_args", "error_handling", "syntax and option errors then recovery", [
        "NOPE",
        "REGISTER onlyone",
        "REGISTER a b cat 100 2",
        "REGISTER a! b cat 100 2 4000",
        "REGISTER ok Name cat 100 2 4000",
        "SEARCH category",
        "SEARCH category=cat category=cat",
        "SEARCH sort=banana",
        "SEARCH min_price=200 max_price=100",
        "REPORT extra",
        "ROLLBACK 0",
        "ROLLBACK 101",
        "SEARCH category=cat",
        "REPORT",
        "EXIT",
    ]))
    cases.append(case("18_err_domain_recovery", "error_handling", "exists/not-found failures recover", [
        "REGISTER d1 Same cat 100 1 4000",
        "REGISTER d1 Again cat 200 2 4100",
        "UPDATE ghost 300 3 4200",
        "REMOVE ghost",
        "UPDATE d1 0 0 0",
        "UPDATE d1 300 3 50001",
        "ROllback 1",
        "REGISTER d2 Deuce cat 400 0 4300",
        "UPDATE d2 250 5 4500",
        "REMOVE d2",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ]))

    cases.append(case("19_stress_scale", "stress", "640-command deterministic scale run",
        stress_scale(rng)))
    cases.append(case("20_stress_adversarial_churn", "stress", "interleaved churn, undo and queries",
        churn(rng)))
    return cases


def stress_scale(rng):
    """Build roughly 640 commands over 100 products with repeated scans."""
    lines = []
    cats = ["home", "tech", "toys", "food", "sport"]
    names = ["Nova", "Orbit", "Pixel", "Harbor", "Maple", "Ridge", "Sun", "Volt"]
    for n in range(1, 101):
        cid = "p%03d" % n
        lines.append("REGISTER %s %s%s %s %d %d %d" % (
            cid, rng.choice(names), n, rng.choice(cats),
            rng.randint(100, 90000), rng.randint(0, 50), rng.randint(0, 50) * 100))
    for n in range(1, 101):
        if n % 9 == 0:
            lines.append("REMOVE p%03d" % n)
        else:
            lines.append("UPDATE p%03d %d %d %d" % (
                n, rng.randint(100, 90000), rng.randint(0, 80), rng.randint(0, 50) * 100))
    for n in range(1, 361):
        mode = n % 6
        if mode == 0:
            lines.append("SEARCH category=%s sort=price limit=8" % rng.choice(cats))
        elif mode == 1:
            lines.append("SEARCH min_price=%d max_price=%d sort=rating" % (
                rng.randint(100, 30000), rng.randint(30001, 90000)))
        elif mode == 2:
            lines.append("LEADERBOARD category=%s k=%d" % (rng.choice(cats), rng.randint(1, 10)))
        elif mode == 3:
            lines.append("SEARCH sort=name limit=5")
        elif mode == 4:
            lines.append("REPORT")
        else:
            lines.append("SEARCH min_rating=%d sort=price" % (rng.randint(0, 50) * 100))
    for _ in range(36):
        lines.append("ROLLBACK 1")
    lines.extend(["REPORT", "LEADERBOARD k=12", "EXIT"])
    return lines


def churn(rng):
    """Interleave valid operations with deliberate misses over a small catalog."""
    lines = []
    live = set()
    for n in range(1, 13):
        cid = "c%02d" % n
        live.add(cid)
        lines.append("REGISTER %s Item%d churn %d %d %d" % (
            cid, n, rng.randint(50, 5000), rng.randint(0, 20), rng.randint(0, 50) * 100))
    for step in range(85):
        mode = step % 5
        if mode == 0:
            lines.append("SEARCH sort=%s limit=6" % rng.choice(["price", "rating", "name", "id"]))
        elif mode == 1:
            victim = sorted(live)[0] if live and rng.randint(0, 4) == 0 else "ghost%02d" % step
            lines.append("REMOVE %s" % victim)
            if victim in live:
                live.discard(victim)
        elif mode == 2 and live:
            chosen = rng.choice(sorted(live))
            lines.append("UPDATE %s %d %d %d" % (
                chosen, rng.randint(50, 5000), rng.randint(0, 25), rng.randint(0, 50) * 100))
        elif mode == 3:
            new_id = "n%02d" % step
            if len(live) < 22:
                live.add(new_id)
                lines.append("REGISTER %s New%d churn %d %d %d" % (
                    new_id, step, rng.randint(50, 5000), rng.randint(0, 25), rng.randint(0, 50) * 100))
            else:
                lines.append("SEARCH max_price=%d sort=price" % rng.randint(1000, 5000))
        else:
            lines.append("LEADERBOARD k=3")
            if step % 15 == 0:
                lines.append("ROLLBACK %d" % rng.randint(1, 3))
    lines.extend(["REPORT", "SEARCH sort=id limit=10", "EXIT"])
    return lines


def main():
    """Write every .in file plus the schema 2.0 manifest."""
    rng = random.Random(SEED)
    os.makedirs(CASES, exist_ok=True)
    entries = build_cases(rng)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p484_shopsearch",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in entries:
        name = item["id"] + ".in"
        path = os.path.join(CASES, name)
        with open(path, "w", encoding="utf-8") as handle:
            handle.write(item["text"])
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + name,
            "out_file": "cases/" + item["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["description"],
        })
    with open(MANIFEST, "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated %d cases, max_lines=%d" % (
        len(entries), max(len(item["lines"]) for item in entries)))


if __name__ == "__main__":
    main()
