#!/usr/bin/env python3
"""Deterministic SportMatch Predictor case generator (seed 7777)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASE_DIR = os.path.join(HERE, "cases")
SPORTS = ["SOCCER", "BASKETBALL", "TENNIS", "HOCKEY", "BASEBALL"]
RNG = random.Random(7777)
CASES = []


def add(cid, tag, description, lines):
    """Register one case with its tag, prose description and command lines."""
    CASES.append({"id": cid, "tag": tag, "description": description, "lines": list(lines)})


def reg(mid, sport, home, away):
    """REGISTER line."""
    return "REGISTER %s %s %s %s" % (mid, sport, home, away)


def feat(mid, form_home, form_away, advantage, h2h):
    """FEATURE line."""
    return "FEATURE %s %d %d %d %d" % (mid, form_home, form_away, advantage, h2h)


def predict(mid):
    """PREDICT line."""
    return "PREDICT " + mid


def result(mid, home_goals, away_goals):
    """RESULT line."""
    return "RESULT %s %d %d" % (mid, home_goals, away_goals)


def filt(sport, minimum):
    """FILTER line."""
    return "FILTER %s %d" % (sport, minimum)


def board(limit):
    """LEADERBOARD line."""
    return "LEADERBOARD %d" % limit


def case_smoke_basic():
    """Two sports, full feature and prediction path plus one report."""
    add("01_smoke_basic", "smoke", "Register two fixtures, predict both, report one.", [
        reg("M001", "SOCCER", "ARGENTINA", "BRAZIL"),
        feat("M001", 720, 540, 130, 560),
        predict("M001"),
        reg("M002", "BASKETBALL", "LAKERS", "CELTICS"),
        feat("M002", 640, 680, 110, 420),
        predict("M002"),
        "REPORT M002",
        "STATS",
        "EXIT",
    ])


def case_smoke_workflow():
    """End-to-end lifecycle: predict, resolve, rank, filter, aggregate."""
    add("02_smoke_workflow", "smoke", "One complete match lifecycle through every aggregate.", [
        reg("W1", "SOCCER", "CITY", "UNITED"),
        feat("W1", 810, 420, 200, 750),
        predict("W1"),
        result("W1", 2, 1),
        board(5),
        filt("SOCCER", 0),
        "STATS",
        "REPORT W1",
        "QUIT",
    ])


def case_func_lifecycle():
    """Status guards: predict twice, feature after predict, closed-fixture errors."""
    add("03_func_lifecycle_guards", "functional",
        "Exercise PENDING/PREDICTED/RESOLVED transitions and their guards.", [
            reg("L01", "SOCCER", "ALPHA", "BETA"),
            predict("L01"),
            predict("L01"),
            feat("L01", 800, 300, 200, 700),
            predict("L01"),
            result("L01", 3, 0),
            predict("L01"),
            feat("L01", 100, 900, 0, 0),
            result("L01", 0, 2),
            "REPORT L01",
            filt("SOCCER", 0),
            "STATS",
            "EXIT",
        ])


def case_func_model():
    """Ten feature vectors covering HOME, DRAW and AWAY picks, ties included."""
    add("04_func_predict_model", "functional",
        "Probability sweep reaching each pick branch and the HOME-first tie rule.", [
            reg("P01", "SOCCER", "ONE", "TWO"), feat("P01", 1000, 0, 500, 1000), predict("P01"),
            reg("P02", "SOCCER", "THREE", "FOUR"), feat("P02", 0, 1000, 0, 0), predict("P02"),
            reg("P03", "TENNIS", "FIVE", "SIX"), feat("P03", 500, 500, 0, 500), predict("P03"),
            reg("P04", "HOCKEY", "SEVEN", "EIGHT"), feat("P04", 0, 0, 0, 0), predict("P04"),
            reg("P05", "BASEBALL", "NINE", "TEN"), feat("P05", 300, 300, 250, 500), predict("P05"),
            reg("P06", "SOCCER", "ELEVEN", "TWELVE"), feat("P06", 200, 300, 0, 900), predict("P06"),
            reg("P07", "SOCCER", "THIRTEEN", "FOURTEEN"), feat("P07", 250, 250, 500, 1000), predict("P07"),
            reg("P08", "BASKETBALL", "FIFTEEN", "SIXTEEN"), feat("P08", 400, 400, 0, 1000), predict("P08"),
            reg("P09", "SOCCER", "SEVENTEEN", "EIGHTEEN"), feat("P09", 0, 300, 0, 1000), predict("P09"),
            reg("P10", "TENNIS", "NINETEEN", "TWENTY"), feat("P10", 0, 0, 500, 0), predict("P10"),
            "STATS",
            "EXIT",
        ])


def case_func_result():
    """Resolve with home win, away win and draw scorelines; verify score and hit."""
    add("05_func_result_scoring", "functional",
        "Accuracy score and hit flag across all three outcome branches.", [
            reg("R1", "SOCCER", "AAA", "BBB"), feat("R1", 600, 600, 0, 500), predict("R1"),
            result("R1", 0, 0), "REPORT R1",
            reg("R2", "SOCCER", "CCC", "DDD"), feat("R2", 900, 100, 400, 800), predict("R2"),
            result("R2", 1, 4),
            reg("R3", "HOCKEY", "EEE", "FFF"), feat("R3", 950, 50, 500, 950), predict("R3"),
            result("R3", 9, 9),
            reg("R4", "BASKETBALL", "GGG", "HHH"), feat("R4", 100, 900, 0, 0), predict("R4"),
            result("R4", 88, 99),
            "STATS",
            board(10),
            "EXIT",
        ])


def case_func_report():
    """Report rendering for pending, predicted and resolved fixtures."""
    add("06_func_report_views", "functional",
        "PROB PENDING vs probed triple, PICK=NONE vs named pick.", [
            reg("V1", "SOCCER", "PENDING", "TEAM"),
            "REPORT V1",
            feat("V1", 450, 450, 100, 300),
            predict("V1"),
            "REPORT V1",
            result("V1", 2, 2),
            "REPORT V1",
            "REPORT NOPE",
            "STATS",
            "EXIT",
        ])


def case_func_filter():
    """Filter by sport and probability floor, with a pending row excluded."""
    add("07_func_filter_sort", "functional",
        "Predicate scan plus descending probability ordering and id tie-break.", [
            reg("F1", "SOCCER", "AA", "BB"), feat("F1", 900, 100, 400, 900), predict("F1"),
            reg("F2", "SOCCER", "CC", "DD"), feat("F2", 900, 100, 400, 900), predict("F2"),
            reg("F3", "TENNIS", "EE", "FF"), feat("F3", 200, 800, 0, 100), predict("F3"),
            reg("F4", "SOCCER", "GG", "HH"), feat("F4", 400, 400, 0, 500), predict("F4"),
            reg("F5", "SOCCER", "II", "JJ"),
            filt("SOCCER", 0),
            filt("TENNIS", 0),
            filt("SOCCER", 5000),
            filt("BASKETBALL", 0),
            filt("SOCCER", 10000),
            "STATS",
            "EXIT",
        ])


def case_func_leaderboard():
    """Identical predictions produce score ties resolved by ascending id."""
    add("08_func_leaderboard_ties", "functional",
        "Top-K truncation, empty range and deterministic score ties.", [
            reg("T1", "SOCCER", "A", "B"), feat("T1", 700, 500, 100, 500), predict("T1"), result("T1", 2, 0),
            reg("T2", "SOCCER", "C", "D"), feat("T2", 700, 500, 100, 500), predict("T2"), result("T2", 2, 0),
            reg("T3", "SOCCER", "E", "F"), feat("T3", 700, 500, 100, 500), predict("T3"), result("T3", 2, 0),
            reg("T4", "TENNIS", "G", "H"), feat("T4", 300, 300, 0, 500), predict("T4"), result("T4", 1, 1),
            reg("T5", "SOCCER", "I", "J"), feat("T5", 200, 200, 0, 500), predict("T5"),
            board(1),
            board(2),
            board(10),
            board(1000),
            "STATS",
            "EXIT",
        ])


def case_func_rollback():
    """Rollback one, three and an impossible distance, checking replay state."""
    add("09_func_rollback_chain", "functional",
        "Snapshot replay after chained mutations, including ERR NO_HISTORY.", [
            reg("K1", "SOCCER", "AAA", "BBB"), feat("K1", 700, 300, 100, 600), predict("K1"),
            reg("K2", "SOCCER", "CCC", "DDD"), feat("K2", 300, 700, 100, 400), predict("K2"),
            result("K2", 0, 3),
            "STATS",
            "ROLLBACK 1",
            "STATS",
            "ROLLBACK 3",
            "STATS",
            board(5),
            "ROLLBACK 1",
            "STATS",
            "ROLLBACK 1000",
            "ROLLBACK 0",
            "EXIT",
        ])


def case_func_recompute():
    """Feature edit after a prediction forces a fresh probability triple."""
    add("10_func_cross_state_recompute", "functional",
        "PREDICT -> FEATURE -> PREDICT recompute, then resolve and aggregate.", [
            reg("X1", "SOCCER", "HOME", "AWAY"),
            feat("X1", 100, 900, 0, 100),
            predict("X1"),
            feat("X1", 950, 100, 500, 950),
            predict("X1"),
            result("X1", 4, 1),
            filt("SOCCER", 0),
            "REPORT X1",
            "STATS",
            board(3),
            "EXIT",
        ])


def case_edge_empty():
    """Empty registry, whitespace-only lines and lookup misses."""
    add("11_edge_empty", "boundary", "Blank lines ignored; empty aggregates stay well formed.", [
        "",
        "   ",
        "STATS",
        filt("SOCCER", 0),
        "LEADERBOARD 1",
        "REPORT GHOST",
        "ROLLBACK 1",
        "STATS",
        "EXIT",
    ])


def case_edge_thresholds():
    """Every inclusive boundary swept just below, at and above the limit."""
    add("12_edge_thresholds", "boundary",
        "0/1000 forms, 500 advantage, 0/99 goals, 0/10000 floors, k 1/1000.", [
            reg("B1", "SOCCER", "T1", "T2"),
            feat("B1", 0, 0, 0, 0), predict("B1"),
            feat("B1", 1000, 0, 500, 1000), predict("B1"),
            feat("B1", 0, 1000, 0, 0), predict("B1"),
            feat("B1", 1000, 1000, 500, 1000), predict("B1"),
            "FEATURE B1 1001 0 0 0",
            "FEATURE B1 -1 0 0 0",
            "FEATURE B1 0 0 501 0",
            "FEATURE B1 0 0 -1 0",
            "FEATURE B1 0 0 0 1001",
            "FEATURE B1 0 0 0 -1",
            result("B1", 0, 0),
            reg("B2", "BASKETBALL", "T3", "T4"),
            feat("B2", 0, 0, 0, 0), predict("B2"),
            result("B2", 99, 0),
            reg("B3", "HOCKEY", "T5", "T6"),
            feat("B3", 0, 0, 0, 0), predict("B3"),
            result("B3", 0, 99),
            filt("SOCCER", 0),
            filt("SOCCER", 10000),
            "FILTER SOCCER 10001",
            "LEADERBOARD 1",
            "LEADERBOARD 1000",
            "LEADERBOARD 0",
            "LEADERBOARD 1001",
            "STATS",
            "EXIT",
        ])


def case_edge_extremes():
    """Zero vectors, negative and oversized integers, leading zeros, no crashes."""
    add("13_edge_zero_neg_extremes", "boundary",
        "Signed tokens rejected by bounded decoding; zero predicate still predicts.", [
            reg("Z1", "SOCCER", "A", "B"),
            feat("Z1", 0, 0, 0, 0), predict("Z1"),
            reg("Z2", "TENNIS", "C", "D"),
            "FEATURE Z2 -5 0 0 0",
            feat("Z2", 5, 5, 0, 5), predict("Z2"),
            reg("Z3", "SOCCER", "E", "F"),
            "FEATURE Z3 99999999 0 0 0",
            "FEATURE Z3 9999999999 0 0 0",
            "RESULT Z1 -1 0",
            "RESULT Z1 0 -1",
            "RESULT Z1 100 0",
            result("Z1", 0, 0),
            reg("Z4", "SOCCER", "G", "H"),
            reg("Z5", "SOCCER", "G", "H"),
            "ROLLBACK 0",
            "ROLLBACK -3",
            "ROLLBACK 999999999",
            "FILTER SOCCER -1",
            "FILTER SOCCER 10001",
            "STATS",
            "EXIT",
        ])


def case_edge_ties():
    """A single fixture plus identical feature vectors create ordering ties."""
    add("14_edge_single_and_ties", "boundary",
        "One entity aggregates, duplicate probabilities and K larger than rows.", [
            reg("S1", "SOCCER", "ONLY", "TEAM"),
            feat("S1", 500, 500, 0, 500), predict("S1"),
            "STATS", "REPORT S1", "LEADERBOARD 1",
            reg("S2", "SOCCER", "DUP", "TEAM"),
            "REGISTER S2 SOCCER OTHER TEAM",
            reg("S3", "SOCCER", "AAA", "ZZZ"), feat("S3", 500, 500, 0, 500), predict("S3"),
            reg("S4", "SOCCER", "BBB", "YYY"), feat("S4", 500, 500, 0, 500), predict("S4"),
            filt("SOCCER", 0),
            result("S3", 1, 1),
            board(1000),
            "STATS",
            "EXIT",
        ])


def case_cf_early_exit():
    """EXIT stops the loop: every command after it must be ignored."""
    add("15_cf_early_exits", "control_flow",
        "Trailing EXIT argument errors then halts; later lines never execute.", [
            reg("C1", "SOCCER", "AAA", "BBB"),
            feat("C1", 600, 300, 100, 400), predict("C1"),
            "STATS",
            "EXIT trailing",
            reg("C2", "SOCCER", "CCC", "DDD"),
            "BOGUS",
            "STATS",
            "QUIT",
        ])


def case_cf_continue_break():
    """Blank lines, mixed case verbs, extra whitespace and guarded recovery."""
    add("16_cf_loop_continue_break", "control_flow",
        "continue on blanks, alternating valid/invalid lines, QUIT terminates.", [
            "",
            "  register G1 soccer alpha beta  ",
            "FEATURE G1 700 300 100 600",
            "",
            "predict G1",
            "FEATURE G1 700 300 100 600",
            "  ",
            "RESULT G1 2 2",
            "report G1",
            "FILTER soccer 0",
            "leaderboard 2",
            "STATS G1",
            "PoKe G1",
            "",
            "QUIT",
        ])


def case_err_syntax():
    """Arity, type and verb errors for every command family."""
    add("17_err_syntax_args", "error_handling",
        "Missing/extra args, non-numeric tokens and unknown verbs, then recovery.", [
            "REGISTER",
            "REGISTER A SOCCER X",
            "REGISTER A SOCCER X Y Z",
            reg("A1", "SOCCER", "X", "Y"),
            "FEATURE",
            "FEATURE A1 1 2 3",
            "FEATURE A1 1 2 3 4 5",
            "FEATURE A1 a b c d",
            "PREDICT",
            "PREDICT A1 extra",
            "REPORT",
            "LEADERBOARD x",
            "FILTER",
            "FILTER SOCCER",
            "FILTER SOCCER abc",
            "ROLLBACK",
            "ROLLBACK abc",
            "STATS extra",
            "NOPE",
            "register A2 SOCCER P Q",
            "predict A2",
            "RESULT A2 1",
            "RESULT A2 one two",
            "FLY",
            "STATS",
            "EXIT",
        ])


def case_err_domain():
    """Domain errors followed by valid recovery commands."""
    add("18_err_domain_recovery", "error_handling",
        "Duplicate ids, unknown sport, bad team chars, missing ids and closed state.", [
            reg("D1", "SOCCER", "AA", "BB"),
            "REGISTER D1 SOCCER CC DD",
            "REGISTER D2 CRICKET AA BB",
            "REGISTER D3 SOCCER AA@BB CC",
            "REGISTER D4 SOCCER AA/BB CC",
            "FEATURE D9 1 1 1 1",
            "PREDICT D9",
            "RESULT D9 1 0",
            reg("D2", "SOCCER", "CC", "DD"),
            "RESULT D2 1 0",
            feat("D2", 100, 200, 300, 400),
            predict("D2"),
            result("D2", 0, 1),
            "FEATURE D2 900 100 0 0",
            "RESULT D2 1 1",
            reg("D5", "TENNIS", "EE", "FF"),
            feat("D5", 500, 500, 0, 500),
            predict("D5"),
            "ROLLBACK 2",
            "STATS",
            "PREDICT D5",
            filt("SOCCER", 0),
            "STATS",
            "EXIT",
        ])


def case_stress_scale():
    """Roughly 600 commands: 60 fixtures, wide queries and rollback waves."""
    lines, ids = [], []
    for i in range(60):
        mid = "S%03d" % (i + 1)
        lines.append(reg(mid, SPORTS[i % 5], "HOME%d" % i, "AWAY%d" % i))
        ids.append(mid)
    for mid in ids:
        lines.append(feat(mid, RNG.randint(0, 1000), RNG.randint(0, 1000),
                          RNG.randint(0, 500), RNG.randint(0, 1000)))
    for mid in ids[:55]:
        lines.append(predict(mid))
    for i, mid in enumerate(ids[:50]):
        lines.append(result(mid, RNG.randint(0, 5), RNG.randint(0, 5)))
        if i % 10 == 0:
            lines.append("STATS")
            lines.append(board(5))
    for i in range(80):
        lines.append(filt(SPORTS[i % 5], (i * 250) % 10001))
    for i in range(40):
        lines.append(board(1 + (i * 7) % 20))
    for _ in range(12):
        lines.append("STATS")
    for i in range(60):
        mid = ids[50 + (i % 10)]
        lines.append(feat(mid, RNG.randint(0, 1000), RNG.randint(0, 1000),
                          RNG.randint(0, 500), RNG.randint(0, 1000)))
        if i % 2 == 0:
            lines.append(predict(mid))
    for i in range(30):
        lines.append("ROLLBACK %d" % (1 + i % 3))
        if i % 5 == 0:
            lines.append("STATS")
    for i in range(15):
        mid = "R%03d" % i
        lines.append(reg(mid, SPORTS[i % 5], "RH%d" % i, "RA%d" % i))
        lines.append(feat(mid, RNG.randint(0, 1000), RNG.randint(0, 1000),
                          RNG.randint(0, 500), RNG.randint(0, 1000)))
        lines.append(predict(mid))
    lines.extend(["STATS", "EXIT"])
    add("19_stress_scale", "stress",
        "Scale run with %d deterministic commands." % len(lines), lines)


def case_stress_churn():
    """Interleaved create/update/predict/resolve/rollback/query cycles."""
    lines = []
    for i in range(40):
        mid = "C%02d" % i
        lines.append(reg(mid, SPORTS[i % 5], "H%d" % i, "A%d" % i))
        lines.append(feat(mid, RNG.randint(0, 1000), RNG.randint(0, 1000),
                          RNG.randint(0, 500), RNG.randint(0, 1000)))
        if i % 2 == 0:
            lines.append(predict(mid))
        if i % 3 == 0:
            lines.append(result(mid, RNG.randint(0, 4), RNG.randint(0, 4)))
        if i % 4 == 0:
            lines.append("ROLLBACK %d" % (1 + i % 3))
        if i % 5 == 0:
            lines.append(board(3))
        if i % 6 == 0:
            lines.append(filt(SPORTS[(i + 1) % 5], i * 100))
        if i % 7 == 0:
            lines.append("STATS")
    for i in range(40, 0, -1):
        mid = "C%02d" % (i - 1)
        lines.append(feat(mid, RNG.randint(0, 1000), RNG.randint(0, 1000),
                          RNG.randint(0, 500), RNG.randint(0, 1000)))
        lines.append(predict(mid))
        lines.append(result(mid, RNG.randint(0, 3), RNG.randint(0, 3)))
        if i % 3 == 0:
            lines.append("ROLLBACK 2")
        if i % 4 == 0:
            lines.append("REPORT " + mid)
        if i % 9 == 0:
            lines.append("LEADERBOARD 1000")
    for i in range(50):
        mid = "C%02d" % (i % 10)
        lines.append("REGISTER %s SOCCER DUP%d DUP%d" % (mid, i, i + 1))
        lines.append("FEATURE %s 0 1000 0 0" % mid)
        lines.append("PREDICT " + mid)
        if i % 5 == 0:
            lines.append("ROLLBACK 1")
        if i % 8 == 0:
            lines.append("STATS")
    lines.extend(["STATS", board(10), filt("SOCCER", 4000), "EXIT"])
    add("20_stress_adversarial_churn", "stress",
        "Churn run with %d deterministic commands." % len(lines), lines)


for builder in (case_smoke_basic, case_smoke_workflow, case_func_lifecycle, case_func_model,
                case_func_result, case_func_report, case_func_filter, case_func_leaderboard,
                case_func_rollback, case_func_recompute, case_edge_empty, case_edge_thresholds,
                case_edge_extremes, case_edge_ties, case_cf_early_exit, case_cf_continue_break,
                case_err_syntax, case_err_domain, case_stress_scale, case_stress_churn):
    builder()


def write_all():
    """Emit .in files plus manifest.json, enforcing coverage and uniqueness."""
    if len(CASES) < 20:
        raise SystemExit("need at least 20 cases, have %d" % len(CASES))
    os.makedirs(CASE_DIR, exist_ok=True)
    entries, tags = [], {}
    for case in CASES:
        if case["id"] in [entry["id"] for entry in entries]:
            raise SystemExit("duplicate case id " + case["id"])
        path = os.path.join(CASE_DIR, case["id"] + ".in")
        with open(path, "w", encoding="utf-8") as handle:
            handle.write("\n".join(case["lines"]) + "\n")
        tags[case["tag"]] = tags.get(case["tag"], 0) + 1
        entries.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/%s.in" % case["id"],
            "out_file": "cases/%s.out" % case["id"],
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {"schema_version": "2.0", "task_id": "p271_sportmatch_predictor",
                "default_timeout_ms": 2000, "float_tol": None, "cases": entries}
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d tags=%s" % (len(entries), sorted(tags.items())))


if __name__ == "__main__":
    write_all()
