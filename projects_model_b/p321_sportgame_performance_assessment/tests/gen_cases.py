"""Generate the deterministic Model-B case corpus and manifest."""
import json
import os
import random

BASE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(BASE, "cases")
RNG = random.Random(7777)
ENTRIES = []


def emit(case_id, tag, lines, description):
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines).rstrip() + "\n")
    ENTRIES.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def main():
    os.makedirs(CASES, exist_ok=True)
    emit("01_smoke_basic", "smoke", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=soccer position=midfield",
        "LOG athlete=Ava match=M1 goals=2 assists=1 minutes=72 rating=84",
        "LOG athlete=Noah match=M2 goals=1 assists=2 minutes=80 rating=79",
        "FILTER sport=soccer min_goals=1 sort=rating limit=2",
        "LEADERBOARD sport=soccer metric=score top=2",
        "REPORT athlete=Ava",
        "EXIT"], "basic registry, logging, filter, board, and report")
    emit("02_smoke_workflow", "smoke", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Leo sport=basketball position=guard",
        "REGISTER athlete=Mia sport=hockey position=wing",
        "LOG athlete=Ava match=M1 goals=1 assists=0 minutes=55 rating=70",
        "LOG athlete=Leo match=B1 goals=3 assists=2 minutes=34 rating=91",
        "LOG athlete=Mia match=H1 goals=0 assists=1 minutes=48 rating=66",
        "UPDATE rec=R1 field=goals value=2",
        "REMOVE rec=R2",
        "REPORT athlete=Leo",
        "LEADERBOARD sport=hockey metric=goals top=2",
        "FILTER sport=ANY min_goals=0 sort=rec limit=4",
        "EXIT"], "cross-command workflow with update and removal")
    emit("03_func_register_domain", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Leo sport=basketball position=guard",
        "REGISTER athlete=Mia sport=hockey position=wing",
        "REGISTER athlete=Zoe sport=tennis position=singles",
        "REGISTER athlete=Eli sport=rugby position=lock",
        "REGISTER athlete=Ava sport=tennis position=singles",
        "REGISTER athlete=Bad sport=running position=runner",
        "REGISTER athlete=A@va sport=soccer position=forward",
        "REGISTER athlete=Cal sport=soccer position=@",
        "REGISTER athlete=Dot sport=rugby position=fly-half",
        "LEADERBOARD sport=soccer metric=score top=3",
        "REPORT athlete=Dot",
        "EXIT"], "all sports, duplicate IDs, invalid tokens, and empty report")
    emit("04_func_log_update", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=soccer position=midfield",
        "LOG athlete=Ava match=M1 goals=2 assists=1 minutes=72 rating=84",
        "LOG athlete=Ava match=M2 goals=0 assists=2 minutes=60 rating=76",
        "LOG athlete=Noah match=M1 goals=1 assists=1 minutes=45 rating=80",
        "LOG athlete=Ava match=M1 goals=3 assists=0 minutes=70 rating=82",
        "UPDATE rec=R1 field=goals value=3",
        "UPDATE rec=R1 field=assists value=0",
        "UPDATE rec=R1 field=minutes value=80",
        "UPDATE rec=R2 field=rating value=88",
        "REPORT athlete=Ava",
        "FILTER sport=soccer min_goals=2 sort=goals limit=3",
        "EXIT"], "logging, duplicate match policy, and each update field")
    emit("05_func_filter_sort", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=soccer position=midfield",
        "REGISTER athlete=Mia sport=soccer position=defender",
        "REGISTER athlete=Zoe sport=basketball position=guard",
        "LOG athlete=Ava match=M1 goals=2 assists=1 minutes=75 rating=70",
        "LOG athlete=Noah match=M2 goals=2 assists=0 minutes=61 rating=90",
        "LOG athlete=Mia match=M3 goals=1 assists=2 minutes=88 rating=88",
        "LOG athlete=Zoe match=B1 goals=3 assists=0 minutes=32 rating=60",
        "FILTER sport=soccer min_goals=2 sort=goals limit=3",
        "FILTER sport=soccer min_goals=0 sort=rating limit=2",
        "FILTER sport=ANY min_goals=1 sort=minutes limit=3",
        "FILTER sport=basketball min_goals=4 sort=assists limit=2",
        "EXIT"], "predicate filtering, four sorts, and deterministic ties")
    emit("06_func_leaderboard", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=soccer position=midfield",
        "REGISTER athlete=Mia sport=soccer position=defender",
        "REGISTER athlete=Zoe sport=tennis position=singles",
        "LOG athlete=Ava match=M1 goals=3 assists=1 minutes=80 rating=85",
        "LOG athlete=Ava match=M2 goals=0 assists=2 minutes=70 rating=75",
        "LOG athlete=Noah match=M3 goals=2 assists=4 minutes=95 rating=88",
        "LOG athlete=Noah match=M4 goals=1 assists=1 minutes=55 rating=80",
        "LOG athlete=Mia match=M5 goals=2 assists=2 minutes=60 rating=90",
        "LEADERBOARD sport=soccer metric=goals top=3",
        "LEADERBOARD sport=soccer metric=assists top=2",
        "LEADERBOARD sport=soccer metric=minutes top=2",
        "LEADERBOARD sport=soccer metric=rating top=3",
        "LEADERBOARD sport=soccer metric=score top=3",
        "LEADERBOARD sport=tennis metric=score top=2",
        "EXIT"], "every leaderboard metric and aggregation")
    emit("07_func_rollback_chain", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "LOG athlete=Ava match=M1 goals=1 assists=0 minutes=45 rating=60",
        "UPDATE rec=R1 field=goals value=4",
        "LOG athlete=Ava match=M2 goals=2 assists=1 minutes=70 rating=80",
        "ROLLBACK steps=2",
        "REPORT athlete=Ava",
        "LOG athlete=Ava match=M2 goals=2 assists=1 minutes=70 rating=80",
        "REMOVE rec=R2",
        "ROLLBACK steps=1",
        "FILTER sport=soccer min_goals=0 sort=rec limit=5",
        "ROLLBACK steps=5",
        "EXIT"], "multi-step rollback, history truncation, and record reuse")
    emit("08_func_report_metrics", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=basketball position=guard",
        "REGISTER athlete=Mia sport=hockey position=wing",
        "LOG athlete=Ava match=M1 goals=2 assists=1 minutes=70 rating=90",
        "LOG athlete=Ava match=M2 goals=0 assists=1 minutes=40 rating=70",
        "LOG athlete=Ava match=M3 goals=1 assists=2 minutes=60 rating=80",
        "LOG athlete=Noah match=B1 goals=4 assists=2 minutes=35 rating=95",
        "LOG athlete=Noah match=B2 goals=2 assists=1 minutes=40 rating=85",
        "LOG athlete=Mia match=H1 goals=3 assists=1 minutes=50 rating=100",
        "REPORT athlete=Ava",
        "REPORT athlete=Noah",
        "REPORT athlete=Mia",
        "REPORT athlete=Ghost",
        "EXIT"], "odd/even medians, percentiles, outliers, and single record")
    emit("09_func_cross_state", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=soccer position=midfield",
        "REGISTER athlete=Mia sport=soccer position=defender",
        "REGISTER athlete=Zoe sport=rugby position=lock",
        "LOG athlete=Ava match=M1 goals=2 assists=2 minutes=90 rating=78",
        "LOG athlete=Noah match=M2 goals=1 assists=3 minutes=70 rating=80",
        "LOG athlete=Mia match=M3 goals=0 assists=1 minutes=50 rating=72",
        "UPDATE rec=R2 field=assists value=4",
        "REMOVE rec=R3",
        "ROLLBACK steps=1",
        "LEADERBOARD sport=soccer metric=assists top=3",
        "FILTER sport=soccer min_goals=0 sort=rating limit=5",
        "REPORT athlete=Noah",
        "EXIT"], "state survives updates, removals, rollback, and queries")
    emit("10_func_filter_bounds", "functional", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Noah sport=hockey position=wing",
        "REGISTER athlete=Mia sport=tennis position=singles",
        "REGISTER athlete=Zoe sport=rugby position=lock",
        "LOG athlete=Ava match=M1 goals=20 assists=3 minutes=110 rating=99",
        "LOG athlete=Noah match=M2 goals=5 assists=20 minutes=120 rating=70",
        "LOG athlete=Mia match=M3 goals=0 assists=0 minutes=0 rating=100",
        "LOG athlete=Zoe match=M4 goals=7 assists=2 minutes=65 rating=81",
        "FILTER sport=ANY min_goals=20 sort=rating limit=1",
        "FILTER sport=ANY min_goals=0 sort=assists limit=50",
        "FILTER sport=hockey min_goals=0 sort=minutes limit=2",
        "FILTER sport=tennis min_goals=0 sort=goals limit=1",
        "EXIT"], "ANY filtering, maximum limits, and sort field diversity")
    emit("11_edge_empty", "boundary", [
        "",
        "FILTER sport=ANY min_goals=0 sort=rec limit=50",
        "",
        "LEADERBOARD sport=soccer metric=score top=50",
        "REPORT athlete=Ghost",
        "ROLLBACK steps=1",
        "",
        "EXIT"], "empty repository queries and empty journal rollback")
    emit("12_edge_thresholds", "boundary", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Bo sport=soccer position=midfield",
        "LOG athlete=Ava match=M1 goals=20 assists=20 minutes=120 rating=100",
        "LOG athlete=Bo match=M2 goals=0 assists=0 minutes=0 rating=0",
        "LOG athlete=Bo match=M3 goals=21 assists=0 minutes=10 rating=50",
        "LOG athlete=Bo match=M4 goals=0 assists=21 minutes=10 rating=50",
        "LOG athlete=Bo match=M5 goals=0 assists=0 minutes=121 rating=50",
        "LOG athlete=Bo match=M6 goals=0 assists=0 minutes=10 rating=101",
        "FILTER sport=soccer min_goals=20 sort=goals limit=50",
        "FILTER sport=soccer min_goals=0 sort=rec limit=1",
        "FILTER sport=soccer min_goals=1 sort=rec limit=0",
        "FILTER sport=soccer min_goals=1 sort=rec limit=51",
        "UPDATE rec=R1 field=goals value=20",
        "UPDATE rec=R1 field=rating value=100",
        "UPDATE rec=R1 field=rating value=101",
        "LEADERBOARD sport=soccer metric=goals top=1",
        "LEADERBOARD sport=soccer metric=goals top=50",
        "LEADERBOARD sport=soccer metric=goals top=0",
        "LEADERBOARD sport=soccer metric=goals top=51",
        "EXIT"], "inclusive and exclusive numeric threshold sweeps")
    emit("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "LOG athlete=Ava match=M1 goals=0 assists=0 minutes=0 rating=0",
        "REPORT athlete=Ava",
        "FILTER sport=soccer min_goals=0 sort=goals limit=1",
        "LOG athlete=Ava match=M2 goals=0 assists=-1 minutes=0 rating=0",
        "UPDATE rec=R1 field=rating value=-5",
        "UPDATE rec=R1 field=goals value=-1",
        "FILTER sport=soccer min_goals=-1 sort=rec limit=1",
        "FILTER sport=soccer min_goals=0 sort=unknown limit=1",
        "LEADERBOARD sport=soccer metric=score top=-1",
        "ROLLBACK steps=-1",
        "REGISTER athlete=Zed sport=soccer position=bench",
        "REPORT athlete=Zed",
        "EXIT"], "zeros, negatives, bounds failures, and empty metrics")
    emit("14_edge_single_and_ties", "boundary", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Bo sport=soccer position=midfield",
        "REGISTER athlete=Cy sport=soccer position=defender",
        "LOG athlete=Ava match=M1 goals=2 assists=1 minutes=50 rating=80",
        "LOG athlete=Bo match=M2 goals=2 assists=1 minutes=50 rating=80",
        "LOG athlete=Cy match=M3 goals=2 assists=1 minutes=50 rating=80",
        "REPORT athlete=Ava",
        "LEADERBOARD sport=soccer metric=goals top=50",
        "LEADERBOARD sport=soccer metric=rating top=2",
        "FILTER sport=soccer min_goals=2 sort=goals limit=5",
        "REMOVE rec=R2",
        "ROLLBACK steps=1",
        "LEADERBOARD sport=soccer metric=goals top=50",
        "EXIT"], "single-record report and complete three-way ties")
    emit("15_cf_early_exits", "control_flow", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "EXIT trailing=ignored",
        "LOG athlete=Ava match=M1 goals=1 assists=1 minutes=30 rating=65",
        "FILTER sport=soccer min_goals=0 sort=rec limit=1",
        "QUIT",
        "REGISTER athlete=Ghost sport=soccer position=forward",
        "LOG athlete=Ghost match=M9 goals=9 assists=9 minutes=90 rating=90",
        "EXIT"], "extra EXIT tokens recover, then QUIT stops the stream")
    emit("16_cf_loop_continue_break", "control_flow", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "BOGUS command",
        "LOG athlete=Ava match=M1 goals=1 assists=0 minutes=20 rating=50",
        "LOG athlete=Ava match=M2 goals=one assists=0 minutes=20 rating=50",
        "",
        "UPDATE rec=R1 field=goals value=3",
        "REMOVE rec=R99",
        "FILTER sport=soccer min_goals=0 sort=rec limit=2 extra=x",
        "REPORT athlete=Ava",
        "QUIT"], "invalid lines do not stop the loop and valid state continues")
    emit("17_err_syntax_args", "error_handling", [
        "REGISTER athlete=Ava sport=soccer",
        "REGISTER athlete=Ava sport=soccer position=x extra=y",
        "REGISTER athlete=Ava sport==soccer position=x",
        "REGISTER athlete=Ava sport=soccer position=",
        "REGISTER Athlete=Ava sport=soccer position=x",
        "LOG athlete=Ava match=M1 goals=1 assists=0 minutes=30",
        "UPDATE rec=R1 field=goals",
        "ROLLBACK",
        "FILTER sport=soccer min_goals=0 sort=rec",
        "LEADERBOARD sport=soccer metric=score",
        "REPORT",
        "REGISTER athlete=Ava sport=soccer position=forward",
        "LOG athlete=Ava match=M1 goals=one assists=0 minutes=30 rating=50",
        "LOG athlete=Ava match=M1 goals=1 assists=0 minutes=30 rating=50",
        "EXIT"], "missing, extra, duplicate, and typed argument failures")
    emit("18_err_domain_recovery", "error_handling", [
        "REGISTER athlete=Ava sport=soccer position=forward",
        "REGISTER athlete=Ava sport=soccer position=forward",
        "LOG athlete=Ghost match=M9 goals=1 assists=0 minutes=20 rating=50",
        "LOG athlete=Ava match=M1 goals=1 assists=0 minutes=30 rating=60",
        "LOG athlete=Ava match=M1 goals=2 assists=0 minutes=30 rating=60",
        "UPDATE rec=R9 field=goals value=3",
        "UPDATE rec=R1 field=shots value=3",
        "UPDATE rec=R1 field=goals value=21",
        "REMOVE rec=R9",
        "FILTER sport=cricket min_goals=0 sort=rec limit=1",
        "LEADERBOARD sport=soccer metric=blocks top=1",
        "ROLLBACK steps=0",
        "REPORT athlete=Ava",
        "FILTER sport=soccer min_goals=0 sort=rec limit=2",
        "LEADERBOARD sport=soccer metric=score top=1",
        "ROLLBACK steps=2",
        "FILTER sport=soccer min_goals=0 sort=rec limit=1",
        "EXIT"], "each domain error followed by a valid recovery operation")

    lines = ["REGISTER athlete=A%02d sport=%s position=p%02d" %
             (i, ("soccer", "basketball", "hockey", "tennis", "rugby")[i % 5], i)
             for i in range(20)]
    n = 0
    for i in range(300):
        name = "A%02d" % RNG.randrange(20)
        lines.append("LOG athlete=%s match=SM%03d goals=%d assists=%d minutes=%d rating=%d" %
                     (name, i, RNG.randrange(0, 8), RNG.randrange(0, 5),
                      RNG.randrange(10, 91), RNG.randrange(45, 101)))
        n += 1
    for _ in range(100):
        rec = RNG.randrange(1, n + 1)
        field = ("goals", "assists", "minutes", "rating")[RNG.randrange(4)]
        value = {"goals": RNG.randrange(0, 11), "assists": RNG.randrange(0, 6),
                 "minutes": RNG.randrange(20, 111), "rating": RNG.randrange(50, 101)}[field]
        lines.append("UPDATE rec=R%d field=%s value=%d" % (rec, field, value))
    for _ in range(70):
        lines.append("FILTER sport=%s min_goals=%d sort=%s limit=%d" %
                     (("ANY", "soccer", "hockey")[RNG.randrange(3)], RNG.randrange(0, 4),
                      ("goals", "rating", "minutes", "rec")[RNG.randrange(4)], RNG.randrange(1, 6)))
    for _ in range(50):
        lines.append("LEADERBOARD sport=%s metric=%s top=5" %
                     (("soccer", "basketball", "tennis")[RNG.randrange(3)],
                      ("goals", "assists", "score", "rating")[RNG.randrange(4)]))
    for _ in range(20):
        lines.append("REPORT athlete=A%02d" % RNG.randrange(20))
    for _ in range(30):
        lines.append("ROLLBACK steps=%d" % RNG.randrange(1, 4))
    for _ in range(20):
        lines.append("REMOVE rec=R%d" % RNG.randrange(1, n + 1))
    lines.append("EXIT")
    emit("19_stress_scale", "stress", lines, "611-command deterministic scale run")

    lines = []
    next_rec = 1
    for i in range(90):
        athlete = "C%02d" % i
        lines.append("REGISTER athlete=%s sport=soccer position=cycle" % athlete)
        lines.append("LOG athlete=%s match=CM%03d goals=%d assists=%d minutes=%d rating=%d" %
                     (athlete, i, i % 8, i % 5, 20 + (i % 90), 50 + (i % 50)))
        lines.append("UPDATE rec=R%d field=goals value=%d" % (next_rec, i % 20))
        lines.append("REMOVE rec=R%d" % next_rec)
        lines.append("ROLLBACK steps=1")
        lines.append("REPORT athlete=%s" % athlete)
        lines.append("FILTER sport=soccer min_goals=0 sort=rec limit=3")
        next_rec += 1
    lines.append("EXIT")
    emit("20_stress_adversarial_churn", "stress", lines,
         "631-command create/update/remove/rollback/query churn")

    manifest = {"schema_version": "2.0", "task_id": "p321_sportgame_performance_assessment",
                "default_timeout_ms": 2000, "float_tol": None, "cases": ENTRIES}
    with open(os.path.join(BASE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("generated", len(ENTRIES), "cases")


if __name__ == "__main__":
    main()
