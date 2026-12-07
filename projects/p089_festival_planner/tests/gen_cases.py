"""Deterministic generator for the 22-case semantic-preservation suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
GENRES = ["rock", "pop", "jazz", "electro", "folk", "hiphop", "classical", "metal"]
RECORDS = []


def emit(case_id, tag, text, description):
    if not text.endswith("\n"):
        text += "\n"
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def basic():
    emit("01_smoke_basic", "smoke", "\n".join([
        "INIT 20000",
        "BOOK headliner rock 4000 3200 1",
        "BOOK opener folk 900 1400 2",
        "STATE",
        "LIST",
        "QUIT",
    ]), "two bookings, state dump and slot listing")


def workflow():
    emit("02_smoke_workflow", "smoke", "\n".join([
        "INIT 50000",
        "PRICE 7500",
        "BOOK a1 pop 2500 2600 3",
        "BOOK a2 electro 3100 3400 4",
        "STEP 2",
        "TOP 2",
        "STATS",
        "QUIT",
    ]), "price, two-day run, ranking and aggregate report")


def init_reset():
    emit("03_func_init_reset", "functional", "\n".join([
        "INIT 10000",
        "BOOK old rock 1200 900 1",
        "STEP 3",
        "INIT 700",
        "STATE",
        "LIST",
        "STATS",
        "TOP 3",
        "QUIT",
    ]), "INIT clears bookings, counters and history")


def book_upsert():
    emit("04_func_book_upsert", "functional", "\n".join([
        "INIT 9000",
        "BOOK star jazz 1500 1200 5",
        "BOOK star jazz 2200 1800 6",
        "STATE",
        "LIST",
        "BOOK star metal 1000 700 6",
        "TOP 2",
        "STATS",
        "QUIT",
    ]), "update in place changes fee, draw and slot")


def cancel_refund():
    emit("05_func_cancel_refund", "functional", "\n".join([
        "INIT 1000",
        "BOOK a rock 999 500 1",
        "BOOK b pop 300 900 2",
        "STATE",
        "CANCEL a",
        "STATE",
        "CANCEL b",
        "STATE",
        "STATS",
        "QUIT",
    ]), "90 percent refund on cancellation, floor rounding")


def price_curve():
    emit("06_func_price_elasticity", "functional", "\n".join([
        "INIT 60000",
        "BOOK a1 rock 1000 3000 1",
        "BOOK a2 pop 1000 3000 2",
        "PRICE 1000",
        "STEP 1",
        "PRICE 6000",
        "STEP 1",
        "PRICE 9000",
        "STEP 1",
        "PRICE 15000",
        "STEP 1",
        "STATS",
        "QUIT",
    ]), "demand slope across four price points")


def list_filter():
    emit("07_func_list_filter", "functional", "\n".join([
        "INIT 15000",
        "BOOK r1 rock 800 900 1",
        "BOOK p1 pop 700 1100 2",
        "BOOK r2 rock 900 1300 3",
        "BOOK j1 jazz 600 700 4",
        "BOOK metal1 metal 500 500 5",
        "LIST",
        "LIST rock",
        "LIST jazz",
        "LIST classical",
        "QUIT",
    ]), "genre filtering returns only matching rows")


def top_ties():
    emit("08_func_top_tiebreak", "functional", "\n".join([
        "INIT 20000",
        "BOOK b1 rock 100 500 1",
        "BOOK a1 pop 200 1000 2",
        "BOOK c1 jazz 300 1500 3",
        "BOOK d1 folk 400 2000 4",
        "TOP 4",
        "TOP 1",
        "TOP 9",
        "QUIT",
    ]), "equal value ties break by draw desc then id asc")


def stats_report():
    emit("09_func_stats_report", "functional", "\n".join([
        "INIT 30000",
        "BOOK a1 rock 1000 100 1",
        "BOOK a2 folk 2000 200 2",
        "BOOK a3 rock 3000 300 3",
        "BOOK a4 metal 4000 400 4",
        "BOOK a5 jazz 5000 555 5",
        "STATS",
        "TOP 5",
        "QUIT",
    ]), "odd-count median and top genre by lexicographic tie")


def undo_chain():
    emit("10_func_undo_chain", "functional", "\n".join([
        "INIT 12000",
        "BOOK a rock 2000 1500 1",
        "BOOK b pop 2000 1500 2",
        "PRICE 5000",
        "STEP 2",
        "STATE",
        "UNDO",
        "STATE",
        "UNDO",
        "UNDO",
        "STATE",
        "UNDO",
        "STATE",
        "QUIT",
    ]), "repeated undo replays snapshots backwards")


def empty_input():
    emit("11_edge_empty", "boundary", "\n   \n\t\n   \t  \n", "whitespace only input exits 0 with no output")


def thresholds():
    lines = ["INIT 40000", "BOOK a1 rock 1000 4000 1", "BOOK a2 pop 1000 4000 12"]
    for price in [0, 1999, 2000, 6000, 6001, 12000, 12001, 100000]:
        lines.append("PRICE " + str(price))
        lines.append("STEP 1")
    lines.append("INIT 40000")
    for slot in [1, 2, 12, 0, 13, -1]:
        lines.append("BOOK x" + str(slot).replace("-", "n") + " rock 100 100 " + str(slot))
    lines.append("LIST")
    lines.append("QUIT")
    emit("12_edge_thresholds", "boundary", "\n".join(lines),
         "price and slot boundaries on both sides of each comparison")


def zero_neg():
    emit("13_edge_zero_neg_extremes", "boundary", "\n".join([
        "INIT 0",
        "BOOK a rock 1 1 1",
        "PRICE 0",
        "STEP 1",
        "STATE",
        "PRICE -1",
        "PRICE 100001",
        "INIT -5",
        "INIT +250",
        "BOOK b rock 0 1 2",
        "BOOK c rock 1 0 3",
        "BOOK d rock 1 5001 4",
        "BOOK e rock 99999999999 1 5",
        "BOOK f rock 1 1 6",
        "STATS",
        "QUIT",
    ]), "zero budget, zero price, negative and overflow arguments")


def single_ties():
    emit("14_edge_single_and_ties", "boundary", "\n".join([
        "INIT 1",
        "BOOK solo rock 1 1 1",
        "STATS",
        "TOP 1",
        "BOOK t1 pop 100 500 2",
        "BOOK t2 jazz 200 1000 3",
        "BOOK t3 folk 300 1500 4",
        "TOP 3",
        "LIST",
        "QUIT",
    ]), "single booking aggregates and a three-way value tie")


def capacity():
    lines = ["INIT 1000000"]
    for index in range(1, 13):
        lines.append("BOOK cap" + str(index) + " rock 100 1000 " + str(index))
    lines += ["STAND", "TOP 12", "STATE"]
    lines.append("BOOK cap13 rock 100 1000 13")
    lines.append("BOOK cap13 rock 100 1000 12")
    lines.append("BOOK cap13 rock 100 1000 1")
    lines.append("BOOK extra rock 100 1000 12")
    lines.append("CANCEL cap6")
    lines.append("BOOK extra rock 100 1000 6")
    lines.append("LIST")
    lines.append("STEP 2")
    lines.append("STATS")
    lines.append("QUIT")
    emit("15_edge_slot_capacity", "boundary", "\n".join(lines),
         "full twelve-slot table, overflow and reuse after cancel")


def early_exits():
    emit("16_cf_early_exits", "control_flow", "\n".join([
        "STATE",
        "LIST",
        "BOOK early rock 100 100 1",
        "STEP 1",
        "STATS",
        "TOP 3",
        "INIT 5000",
        "BOOK keep rock 100 100 1",
        "STATE",
        "QUIT extra",
        "STATE",
        "QUIT",
        "STATE",
    ]), "guard clauses before INIT and early QUIT termination")


def loops():
    lines = ["INIT 90000"]
    for index in range(1, 11):
        lines.append("BOOK loop" + str(index) + " " + GENRES[index % 8]
                     + " " + str(200 + index) + " " + str(300 + index * 7) + " " + str(index))
    lines += ["", "   ", "STEP 30", "STEP 31", "STEP 0", "STEP 5",
              "LIST", "TOP 12", "STATS", "QUIT"]
    emit("17_cf_loop_continue_break", "control_flow", "\n".join(lines),
         "blank-line continue, thirty-day loop and invalid day short-circuits")


def syntax_errors():
    emit("18_err_syntax_args", "error_handling", "\n".join([
        "BOGUS",
        "INIT",
        "INIT 100 200",
        "INIT abc",
        "INIT 1x0",
        "LIST",
        "INIT 5000",
        "BOOK a1",
        "BOOK a1 rock 100",
        "BOOK a1 rock 100 100",
        "BOOK a1 rock x 100 1",
        "BOOK a1 rock 100 100 1 9",
        "BOOK a1 rock 100 100 zz",
        "BOOK bad$id rock 100 100 1",
        "BOOK a1 disco 100 100 1",
        "PRICE",
        "PRICE abc",
        "STEP x",
        "UNDO extra",
        "TOP",
        "TOP 0",
        "TOP 13",
        "LIST rock pop",
        "STATS extra",
        "INIT 5000",
        "BOOK good rock 100 100 1",
        "TOP 1",
        "STATS",
        "QUIT",
    ]), "syntax and arity errors followed by a valid recovery block")


def domain_errors():
    emit("19_err_domain_recovery", "error_handling", "\n".join([
        "INIT 1000",
        "CANCEL ghost",
        "BOOK a rock 900 100 1",
        "BOOK b rock 900 200 1",
        "BOOK c rock 200 300 2",
        "BOOK d rock 500 400 3",
        "BOOK d rock 100 400 3",
        "UNDO",
        "UNDO",
        "UNDO",
        "UNDO",
        "CANCEL a",
        "CANCEL a",
        "STATE",
        "BOOK e pop 300 900 1",
        "STEP 2",
        "TOP 2",
        "STATS",
        "QUIT",
    ]), "unknown ids, occupied slots, budget limits and empty undo")


def stress_scale():
    rng = random.Random(2026)
    lines = ["INIT 4000000"]
    for index in range(1, 13):
        lines.append("BOOK art" + str(index) + " " + GENRES[index % 8]
                     + " " + str(120 + index * 37) + " " + str(900 + index * 113)
                     + " " + str(index))
    lines.append("STEP 7")
    for step in range(24):
        kind = rng.randrange(6)
        if kind == 0:
            lines.append("PRICE " + str(1000 + (step * 733) % 19000))
            lines.append("STEP 1")
        elif kind == 1:
            target = "art" + str(1 + (step * 5) % 12)
            lines.append("TOP " + str(1 + (step % 12)))
            lines.append("BOOK " + target + " " + GENRES[(step + 3) % 8]
                         + " " + str(150 + (step * 61) % 4000) + " " + str(700 + (step * 97) % 4000)
                         + " " + str(1 + (step * 7) % 12))
        elif kind == 2:
            target = "art" + str(1 + (step * 11) % 12)
            lines.append("LIST " + GENRES[step % 8])
            lines.append("CANCEL " + target)
            lines.append("UNDO")
        elif kind == 3:
            lines.append("STEP " + str(1 + step % 6))
            lines.append("STATS")
        elif kind == 4:
            target = "art" + str(1 + (step * 3) % 12)
            lines.append("BOOK " + target + " " + GENRES[(step * 2) % 8]
                         + " " + str(200 + (step * 29) % 3000) + " " + str(800 + (step * 53) % 3500)
                         + " " + str(1 + (step * 9) % 12))
        else:
            lines.append("STATE")
            lines.append("UNDO")
    for tail in range(60):
        lines.append("PRICE " + str(500 + (tail * 419) % 26000))
        lines.append("STEP 1")
        lines.append("TOP " + str(1 + tail % 12))
    lines.append("LIST")
    lines.append("STATS")
    lines.append("STATE")
    lines.append("QUIT")
    emit("20_stress_scale", "stress", "\n".join(lines),
         "six hundred deterministic mixed commands at scale")


def churn():
    rng = random.Random(2026)
    lines = ["INIT 3500000"]
    names = ["ch" + str(index) for index in range(1, 16)]
    for index, name in enumerate(names[:12], start=1):
        lines.append("BOOK " + name + " " + GENRES[index % 8] + " " + str(300 + index * 40)
                     + " " + str(600 + index * 90) + " " + str(index))
    for step in range(220):
        choice = rng.randrange(8)
        if choice < 3:
            name = names[step % 15]
            lines.append("BOOK " + name + " " + GENRES[(step * 3) % 8] + " "
                         + str(150 + (step * 47) % 2500) + " " + str(400 + (step * 83) % 4200)
                         + " " + str(1 + (step * 5) % 12))
        elif choice == 3:
            lines.append("CANCEL " + names[(step + 4) % 15])
        elif choice == 4:
            lines.append("UNDO")
        elif choice == 5:
            lines.append("PRICE " + str(2000 + (step * 613) % 16000))
            lines.append("STEP " + str(1 + step % 3))
        elif choice == 6:
            lines.append("TOP " + str(1 + step % 12))
        else:
            lines.append("LIST " + GENRES[(step * 7) % 8])
            lines.append("STATS")
    lines.append("UNDO")
    lines.append("STATE")
    lines.append("STATS")
    lines.append("QUIT")
    emit("21_stress_adversarial_churn", "stress", "\n".join(lines),
         "interleaved upserts, deletes, undo and queries under churn")


def weather_cycle():
    lines = ["INIT 80000"]
    for index in range(1, 9):
        lines.append("BOOK wx" + str(index) + " " + GENRES[index % 8] + " 500 "
                     + str(1200 + index * 100) + " " + str(index))
    lines.append("PRICE 5000")
    lines.append("STEP 14")
    lines.append("STATS")
    lines.append("TOP 8")
    lines.append("QUIT")
    emit("22_func_weather_cycle", "functional", "\n".join(lines),
         "fourteen days cross every weather and competition branch")


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    basic()
    workflow()
    init_reset()
    book_upsert()
    cancel_refund()
    price_curve()
    list_filter()
    top_ties()
    stats_report()
    undo_chain()
    empty_input()
    thresholds()
    zero_neg()
    single_ties()
    capacity()
    early_exits()
    loops()
    syntax_errors()
    domain_errors()
    stress_scale()
    churn()
    weather_cycle()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p089_festival_planner",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(RECORDS), "cases")


if __name__ == "__main__":
    main()
