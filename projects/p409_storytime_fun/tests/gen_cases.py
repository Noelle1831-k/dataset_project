"""Deterministic generator for the Storytime Fun semantic test suite."""

import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
TAGS = ["smoke", "functional", "boundary", "control_flow", "error_handling", "stress"]


def build_cases(rng):
    cases = []

    def add(cid, tag, text, desc):
        cases.append({
            "id": cid,
            "tag": tag,
            "text": text.strip("\n") + "\n",
            "description": desc,
        })

    add("01_smoke_basic", "smoke",
        "CREATE s1 moon 3 7\n"
        "ADD s1 a1 space robot 120\n"
        "QUIZ s1 a1 2 3\n"
        "PLAY s1\n"
        "STATS s1\n",
        "create a story, add a scene, attach a quiz, play and report stats")

    add("02_smoke_workflow", "smoke",
        "CREATE s1 tide 2 5\n"
        "CREATE s2 peak 4 8\n"
        "ADD s1 a1 ocean fox 200\n"
        "ADD s1 a2 ocean fairy 350\n"
        "ADD s2 b1 castle dragon 90\n"
        "QUIZ s1 a2 4 2\n"
        "PLAY s1\n"
        "PLAY s2\n"
        "RANK 5\n"
        "FIND ocean 0\n"
        "UNDO\n"
        "RANK 2\n",
        "multi-story workflow with ranking, scanning and rollback")

    add("03_func_create_validation", "functional",
        "CREATE s1 book 1 4\n"
        "CREATE s1 other 2 5\n"
        "CREATE s2 book2 5 2\n"
        "CREATE S3 book3 1 4\n"
        "CREATE s3 good_title 0 12\n"
        "CREATE s4 t 0 13\n"
        "CREATE s5 t2 3\n",
        "duplicate ids and invalid age ranges are rejected, valid create succeeds")

    add("04_func_scene_authoring", "functional",
        "CREATE s1 tale 2 6\n"
        "ADD s1 a1 forest fox 100\n"
        "ADD s1 a2 forest bear 150\n"
        "ADD s1 a1 city robot 50\n"
        "ADD s1 a3 ocean fairy 200\n"
        "ADD s1 a4 space dragon 300\n"
        "ADD s1 a5 castle robot 400\n"
        "PLAY s1\n"
        "STATS s1\n",
        "scene insertion order, duplicate scene id, theme and character variety")

    add("05_func_quiz_rules", "functional",
        "CREATE s1 q 3 6\n"
        "ADD s1 a1 forest fox 80\n"
        "QUIZ s1 a1 2 2\n"
        "ADD s1 a2 ocean bear 120\n"
        "QUIZ s1 a2 11 2\n"
        "QUIZ s1 a2 2 6\n"
        "QUIZ s1 a2 3 4\n"
        "QUIZ s1 a2 5 1\n"
        "PLAY s1\n"
        "STATS s1\n",
        "quiz rejected below 100 words and on out-of-range values, later attach wins")

    add("06_func_edit_remove", "functional",
        "CREATE s1 ed 2 5\n"
        "ADD s1 a1 city fox 60\n"
        "ADD s1 a2 city bear 160\n"
        "EDIT s1 a1 900\n"
        "EDIT s1 zz 100\n"
        "EDIT s1 a2 0\n"
        "REMOVE s1 a2\n"
        "PLAY s1\n"
        "REMOVE s1 a1\n"
        "STATS s1\n"
        "REMOVE s1 a1\n",
        "edit word counts, remove scenes, then play an empty story")

    add("07_func_play_scoring", "functional",
        "CREATE s1 big 0 12\n"
        "ADD s1 a1 castle dragon 5000\n"
        "ADD s1 a2 castle dragon 5000\n"
        "QUIZ s1 a1 10 5\n"
        "QUIZ s1 a2 10 5\n"
        "PLAY s1\n"
        "STATS s1\n"
        "CREATE s2 tiny 0 0\n"
        "ADD s2 b1 city fox 1\n"
        "PLAY s2\n",
        "readiness clamp at 100 and minimal story scoring")

    add("08_func_rank_ties", "functional",
        "CREATE zeta t 2 4\n"
        "CREATE alpha t 2 4\n"
        "CREATE mike t 2 4\n"
        "ADD zeta a1 city fox 100\n"
        "ADD alpha a1 city fox 100\n"
        "ADD mike a1 city fox 100\n"
        "RANK 10\n"
        "ADD mike a1 city fox 400\n"
        "ADD alpha a1 city fox 900\n"
        "RANK 2\n"
        "RANK 1\n",
        "identical stories rank by ascending id, then differentiation by words")

    add("09_func_stats_median", "functional",
        "CREATE s1 m 2 6\n"
        "ADD s1 a1 forest fox 100\n"
        "ADD s1 a2 ocean bear 300\n"
        "ADD s1 a3 city robot 200\n"
        "ADD s1 a4 castle fairy 400\n"
        "STATS s1\n"
        "CREATE s2 n 2 6\n"
        "ADD s2 b1 forest fox 101\n"
        "ADD s2 b2 ocean bear 200\n"
        "ADD s2 b3 city robot 300\n"
        "STATS s2\n",
        "even count floor median and odd count median with integer mean")

    add("10_func_find_filter", "functional",
        "CREATE s1 f 2 6\n"
        "ADD s1 a1 ocean fox 100\n"
        "ADD s1 a2 ocean bear 100\n"
        "ADD s1 a3 ocean fairy 50\n"
        "CREATE s2 g 2 6\n"
        "ADD s2 b1 ocean robot 100\n"
        "ADD s2 b2 forest dragon 500\n"
        "FIND ocean 0\n"
        "FIND ocean 100\n"
        "FIND forest 5000\n"
        "FIND space 0\n",
        "theme filter with word threshold and deterministic tie ordering")

    add("11_func_undo_chain", "functional",
        "CREATE s1 u 2 5\n"
        "ADD s1 a1 forest fox 100\n"
        "ADD s1 a2 ocean bear 200\n"
        "EDIT s1 a1 300\n"
        "QUIZ s1 a2 2 2\n"
        "REMOVE s1 a2\n"
        "PLAY s1\n"
        "STATS s1\n"
        "UNDO\n"
        "UNDO\n"
        "STATS s1\n"
        "UNDO\n"
        "UNDO\n"
        "UNDO\n"
        "UNDO\n"
        "UNDO\n"
        "RANK 3\n",
        "deep undo chain restores removal, quiz, edit and creations in order")

    add("12_edge_empty", "boundary",
        "\n   \n\t\n\nQUIT\nCREATE s1 after 1 2\n",
        "blank and whitespace lines ignored, QUIT stops processing")

    add("13_edge_thresholds", "boundary",
        "CREATE s1 t 0 12\n"
        "ADD s1 a1 forest fox 99\n"
        "QUIZ s1 a1 1 1\n"
        "EDIT s1 a1 100\n"
        "QUIZ s1 a1 1 1\n"
        "ADD s1 a2 ocean bear 1\n"
        "ADD s1 a3 ocean bear 5000\n"
        "ADD s1 a4 city robot 100\n"
        "ADD s1 a5 city robot 100\n"
        "ADD s1 a6 city robot 100\n"
        "ADD s1 a7 city robot 100\n"
        "ADD s1 a8 city robot 100\n"
        "ADD s1 a9 city robot 100\n"
        "ADD s1 a10 city robot 100\n"
        "ADD s1 a11 city robot 100\n"
        "ADD s1 a12 city robot 100\n"
        "ADD s1 a13 city robot 100\n"
        "PLAY s1\n",
        "exact boundaries: age 0/12, words 1/5000, quiz gate 100, scene cap 12")

    add("14_edge_zero_neg_extremes", "boundary",
        "CREATE s1 n 0 0\n"
        "CREATE s2 n2 -1 5\n"
        "CREATE s3 n3 0 -1\n"
        "ADD s1 a1 city fox -5\n"
        "ADD s1 a2 city fox 0\n"
        "EDIT s1 a1 -100\n"
        "RANK 0\n"
        "RANK 11\n"
        "RANK -1\n"
        "FIND ocean -1\n"
        "FIND ocean 5001\n"
        "STATS nope\n"
        "STATS s1\n",
        "negative tokens, zero limits and out-of-range k are rejected safely")

    add("15_edge_single_and_ties", "boundary",
        "CREATE s1 solo 1 1\n"
        "CREATE s2 solo2 1 1\n"
        "ADD s1 a1 forest fox 100\n"
        "ADD s2 b1 forest fox 100\n"
        "PLAY s1\n"
        "STATS s1\n"
        "RANK 10\n"
        "FIND forest 100\n"
        "UNDO\n"
        "PLAY s2\n",
        "single-scene stories and exact ties across rank and find")

    add("16_cf_early_exits", "control_flow",
        "create s1 low 2 5\n"
        "ADD s1 a1 forest fox 100\n"
        "add s1 a2 ocean bear 200\n"
        "PLAY s1 extra\n"
        "PLAY\n"
        "RANK\n"
        "RANK 2 3\n"
        "STATS\n"
        "FIND ocean\n"
        "FIND bad 10\n"
        "quit extra\n"
        "CREATE s2 after 1 2\n",
        "lowercase commands, extra args, guard clauses and early quit exit")

    add("17_cf_loop_continue_break", "control_flow",
        "CREATE s1 loop 2 8\n"
        "ADD s1 a1 forest fox 100\n"
        "ADD s1 a2 ocean bear 50\n"
        "ADD s1 a3 forest robot 150\n"
        "ADD s1 a4 ocean fairy 250\n"
        "ADD s1 a5 city dragon 350\n"
        "ADD s1 a6 forest bear 450\n"
        "FIND forest 100\n"
        "FIND ocean 100\n"
        "EDIT s1 a3 30\n"
        "FIND forest 100\n"
        "STATS s1\n"
        "UNDO\n"
        "UNDO\n"
        "STATS s1\n",
        "scan loops with filter skips, alternating branches and repeated undo")

    add("18_err_syntax_args", "error_handling",
        "CREATE\n"
        "CREATE s1\n"
        "CREATE s1 title 1\n"
        "CREATE s1 title a b\n"
        "CREATE 1s title 1 2\n"
        "CREATE s1 ti!tle 1 2\n"
        "ADD s1\n"
        "ADD s1 a1 forest fox\n"
        "ADD s1 a1 jungle fox 10\n"
        "ADD s1 a1 forest unicorn 10\n"
        "ADD s1 a1 forest fox ten\n"
        "ADD s1 a1 forest fox 5001\n"
        "ADD ghost a1 forest fox 10\n"
        "EDIT s1 a1\n"
        "QUIZ s1 a1\n"
        "REMOVE s1\n"
        "REMOVE ghost a1\n"
        "UNDO\n"
        "UNDO\n"
        "CREATE ok fine 1 3\n"
        "ADD ok k1 forest fox 100\n"
        "FIND forest 100\n",
        "malformed arity, ids and numeric tokens followed by valid recovery")

    add("19_err_domain_recovery", "error_handling",
        "CREATE s1 d 2 4\n"
        "CREATE s1 d2 2 4\n"
        "ADD s1 a1 forest fox 50\n"
        "ADD s1 a1 ocean bear 100\n"
        "QUIZ s1 a1 1 1\n"
        "QUIZ s1 a2 1 1\n"
        "EDIT s1 a2 100\n"
        "REMOVE s1 a2\n"
        "REMOVE s1 a1\n"
        "UNDO\n"
        "UNDO\n"
        "PLAY s1\n"
        "STATS s1\n"
        "CREATE s2 r 1 9\n"
        "ADD s2 b1 space robot 120\n"
        "QUIZ s2 b1 4 3\n"
        "PLAY s2\n",
        "domain errors (dup, missing, quiz rule) then rollback and fresh work")

    lines = []
    for i in range(20):
        sid = "s" + str(i)
        low = rng.randint(0, 5)
        high = rng.randint(low, 12)
        lines.append("CREATE " + sid + " book" + str(i) + " " + str(low) + " " + str(high))
        for j in range(rng.randint(3, 6)):
            theme = rng.choice(["forest", "ocean", "space", "castle", "city"])
            char = rng.choice(["fox", "bear", "robot", "fairy", "dragon"])
            words = rng.randint(1, 5000)
            lines.append("ADD " + sid + " c" + str(j) + " " + theme + " " + char + " " + str(words))
        for j in range(rng.randint(0, 2)):
            lines.append("EDIT " + sid + " c" + str(j) + " " + str(rng.randint(1, 5000)))
        for j in range(rng.randint(0, 3)):
            lines.append("QUIZ " + sid + " c" + str(j) + " " + str(rng.randint(1, 10)) + " " + str(rng.randint(1, 5)))
    for _ in range(90):
        lines.append(rng.choice(["PLAY s" + str(rng.randint(0, 19)), "STATS s" + str(rng.randint(0, 19)),
                                 "FIND " + rng.choice(["forest", "ocean", "space", "castle", "city"]) + " " + str(rng.randint(0, 5000)),
                                 "RANK " + str(rng.randint(1, 10)), "UNDO"]))
    add("20_stress_scale", "stress", "\n".join(lines),
        "520+ deterministic mixed commands across twenty storybooks")

    churn = ["CREATE churn root 0 12"]
    for i in range(6):
        churn.append("ADD churn d" + str(i) + " ocean fox " + str(100 + i * 50))
    for i in range(300):
        op = rng.randint(0, 5)
        sid = "d" + str(rng.randint(0, 5))
        if op == 0:
            churn.append("ADD churn d" + str(rng.randint(0, 8)) + " " +
                         rng.choice(["forest", "ocean", "space", "castle", "city"]) + " " +
                         rng.choice(["fox", "bear", "robot", "fairy", "dragon"]) + " " + str(rng.randint(1, 5000)))
        elif op == 1:
            churn.append("EDIT churn " + sid + " " + str(rng.randint(1, 5000)))
        elif op == 2:
            churn.append("QUIZ churn " + sid + " " + str(rng.randint(1, 10)) + " " + str(rng.randint(1, 5)))
        elif op == 3:
            churn.append("REMOVE churn " + sid)
        elif op == 4:
            churn.append("UNDO")
        else:
            churn.append(rng.choice(["PLAY churn", "STATS churn", "FIND ocean 100", "RANK 5"]))
    churn.append("RANK 10")
    add("21_stress_adversarial_churn", "stress", "\n".join(churn),
        "300 interleaved add/edit/quiz/remove/undo churn steps with queries")
    return cases


def main():
    rng = random.Random(2026)
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases(rng)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p409_storytime_fun",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for case in cases:
        name = case["id"]
        path_in = os.path.join(CASES, name + ".in")
        with open(path_in, "w", encoding="utf-8") as handle:
            handle.write(case["text"])
        manifest["cases"].append({
            "id": name,
            "tag": case["tag"],
            "in_file": "cases/" + name + ".in",
            "out_file": "cases/" + name + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(cases), "cases")


if __name__ == "__main__":
    main()
