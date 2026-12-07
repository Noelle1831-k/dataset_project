"""Deterministic semantic-preservation case generator (fixed seed 2026)."""

import json
import random
from pathlib import Path

BASE = Path(__file__).resolve().parent
CASE_DIR = BASE / "cases"


def elapsed_at(modules, loc, complexity, team):
    compile_ms = loc * complexity // 50 + modules * 180 + 400
    link_ms = modules * 220 + (loc // 100) * 30 + 150
    test_ms = loc * complexity // 120 + modules * 70 + 200
    return (compile_ms + link_ms + test_ms + team - 1) // team


def locate_elapsed(target):
    """Find modest fields whose exact integer estimate equals target."""
    for modules in range(0, 20):
        low, high = 0, 2_000_000
        while low < high:
            mid = (low + high) // 2
            if elapsed_at(modules, mid, 1, 1) >= target:
                high = mid
            else:
                low = mid + 1
        start = max(0, low - 80)
        for loc in range(start, low + 100):
            if elapsed_at(modules, loc, 1, 1) == target:
                return modules, loc
    return 0, 0


class Builder:
    def __init__(self):
        self.cases = []

    def add(self, case_id, tag, description, lines):
        CASE_DIR.mkdir(parents=True, exist_ok=True)
        body = "\n".join(lines)
        if body:
            body += "\n"
        (CASE_DIR / (case_id + ".in")).write_text(body, encoding="utf-8")
        self.cases.append(
            {
                "id": case_id,
                "tag": tag,
                "in_file": "cases/" + case_id + ".in",
                "out_file": "cases/" + case_id + ".out",
                "expected_exit_code": 0,
                "timeout_ms": 2000,
                "description": description,
            }
        )

    def manifest(self):
        payload = {
            "schema_version": "2.0",
            "task_id": "p079_build_time_estimator",
            "default_timeout_ms": 2000,
            "float_tol": None,
            "cases": self.cases,
        }
        (BASE / "manifest.json").write_text(
            json.dumps(payload, indent=2) + "\n", encoding="utf-8"
        )


def stress_scale(rng):
    lines = []
    live = []
    serial = 0
    while len(lines) < 620:
        phase = len(lines) % 10
        if not live or phase < 2:
            ident = "s{:03d}".format(serial)
            serial += 1
            lines.append(
                "ADD {} {} {} {} {}".format(
                    ident,
                    rng.randint(0, 60),
                    rng.randint(0, 250000),
                    rng.randint(1, 100),
                    rng.randint(1, 12),
                )
            )
            live.append(ident)
        elif phase < 5:
            lines.append("SET {} {} {}".format(rng.choice(live), rng.choice(
                ["modules", "loc", "complexity", "team"]), rng.randint(1, 300)))
        elif phase == 5:
            if rng.random() < 0.6:
                lines.append("EST " + rng.choice(live))
            else:
                lines.append("RANK {} {}".format(rng.randint(1000, 250000), rng.randint(0, 12)))
        elif phase == 6:
            lines.append("STATS")
        elif phase == 7:
            burden = rng.choice(live)
            lines.append("DEL " + burden)
            live.remove(burden)
        elif phase == 8:
            lines.append("UNDO")
        else:
            lines.append("RANK {} {}".format(rng.randint(1, 50000), rng.randint(0, 8)))
    lines.append("QUIT")
    return lines


def stress_churn(rng):
    lines = []
    live = []
    for i in range(18):
        ident = "c{:02d}".format(i)
        lines.append("ADD {} {} {} {} {}".format(
            ident, rng.randint(0, 30), rng.randint(0, 90000),
            rng.randint(1, 60), rng.randint(1, 8)))
        live.append(ident)
    while len(lines) < 400:
        mode = rng.randrange(6)
        if mode == 0:
            ident = "n{:03d}".format(len(lines))
            lines.append("ADD {} {} {} {} {}".format(
                ident, rng.randint(0, 12), rng.randint(0, 40000),
                rng.randint(1, 40), rng.randint(1, 6)))
            live.append(ident)
        elif mode == 1 and live:
            lines.append("SET {} {} {}".format(
                rng.choice(live), rng.choice(["modules", "loc", "complexity", "team"]),
                rng.randint(1, 200)))
        elif mode == 2:
            lines.append("STATS")
        elif mode == 3:
            lines.append("RANK {} {}".format(rng.randint(100, 120000), rng.randint(0, 9)))
        elif mode == 4 and live:
            victim = rng.choice(live)
            lines.append("DEL " + victim)
            live.remove(victim)
        else:
            lines.append("UNDO")
        if len(lines) % 17 == 0:
            lines.append("EST " + rng.choice(live))
    lines.append("QUIT")
    return lines


def main():
    rng = random.Random(2026)
    b = Builder()
    b.add("01_smoke_basic", "smoke", "Basic add, estimate, stats, and rank", [
        "ADD alpha 2 1200 5 2", "ADD beta 0 0 1 1", "EST alpha", "EST beta",
        "STATS", "RANK 1000000 2"])
    b.add("02_smoke_workflow", "smoke", "CRUD workflow with delete, undo, and rank", [
        "ADD core 4 8000 10 3", "SET core team 6", "EST core", "ADD ui 2 3000 4 2",
        "EST ui", "DEL ui", "UNDO", "STATS", "RANK 100000 5"])
    b.add("03_func_add_est", "functional", "Creation and all estimate components", [
        "ADD small 0 10 1 1", "ADD mid 12 48000 25 4", "ADD large 90 900000 80 16",
        "EST small", "EST mid", "EST large"])
    b.add("04_func_set_domains", "functional", "Every mutable field and extreme valid values", [
        "ADD p 1 100 2 2", "SET p modules 10000", "SET p loc 100000000",
        "SET p complexity 100", "SET p team 256", "EST p", "SET p modules 0",
        "SET p loc 0", "SET p complexity 1", "SET p team 1", "EST p", "STATS"])
    b.add("05_func_del_undo", "functional", "Delete followed by inverse replay", [
        "ADD gone 3 9000 7 3", "ADD stay 2 3000 6 2", "EST gone", "DEL gone",
        "EST gone", "UNDO", "EST gone", "DEL stay", "UNDO", "STATS", "RANK 500000 9"])
    b.add("06_func_rank_filter", "functional", "Inclusive threshold filtering and top-k", [
        "ADD a 0 0 1 1", "ADD b 1 1000 2 1", "ADD c 2 5000 5 2", "ADD d 8 24000 12 3",
        "RANK 750 4", "RANK 1000 3", "RANK 500000 2", "RANK 500000 0", "RANK 0 9"])
    b.add("07_func_rank_ties", "functional", "Identifier tie-break under equal elapsed", [
        "ADD zeta 2 1200 5 2", "ADD alpha 2 1200 5 2", "ADD mike 2 1200 5 2",
        "ADD beta 2 1200 5 2", "RANK 999999 10", "DEL alpha", "UNDO",
        "RANK 999999 2", "STATS"])
    b.add("08_func_stats_median_even", "functional", "Even-count median, sum, mean, buckets", [
        "ADD q1 0 0 1 1", "ADD q2 1 400 2 1", "ADD q3 2 9000 4 2",
        "ADD q4 6 30000 12 4", "ADD q5 12 70000 30 6", "ADD q6 30 200000 70 10",
        "SET q6 loc 350000", "EST q1", "EST q6", "STATS"])
    b.add("09_func_cross_state_undo", "functional", "Nested add/set/delete undo sequence", [
        "ADD base 2 2400 4 2", "SET base loc 8000", "SET base complexity 20",
        "ADD temp 1 100 1 1", "DEL base", "UNDO", "EST base", "UNDO", "EST base",
        "UNDO", "EST base", "STATS", "RANK 1000000 5"])
    b.add("10_func_all_commands_branch", "functional", "One branch of every command family", [
        "ADD one 0 0 1 1", "ADD two 4 16000 16 4", "ADD three 9 65000 50 8",
        "EST one", "SET two team 2", "EST two", "DEL three", "RANK 60000 10",
        "UNDO", "EST three", "STATS"])
    under = locate_elapsed(9999)
    edge = locate_elapsed(10000)
    above = locate_elapsed(10001)
    normal = locate_elapsed(60000)
    slow = locate_elapsed(300000)
    b.add("11_edge_empty", "boundary", "Whitespace-only input and immediate QUIT", [
        "   ", "\t", "", "QUIT"])
    b.add("12_edge_thresholds", "boundary", "Exact grade and rank boundary sweeps", [
        "ADD under {} {} 1 1".format(under[0], under[1]),
        "ADD edge {} {} 1 1".format(edge[0], edge[1]),
        "ADD above {} {} 1 1".format(above[0], above[1]),
        "ADD normal {} {} 1 1".format(normal[0], normal[1]),
        "ADD slow {} {} 1 1".format(slow[0], slow[1]),
        "EST under", "EST edge", "EST above", "EST normal", "EST slow",
        "RANK 9999 9", "RANK 10000 9", "RANK 10001 9", "RANK 59999 9",
        "RANK 60000 9", "RANK 299999 9", "RANK 300000 9"])
    b.add("13_edge_zero_neg_extremes", "boundary", "Zero values, negatives, domain maxima", [
        "ADD zero 0 0 1 1", "EST zero", "SET zero modules -1", "SET zero loc -2",
        "SET zero complexity 0", "SET zero team 0", "ADD neg 1 100 -1 1",
        "ADD badteam 1 1 1 257", "ADD big 10000 100000000 100 1", "EST big",
        "RANK 0 5", "STATS", "DEL big", "UNDO", "EST big"])
    b.add("14_edge_single_and_ties", "boundary", "Single record, ties, and reordered values", [
        "ADD b 2 1200 5 2", "ADD a 2 1200 5 2", "ADD c 2 1200 5 2",
        "EST c", "RANK 1000000 2", "SET a modules 1", "RANK 1000000 3",
        "DEL b", "UNDO", "STATS", "RANK 1000000 1"])
    b.add("15_cf_early_exits", "control_flow", "Guard clauses and short-circuit validation", [
        "ADD ok 1 1 1 1", "ADD ok 1 1 1 1", "BADCMD 1 2", "SET missing team 2",
        "SET ok team 0", "DEL missing", "EST missing", "SET ok nope 3",
        "RANK 5 -1", "QUIT", "ADD ignored 1 1 1 1"])
    loop_lines = []
    for i in range(10):
        loop_lines.append("ADD l{} {} {} {} {}".format(
            i, i % 4, 5000 + i * 2300, 1 + i * 9, 1 + i % 5))
    for i in range(10):
        loop_lines.append("SET l{} complexity {}".format(i, 2 + i * 7))
    loop_lines.extend(["SET l3 team 0", "SET l3 team 4", "SET l7 loc -9",
                       "SET l7 loc 91000", "STATS", "RANK 100000 4"])
    for _ in range(8):
        loop_lines.append("UNDO")
    loop_lines.extend(["STATS", "RANK 1000000 100", "RANK 1000000 0",
                       "RANK 1 100", "STATS", "QUIT"])
    b.add("16_cf_loop_continue_break", "control_flow", "Long update/undo loop with skipped invalid rows",
          loop_lines)
    b.add("17_err_syntax_args", "error_handling", "Bad shapes, types, commands, then recovery", [
        "ADD", "ADD a 1 2 3", "ADD a 1 2 3 4 5", "SET a", "SET a modules",
        "SET a nope 4", "ADD !bad 1 2 3 4", "FROB", "RANK", "RANK 10",
        "STATS extra", "UNDO extra", "EST", "EST missing", "DEL",
        "ADD recover 1 100 2 2", "EST recover", "SET recover loc 4000",
        "STATS", "RANK 50000 3"])
    b.add("18_err_domain_recovery", "error_handling", "Domain failures followed by valid recovery", [
        "ADD dom 10000 100000000 100 256", "EST dom", "SET dom modules 10001",
        "SET dom loc 100000001", "SET dom complexity 101", "SET dom team 257",
        "SET dom complexity 100", "SET dom team 256", "EST dom",
        "ADD low 0 0 1 1", "SET low modules -1", "SET low loc -100",
        "SET low complexity 0", "SET low team 0", "DEL missing",
        "EST low", "UNDO", "UNDO", "STATS", "RANK 999999999 5"])
    b.add("19_stress_scale", "stress", "620 deterministic mixed commands at scale",
          stress_scale(rng))
    b.add("20_stress_adversarial_churn", "stress", "400 interleaved churn and rollback commands",
          stress_churn(rng))
    b.manifest()
    print("generated", len(b.cases), "cases")


if __name__ == "__main__":
    main()
