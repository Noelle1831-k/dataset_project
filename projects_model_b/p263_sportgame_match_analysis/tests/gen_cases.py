"""Deterministic case generator for the SportGame match-analysis CLI."""

import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")


def L(*lines):
    return "\n".join(lines) + "\n"


def case(cid, tag, desc, text):
    return {"id": cid, "tag": tag, "description": desc, "text": text}


def smoke_cases():
    return [
        case("01_smoke_basic", "smoke", "register, record and report one match",
             L("REGISTER match=m001 sport=football home=reds away=blues",
               "RECORD match=m001 goals=3 assists=2 minutes=90",
               "REPORT scope=match match=m001", "EXIT")),
        case("02_smoke_workflow", "smoke", "three matches, filter, stats and quit",
             L("# opening fixture", "REGISTER match=sp01 sport=football home=alpha away=beta",
               "REGISTER match=sp02 sport=football home=gamma away=delta",
               "REGISTER match=sp03 sport=basketball home=epsilon away=zeta", "",
               "RECORD match=sp01 goals=2 assists=1 minutes=90",
               "RECORD match=sp02 goals=1 assists=4 minutes=75",
               "UPDATE match=sp02 field=minutes value=15 mode=delta",
               "FILTER sport=football sort=score limit=5", "REPORT scope=all", "QUIT")),
    ]


