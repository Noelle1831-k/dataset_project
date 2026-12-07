"""Generate deterministic NotebookMind semantic-preservation cases."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
KINDS = ["idea", "map", "flow", "diagram"]
COLORS = ["red", "blue", "green", "amber", "coral", "navy", "teal", "gold"]


def add_case(case_id, tag, text, description):
    CASES.mkdir(parents=True, exist_ok=True)
    (CASES / (case_id + ".in")).write_text(text.rstrip() + "\n", encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 3000 if tag == "stress" else 2000,
        "description": description,
    }


def stress_scale(rng):
    lines = []
    active = []
    for offset in range(180):
        idea_id = 2000 + offset
        page = rng.randint(1, 12)
        kind = KINDS[rng.randrange(4)]
        color = COLORS[rng.randrange(len(COLORS))]
        label = "n%d" % idea_id
        weight = rng.randint(1, 100)
        lines.append("CREATE %d %d %s %s %s %d" % (idea_id, page, kind, color, label, weight))
        active.append(idea_id)
    for _ in range(180):
        idea_id = active[rng.randrange(len(active))]
        field = ["page", "kind", "color", "label", "weight"][rng.randrange(5)]
        if field == "page":
            value = str(rng.randint(1, 12))
        elif field == "kind":
            value = KINDS[rng.randrange(4)]
        elif field == "color":
            value = COLORS[rng.randrange(len(COLORS))]
        elif field == "label":
            value = "u%d" % rng.randint(1, 999)
        else:
            value = str(rng.randint(1, 100))
        lines.append("UPDATE %d %s %s" % (idea_id, field, value))
    for _ in range(120):
        left = active[rng.randrange(len(active))]
        right = active[rng.randrange(len(active))]
        if left == right:
            right = active[(active.index(left) + 1) % len(active)]
        lines.append("LINK %d %d %d" % (left, right, rng.randint(1, 9)))
    for _ in range(40):
        idea_id = active.pop(rng.randrange(len(active)))
        lines.append("DELETE %d" % idea_id)
    for _ in range(80):
        choice = rng.randrange(3)
        page = rng.randint(1, 12)
        if choice == 0:
            kind = "*" if rng.random() < 0.5 else KINDS[rng.randrange(4)]
            lines.append("RANK %d %d %s" % (page, rng.randint(1, 20), kind))
        elif choice == 1:
            lines.append("FIND %d %s" % (page, COLORS[rng.randrange(len(COLORS))]))
        else:
            lines.append("STATS %s" % ("*" if rng.random() < 0.25 else str(page)))
    lines.extend(["STATS *", "RANK 1 10 *", "QUIT"])
    return "\n".join(lines)


def stress_churn(rng):
    lines = []
    active = []
    seen = set()
    next_id = 3000
    for _ in range(120):
        kind = KINDS[rng.randrange(4)]
        page = rng.randint(1, 15)
        lines.append("CREATE %d %d %s %s c%d %d" % (
            next_id, page, kind, COLORS[rng.randrange(len(COLORS))],
            next_id, rng.randint(1, 100)))
        active.append(next_id)
        seen.add(next_id)
        next_id += 1
    for _ in range(400):
        action = rng.randrange(7)
        if action == 0 and len(active) < 150:
            lines.append("CREATE %d %d %s %s c%d %d" % (
                next_id, rng.randint(1, 15), KINDS[rng.randrange(4)],
                COLORS[rng.randrange(len(COLORS))], next_id, rng.randint(1, 100)))
            active.append(next_id)
            seen.add(next_id)
            next_id += 1
        elif action == 1 and active:
            idea_id = active[rng.randrange(len(active))]
            field = ["page", "kind", "color", "label", "weight"][rng.randrange(5)]
            if field == "page":
                value = str(rng.randint(1, 15))
            elif field == "kind":
                value = KINDS[rng.randrange(4)]
            elif field == "color":
                value = COLORS[rng.randrange(len(COLORS))]
            elif field == "label":
                value = "z%d" % rng.randint(1, 999)
            else:
                value = str(rng.randint(1, 100))
            lines.append("UPDATE %d %s %s" % (idea_id, field, value))
        elif action == 2 and len(active) >= 2:
            left = active[rng.randrange(len(active))]
            right = active[rng.randrange(len(active))]
            if left == right:
                right = active[(active.index(left) + 1) % len(active)]
            lines.append("LINK %d %d %d" % (left, right, rng.randint(1, 9)))
        elif action == 3 and len(active) > 8:
            pos = rng.randrange(len(active))
            idea_id = active.pop(pos)
            lines.append("DELETE %d" % idea_id)
        elif action == 4:
            lines.append("UNDO")
        elif action == 5:
            lines.append("RANK %d %d %s" % (
                rng.randint(1, 15), rng.randint(1, 10),
                "*" if rng.random() < 0.5 else KINDS[rng.randrange(4)]))
        else:
            lines.append("STATS %s" % ("*" if rng.random() < 0.3 else str(rng.randint(1, 15))))
    lines.extend(["FIND 3 red", "UNDO", "STATS *", "QUIT"])
    return "\n".join(lines)


def main():
    rng = random.Random(2026)
    cases = []
    cases.append(add_case("01_smoke_basic", "smoke",
        "CREATE 1 1 idea amber alpha 10\nCREATE 2 1 map blue beta 20\n"
        "CREATE 3 1 flow green gamma 30\nRANK 1 3 *\nSTATS 1\nFIND 1 a",
        "Basic creation, ranking, aggregate and substring lookup."))
    cases.append(add_case("02_smoke_workflow", "smoke",
        "CREATE 10 2 idea coral launch 40\nCREATE 11 2 map teal budget 25\n"
        "LINK 10 11 5\nRANK 2 2 *\nUPDATE 11 weight 60\nRANK 2 2 *\n"
        "UNDO\nSTATS 2",
        "Link weighting, update, undo and statistics workflow."))
    cases.append(add_case("03_func_create_update", "functional",
        "CREATE 101 3 idea red root 12\nCREATE 102 3 map blue plan 35\n"
        "CREATE 103 4 flow green flow 50\nUPDATE 101 page 3\n"
        "UPDATE 102 label roadmap\nUPDATE 102 weight 60\n"
        "UPDATE 103 kind diagram\nRANK 3 5 *\nSTATS 3\nSTATS 4",
        "Every mutable field plus page-local ranking."))
    cases.append(add_case("04_func_delete_undo", "functional",
        "CREATE 201 5 idea gold node 44\nCREATE 202 5 map navy twin 18\n"
        "LINK 201 202 4\nDELETE 201\nRANK 5 5 *\nSTATS 5\n"
        "UNDO\nRANK 5 5 *\nSTATS 5\nUNDO\nSTATS 5",
        "Delete deactivates graph edges; undo restores idea and linkage."))
    cases.append(add_case("05_func_link_rank", "functional",
        "CREATE 301 7 idea red alpha 10\nCREATE 302 7 map blue beta 20\n"
        "CREATE 303 7 flow green gamma 30\nCREATE 304 7 diagram amber delta 40\n"
        "LINK 301 302 9\nLINK 303 302 8\nLINK 301 303 2\nLINK 304 301 5\n"
        "RANK 7 10 *\nLINK 304 303 7\nRANK 7 3 map",
        "Weighted inbound link scores and kind filtering."))
    cases.append(add_case("06_func_find", "functional",
        "CREATE 401 8 idea amber alpha 15\nCREATE 402 8 map blue beta 25\n"
        "CREATE 403 9 flow green gamma 35\nCREATE 404 8 diagram coral delta 45\n"
        "FIND 8 a\nFIND 8 b\nFIND 8 delta\nFIND 8 zzz",
        "Case-sensitive substring search over label, color and kind."))
    cases.append(add_case("07_func_stats", "functional",
        "CREATE 501 10 idea red one 7\nCREATE 502 10 map blue two 13\n"
        "CREATE 503 10 flow red three 21\nCREATE 504 10 diagram green four 34\n"
        "CREATE 505 11 idea blue five 2\nSTATS 10\nSTATS *\nSTATS 11",
        "Aggregate means, lower median, extrema, colors and kinds."))
    cases.append(add_case("08_func_cross_command", "functional",
        "CREATE 601 12 idea red x 10\nCREATE 602 12 map blue y 20\n"
        "LINK 601 602 3\nUPDATE 601 page 13\nRANK 12 5 *\nRANK 13 5 *\n"
        "STATS 12\nSTATS 13\nUNDO\nSTATS 13",
        "Cross-page links and page mutation followed by rollback."))
    cases.append(add_case("09_func_rank_ties", "functional",
        "CREATE 701 14 idea red aaa 30\nCREATE 702 14 map blue bbb 30\n"
        "CREATE 703 14 flow green ccc 30\nCREATE 704 14 diagram amber ddd 10\n"
        "LINK 701 704 9\nRANK 14 4 *\nRANK 14 2 *\nRANK 14 5 idea",
        "Equal-score tie break by ascending id and top-k truncation."))
    cases.append(add_case("10_func_undo_chain", "functional",
        "CREATE 801 15 idea red one 5\nCREATE 802 15 map blue two 6\n"
        "UPDATE 801 weight 50\nLINK 801 802 8\nDELETE 802\n"
        "RANK 15 5 *\nUNDO\nUNDO\nUNDO\nUNDO\nSTATS 15",
        "Full inverse replay of create, update, link and delete."))
    cases.append(add_case("11_edge_empty", "boundary", " \n\t\n\n   \n",
        "Whitespace-only stdin exits cleanly with no records."))
    cases.append(add_case("12_edge_thresholds", "boundary",
        "CREATE 1 1 idea red low 1\nCREATE 2 999 diagram blue high 100\n"
        "LINK 1 2 1\nLINK 2 1 9\nRANK 999 1 *\nRANK 1 50 *\nSTATS 1\n"
        "CREATE 3 0 idea red bad 5\nCREATE 4 1 idea red bad 0\n"
        "CREATE 5 1 idea red bad 101\nLINK 1 2 0\nLINK 1 2 10\n"
        "UPDATE 1 weight 100\nUPDATE 2 weight 1\nRANK 1 2 *\nSTATS *",
        "Exact lower and upper domain thresholds, with invalid neighbours."))
    cases.append(add_case("13_edge_zero_neg_extremes", "boundary",
        "CREATE -5 1 idea red neg 10\nCREATE 0 1 idea red zero 10\n"
        "CREATE 7 1 idea red seven 10\nCREATE 8 1 idea red eight 10\n"
        "CREATE +9 1 idea red nine 10\nCREATE 10 -1 idea red bad 10\n"
        "CREATE 11 1 nope red bad 10\nCREATE 12 1 idea red bad -1\n"
        "UPDATE 8 weight -5\nUPDATE 8 page 0\nLINK 7 8 0\nLINK 7 7 5\n"
        "RANK 1 10 *\nSTATS 1",
        "Signed zero and negative inputs are rejected without state loss."))
    cases.append(add_case("14_edge_single_and_ties", "boundary",
        "CREATE 21 20 idea red only 9\nRANK 20 5 *\nSTATS 20\n"
        "CREATE 22 20 map red twin 9\nCREATE 23 20 flow red twin 9\n"
        "LINK 21 22 3\nLINK 21 23 3\nRANK 20 5 *\nSTATS 20",
        "Single-record aggregates and exact multi-record score ties."))
    cases.append(add_case("15_cf_early_exits", "control_flow",
        "BOGUS one\nCREATE 31 30 idea red first 10\nCREATE\n"
        "UPDATE 31 nope x\nCREATE 31 30 idea red dup 10\n"
        "QUIT trailing ignored\nCREATE 32 30 map blue never 20",
        "Guard exits, malformed early returns and QUIT short circuit."))
    cases.append(add_case("16_cf_loop_continue_break", "control_flow",
        "\nCREATE 41 31 idea red aa 1\n\nBADCMD\nCREATE 42 31 map blue bb 2\n"
        "CREATE 41 31 map blue dup 3\nLINK 41 42 4\nLINK 41 41 2\n"
        "UPDATE 42 weight 8\nRANK 31 9 *\nSTATS 31\nFIND 31 b",
        "Blank-line continuation, duplicate guard and self-link rejection."))
    cases.append(add_case("17_err_syntax_args", "error_handling",
        "CREATE\nCREATE 1\nCREATE 1 1 idea\nCREATE x 1 idea red label 4\n"
        "CREATE 1 1 idea red label\nUPDATE\nUPDATE 2 weight\nDELETE\n"
        "DELETE x\nLINK\nLINK 1\nLINK 1 2 x\nUNDO x\nRANK\nRANK 1\n"
        "RANK 1 2 nope\nFIND\nFIND 1\nSTATS\nSTATS nope\n"
        "CREATE 5 1 idea red good 4\nSTATS 1",
        "Every command's arity/type validation followed by recovery."))
    cases.append(add_case("18_err_domain_recovery", "error_handling",
        "CREATE 1 1 idea red good 5\nCREATE 1 1 map blue dup 6\n"
        "UPDATE 77 weight 5\nUPDATE 1 weight 0\nUPDATE 1 color bad!\n"
        "DELETE 77\nLINK 1 1 5\nLINK 1 99 5\nCREATE 2 1 map blue second 10\n"
        "LINK 1 2 9\nUPDATE 2 label changed\nDELETE 2\nUNDO\n"
        "RANK 1 4 *\nUNDO\nUNDO\nSTATS 1",
        "Domain and missing-id errors followed by valid recovery and undo."))
    cases.append(add_case("19_stress_scale", "stress", stress_scale(rng),
        "Six hundred deterministic CRUD/link/query operations at scale."))
    cases.append(add_case("20_stress_adversarial_churn", "stress", stress_churn(rng),
        "Interleaved creates, updates, links, deletes, undos and scans."))
    cases.append(add_case("21_edge_whitespace", "boundary",
        "   CREATE   91   40 idea   red   spaced   7   \n"
        "\tCREATE\t92\t40\tmap\tblue\tsecond\t8\n"
        "create 93 40 flow green third 9\nFIND 40 red\nRANK 40 2 *\nSTATS 40",
        "Tabs, repeated spaces, lowercase command and substring search."))
    cases.append(add_case("22_cf_alternating", "control_flow",
        "CREATE 101 41 idea red low 10\nCREATE 102 41 idea blue high 90\n"
        "UPDATE 101 weight 50\nUPDATE 102 kind map\nRANK 41 5 idea\n"
        "RANK 41 5 map\nDELETE 101\nUNDO\nDELETE 102\nRANK 41 5 *\n"
        "UNDO\nUPDATE 102 weight 5\nRANK 41 5 *\nSTATS 41",
        "Alternating branch outcomes across filters, deletes and undo."))
    manifest = {
        "schema_version": "2.0",
        "task_id": "p325_notebookmind",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated %d cases" % len(cases))


if __name__ == "__main__":
    main()
