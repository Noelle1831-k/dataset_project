"""Generate the deterministic 21-case Lyric Analyzer corpus."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASES = BASE / "cases"
RNG = random.Random(2026)


def add(case_id, tag, lines, description):
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if text:
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def lyric(count):
    pool = ["light", "night", "river", "dream", "heart", "shadow", "fire",
            "morning", "echo", "gold", "silver", "rain", "open", "road"]
    return " ".join(RNG.choice(pool) for _ in range(count))


def build_manifest():
    cases = []
    cases.append(add("01_smoke_basic", "smoke", [
        "CREATE s1 pop", "ADD s1 Hello, world!",
        "ADD s1 we will shine tonight", "SHOW s1", "REPORT s1 5", "QUIT"
    ], "Create, add two lines, list, and summarize."))
    cases.append(add("02_smoke_workflow", "smoke", [
        "CREATE songA pop", "ADD songA love is a fire",
        "ADD songA higher and higher", "SET songA 2 we rise higher",
        "SHOW songA higher", "UNDO", "SHOW songA", "REPORT songA 4"
    ], "Update, undo, filtered view, and report."))
    cases.append(add("03_func_create_add", "functional", [
        "CREATE pop1 pop", "ADD pop1 Midnight train is calling",
        "ADD pop1 I hear the whistle sound", "SHOW pop1",
        "CREATE rock2 rock", "ADD rock2 break the chain",
        "SHOW rock2", "REPORT pop1 3"
    ], "Multiple stores and append behavior."))
    cases.append(add("04_func_set_delete", "functional", [
        "CREATE edit synth", "ADD edit alpha beta gamma",
        "ADD edit second line here", "SET edit 2 replaced words now",
        "SHOW edit", "DEL edit 1", "SHOW edit", "REPORT edit 5"
    ], "In-place replacement and index renumbering after deletion."))
    cases.append(add("05_func_undo_chain", "functional", [
        "CREATE u pop", "ADD u first light", "ADD u second night",
        "SET u 1 opening light", "DEL u 2", "SHOW u", "UNDO", "SHOW u",
        "UNDO", "SHOW u", "UNDO", "SHOW u", "UNDO", "SHOW u", "UNDO", "SHOW u"
    ], "LIFO undo across add, set, delete, and create."))
    cases.append(add("06_func_show_filter", "functional", [
        "CREATE q pop", "ADD q star light star bright",
        "ADD q first star i see tonight", "ADD q wish i may wish i might",
        "ADD q starlight in your eyes", "SHOW q star", "SHOW q wish",
        "SHOW q absent"
    ], "Substring filtering over normalized lyric lines."))
    cases.append(add("07_func_report_stats", "functional", [
        "CREATE stats folk", "ADD stats one", "ADD stats two three",
        "ADD stats four five six", "ADD stats seven eight nine ten",
        "REPORT stats 5"
    ], "Averages, median, longest line, sentiment, rhyme, and ranking."))
    cases.append(add("08_func_rank_ties", "functional", [
        "CREATE ties pop", "ADD ties rain rain go away",
        "ADD ties come again another day", "ADD ties little children want to play",
        "ADD ties rain rain go away", "REPORT ties 7"
    ], "Frequency ordering with lexicographic tie breaks."))
    cases.append(add("09_func_rhyme_sentiment", "functional", [
        "CREATE rs ballad", "ADD rs I love the sunlight",
        "ADD rs we dream of hope", "ADD rs tears fall in the dark",
        "ADD rs but we rise above the pain", "REPORT rs 10", "SHOW rs love"
    ], "Rhyme classes and mixed positive-negative sentiment."))
    cases.append(add("10_func_cross_state", "functional", [
        "CREATE a pop", "CREATE b jazz", "ADD a one two three",
        "ADD b four five", "SET a 2 changed line", "DEL b 1",
        "SHOW a", "SHOW b", "UNDO", "SHOW b", "REPORT a 4", "REPORT b 2"
    ], "Interleaved state across independent songs."))

    cases.append(add("11_edge_empty", "boundary", ["", "   ", "\t", "QUIT"],
                     "Blank input produces no output."))
    cases.append(add("12_edge_thresholds", "boundary", [
        "CREATE b pop", "ADD b a b c", "REPORT b 1", "REPORT b 20",
        "ADD b d e f g h", "SET b 0 changed", "SET b 2 changed words",
        "DEL b 3", "REPORT b 0", "REPORT b 21", "SHOW b"
    ], "K and line-number threshold sweeps."))
    cases.append(add("13_edge_zero_neg_extremes", "boundary", [
        "CREATE z pop", "ADD z -1 0 +2 999999999999",
        "SET z -1 x", "DEL z +1", "REPORT z -2", "REPORT z 0",
        "REPORT z 21", "REPORT z 2147483648", "UNDO"
    ], "Zero, negative, and integer-overflow argument handling."))
    cases.append(add("14_edge_single_and_ties", "boundary", [
        "CREATE one pop", "ADD one solo", "REPORT one 20", "REPORT one 1",
        "SHOW one solo", "SHOW one xyz", "UNDO", "SHOW one"
    ], "Singleton song and one-word ranking."))

    long_loop = ["CREATE loop pop"]
    for index in range(1, 21):
        line = ("night " if index % 3 == 0 else "day ") + lyric(5)
        long_loop.append("ADD loop " + line)
    long_loop.extend(["SHOW loop night", "REPORT loop 8", "UNDO", "SHOW loop"])
    cases.append(add("15_cf_early_exits", "control_flow", [
        "BOGUS", "CREATE c pop extra", "CREATE c pop", "ADD c one two",
        "ADD c three", "SET c 3 four", "DEL c 1", "SHOW c", "UNDO"
    ], "Guard clauses and early returns before mutation."))
    cases.append(add("16_cf_loop_continue_break", "control_flow", long_loop,
                     "Many filtered iterations, break/continue-style scanning."))
    cases.append(add("17_cf_short_circuit", "control_flow", [
        "CREATE sc pop", "ADD sc alpha", "UNDO", "UNDO", "UNDO",
        "SHOW sc", "REPORT sc 2", "CREATE sc pop", "ADD sc beta",
        "DEL sc 1", "UNDO", "SHOW sc"
    ], "Short-circuit history and recovery paths."))

    cases.append(add("18_err_syntax_args", "error_handling", [
        "CREATE", "CREATE id", "ADD id", "SET id 1", "DEL id", "UNDO x",
        "SHOW", "REPORT id", "REPORT id 1 extra", "NOPE whatever",
        "CREATE good pop", "ADD good valid line", "SHOW good"
    ], "Syntax and arity errors followed by valid recovery."))
    cases.append(add("19_err_domain_recovery", "error_handling", [
        "CREATE bad!id pop", "CREATE empty pop", "REPORT empty 5",
        "ADD empty !!!", "ADD empty good", "SET empty 0 bad",
        "SET empty 2 bad", "DEL empty 0", "DEL empty 99",
        "REPORT missing 3", "SHOW missing", "SHOW empty good",
        "UNDO", "SHOW empty"
    ], "Domain errors followed by successful recovery."))

    stress = []
    counts = {}
    for number in range(1, 21):
        song_id = "s%02d" % number
        counts[song_id] = 0
        stress.append("CREATE " + song_id + " pop")
        for line_no in range(1, 21):
            stress.append("ADD " + song_id + " " + lyric(5))
            counts[song_id] += 1
    for number in range(1, 21):
        stress.append("SHOW s%02d night" % number)
    for number in range(1, 21):
        stress.append("REPORT s%02d 3" % number)
    for number in range(50):
        song_id = "s%02d" % ((number % 20) + 1)
        line_no = (number % counts[song_id]) + 1
        stress.append("SET %s %d %s" % (song_id, line_no, lyric(4)))
    for number in range(50):
        song_id = "s%02d" % ((number % 20) + 1)
        stress.append("DEL %s 1" % song_id)
        counts[song_id] -= 1
    for number in range(40):
        stress.append("SHOW s%02d dream" % ((number % 20) + 1))
    cases.append(add("20_stress_scale", "stress", stress,
                     "600 deterministic commands over twenty songs."))

    churn = []
    counts = {}
    for number in range(1, 31):
        song_id = "c%02d" % number
        counts[song_id] = 0
        churn.append("CREATE " + song_id + " pop")
        for line_no in range(10):
            churn.append("ADD " + song_id + " " + lyric(6))
            counts[song_id] += 1
    for turn in range(100):
        song_id = "c%02d" % ((turn % 30) + 1)
        action = turn % 4
        if action == 0:
            line_no = (turn % counts[song_id]) + 1
            churn.append("SET %s %d %s" % (song_id, line_no, lyric(3)))
        elif action == 1:
            churn.append("DEL %s 1" % song_id)
            counts[song_id] -= 1
        elif action == 2:
            churn.append("ADD %s %s" % (song_id, lyric(4)))
            counts[song_id] += 1
        else:
            churn.append("SHOW %s river" % song_id)
    for turn in range(50):
        churn.append("UNDO")
    for turn in range(20):
        churn.append("REPORT c%02d 4" % ((turn % 30) + 1))
    for turn in range(40):
        churn.append("SHOW c%02d" % ((turn % 30) + 1))
    cases.append(add("21_stress_adversarial_churn", "stress", churn,
                     "Interleaved add/set/delete/show then fifty undos and reports."))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p120_lyric_analyzer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (BASE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    build_manifest()