def functional_cases():
    return [
        case("03_func_register", "functional", "id/sport normalisation, duplicates, invalid shapes",
             L("REGISTER match=aa1 sport=FOOTBALL home=Reds away=Blues",
               "REGISTER match=AA1 sport=football home=reds away=blues",
               "REGISTER match=bb2 sport=Basketball home=North away=South",
               "REGISTER match=thisidentifieristoolong sport=football home=a away=b",
               "REGISTER match=cc3 sport=foot ball home=a away=b",
               "REGISTER match=dd4 sport=football home=a away=b extra=1",
               "REGISTER match=ee5 sport=football home=a",
               "FILTER sort=id order=asc")),
        case("04_func_record", "functional", "record guards, state conflict and pending report",
             L("REGISTER match=r01 sport=football home=a away=b",
               "REGISTER match=r02 sport=football home=c away=d",
               "RECORD match=r01 goals=1 assists=0 minutes=30",
               "RECORD match=r01 goals=2 assists=0 minutes=30",
               "REPORT scope=match match=r02",
               "UPDATE match=r02 field=goals value=1",
               "RECORD match=r02 goals=100 assists=0 minutes=30",
               "RECORD match=r02 goals=x assists=0 minutes=30",
               "RECORD match=r02 goals=0 assists=0 minutes=30",
               "FILTER status=recorded sort=id")),
        case("05_func_update_set_delta", "functional", "set/delta modes, bounds and bad fields",
             L("REGISTER match=u01 sport=hockey home=a away=b",
               "RECORD match=u01 goals=2 assists=2 minutes=40",
               "UPDATE match=u01 field=goals value=5",
               "UPDATE match=u01 field=goals value=2 mode=delta",
               "UPDATE match=u01 field=minutes value=-15 mode=delta",
               "UPDATE match=u01 field=minutes value=30 mode=delta",
               "UPDATE match=u01 field=assists value=99",
               "UPDATE match=u01 field=assists value=1 mode=delta",
               "UPDATE match=u01 field=blocks value=1",
               "UPDATE match=u01 field=goals value=1 mode=multiply",
               "UPDATE match=u01 field=goals value=99 mode=delta",
               "REPORT scope=match match=u01")),
        case("06_func_filter_predicates", "functional", "sport, status and metric range predicates",
             L("REGISTER match=f1 sport=football home=a away=b",
               "REGISTER match=f2 sport=football home=c away=d",
               "REGISTER match=f3 sport=basketball home=e away=f",
               "REGISTER match=f4 sport=basketball home=g away=h",
               "RECORD match=f1 goals=1 assists=1 minutes=60",
               "RECORD match=f2 goals=6 assists=2 minutes=90",
               "RECORD match=f3 goals=3 assists=3 minutes=48",
               "FILTER sport=football",
               "FILTER sport=basketball min_goals=2",
               "FILTER min_goals=2 max_goals=5",
               "FILTER min_score=2000 max_score=4000",
               "FILTER status=pending",
               "FILTER min_goals=9",
               "FILTER sport=football sort=goals order=asc")),
        case("07_func_filter_sort_ties", "functional", "multi-key sort and tie-breaking",
             L("REGISTER match=t5 sport=football home=a away=b",
               "REGISTER match=t2 sport=football home=c away=d",
               "REGISTER match=t9 sport=football home=e away=f",
               "REGISTER match=t1 sport=basketball home=g away=h",
               "REGISTER match=t7 sport=basketball home=i away=j",
               "RECORD match=t5 goals=4 assists=1 minutes=90",
               "RECORD match=t2 goals=4 assists=1 minutes=90",
               "RECORD match=t9 goals=4 assists=2 minutes=50",
               "RECORD match=t1 goals=2 assists=5 minutes=110",
               "FILTER sort=score order=desc",
               "FILTER sort=goals order=asc",
               "FILTER sort=sport order=desc limit=3",
               "FILTER sort=id order=desc limit=2",
               "FILTER sort=minutes order=asc")),
        case("08_func_report_match", "functional", "match dossiers with ties and pending rows",
             L("REGISTER match=q1 sport=tennis home=ana away=bea",
               "REGISTER match=q2 sport=tennis home=cara away=dana",
               "REGISTER match=q3 sport=tennis home=eva away=fay",
               "RECORD match=q1 goals=3 assists=3 minutes=60",
               "RECORD match=q2 goals=3 assists=3 minutes=60",
               "REPORT scope=match match=q1",
               "REPORT scope=match match=q2",
               "REPORT scope=match match=q3",
               "REPORT match=q1",
               "REPORT scope=match match=nope")),
        case("09_func_report_all_stats", "functional", "median, p90, mean and outlier rollup",
             L("REGISTER match=s1 sport=football home=a away=b",
               "REGISTER match=s2 sport=football home=c away=d",
               "REGISTER match=s3 sport=basketball home=e away=f",
               "REGISTER match=s4 sport=basketball home=g away=h",
               "REGISTER match=s5 sport=hockey home=i away=j",
               "REGISTER match=s6 sport=hockey home=k away=l",
               "RECORD match=s1 goals=1 assists=0 minutes=90",
               "RECORD match=s2 goals=2 assists=0 minutes=90",
               "RECORD match=s3 goals=3 assists=0 minutes=90",
               "RECORD match=s4 goals=4 assists=0 minutes=90",
               "RECORD match=s5 goals=5 assists=0 minutes=90",
               "RECORD match=s6 goals=10 assists=0 minutes=90",
               "REPORT scope=all", "REPORT")),
        case("10_func_remove", "functional", "removal of pending and recorded rows",
             L("REGISTER match=x1 sport=football home=a away=b",
               "REGISTER match=x2 sport=football home=c away=d",
               "RECORD match=x2 goals=2 assists=2 minutes=80",
               "REMOVE match=x1", "REMOVE match=x2", "REMOVE match=x2",
               "FILTER sort=id", "REPORT scope=all",
               "REGISTER match=x3 sport=hockey home=e away=f",
               "RECORD match=x3 goals=1 assists=1 minutes=20")),
        case("11_func_rollback_chain", "functional", "chained undo across create/update/remove",
             L("REGISTER match=b1 sport=football home=a away=b",
               "RECORD match=b1 goals=1 assists=1 minutes=30",
               "UPDATE match=b1 field=goals value=7",
               "REGISTER match=b2 sport=football home=c away=d",
               "RECORD match=b2 goals=2 assists=2 minutes=60",
               "REMOVE match=b1",
               "ROLLBACK n=1", "REPORT scope=match match=b1",
               "ROLLBACK n=2", "FILTER sort=id order=asc",
               "ROLLBACK n=9", "REPORT scope=all")),
        case("12_func_cross_state", "functional", "interleaved writes and reads share one state",
             L("REGISTER match=c1 sport=football home=a away=b",
               "RECORD match=c1 goals=4 assists=1 minutes=70",
               "REGISTER match=c2 sport=football home=c away=d",
               "FILTER status=recorded sort=score",
               "UPDATE match=c1 field=assists value=5 mode=delta",
               "RECORD match=c2 goals=1 assists=1 minutes=10",
               "REPORT scope=match match=c2",
               "REMOVE match=c1", "ROLLBACK n=2",
               "UPDATE match=c1 field=goals value=1 mode=delta",
               "FILTER sort=score order=desc limit=4",
               "REPORT scope=match match=c1")),
    ]


