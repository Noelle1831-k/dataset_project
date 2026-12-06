"""Deterministic generator for the collage engine semantic-preservation suite."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")
RNG = random.Random(2026)


def case(cid, tag, text, desc):
    return {"id": cid, "tag": tag, "text": text, "desc": desc}


def build_basic():
    return "\n".join([
        "CANVAS 20 12",
        "ADD hero 6 5 1 1",
        "ADD side 4 4 8 2",
        "STYLE hero 2 1",
        "MOVE side 15 1 4 8",
        "LIST",
        "TOP 3",
        "STATS",
        "EXPORT",
        "UNDO 1",
        "LIST 0",
        "QUIT",
    ]) + "\n"


def build_workflow():
    return "\n".join([
        "CANVAS 30 18",
        "ADD cover 10 9 0 0",
        "ADD inset 8 6 12 1",
        "STYLE cover 1 2",
        "STYLE inset 3 1",
        "ADD footer 6 3 20 10",
        "MOVE footer 22 12 6 4",
        "REMOVE inset",
        "UNDO 1",
        "TOP 5",
        "LIST 1",
        "STATS",
        "EXPORT",
        "",
        "QUIT",
    ]) + "\n"


def build_canvas_add():
    return "\n".join([
        "CANVAS 12 8",
        "ADD a 5 4 0 0",
        "ADD b 5 4 6 0",
        "ADD c 12 3 0 5",
        "LIST",
        "STATS",
        "CANVAS 9 7",
        "LIST",
        "STATS",
        "ADD late 2 2",
        "EXPORT",
        "QUIT",
    ]) + "\n"


def build_autofit():
    return "\n".join([
        "CANVAS 13 9",
        "ADD p1 6 4",
        "ADD p2 6 4",
        "ADD p3 6 4",
        "ADD p4 5 3",
        "ADD p5 3 2",
        "LIST",
        "TOP 5",
        "ADD too 13 9",
        "ADD wide 13 1",
        "STATS",
        "EXPORT",
        "QUIT",
    ]) + "\n"


def build_move_resize():
    return "\n".join([
        "CANVAS 16 10",
        "ADD a 4 4 0 0",
        "ADD b 4 4 5 0",
        "MOVE a 0 0 8 5",
        "MOVE b 9 5 4 4",
        "LIST",
        "MOVE a 2 2 3 3",
        "MOVE b 12 0 4 10",
        "STATS",
        "MOVE a 8 0",
        "LIST",
        "EXPORT",
        "QUIT",
    ]) + "\n"


def build_style():
    return "\n".join([
        "CANVAS 24 10",
        "ADD a 5 5 0 0",
        "ADD b 5 5 6 0",
        "ADD c 5 5 12 0",
        "ADD d 5 5 18 0",
        "STYLE a 0 0",
        "STYLE b 4 1",
        "STYLE c 8 2",
        "STYLE d 1 3",
        "LIST",
        "LIST 2",
        "LIST -",
        "STATS",
        "TOP 4",
        "QUIT",
    ]) + "\n"


def build_remove_list():
    return "\n".join([
        "CANVAS 18 12",
        "ADD x1 5 4 0 0",
        "ADD x2 5 4 6 0",
        "ADD x3 5 4 12 0",
        "ADD y1 4 5 0 5",
        "ADD y2 4 5 6 5",
        "REMOVE x2",
        "LIST",
        "REMOVE nope",
        "REMOVE x1",
        "TOP 3",
        "STATS",
        "ADD x2 5 4 6 0",
        "LIST",
        "QUIT",
    ]) + "\n"


def build_undo():
    return "\n".join([
        "CANVAS 20 14",
        "ADD one 6 6 0 0",
        "ADD two 6 6 7 0",
        "ADD three 6 6 14 0",
        "STYLE two 5 3",
        "MOVE one 0 7 6 6",
        "REMOVE three",
        "STATS",
        "UNDO 1",
        "UNDO 2",
        "STATS",
        "UNDO 1",
        "UNDO 1",
        "LIST",
        "UNDO 1",
        "UNDO 9",
        "LIST",
        "QUIT",
    ]) + "\n"


def build_top_ties():
    return "\n".join([
        "CANVAS 20 12",
        "ADD d4 3 2 0 0",
        "ADD c3 2 3 4 0",
        "ADD b2 6 1 8 0",
        "ADD a1 1 6 16 0",
        "ADD e5 4 2 0 3",
        "TOP 5",
        "TOP 2",
        "TOP 40",
        "STYLE a1 0 2",
        "LIST 2",
        "STATS",
        "QUIT",
    ]) + "\n"


def build_stats_export():
    return "\n".join([
        "CANVAS 11 7",
        "ADD aa 3 3 0 0",
        "ADD bb 4 2 4 0",
        "ADD cc 2 4 9 0",
        "ADD dd 5 3 0 4",
        "STYLE aa 3 2",
        "STYLE bb 1 2",
        "STYLE cc 0 0",
        "STYLE dd 2 1",
        "STATS",
        "EXPORT",
        "TOP 4",
        "QUIT",
    ]) + "\n"


def build_empty():
    return "  \n\n\t\n   \n"


def build_thresholds():
    return "\n".join([
        "CANVAS 8 6",
        "ADD edge 8 6 0 0",
        "ADD one 1 1 0 0",
        "CANVAS 8 6",
        "ADD full 8 6",
        "ADD z 1 1 7 5",
        "MOVE full 0 0 8 7",
        "MOVE full 1 0 7 6",
        "MOVE full 0 0 8 6",
        "STYLE full 8 3",
        "STYLE full 9 3",
        "STYLE full 8 4",
        "TOP 1",
        "TOP 64",
        "TOP 65",
        "UNDO 200",
        "STATS",
        "EXPORT",
        "QUIT",
    ]) + "\n"


def build_zero_neg():
    return "\n".join([
        "CANVAS 10 10",
        "ADD a 0 1",
        "ADD b 1 0",
        "ADD c -1 1",
        "ADD d 1 1 -1 0",
        "ADD e 1 1 10 0",
        "ADD f 1 1 0 10",
        "ADD g 1 1",
        "STYLE a -1 0",
        "STYLE b 0 -1",
        "MOVE g -1 0",
        "MOVE g 0 0 0 1",
        "UNDO 0",
        "UNDO -1",
        "CANVAS 0 1",
        "CANVAS 81 1",
        "CANVAS 1 41",
        "CANVAS 1 1",
        "ADD tiny 1 1",
        "EXPORT",
        "STATS",
        "QUIT",
    ]) + "\n"


def build_single_ties():
    return "\n".join([
        "CANVAS 1 1",
        "ADD s 1 1",
        "TOP 1",
        "TOP 2",
        "LIST",
        "STATS",
        "EXPORT",
        "CANVAS 7 5",
        "ADD m 2 2 0 0",
        "ADD n 2 2 3 0",
        "ADD o 2 2 0 2",
        "ADD p 2 2 3 2",
        "TOP 9",
        "STATS",
        "EXPORT",
        "QUIT",
    ]) + "\n"


def build_capacity():
    lines = ["CANVAS 8 8"]
    for i in range(64):
        lines.append("ADD p%02d 1 1 %d %d" % (i, i % 8, i // 8))
    lines += [
        "STATS",
        "ADD over 1 1",
        "REMOVE p00",
        "ADD over 1 1 0 0",
        "STATS",
        "TOP 3",
        "UNDO 3",
        "STATS",
        "QUIT",
    ]
    return "\n".join(lines) + "\n"


def build_early_exits():
    return "\n".join([
        "STATS",
        "LIST",
        "TOP 3",
        "EXPORT",
        "UNDO 1",
        "REMOVE ghost",
        "STYLE ghost 1 1",
        "MOVE ghost 0 0",
        "ADD ghost 2 2",
        "CANVAS 6 4",
        "ADD ok 2 2 0 0",
        "UNDO 2",
        "QUIT",
        "ADD after 1 1",
        "STATS",
    ]) + "\n"


def build_loop_mixed():
    lines = ["CANVAS 12 6"]
    ids = []
    for i in range(12):
        pid = "q%02d" % i
        ids.append(pid)
        lines.append("ADD %s 2 2 %d %d" % (pid, (i % 6) * 2, (i // 6) * 2))
    for i in range(0, 12, 2):
        lines.append("STYLE %s %d %d" % (ids[i], i % 9, i % 4))
    for i in range(1, 12, 3):
        lines.append("MOVE %s %d %d" % (ids[i], (i % 5) * 2, (1 if i > 5 else 0)))
    lines += ["LIST 1", "LIST 3", "TOP 6", "STATS", "UNDO 4", "LIST", "EXPORT", "QUIT"]
    return "\n".join(lines) + "\n"


def build_err_syntax():
    return "\n".join([
        "HELLO",
        "CANVAS",
        "CANVAS 1 2 3",
        "CANVAS a b",
        "ADD",
        "ADD a 2",
        "ADD a 2 2 0",
        "ADD a 2 2 0 0 0",
        "MOVE a 1",
        "STYLE a 1",
        "STYLE a 1 2 3",
        "REMOVE",
        "REMOVE a b",
        "UNDO 1 2",
        "TOP",
        "TOP 1 2",
        "LIST 1 2",
        "EXPORT now",
        "STATS x",
        "ADD 9bad 2 2",
        "ADD _bad 2 2",
        "ADD toolongidentifier 2 2",
        "ADD ok! 2 2",
        "CANVAS 8 8",
        "ADD good 2 2 0 0",
        "LIST",
        "QUIT tail",
    ]) + "\n"


def build_err_recovery():
    return "\n".join([
        "CANVAS 10 10",
        "ADD a 3 3 0 0",
        "ADD a 3 3 4 0",
        "ADD b 3 3 0 0",
        "ADD c 9 9 2 2",
        "ADD d 1 1 20 20",
        "ADD e 1 1 -3 0",
        "MOVE a 2 2",
        "MOVE a 8 8",
        "MOVE z 0 0",
        "STYLE a 10 0",
        "STYLE a 0 9",
        "STYLE z 1 1",
        "REMOVE z",
        "UNDO 99",
        "TOP 0",
        "TOP 99",
        "LIST 7",
        "ADD f 2 2",
        "STATS",
        "UNDO 5",
        "LIST",
        "STATS",
        "ADD a 3 3 0 0",
        "TOP 4",
        "EXPORT",
        "QUIT",
    ]) + "\n"


def build_stress_scale():
    lines = ["CANVAS 40 20"]
    slots = []
    for row in range(6):
        for col in range(13):
            slots.append((col * 3, row * 3))
    for i, (x, y) in enumerate(slots):
        lines.append("ADD g%02d 2 2 %d %d" % (i, x, y))
    for i in range(len(slots)):
        lines.append("STYLE g%02d %d %d" % (i, i % 9, i % 4))
    for i in range(len(slots)):
        x = slots[i][0] + (i % 2)
        y = slots[i][1] + ((i // 2) % 2)
        lines.append("MOVE g%02d %d %d" % (i, x, y))
    idx = 0
    while idx < 160:
        mode = idx % 8
        photo = "g%02d" % ((idx * 7) % len(slots))
        if mode == 0:
            lines.append("TOP %d" % (1 + idx % 40))
        elif mode == 1:
            lines.append("LIST %d" % (idx % 4))
        elif mode == 2:
            lines.append("STATS")
        elif mode == 3:
            lines.append("EXPORT")
        elif mode == 4:
            lines.append("UNDO 1")
        elif mode == 5:
            x = slots[idx % len(slots)][0]
            y = slots[idx % len(slots)][1]
            lines.append("MOVE %s %d %d" % (photo, x, y))
        elif mode == 6:
            lines.append("STYLE %s %d %d" % (photo, (idx * 3) % 9, (idx * 5) % 4))
        else:
            lines.append("REMOVE " + photo)
            lines.append("ADD " + photo + " 2 2 " + str(slots[idx % len(slots)][0]) + " " + str(slots[idx % len(slots)][1]))
        idx += 1
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_stress_churn():
    lines = ["CANVAS 30 18"]
    lines += ["ADD base 4 4 0 0", "ADD mix 6 6 4 0", "ADD tile 5 5 11 0", "ADD band 8 4 16 0"]
    present = {"base": (4, 4), "mix": (6, 6), "tile": (5, 5), "band": (8, 4)}
    free = [(0, 5), (4, 7), (11, 6), (16, 5), (24, 0), (0, 10), (6, 11), (13, 12), (20, 10)]
    ops = ["MOVE", "STYLE", "REMOVE", "UNDO", "ADD", "LIST", "TOP", "STATS", "EXPORT"]
    counter = 0
    idx = 0
    while idx < 520:
        op = ops[RNG.randrange(0, len(ops))]
        counter += 1
        tag = "k%03d" % counter
        if op == "ADD" and len(present) < 12:
            spot = RNG.randrange(0, 21)
            w = 1 + spot % 4
            h = 1 + (spot // 4) % 3
            x = (spot * 3) % (30 - w + 1)
            y = (spot * 5) % (18 - h + 1)
            lines.append("ADD %s %d %d %d %d" % (tag, w, h, x, y))
            present[tag] = (x, y)
        elif op == "MOVE" and present:
            pid = RNG.choice(sorted(present))
            x = RNG.randrange(0, 12)
            y = RNG.randrange(0, 8)
            lines.append("MOVE %s %d %d 3 3" % (pid, x, y))
        elif op == "STYLE" and present:
            pid = RNG.choice(sorted(present))
            lines.append("STYLE %s %d %d" % (pid, RNG.randrange(0, 10), RNG.randrange(0, 5)))
        elif op == "REMOVE" and present:
            pid = RNG.choice(sorted(present))
            lines.append("REMOVE " + pid)
            del present[pid]
        elif op == "UNDO":
            lines.append("UNDO %d" % (1 + counter % 4))
        elif op == "ADD":
            lines.append("ADD dup 2 2 0 0")
        elif op == "LIST":
            lines.append("LIST %d" % (counter % 5))
        elif op == "TOP":
            lines.append("TOP %d" % (1 + counter % 8))
        elif op == "STATS":
            lines.append("STATS")
        elif op == "EXPORT":
            lines.append("EXPORT")
        idx += 1
    lines += ["QUIT"]
    return "\n".join(lines) + "\n"


def build_cross_state():
    return "\n".join([
        "CANVAS 17 13",
        "ADD k1 5 5 0 0",
        "STYLE k1 2 1",
        "ADD k2 5 5 6 0",
        "MOVE k1 0 6 5 3",
        "LIST 1",
        "ADD k3 3 3 11 8",
        "TOP 3",
        "UNDO 2",
        "LIST",
        "MOVE k2 6 4",
        "STATS",
        "EXPORT",
        "UNDO 3",
        "TOP 2",
        "STATS",
        "REMOVE k3",
        "LIST -",
        "QUIT",
    ]) + "\n"


def main():
    cases = [
        case("01_smoke_basic", "smoke", build_basic(), "canvas, add, style, move, list, top, stats"),
        case("02_smoke_workflow", "smoke", build_workflow(), "end-to-end collage workflow with undo"),
        case("03_func_canvas_and_add", "functional", build_canvas_add(), "canvas reset and explicit placement"),
        case("04_func_autofit_grid", "functional", build_autofit(), "row-major first-fit placement scan"),
        case("05_func_move_resize", "functional", build_move_resize(), "move and combined resize transitions"),
        case("06_func_style_filters", "functional", build_style(), "border/effect styling and effect filters"),
        case("07_func_remove_and_list", "functional", build_remove_list(), "removal, missing id and insertion order"),
        case("08_func_undo_chain", "functional", build_undo(), "multi-step undo restoring snapshots"),
        case("09_func_top_ties", "functional", build_top_ties(), "area ranking with identifier tie-break"),
        case("10_func_stats_export", "functional", build_stats_export(), "aggregate stats and ascii export"),
        case("11_edge_empty", "boundary", build_empty(), "empty stdin and whitespace-only lines"),
        case("12_edge_thresholds", "boundary", build_thresholds(), "exact bounds versus off-by-one limits"),
        case("13_edge_zero_neg", "boundary", build_zero_neg(), "zero, negative and oversize scalars"),
        case("14_edge_single_ties", "boundary", build_single_ties(), "single cell canvas and equal areas"),
        case("15_edge_capacity", "boundary", build_capacity(), "full 64 photo capacity and eviction"),
        case("16_cf_early_exits", "control_flow", build_early_exits(), "guard clauses before canvas startup"),
        case("17_cf_loop_mixed", "control_flow", build_loop_mixed(), "looped adds with alternating styles"),
        case("18_err_syntax", "error_handling", build_err_syntax(), "bad arity, bad ids and recovery"),
        case("19_err_domain", "error_handling", build_err_recovery(), "domain errors followed by valid commands"),
        case("20_stress_scale", "stress", build_stress_scale(), "large generated workload over 78 slots"),
        case("21_stress_churn", "stress", build_stress_churn(), "adversarial add/remove/undo churn"),
        case("22_func_cross_state", "functional", build_cross_state(), "cross-command state consistency"),
    ]
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p308_photo_collage_layout_maker",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for item in cases:
        in_name = item["id"] + ".in"
        out_name = item["id"] + ".out"
        with open(os.path.join(CASES_DIR, in_name), "w") as fh:
            fh.write(item["text"])
        manifest["cases"].append({
            "id": item["id"],
            "tag": item["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + out_name,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": item["desc"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w") as fh:
        json.dump(manifest, fh, indent=2)
        fh.write("\n")
    print("cases=%d" % len(cases))


if __name__ == "__main__":
    main()
