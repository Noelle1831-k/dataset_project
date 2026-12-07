"""Generate deterministic semantic-preservation cases for the loop engine."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(HERE, "cases")

INSTRUMENTS = ("drum", "bass", "keys", "lead", "pad")


def pattern(rng, steps):
    parts = []
    for _ in range(steps):
        parts.append("%d:%d" % (rng.randint(0, 127), rng.randint(1, 8)))
    return ",".join(parts)


def build_stress_scale():
    rng = random.Random(2026)
    lines = ["TEMPO 150"]
    ids = []
    for i in range(100):
        track_id = "s%03d" % i
        ids.append(track_id)
        lines.append("ADD %s %s %s" % (
            track_id, INSTRUMENTS[i % len(INSTRUMENTS)], pattern(rng, 3)))
    for i in range(150):
        track_id = ids[(i * 7) % len(ids)]
        field = ("gain", "active", "pattern", "instrument")[i % 4]
        if field == "gain":
            value = str((i * 13) % 101)
        elif field == "active":
            value = str(i % 2)
        elif field == "pattern":
            value = pattern(rng, 2)
        else:
            value = INSTRUMENTS[(i + 2) % len(INSTRUMENTS)]
        lines.append("SET %s %s %s" % (track_id, field, value))
    for i in range(100):
        lines.append("DEL %s" % ids[(i * 11) % len(ids)])
    for i in range(100):
        lines.append("LIST %s %d %s" % (
            INSTRUMENTS[i % len(INSTRUMENTS)], i % 4, ("id", "beats", "bars")[i % 3]))
    for _ in range(50):
        lines.append("STATS")
    for i in range(60):
        lines.append("UNDO %d" % (1 + (i % 5)))
    return "\n".join(lines) + "\n"


def build_stress_churn():
    rng = random.Random(2026)
    lines = ["TEMPO 96"]
    pool = []
    counter = 0
    for i in range(40):
        track_id = "c%02d" % i
        pool.append(track_id)
        lines.append("ADD %s %s %s" % (
            track_id, INSTRUMENTS[i % 5], pattern(rng, 2)))
    for step in range(500):
        op = rng.randint(0, 6)
        if op == 0 and pool:
            track_id = pool[rng.randint(0, len(pool) - 1)]
            lines.append("SET %s gain %d" % (track_id, rng.randint(0, 100)))
        elif op == 1 and pool:
            track_id = pool[rng.randint(0, len(pool) - 1)]
            lines.append("SET %s pattern %s" % (track_id, pattern(rng, 2)))
        elif op == 2 and pool:
            position = rng.randint(0, len(pool) - 1)
            lines.append("DEL %s" % pool[position])
            pool.pop(position)
        elif op == 3:
            lines.append("UNDO %d" % rng.randint(1, 3))
        elif op == 4:
            track_id = "n%03d" % counter
            counter += 1
            pool.append(track_id)
            lines.append("ADD %s %s %s" % (
                track_id, INSTRUMENTS[counter % 5], pattern(rng, 2)))
        elif op == 5:
            lines.append("LIST %s %d %s" % (
                INSTRUMENTS[step % 5], step % 3, ("bars", "id", "beats")[step % 3]))
        else:
            lines.append("STATS")
    lines.append("STATS")
    return "\n".join(lines) + "\n"


CASES = [
    ("01_smoke_basic", "smoke",
     "Create two tracks, inspect stats and listing.",
     "TEMPO 90\nADD kick drum 60:4,64:4\nADD bassline bass 40:2,43:2,47:4\nSTATS\nLIST * 0 id\nQUIT\n"),
    ("02_smoke_workflow", "smoke",
     "Add, update, deactivate, filter and undo one step.",
     "TEMPO 100\nADD padA pad 72:1,74:1,76:2\nSET padA gain 55\nSET padA active 0\nLIST * 1 bars\nUNDO 1\nSTATS\nEOF\n"),
    ("03_func_tempo", "functional",
     "Tempo boundary values, tempo undo and duration math.",
     "STATS\nTEMPO 40\nSTATS\nTEMPO 300\nSTATS\nTEMPO 120\nADD a lead 60:2\nSTATS\nUNDO 2\nSTATS\n"),
    ("04_func_add", "functional",
     "Every instrument and several pattern lengths.",
     "ADD a drum 0:1\nADD b bass 60:4,64:4\nADD c keys 72:2,74:2,76:3\nADD d lead 1:8,2:8\nADD e pad 100:4\nLIST * 0 id\nSTATS\n"),
    ("05_func_set", "functional",
     "Update gain, active, instrument and pattern fields.",
     "ADD a drum 60:4\nSET a gain 25\nSET a active 0\nSET a instrument lead\nSET a pattern 60:2,62:2,64:4\nLIST * 0 id\nSTATS\nSET a gain 100\nSET a active 1\nLIST * 0 beats\n"),
    ("06_func_delete", "functional",
     "Delete, re-create the same id, delete a missing id.",
     "ADD a drum 60:4\nADD b bass 40:2\nDEL a\nDEL ghost\nADD a keys 72:2\nLIST * 0 id\nDEL b\nSTATS\n"),
    ("07_func_undo_chain", "functional",
     "Long undo chain across add, set, delete and tempo.",
     "TEMPO 110\nADD a drum 60:2\nADD b bass 40:4\nSET b pattern 40:8\nDEL a\nUNDO 4\nLIST * 0 id\nSTATS\n"),
    ("08_func_list_filter", "functional",
     "Instrument and minimum-bar filters with empty results.",
     "ADD a drum 60:4\nADD b bass 40:2,41:2\nADD c keys 72:1\nADD d lead 1:8,2:8\nLIST drum 1 bars\nLIST * 2 beats\nLIST pad 0 id\nLIST a 0 id\n"),
    ("09_func_list_order", "functional",
     "Sort orders and tie-breaking on identical lengths.",
     "ADD z drum 60:1\nADD y bass 40:1\nADD x keys 72:1\nADD w lead 1:1\nLIST * 0 id\nLIST * 0 beats\nLIST * 0 bars\nADD v pad 2:2,3:2\nLIST * 0 bars\n"),
    ("10_func_stats", "functional",
     "Even and odd medians plus duration milliseconds.",
     "TEMPO 75\nADD a drum 60:1\nADD b bass 40:2\nADD c keys 72:3\nSTATS\nADD d lead 1:4\nSTATS\nSET b active 0\nSTATS\n"),
    ("11_edge_empty", "boundary",
     "Empty and whitespace-only input produces no output.",
     "\n   \n\t\n"),
    ("12_edge_thresholds", "boundary",
     "Exact comparison sweeps around documented limits.",
     "TEMPO 39\nTEMPO 40\nTEMPO 300\nTEMPO 301\nADD z drum 0:1\nADD y drum 127:8\nADD x drum 128:1\nADD w drum 0:0\nADD v drum 0:9\nSET z gain 0\nSET z gain 100\nSET z gain 101\nSET z gain -1\nSET z active 0\nSET z active 1\nSET z active 2\nLIST * 0 id\nLIST * 1000 bars\nLIST * 1001 id\n"),
    ("13_edge_zero_neg_extremes", "boundary",
     "Zero pitch, gain, bars and signed negative tokens.",
     "ADD z drum 0:1\nSET z gain 0\nSET z active 0\nSET z gain -5\nSET z active -1\nTEMPO -120\nTEMPO 40\nLIST * 0 id\nSTATS\nUNDO -1\nUNDO 0\nADD n bass 0:1,0:1\nSTATS\n"),
    ("14_edge_single_and_ties", "boundary",
     "Single track and lexicographic id tie-breaks.",
     "ADD A drum 60:4\nSET A gain 0\nLIST * 0 id\nADD a drum 61:4\nADD b2 drum 62:4\nLIST * 0 bars\nLIST * 0 beats\nLIST * 0 id\nDEL A\nLIST * 0 id\nSTATS\n"),
    ("15_cf_early_exits", "control_flow",
     "QUIT stops the loop before later commands.",
     "TEMPO 80\nADD a drum 60:4\nNOPE\nQUIT\nADD b bass 40:4\nSTATS\n"),
    ("16_cf_loop_continue_break", "control_flow",
     "Blank and invalid lines are skipped, undo drains the stack.",
     "\nADD a drum 60:4\n\nBADCMD\nSET a gain 10\n   \nTEMPO 130\nUNDO 10\nLIST * 0 id\nSTATS\nUNDO 1\nSTATS\n"),
    ("17_err_syntax_args", "error_handling",
     "Arity, integer, command and range errors before recovery.",
     "ADD\nADD onlyid drum\nADD extra drum 60:4 junk\nTEMPO\nTEMPO 120 130\nSET\nSET ghost gain 50\nDEL\nLIST * 0\nLIST * 0 id extra\nSTATS extra\nNOPE\nUNDO\nUNDO 0\nUNDO 1001\nSTATS\n"),
    ("18_err_domain_recovery", "error_handling",
     "Domain errors followed by successful recovery commands.",
     "ADD a synth 60:4\nADD a drum 60:4\nADD b drum 60:0\nADD c drum 60:4,\nADD !bad drum 60:4\nSET a volume 50\nSET a gain xyz\nSET a instrument guitar\nSET a pattern 60:4,64:2\nLIST guitar 0 id\nTEMPO 500\nTEMPO 130\nLIST * 0 bars\nDEL a\nDEL a\nUNDO 3\nLIST * 0 id\nSTATS\n"),
    ("19_stress_scale", "stress",
     "Six hundred deterministic commands across every operation.",
     build_stress_scale()),
    ("20_stress_adversarial_churn", "stress",
     "Interleaved add, set, delete, undo, list and stats churn.",
     build_stress_churn()),
    ("21_func_cross_state", "functional",
     "Undo restores deleted tracks and previous patterns.",
     "ADD a drum 60:2\nADD b bass 40:4\nSET b pattern 40:8\nDEL a\nUNDO 2\nLIST * 0 id\nSTATS\nUNDO 5\nLIST * 0 id\nSTATS\n"),
    ("22_edge_min_values", "boundary",
     "Minimum one-character id, pitch, beats and gain.",
     "ADD x drum 0:1\nSET x gain 0\nSET x active 0\nLIST * 0 id\nSTATS\nSET x pattern 127:8\nLIST * 0 bars\nSTATS\n"),
]


def main():
    os.makedirs(CASES_DIR, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p159_music_loop_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case_id, tag, description, text in CASES:
        in_file = "cases/%s.in" % case_id
        out_file = "cases/%s.out" % case_id
        with open(os.path.join(HERE, in_file), "w", encoding="utf-8") as handle:
            handle.write(text)
        manifest["cases"].append({
            "id": case_id,
            "tag": tag,
            "in_file": in_file,
            "out_file": out_file,
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": description,
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2, sort_keys=True)
        handle.write("\n")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