def boundary_cases():
    return [
        case("13_edge_empty", "boundary", "comments and blank lines only, then exit",
             L("# nothing to analyse", "", "   ", "# trailing note", "EXIT")),
        case("14_edge_thresholds", "boundary", "scores exactly around verdict thresholds",
             L("REGISTER match=h1 sport=football home=a away=b",
               "REGISTER match=h2 sport=football home=c away=d",
               "REGISTER match=h3 sport=football home=e away=f",
               "REGISTER match=h4 sport=football home=g away=h",
               "REGISTER match=h5 sport=football home=i away=j",
               "REGISTER match=h6 sport=football home=k away=l",
               "RECORD match=h1 goals=10 assists=4 minutes=199",
               "RECORD match=h2 goals=10 assists=4 minutes=200",
               "RECORD match=h3 goals=20 assists=8 minutes=399",
               "RECORD match=h4 goals=20 assists=8 minutes=400",
               "RECORD match=h5 goals=35 assists=16 minutes=399",
               "RECORD match=h6 goals=35 assists=16 minutes=400",
               "REPORT scope=match match=h1", "REPORT scope=match match=h2",
               "REPORT scope=match match=h4", "REPORT scope=match match=h6",
               "FILTER min_score=6000 sort=score order=asc")),
        case("15_edge_zero_neg_extremes", "boundary", "zero, negative and maximum metric values",
             L("REGISTER match=z1 sport=football home=a away=b",
               "REGISTER match=z2 sport=football home=c away=d",
               "RECORD match=z1 goals=0 assists=0 minutes=0",
               "RECORD match=z2 goals=99 assists=99 minutes=999",
               "REPORT scope=match match=z1", "REPORT scope=match match=z2",
               "UPDATE match=z1 field=goals value=-1",
               "UPDATE match=z1 field=goals value=+5",
               "UPDATE match=z1 field=goals value=-5 mode=delta",
               "UPDATE match=z2 field=minutes value=-999 mode=delta",
               "UPDATE match=z2 field=minutes value=-1 mode=delta",
               "UPDATE match=z2 field=goals value=0 mode=delta",
               "RECORD match=z1 goals=-0 assists=0 minutes=0",
               "RECORD match=z1 goals=1000000 assists=0 minutes=0")),
        case("16_edge_single_and_ties", "boundary", "single match percentile and equal-score ranks",
             L("REGISTER match=o1 sport=tennis home=a away=b",
               "RECORD match=o1 goals=2 assists=0 minutes=60",
               "REPORT scope=match match=o1",
               "REGISTER match=o2 sport=tennis home=c away=d",
               "RECORD match=o2 goals=2 assists=0 minutes=60",
               "REPORT scope=match match=o2",
               "FILTER sort=score limit=1",
               "FILTER sort=score limit=2")),
        case("17_edge_limits", "boundary", "limit and range boundaries on FILTER",
             L("REGISTER match=l1 sport=football home=a away=b",
               "REGISTER match=l2 sport=football home=c away=d",
               "REGISTER match=l3 sport=football home=e away=f",
               "RECORD match=l1 goals=1 assists=0 minutes=10",
               "RECORD match=l2 goals=2 assists=0 minutes=10",
               "RECORD match=l3 goals=3 assists=0 minutes=10",
               "FILTER limit=0 sort=id",
               "FILTER limit=1 sort=id",
               "FILTER limit=101",
               "FILTER min_goals=5 max_goals=2",
               "FILTER min_score=9 max_score=3",
               "FILTER status=finished",
               "FILTER sort=blocks",
               "FILTER order=sideways")),
    ]


