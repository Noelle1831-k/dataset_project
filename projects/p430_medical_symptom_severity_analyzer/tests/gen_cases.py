"""Deterministic generator for the symptom analyzer semantic test suite."""

import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
SYMS = ["headache", "fever", "rash", "cough", "nausea", "fatigue"]


def write_case(case_id, tag, description, lines):
    CASES.mkdir(parents=True, exist_ok=True)
    if isinstance(lines, str):
        text = lines
    else:
        text = "\n".join(lines)
        if lines:
            text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 3000,
        "description": description,
    }


class Churn:
    def __init__(self, seed):
        self.rng = random.Random(seed)
        self.alive = {}
        self.stack = []
        self.next_id = 1
        self.day = 0
        self.lines = []

    def log(self, sym=None, sev=None, dur=None):
        self.day += 1
        if sym is None:
            sym = self.rng.choice(SYMS)
        if sev is None:
            sev = self.rng.randint(0, 10)
        if dur is None:
            dur = self.rng.randint(0, 120)
        rid = self.next_id
        self.next_id += 1
        self.alive[rid] = (sym, self.day, sev, dur)
        self.stack.append(("LOG", rid, None))
        self.lines.append("LOG %s %d %d %d" % (sym, self.day, sev, dur))
        return rid

    def update(self, rid):
        sym, day, sev, dur = self.alive[rid]
        new_sev = self.rng.randint(0, 10)
        new_dur = self.rng.randint(0, 180)
        self.stack.append(("UPDATE", rid, (sym, day, sev, dur)))
        self.alive[rid] = (sym, day, new_sev, new_dur)
        self.lines.append("UPDATE %d %d %d" % (rid, new_sev, new_dur))

    def delete(self, rid):
        old = self.alive.pop(rid)
        self.stack.append(("DELETE", rid, old))
        self.lines.append("DELETE %d" % rid)

    def undo(self):
        kind, rid, old = self.stack.pop()
        if kind == "LOG":
            self.alive.pop(rid, None)
        elif kind == "UPDATE":
            self.alive[rid] = old
        elif kind == "DELETE":
            self.alive[rid] = old
        self.lines.append("UNDO")

    def choose(self):
        return self.rng.choice(sorted(self.alive.keys()))

    def query(self):
        choice = self.rng.randint(0, 3)
        if choice == 0:
            start = max(1, self.day - self.rng.randint(5, 40))
            self.lines.append("LIST %s %d %d" % (self.rng.choice(SYMS + ["*"]), start, start + 35))
        elif choice == 1:
            self.lines.append("RANK %d %s" % (self.rng.randint(1, 8), self.rng.choice(SYMS + ["*"])))
        elif choice == 2:
            self.lines.append("STATS %s" % self.rng.choice(SYMS + ["*"]))
        else:
            self.lines.append("LIST * 1 %d" % max(1, self.day))


def build_stress(seed, target):
    churn = Churn(seed)
    for _ in range(60):
        churn.log()
    while len(churn.lines) < target - 1:
        roll = churn.rng.random()
        if roll < 0.30 and churn.alive:
            churn.update(churn.choose())
        elif roll < 0.42 and churn.alive:
            churn.delete(churn.choose())
        elif roll < 0.52 and churn.stack:
            churn.undo()
        elif roll < 0.62:
            churn.log()
        elif roll < 0.86:
            churn.query()
        else:
            churn.lines.append("")
    churn.lines.append("QUIT")
    return churn.lines


