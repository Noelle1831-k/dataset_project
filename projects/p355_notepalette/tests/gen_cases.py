"""Deterministic semantic-preservation case generator for NotePalette (seed 2026)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES_DIR = BASE / "cases"

CASES = []

WARM = ["#FF6B35", "#F7931E", "#FDC830", "#F37335", "#FF4E50"]
COOL = ["#1E3C72", "#2A5298", "#00B4DB", "#0083B0", "#3A7BD5"]
PASTEL = ["#FAD0C4", "#FFD1FF", "#A1C4FD", "#C2E9FB", "#FBC2EB"]
NEUTRAL = ["#000000", "#FFFFFF", "#808080", "#A9A9A9", "#D3D3D3"]
HEX_SWEEP = ["#FF0000", "#FF8000", "#FFFF00", "#80FF00", "#00FF00", "#00FF80",
             "#00FFFF", "#0080FF", "#0000FF", "#8000FF", "#FF00FF", "#FF0080"]


def case(cid, tag, desc, lines):
    CASES.append({"id": cid, "tag": tag, "description": desc, "lines": list(lines)})


def pal(pid, name, cat="warm"):
    return "PALETTE %d %s %s" % (pid, name, cat)


def add(pid, hx, note="-"):
    return "ADD %d %s %s" % (pid, hx, note)


def sweep(pid, colors, note="c"):
    rows = [pal(pid, "p%d" % pid, "cool")]
    for idx, hx in enumerate(colors):
        rows.append(add(pid, hx, "%s%d" % (note, idx)))
    return rows


def build_smoke():
    case("01_smoke_basic", "smoke", "create one palette, add three colors, inspect",
         [pal(1, "aurora", "warm"), add(1, "#FF6B35", "ember"),
          add(1, "#F7C59F", "sand"), add(1, "#FFD166", "sun"),
          "SHOW 1", "STATS 1", "RANK 1"])
    case("02_smoke_workflow", "smoke", "two palettes, reorder, duplicate, undo, list",
         [pal(2, "ocean", "cool"), pal(3, "moss", "neutral"),
          add(2, "#00B4DB", "sky"), add(2, "#0083B0", "deep"),
          add(2, "#1E3C72", "night"), add(3, "#A9A9A9", "stone"),
          "MOVE 2 0 2", "DUP 2 1", "UNDO", "SHOW 2", "SHOW ALL", "RANK 2"])


def build_functional():
    case("03_func_lifecycle", "functional", "full CRUD lifecycle of a palette",
         [pal(10, "life", "pastel"), add(10, "#FAD0C4", "a"),
          add(10, "#FFD1FF", "b"), add(10, "#A1C4FD", "c"),
          "DEL 10 1", "SHOW 10", "ADD 10 #C2E9FB d", "SHOW 10",
          "MOVE 10 2 0", "DUP 10 0", "SHOW 10", "STATS 10", "UNDO 2", "SHOW 10"])
    case("04_func_layouts", "functional", "empty palette layout versus populated layout",
         [pal(11, "empty", "cool"), "SHOW 11", "STATS 11", pal(12, "full", "warm"),
          add(12, "#FF4E50", "hot"), add(12, "#FDC830", "gold"),
          "SHOW 12", "SHOW ALL", "SHOW 999", "STATS ALL"])
    reorder = [pal(13, "stack", "warm")]
    for idx, hx in enumerate(WARM):
        reorder.append(add(13, hx, "s%d" % idx))
    reorder += ["MOVE 13 0 4", "SHOW 13", "MOVE 13 4 1", "MOVE 13 1 3",
                "DUP 13 3", "DEL 13 0", "SHOW 13", "STATS 13"]
    case("05_func_reorder", "functional", "chained moves, duplicate and delete order", reorder)
    undo = [pal(14, "rewind", "neutral")]
    for idx, hx in enumerate(PASTEL):
        undo.append(add(14, hx, "u%d" % idx))
    undo += ["UNDO 1", "SHOW 14", "UNDO 3", "SHOW 14", "UNDO 2", "SHOW 14",
             "UNDO 4", "SHOW 14", "STATS 14"]
    case("06_func_undo_chain", "functional", "incremental undo replay of snapshots", undo)
    ties = [pal(21, "t1", "warm"), add(21, "#FF0000", "red"),
            pal(22, "t2", "warm"), add(22, "#FF0000", "red"),
            pal(23, "t3", "warm"), add(23, "#FF0000", "red"),
            pal(24, "rich", "cool"), add(24, "#FF0000", "red"), add(24, "#00FF00", "green"),
            "RANK 10", "RANK 1", "RANK 2"]
    case("07_func_ranking_ties", "functional", "score ties resolved by pid ascending", ties)
    agg = [pal(31, "w", "warm")] + [add(31, h, "w") for h in WARM] + \
          [pal(32, "c", "cool")] + [add(32, h, "c") for h in COOL] + \
          [pal(33, "n", "neutral")] + [add(33, h, "n") for h in NEUTRAL]
    agg += ["STATS 31", "STATS 32", "STATS 33", "STATS ALL", "SHOW ALL", "RANK 5"]
    case("08_func_aggregate", "functional", "per-palette and global aggregate statistics", agg)
    hue = [pal(34, "sweep", "cool")] + [add(34, h, "h%02d" % i)
                                        for i, h in enumerate(HEX_SWEEP)]
    hue += ["SHOW 34", "STATS 34", "ADD 34 #FFFFFF white", "ADD 34 #000000 black",
            "STATS 34", "RANK 3"]
    case("09_func_hue_buckets", "functional", "twelve hue buckets plus achromatic tail", hue)
    cross = [pal(41, "temp", "warm"), add(41, "#FF6B35", "one"), add(41, "#F7931E", "two"),
             "DEL 41 0", "DEL 41 0", "SHOW 41", "UNDO 1", "UNDO 1", "SHOW 41",
             "PALETTE 41 clone pastel", "SHOW ALL", "DEL 41 0", "STATS ALL", "UNDO 1",
             "SHOW 41", "PALETTE 42 fresh cool", "ADD 42 #00B4DB sea", "RANK 4"]
    case("10_func_cross_state", "functional", "pid reuse after full undo and cross-command state", cross)
    bucket = [pal(51, "one", "warm"), add(51, "#FF0000", "a"),
              pal(52, "many", "warm")]
    for idx, hx in enumerate(HEX_SWEEP[:6]):
        bucket.append(add(52, hx, "m%d" % idx))
    bucket += ["RANK 5", "STATS 51", "STATS 52", "STATS ALL", "DUP 52 0", "RANK 5"]
    case("22_func_bucket_diversity", "functional", "hue diversity drives ranking score", bucket)


def build_boundary():
    case("11_edge_empty", "boundary", "blank stdin lines only, then quit",
         ["", "   ", "\t", "SHOW ALL", "RANK 3", "STATS ALL", "UNDO", "QUIT"])
    case("12_edge_thresholds", "boundary", "pid and index limits, rank clamp, contrast extreme",
         [pal(1, "lo", "warm"), pal(999999, "hi", "cool"),
          "PALETTE 0 bad warm", "PALETTE 1000000 bad warm", "PALETTE 1 dup cool",
          add(1, "#000000", "dark"), add(1, "#FFFFFF", "light"),
          "DEL 1 2", "MOVE 1 0 2", "MOVE 1 2 0", "RANK 0", "RANK 99",
          "STATS 1", "STATS 999999", "SHOW 999999"])
    case("13_edge_zero_neg_extremes", "boundary", "black, white, grey, signed tokens rejected",
         [pal(61, "extreme", "neutral"), add(61, "#000000", "zero"),
          add(61, "#FFFFFF", "max"), add(61, "#808080", "mid"),
          "STATS 61", "SHOW 61", "ADD 61 #000000 -", "ADD -61 #111111 neg",
          "DEL 61 -1", "MOVE 61 -1 0", "STATS 61"])
    case("14_edge_single_and_ties", "boundary", "single color palette and single rank row",
         [pal(70, "solo", "pastel"), add(70, "#FAD0C4", "only"),
          "RANK 1", "RANK 5", "DUP 70 0", "STATS 70", "UNDO", "STATS 70", "SHOW 70"])
    case("21_edge_tokens", "boundary", "name and note length boundaries",
         [pal(80, "abcdefghij0123456789", "cool"), pal(81, "abcdefghij01234567890", "cool"),
          pal(82, "bad!name", "cool"), "ADD 80 #123456 abcdefghij0123456789abc",
          "ADD 80 #123456 abcdefghij0123456789abcd", "ADD 80 #123456 -",
          "SHOW 80", "SHOW 81"])


def build_control():
    case("15_cf_early_exits", "control_flow", "quit terminates the loop and trailing input is ignored",
         [pal(85, "halt", "warm"), add(85, "#FF6B35", "a"), "SHOW 85", "QUIT",
          "PALETTE 86 after warm", "ADD 85 #FFFFFF late", "RANK 3"])
    case("16_cf_loop_continue_break", "control_flow", "blank lines skipped, failures interleaved",
         [pal(86, "mixed", "cool"), "", "ADD 86 #00B4DB ok", "   ",
          "MOVE 86 5 0", "ADD 86 #ZZZZZZ bad", "DUP 86 0", "UNDO", "UNDO",
          "UNDO", "ADD 86 #0083B0 second", "SHOW 86", "DEL 86 0", "STATS 86"])


def build_errors():
    case("17_err_syntax_args", "error_handling", "unknown commands, arity and token type failures",
         ["BOGUS 1", "PALETTE", "PALETTE 1", "PALETTE 1 name", "PALETTE x name warm",
          "PALETTE 1 name hot", "PALETTE 1 na!me warm", "ADD", "ADD 1", "ADD 1 #12345 z",
          "ADD 1 #GGGGGG z", "ADD 1 #123456 " + "n" * 25, "DEL 1", "DEL 1 x y",
          "DEL 1 9", "MOVE 1 0", "MOVE 1 0 9", "STATS", "RANK", "SHOW 1 2"])
    case("18_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
         [pal(90, "recover", "warm"), "ADD 90 #000000 ok",
          "ADD 90 #1234567 bad", "ADD 90 #FFFFFF good", "ADD 91 #FFFFFF missing",
          "DEL 90 5", "DEL 90 1", "SHOW 90", "PALETTE 90 again warm",
          "PALETTE 91 again cool", "ADD 91 #00B4DB sea", "STATS ALL", "RANK 9"])


def build_stress():
    rng = random.Random(2026)
    cats = ["warm", "cool", "pastel", "neutral"]
    lines = []
    pids = list(range(1, 41))
    for pid in pids[:20]:
        lines.append(pal(pid, "p%d" % pid, cats[pid % 4]))
    for step in range(566):
        pid = rng.choice(pids[:20])
        op = rng.randrange(100)
        if op < 46:
            hx = "#%02X%02X%02X" % (rng.randrange(256), rng.randrange(256),
                                    rng.randrange(256))
            lines.append(add(pid, hx, "n%d" % (step % 9)))
        elif op < 60:
            lines.append("DEL %d %d" % (pid, rng.randrange(0, 5)))
        elif op < 74:
            lines.append("MOVE %d %d %d" % (pid, rng.randrange(0, 5), rng.randrange(0, 5)))
        elif op < 84:
            lines.append("DUP %d %d" % (pid, rng.randrange(0, 5)))
        elif op < 94:
            lines.append("UNDO" if rng.randrange(2) == 0 else "UNDO 3")
        else:
            lines.append("SHOW %d" % pid)
    lines += ["SHOW ALL", "RANK 10", "STATS ALL"]
    case("19_stress_scale", "stress", "566 mixed commands over 20 palettes plus summaries",
         lines)

    churn = [pal(90, "core", "pastel"), pal(91, "heat", "warm")]
    for step in range(186):
        pid = 90 + (step % 2)
        kind = rng.randrange(11)
        if kind < 4:
            hx = "#%02X%02X%02X" % (rng.randrange(256), rng.randrange(256),
                                    rng.randrange(256))
            churn.append(add(pid, hx, "k%d" % (step % 5)))
        elif kind < 7:
            churn.append("DEL %d %d" % (pid, rng.randrange(0, 6)))
        elif kind < 9:
            churn.append("MOVE %d %d %d" % (pid, rng.randrange(0, 6), rng.randrange(0, 6)))
        elif kind < 10:
            churn.append("UNDO %d" % rng.choice([1, 2, 4]))
        else:
            churn.append("SHOW %d" % pid)
    churn += ["SHOW ALL", "STATS 90", "STATS 91", "STATS ALL", "RANK 6"]
    case("20_stress_adversarial_churn", "stress", "interleaved churn with undo and queries",
         churn)


def main():
    build_smoke()
    build_functional()
    build_boundary()
    build_control()
    build_errors()
    build_stress()
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest = {"schema_version": "2.0", "task_id": "p355_notepalette",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for entry in CASES:
        text = "\n".join(entry["lines"]) + "\n"
        in_name = "cases/%s.in" % entry["id"]
        (CASES_DIR / (entry["id"] + ".in")).write_text(text, encoding="utf-8")
        manifest["cases"].append({
            "id": entry["id"], "tag": entry["tag"], "in_file": in_name,
            "out_file": "cases/%s.out" % entry["id"], "expected_exit_code": 0,
            "timeout_ms": 2000, "description": entry["description"]})
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(manifest["cases"]))


if __name__ == "__main__":
    main()