def control_cases():
    return [
        case("18_cf_early_exits", "control_flow", "EXIT stops the loop and ignores trailing tokens",
             L("REGISTER match=e1 sport=football home=a away=b", "EXIT now please",
               "REMOVE match=e1", "REPORT scope=all", "GARBAGE")),
        case("19_cf_loop_continue_break", "control_flow", "guards keep the loop alive across noise",
             L("# noise first", "", "REGISTER match=k1 sport=football home=a away=b",
               "BOGUS", "RECORD match=k1 goals=2 assists=0 minutes=20",
               "REGISTER match=k1 sport=football home=a away=b",
               "UPDATE match=k1 field=goals value=1 mode=delta",
               "FILTER sport=football", "   ", "FILTER nope=1",
               "REPORT scope=match match=k1", "REPORT scope=nope",
               "QUIT")),
    ]


def error_cases():
    long_line = "REGISTER match=long sport=football home=" + ("a" * 600)
    return [
        case("20_err_syntax_args", "error_handling", "syntax defects of every lexical shape",
             L("REGISTER", "REGISTER match=e1 sport=football home=a",
               "REGISTER match= sport=football home=a away=b",
               "REGISTER match=e1 sport=football home=a away=b broken",
               "REGISTER match=e1 sport=football home=a away=b away=c",
               "REGISTER match=e1 sport=football home=a away=b extra=z",
               "RECORD match=nope goals=1 assists=1 minutes=1",
               "RECORD match=x goals=- assists=1 minutes=1",
               "RECORD match=x goals=1 assists=1 minutes=1junk",
               long_line,
               "FILTER limit=ten", "FILTER sport=",
               "UPDATE match=x field=goals value=",
               "NONSENSE a=b")),
        case("21_err_domain_recovery", "error_handling", "domain errors followed by valid recovery",
             L("RECORD match=ghost goals=1 assists=1 minutes=1",
               "REMOVE match=ghost",
               "UPDATE match=ghost field=goals value=1",
               "REPORT scope=match match=ghost",
               "ROLLBACK",
               "REGISTER match=ok1 sport=football home=a away=b",
               "REGISTER match=ok1 sport=football home=a away=b",
               "RECORD match=ok1 goals=2 assists=1 minutes=60",
               "RECORD match=ok1 goals=3 assists=1 minutes=60",
               "UPDATE match=ok1 field=minutes value=10 mode=delta",
               "ROLLBACK n=2",
               "UPDATE match=ok1 field=minutes value=99 mode=delta",
               "ROLLBACK n=99",
               "REPORT scope=match match=ok1",
               "FILTER sort=id")),
    ]