def standard_cases():
    cases = []
    cases.append(write_case(
        "01_smoke_basic", "smoke", "Two logs, a range listing, aggregate stats, and rank.",
        [
            "LOG headache 1 4 30",
            "LOG fatigue 1 2 120",
            "LIST * 1 2",
            "STATS *",
            "RANK 2",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "02_smoke_workflow", "smoke", "Create, update, delete, undo, then inspect.",
        [
            "LOG cough 2 5 40",
            "LOG fever 3 7 60",
            "UPDATE 1 6 55",
            "DELETE 2",
            "UNDO",
            "LIST * 1 4",
            "STATS *",
            "RANK 2",
        ],
    ))
    cases.append(write_case(
        "03_func_crud_lifecycle", "functional", "Full mutation lifecycle with repeated rollback.",
        [
            "LOG migraine 1 6 90",
            "LOG migraine 2 7 120",
            "UPDATE 2 5 60",
            "DELETE 1",
            "UNDO",
            "LIST migraine 1 3",
            "STATS migraine",
            "RANK 3 migraine",
            "UNDO",
            "UNDO",
            "LIST * 1 3",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "04_func_range_filter", "functional", "Symptom-specific and wildcard day windows.",
        [
            "LOG rash 5 3 10",
            "LOG rash 8 5 20",
            "LOG fever 6 7 45",
            "LOG rash 11 2 5",
            "LOG fever 9 6 30",
            "LIST rash 5 10",
            "LIST * 6 9",
            "LIST fever 1 4",
            "RANK 4 rash",
            "STATS *",
        ],
    ))
    cases.append(write_case(
        "05_func_ranking_ties", "functional", "Severity, duration, day, and id tie-breaking.",
        [
            "LOG a 10 5 30",
            "LOG b 9 5 30",
            "LOG c 8 5 45",
            "LOG d 7 5 30",
            "LOG e 6 4 90",
            "RANK 3",
            "RANK 10",
            "STATS *",
        ],
    ))
    cases.append(write_case(
        "06_func_stats_bands", "functional", "Even median and all severity bands.",
        [
            "LOG pain 1 0 0",
            "LOG pain 2 3 10",
            "LOG pain 3 4 20",
            "LOG pain 4 6 30",
            "LOG pain 5 7 40",
            "LOG pain 6 10 50",
            "STATS pain",
            "STATS *",
        ],
    ))
    cases.append(write_case(
        "07_func_undo_stack", "functional", "Nested undo pops actions in reverse order.",
        [
            "LOG x 1 3 10",
            "LOG x 2 8 20",
            "UPDATE 2 5 15",
            "LOG y 3 9 25",
            "DELETE 1",
            "UNDO",
            "UNDO",
            "UNDO",
            "LIST * 1 3",
            "STATS *",
            "RANK 2",
            "UNDO",
            "UNDO",
            "STATS *",
        ],
    ))
    cases.append(write_case(
        "08_func_cross_state", "functional", "Queries after delete and restore transitions.",
        [
            "LOG a 1 5 30",
            "LOG b 2 6 40",
            "UPDATE 1 8 50",
            "LIST * 1 2",
            "DELETE 2",
            "LIST * 1 3",
            "UNDO",
            "DELETE 1",
            "UNDO",
            "RANK 2",
            "STATS *",
        ],
    ))
    cases.append(write_case(
        "09_func_duplicate_restore", "functional", "Duplicate rejection and rollback of creates.",
        [
            "LOG ache 1 4 20",
            "LOG ache 1 9 30",
            "LOG ache 2 9 30",
            "UPDATE 99 5 5",
            "DELETE 99",
            "LOG ache 1 5 15",
            "LIST ache 1 3",
            "UNDO",
            "UNDO",
            "LIST ache 1 3",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "10_func_mixed_report", "functional", "Every command interleaved in one report.",
        [
            "LOG nausea 1 2 15",
            "LOG nausea 2 6 25",
            "LOG nausea 3 9 35",
            "LOG chills 2 4 20",
            "UPDATE 2 7 45",
            "RANK 3 nausea",
            "STATS nausea",
            "DELETE 3",
            "LIST * 1 4",
            "UNDO",
            "STATS nausea",
            "LIST nausea 2 3",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "11_edge_empty", "boundary", "Empty and whitespace-only input.",
        "\n   \n\t\r\n\n",
    ))
    cases.append(write_case(
        "12_edge_thresholds", "boundary", "Exact day, severity, and duration limits.",
        [
            "LOG t 1 0 0",
            "LOG t 10000 10 1440",
            "LOG t 2 3 600",
            "LIST t 1 1",
            "LIST t 10000 10000",
            "LIST t 1 10000",
            "RANK 2 t",
            "STATS t",
            "LOG u 10001 4 20",
            "LOG u 3 11 20",
            "LOG u 3 -1 20",
            "LOG u 3 4 1441",
            "UPDATE 1 10 1440",
            "STATS t",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "13_edge_zero_neg_extremes", "boundary", "Zero, negative, and inverted extremes.",
        [
            "LOG z 0 5 10",
            "LOG z -1 5 10",
            "UPDATE 0 5 10",
            "DELETE -1",
            "RANK 0",
            "LIST * 5 1",
            "LIST * 0 5",
            "LOG z 1 -1 10",
            "LOG z 1 11 10",
            "LOG z 1 5 -1",
            "LOG z 1 5 1441",
            "STATS z",
            "RANK 1",
            "LIST * 1 5",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "14_edge_single_and_ties", "boundary", "Single record, oversized k, and no-op update.",
        [
            "LOG s 5 8 60",
            "STATS s",
            "RANK 1",
            "RANK 99",
            "LIST s 5 5",
            "UPDATE 1 8 60",
            "UNDO",
            "STATS s",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "15_cf_early_exits", "control_flow", "Malformed QUIT guard then clean early exit.",
        [
            "LOG a 1 4 20",
            "QUIT now",
            "LOG b 2 9 30",
            "STATS *",
            "LIST * 1 2",
            "QUIT",
            "LOG c 3 1 5",
        ],
    ))
    cases.append(write_case(
        "16_cf_loop_continue_break", "control_flow", "Sparse days exercise lower-bound scans and breaks.",
        [
            "LOG p 2 4 10",
            "LOG p 4 6 20",
            "LOG p 6 8 30",
            "LOG q 8 5 25",
            "LOG p 10 7 40",
            "LOG p 12 9 50",
            "",
            "LIST p 3 9",
            "LIST p 1 12",
            "RANK 2",
            "RANK 5 p",
            "",
            "STATS p",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "17_err_syntax_args", "error_handling", "Syntax and arity errors followed by recovery.",
        [
            "BOGUS",
            "LOG",
            "LOG onlyone 1 2",
            "LOG bad! 1 3 10",
            "LOG x abc 3 10",
            "UPDATE x 5 5",
            "UPDATE 1 5",
            "DELETE",
            "DELETE abc",
            "LIST x 1",
            "LIST x abc 5",
            "RANK",
            "RANK abc",
            "STATS",
            "UNDO extra",
            "LOG ok 1 5 10",
            "LIST * 1 1",
            "STATS *",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "18_err_domain_recovery", "error_handling", "Domain errors, duplicate, and recovery mutations.",
        [
            "LOG a 1 5 10",
            "LOG a 2 2 20",
            "UPDATE 1 11 10",
            "UPDATE 1 5 -1",
            "UPDATE 1 7 30",
            "DELETE 2",
            "DELETE 2",
            "UNDO",
            "UPDATE 2 0 0",
            "LIST a 1 2",
            "RANK 2 a",
            "STATS a",
            "LOG a 2 3 3",
            "UNDO",
            "STATS a",
            "QUIT",
        ],
    ))
    cases.append(write_case(
        "19_stress_scale", "stress", "Six hundred deterministic mixed commands.",
        build_stress(43001, 600),
    ))
    cases.append(write_case(
        "20_stress_adversarial_churn", "stress", "Seven hundred interleaved mutation and query commands.",
        build_stress(43002, 700),
    ))
    return cases


def main():
    manifest = {
        "schema_version": "2.0",
        "task_id": "p430_medical_symptom_severity_analyzer",
        "default_timeout_ms": 3000,
        "float_tol": None,
        "cases": standard_cases(),
    }
    (HERE / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print("generated", len(manifest["cases"]), "cases")


if __name__ == "__main__":
    main()
