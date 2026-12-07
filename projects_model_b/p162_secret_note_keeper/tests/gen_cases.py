"""Generate the deterministic Model-B case corpus and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
SEED = 7777


def render(id_, tag, description, lines):
    """Write one .in file and return its manifest record."""
    name = f"{id_}.in"
    (CASES / name).write_text("\n".join(lines) + "\n", encoding="utf-8")
    return {
        "id": id_,
        "tag": tag,
        "in_file": f"cases/{name}",
        "out_file": f"cases/{id_}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def main():
    """Create all twenty cases, covering every command and six tags."""
    CASES.mkdir(parents=True, exist_ok=True)
    cases = []
    add = lambda i, nb, t, b, p: f"ADD {i} {nb} {t} {b} {p}"
    edit = lambda i, t, b, p: f"EDIT {i} {t} {b} {p}"

    cases.append(render("01_smoke_basic", "smoke", "Add and inspect one note", [
        add(1, "personal", "Diary", "private", 40),
        "SHOW 1",
        "EXIT",
    ]))
    cases.append(render("02_smoke_workflow", "smoke", "CRUD then undo and report", [
        add(1, "work", "Plan", "launch", 30),
        add(2, "work", "Retro", "review", 70),
        edit(1, "PlanV2", "ship", 65),
        "FIND work 0 priority 10",
        "REPORT work 2",
        "DELETE 2",
        "SHOW 2",
        "UNDO 1",
        "REPORT * 10",
        "QUIT",
    ]))

    cases.append(render("03_func_add_show", "functional", "Multiple inserts and payload rendering", [
        add(1, "alpha", "First", "abcXYZ09", 12),
        add(2, "beta", "Second", "Case99", 99),
        add(3, "alpha", "Third", "zeta", 50),
        add(4, "gamma", "Fourth", "mix7", 0),
        "SHOW 1", "SHOW 2", "SHOW 3", "SHOW 4", "EXIT",
    ]))
    cases.append(render("04_func_edit_revisions", "functional", "Revision increments across two edits", [
        add(1, "work", "Draft", "one", 10),
        edit(1, "Draft2", "two", 55),
        edit(1, "Final", "three", 80),
        "SHOW 1", "FIND work 0 id 5", "REPORT work 5", "EXIT",
    ]))
    cases.append(render("05_func_delete_lookup", "functional", "Delete visibility and restoration", [
        add(1, "box", "A", "aa", 20),
        add(2, "box", "B", "bb", 60),
        add(3, "box", "C", "cc", 40),
        "DELETE 2", "SHOW 2", "FIND box 0 id 10", "UNDO 1", "SHOW 2", "EXIT",
    ]))
    cases.append(render("06_func_undo_chain", "functional", "Nested undo chain restores then removes", [
        add(1, "n1", "T1", "b1", 1),
        add(2, "n2", "T2", "b2", 2),
        add(3, "n3", "T3", "b3", 3),
        edit(1, "T1x", "b1x", 11),
        edit(2, "T2x", "b2x", 22),
        "DELETE 3", "UNDO 3", "SHOW 1", "SHOW 2", "SHOW 3",
        "UNDO 3", "FIND * 0 id 10", "REPORT * 8", "EXIT",
    ]))
    cases.append(render("07_func_find_filters", "functional", "Notebook and priority predicates", [
        add(1, "work", "R1", "x1", 10),
        add(2, "work", "R2", "x2", 60),
        add(3, "work", "R3", "x3", 60),
        add(4, "home", "R4", "x4", 100),
        add(5, "home", "R5", "x5", 0),
        add(6, "misc", "R6", "x6", 59),
        "FIND work 60 priority 3", "FIND home 0 id 8", "FIND * 60 title 10",
        "FIND misc 59 id 100", "FIND none 0 id 5", "EXIT",
    ]))
    cases.append(render("08_func_find_sorting_ties", "functional", "All sort modes and tie breakers", [
        add(7, "ties", "Beta", "b", 50),
        add(3, "ties", "Alpha", "a", 50),
        add(9, "ties", "Alpha", "a2", 50),
        add(5, "ties", "Gamma", "g", 75),
        add(1, "ties", "Delta", "d", 25),
        "FIND ties 0 id 20", "FIND ties 0 priority 20",
        "FIND ties 0 title 20", "FIND ties 0 priority 2", "EXIT",
    ]))
    cases.append(render("09_func_report_stats", "functional", "Mean and median over odd and even counts", [
        add(1, "odd", "P0", "v", 0),
        add(2, "odd", "P20", "v", 20),
        add(3, "odd", "P100", "v", 100),
        add(4, "even", "Q0", "v", 0),
        add(5, "even", "Q99", "v", 99),
        add(6, "even", "Q100", "v", 100),
        add(7, "even", "Q50", "v", 50),
        "REPORT odd 3", "REPORT even 4", "REPORT * 5", "EXIT",
    ]))
    cases.append(render("10_func_notebook_isolation", "functional", "Notebook isolation and global ranking", [
        add(1, "red", "One", "r1", 10),
        add(2, "blue", "Two", "b2", 80),
        add(3, "red", "Three", "r3", 70),
        add(4, "green", "Four", "g4", 40),
        edit(3, "ThreeX", "r3x", 90),
        "REPORT red 10", "REPORT blue 10", "REPORT green 10",
        "FIND red 0 priority 10", "FIND blue 0 title 10", "EXIT",
    ]))

    cases.append(render("11_edge_empty", "boundary", "Empty state, blank lines and empty undo", [
        "", "   ", "FIND * 0 id 10", "REPORT * 10", "SHOW 1",
        "UNDO 1", "EXIT",
    ]))
    cases.append(render("12_edge_thresholds", "boundary", "Exact priority threshold sweeps", [
        add(1, "n", "P0", "v", 0), add(2, "n", "P29", "v", 29),
        add(3, "n", "P30", "v", 30), add(4, "n", "P31", "v", 31),
        add(5, "n", "P59", "v", 59), add(6, "n", "P60", "v", 60),
        add(7, "n", "P61", "v", 61), add(8, "n", "P99", "v", 99),
        add(9, "n", "P100", "v", 100),
        "FIND n 0 id 100", "FIND n 30 id 100", "FIND n 60 id 100",
        "FIND n 100 id 100", "REPORT n 3", "EXIT",
    ]))
    cases.append(render("13_edge_zero_neg_extremes", "boundary", "Zero, negatives, extremes and range guards", [
        add(99999999, "max", "Extreme", "edge", 0),
        add(1, "max", "Zero", "z", 100),
        add(0, "bad", "ZeroId", "z", 50), add(-5, "bad", "NegId", "z", 50),
        edit(1, "Zero", "z", 101), "FIND max 0 id 1", "FIND max 0 id 100",
        "FIND max 100 id 100", "REPORT max 100", "EXIT",
    ]))
    cases.append(render("14_edge_single_and_ties", "boundary", "Single note lifecycle and repeated keys", [
        add(4, "solo", "Only", "s", 50),
        "SHOW 4", "REPORT solo 1", "UNDO 1", "REPORT solo 1",
        add(1, "pair", "Same", "a", 50), add(2, "pair", "Same", "b", 50),
        "FIND pair 0 priority 2", "FIND pair 0 title 2", "EXIT",
    ]))

    cases.append(render("15_cf_early_exits", "control_flow", "Malformed exit, early stop and ignored tail", [
        "EXIT extra", "BOGUS", add(1, "flow", "Before", "ok", 25),
        "FIND flow 0 id 1", "QUIT", "ADD 2 flow After no 50",
    ]))
    cases.append(render("16_cf_loop_continue_break", "control_flow", "Repeated guards, filtered loops and limits", [
        add(1, "a", "One", "a", 0), add(2, "b", "Two", "b", 10),
        add(3, "a", "Three", "a", 20), add(4, "c", "Four", "c", 30),
        add(5, "a", "Five", "a", 40), add(6, "b", "Six", "b", 50),
        "UNDO 1000", "FIND a 20 id 2", "FIND b 0 priority 1",
        "FIND zz 0 id 5", "UNDO 2", "REPORT a 4", "REPORT * 100",
        "FIND * 40 title 3", "EXIT",
    ]))

    cases.append(render("17_err_syntax_args", "error_handling", "Bad commands, arity, numbers and selectors", [
        "NOPE", "ADD", "ADD 1 only", "ADD 1 nb t b x",
        "ADD 1 nb t b 50 extra", "EDIT 1 t b", "DELETE",
        "SHOW one", "FIND nb zero id 3", "FIND nb 0 name 3",
        "FIND nb 0 id zero", "REPORT nb 0", "UNDO -1",
        add(7, "good", "Recover", "yes", 50), "SHOW 7", "EXIT",
    ]))
    cases.append(render("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery", [
        add(1, "r", "A", "a", 50), add(1, "r", "Dup", "d", 50),
        "EDIT 99 X y 20", "DELETE 99", "SHOW 99", "UNDO 1",
        add(2, "r", "B", "b", 20), edit(2, "B2", "b2", 101),
        edit(2, "B3", "b3", 20), "DELETE 2", "UNDO 2",
        "SHOW 1", "SHOW 2", "REPORT r 5", "EXIT",
    ]))

    stress = [add(i, f"nb{i % 7}", f"Seed{i}", f"seed{i}", (i * 17) % 101) for i in range(1, 11)]
    rng = random.Random(SEED)
    live = list(range(1, 11))
    next_id = 11
    notebooks = ("work", "home", "ideas", "journal", "archive", "misc", "vault")
    body_lines = 0
    while body_lines < 610:
        roll = rng.randrange(100)
        if roll < 58 or not live:
            stress.append(add(next_id, notebooks[rng.randrange(7)],
                              f"Note{next_id}", f"data{next_id}",
                              rng.randrange(101)))
            live.append(next_id)
            next_id += 1
        elif roll < 70:
            target = live[rng.randrange(len(live))]
            stress.append(edit(target, f"Edit{target}{body_lines}",
                               f"text{body_lines}", rng.randrange(101)))
        elif roll < 78:
            target = live.pop(rng.randrange(len(live)))
            stress.append(f"DELETE {target}")
        elif roll < 90:
            stress.append(f"FIND {notebooks[rng.randrange(7)]} {rng.randrange(101)} "
                          f"{('id', 'priority', 'title')[rng.randrange(3)]} {rng.randrange(1, 31)}")
        elif roll < 95:
            stress.append(f"REPORT {notebooks[rng.randrange(7)]} {rng.randrange(1, 21)}")
        elif roll < 99 and live:
            stress.append(f"SHOW {live[rng.randrange(len(live))]}")
        else:
            stress.append(f"UNDO {rng.randrange(1, 8)}")
        body_lines += 1
    stress.append("EXIT")
    cases.append(render("19_stress_scale", "stress", "610 randomized stateful commands", stress))

    churn = []
    for cycle in range(30):
        base = cycle * 2 + 1
        notebook = ("audit", "ledger", "vault")[cycle % 3]
        churn.append(add(base, notebook, f"Open{base}", f"alpha{cycle}", (cycle * 7) % 101))
        churn.append(add(base + 1, notebook, f"Zero{base}", f"omega{cycle}", (cycle * 11) % 101))
        churn.append(edit(base, f"Reopen{base}", f"revised{cycle}", (cycle * 13) % 101))
        churn.append(f"DELETE {base + 1}")
        churn.append(f"FIND {notebook} 0 priority 5")
        churn.append(f"SHOW {base}")
        churn.append("UNDO 2")
        churn.append(f"REPORT {notebook} 3")
    churn.append("EXIT")
    cases.append(render("20_stress_adversarial_churn", "stress", "Interleaved create/edit/remove/undo/query cycles", churn))

    manifest = {
        "schema_version": "2.0",
        "task_id": "p162_secret_note_keeper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print(f"generated {len(cases)} cases")


if __name__ == "__main__":
    main()