def stress_scale():
    rng = random.Random(7777)
    sports = ["football", "basketball", "hockey", "tennis"]
    lines = ["# scale fixture set"]
    ids = ["s%03d" % i for i in range(1, 181)]
    for i, mid in enumerate(ids):
        lines.append("REGISTER match=%s sport=%s home=h%d away=a%d" %
                     (mid, sports[i % 4], i, i + 1))
    for i, mid in enumerate(ids[:150]):
        goals = rng.randint(0, 8)
        assists = rng.randint(0, 6)
        minutes = rng.randint(10, 120)
        lines.append("RECORD match=%s goals=%d assists=%d minutes=%d" %
                     (mid, goals, assists, minutes))
    fields = ["goals", "assists", "minutes"]
    for i in range(120):
        mid = ids[rng.randrange(150)]
        field = fields[rng.randrange(3)]
        value = rng.randint(0, 8 if field != "minutes" else 90)
        lines.append("UPDATE match=%s field=%s value=%d mode=delta" %
                     (mid, field, value))
    for i in range(60):
        sport = sports[rng.randrange(4)]
        status = ["all", "pending", "recorded"][rng.randrange(3)]
        sort = ["score", "goals", "id", "minutes", "sport"][rng.randrange(5)]
        order = ["asc", "desc"][rng.randrange(2)]
        limit = rng.randint(1, 6)
        lines.append("FILTER sport=%s status=%s sort=%s order=%s limit=%d" %
                     (sport, status, sort, order, limit))
    for i in range(20):
        lines.append("REPORT scope=match match=%s" % ids[rng.randrange(180)])
    lines.extend(["REPORT scope=all", "EXIT"])
    return case("22_stress_scale", "stress", "540-command scale sweep over 180 matches",
                L(*lines))


def stress_churn():
    rng = random.Random(7777)
    sports = ["football", "hockey", "basketball"]
    lines = ["# churn fixture"]
    live = []
    for i in range(1, 41):
        mid = "c%02d" % i
        lines.append("REGISTER match=%s sport=%s home=t%d away=u%d" %
                     (mid, sports[i % 3], i, i + 1))
        live.append(mid)
    fields = ["goals", "assists", "minutes"]
    for cycle in range(60):
        mid = live[rng.randrange(len(live))]
        action = rng.randrange(6)
        if action == 0:
            lines.append("RECORD match=%s goals=%d assists=%d minutes=%d" %
                         (mid, rng.randint(0, 6), rng.randint(0, 4),
                          rng.randint(10, 100)))
        elif action == 1:
            field = fields[rng.randrange(3)]
            lines.append("UPDATE match=%s field=%s value=%d mode=delta" %
                         (mid, field, rng.randint(1, 3)))
        elif action == 2:
            lines.append("REMOVE match=%s" % mid)
        elif action == 3:
            lines.append("ROLLBACK n=%d" % rng.randint(1, 3))
        elif action == 4:
            lines.append("FILTER status=recorded sort=score limit=%d" % rng.randint(1, 4))
        else:
            lines.append("REPORT scope=match match=%s" % mid)
        if cycle % 5 == 0 and len(live) < 45:
            fresh = "d%02d" % cycle
            lines.append("REGISTER match=%s sport=%s home=w%d away=x%d" %
                         (fresh, sports[cycle % 3], cycle, cycle + 1))
            live.append(fresh)
    lines.extend(["FILTER sort=id order=asc limit=5", "REPORT scope=all", "EXIT"])
    return case("23_stress_adversarial_churn", "stress",
                "interleaved create/update/remove/rollback cycles with queries", L(*lines))


def build_cases():
    cases = smoke_cases() + functional_cases() + boundary_cases()
    cases += control_cases() + error_cases()
    cases += [stress_scale(), stress_churn()]
    return cases


def main():
    os.makedirs(CASES, exist_ok=True)
    cases = build_cases()
    manifest = {"schema_version": "2.0", "task_id": "p263_sportgame_match_analysis",
                "default_timeout_ms": 2000, "float_tol": None, "cases": []}
    for entry in cases:
        name = entry["id"] + ".in"
        with open(os.path.join(CASES, name), "w", encoding="utf-8") as handle:
            handle.write(entry["text"])
        manifest["cases"].append({
            "id": entry["id"], "tag": entry["tag"],
            "in_file": "cases/" + name, "out_file": "cases/" + entry["id"] + ".out",
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": entry["description"],
        })
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d tags=%d" % (len(cases), len({c["tag"] for c in cases})))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
