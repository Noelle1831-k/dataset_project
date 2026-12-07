"""Generate the deterministic FriendMatch conformance corpus."""
import json
import random
from pathlib import Path

RNG = random.Random(7777)
ROOT = Path(__file__).resolve().parent


def register(pid, age, city, interests):
    return f"REGISTER {pid} {age} {city} {','.join(interests)}"


def update(pid, age, city, interests):
    return f"UPDATE {pid} {age} {city} {','.join(interests)}"


def build_cases():
    cities = ["berlin", "lisbon", "oslo", "porto", "kyoto"]
    pool = ["chess", "music", "travel", "yoga", "books", "film", "surf", "food"]
    cases = []

    basic = [
        register("alice", 29, "berlin", ["books", "chess"]),
        register("bob", 31, "berlin", ["chess", "music"]),
        "MATCH alice 3",
        "FILTER 25 35 any any",
        "REPORT",
        "EXIT",
    ]
    cases.append(("01_smoke_basic", "smoke", "Small register/match/filter/report smoke.", basic))

    workflow = [
        register("carol", 27, "lisbon", ["surf", "yoga"]),
        register("dave", 30, "lisbon", ["yoga", "film"]),
        update("carol", 28, "porto", ["surf", "film"]),
        "MATCH carol 2",
        "REMOVE dave",
        "ROLLBACK 2",
        "REPORT",
        "",
        "QUIT",
    ]
    cases.append(("02_smoke_workflow", "smoke", "Stateful workflow terminated by QUIT.", workflow))

    func_register = [
        register("zoe", 22, "OSLO", ["Hiking", "READING"]),
        register("yuri", 27, "oslo", ["reading", "chess"]),
        "UPDATE yuri 24 oslo reading,hiking",
        "MATCH yuri 5",
        "FILTER 20 30 oslo any",
        "REPORT",
        register("mika", 26, "kyoto", ["hiking"]),
        "REMOVE zoe",
        "REPORT",
        "EXIT",
    ]
    cases.append(("03_func_register_update", "functional", "Canonicalization plus create/update/remove lifecycle.", func_register))

    func_match = [
        register("m1", 30, "berlin", ["chess", "music", "travel"]),
        register("m2", 30, "berlin", ["chess", "music"]),
        register("m3", 40, "berlin", ["chess"]),
        register("m4", 30, "lisbon", ["music", "travel"]),
        "MATCH m1 3",
        "MATCH m4 2",
        "MATCH nope 4",
        "EXIT",
    ]
    cases.append(("04_func_match_ranking", "functional", "Weighted compatibility ranking across cities and ages.", func_match))

    func_ties = [
        register("p10", 35, "oslo", ["chess", "books"]),
        register("p02", 35, "oslo", ["chess", "books"]),
        register("p01", 35, "oslo", ["books", "chess"]),
        register("p07", 35, "oslo", ["chess", "books"]),
        "MATCH p10 10",
        "FILTER 35 35 oslo books",
        "EXIT",
    ]
    cases.append(("05_func_tie_break", "functional", "Equal scores and shared counts break by id.", func_ties))

    func_filter = [
        register("f1", 18, "porto", ["surf"]),
        register("f2", 18, "porto", ["surf", "food"]),
        register("f3", 24, "lisbon", ["music"]),
        register("f4", 31, "porto", ["surf", "music"]),
        register("f5", 44, "kyoto", ["books"]),
        "FILTER 18 31 porto surf",
        "FILTER 18 31 any music",
        "FILTER 25 99 lisbon any",
        "FILTER 60 99 any any",
        "EXIT",
    ]
    cases.append(("06_func_filter_facets", "functional", "Combined age, city, and interest predicates.", func_filter))

    func_rollback = [
        register("ra", 20, "oslo", ["chess"]),
        register("rb", 21, "oslo", ["chess", "music"]),
        register("rc", 22, "oslo", ["music"]),
        update("rb", 31, "berlin", ["travel"]),
        "REMOVE rc",
        "ROLLBACK 1",
        "REPORT",
        "ROLLBACK 2",
        "REPORT",
        "EXIT",
    ]
    cases.append(("07_func_rollback_chain", "functional", "Newest-first inverse replay across mixed mutations.", func_rollback))

    func_rollback_cross = [
        register("k1", 26, "kyoto", ["food", "books"]),
        update("k1", 27, "porto", ["books", "surf"]),
        update("k1", 28, "porto", ["surf", "travel"]),
        "ROLLBACK 3",
        "MATCH k1 2",
        register("k2", 28, "porto", ["surf", "travel"]),
        "ROLLBACK 1",
        "FILTER 20 35 any any",
        "EXIT",
    ]
    cases.append(("08_func_rollback_cross_state", "functional", "Rollback restores older field versions before queries.", func_rollback_cross))

    func_report = [
        register("s1", 20, "berlin", ["chess", "music"]),
        register("s2", 30, "berlin", ["music"]),
        register("s3", 40, "lisbon", ["books"]),
        register("s4", 50, "kyoto", ["food", "books"]),
        "REPORT",
        "REMOVE s2",
        "REPORT",
        "FILTER 20 50 any books",
        "EXIT",
    ]
    cases.append(("09_func_report_stats", "functional", "Mean, lower median, city count, and interest leaders.", func_report))

    func_full = [
        register("a1", 24, "oslo", ["yoga", "film"]),
        register("a2", 25, "oslo", ["film", "travel"]),
        register("a3", 33, "lisbon", ["travel", "food"]),
        "MATCH a1 1",
        "FILTER 24 33 any travel",
        "UPDATE a3 34 lisbon food,travelling",
        "MATCH a2 10",
        "ROLLBACK 4",
        "FILTER 0 120 any any",
        "EXIT",
    ]
    cases.append(("10_func_cross_command", "functional", "Cross-command state, limit, and full rollback.", func_full))

    edge_empty = [
        "REPORT",
        "FILTER 0 120 any any",
        "ROLLBACK 0",
        "MATCH ghost 3",
        "",
        "EXIT",
    ]
    cases.append(("11_edge_empty", "boundary", "Operations against an empty registry.", edge_empty))

    edge_threshold = [
        register("t18", 18, "oslo", ["chess"]),
        register("t99", 99, "oslo", ["chess"]),
        "FILTER 18 18 any chess",
        "FILTER 99 99 any chess",
        "FILTER 19 98 any any",
        "MATCH t18 10",
        "ROLLBACK 100",
        "ROLLBACK 0",
        "FILTER 18 17 any any",
        "EXIT",
    ]
    cases.append(("12_edge_thresholds", "boundary", "Inclusive age, k, and rollback boundaries.", edge_threshold))

    edge_extremes = [
        register("x1", 17, "oslo", ["chess"]),
        register("x2", 100, "oslo", ["chess"]),
        "REGISTER x3 -2 oslo chess",
        "FILTER -1 20 any any",
        "MATCH x1 0",
        "ROLLBACK -2",
        "REGISTER x4 18 o chess,music,travel,yoga,books,film,surf,food,art",
        register("x5", 18, "oslo", ["chess"]),
        "REPORT",
        "EXIT",
    ]
    cases.append(("13_edge_zero_neg_extremes", "boundary", "Negative, zero, and over-limit field values.", edge_extremes))

    edge_single = [
        register("one", 30, "berlin", ["chess", "books"]),
        "MATCH one 10",
        "FILTER 30 30 any chess",
        register("two", 30, "berlin", ["chess", "books"]),
        register("six", 30, "berlin", ["chess", "books"]),
        "MATCH one 10",
        "REPORT",
        "ROLLBACK 1",
        "MATCH one 2",
        "EXIT",
    ]
    cases.append(("14_edge_single_and_ties", "boundary", "Singleton queries, lower median, and duplicate score ties.", edge_single))

    early = [
        register("e1", 21, "porto", ["surf"]),
        "EXIT",
        "REGISTER e2 22 porto surf",
        "REPORT",
        "THIS MUST NOT RUN",
    ]
    cases.append(("15_cf_early_exits", "control_flow", "EXIT short-circuits the stdin loop immediately.", early))

    loops = [
        register("l1", 19, "kyoto", ["food"]),
        register("l2", 29, "kyoto", ["food", "books"]),
        register("l3", 39, "kyoto", ["books"]),
        "FILTER 19 19 any food",
        "FILTER 19 19 kyoto books",
        "FILTER 90 99 any food",
        "MATCH l1 10",
        "ROLLBACK 0",
        "",
        "ROLLBACK 9",
        "FILTER 18 40 any any",
        "EXIT",
    ]
    cases.append(("16_cf_loop_guards", "control_flow", "Guard clauses, empty selections, and bounded replay loops.", loops))

    errors = [
        "BOGUS a b",
        "REGISTER",
        "REGISTER q1 200 berlin chess",
        "REGISTER q2 20 b chess",
        "REGISTER q3 20 berlin chess,chess",
        "UPDATE missing 20 berlin chess",
        "MATCH missing 1",
        "ROLLBACK",
        register("ok1", 20, "berlin", ["chess"]),
        "REPORT",
        "EXIT",
    ]
    cases.append(("17_err_syntax_args", "error_handling", "Malformed arity, types, and tokens followed by recovery.", errors))

    recovery = [
        register("r1", 30, "berlin", ["chess"]),
        register("r1", 31, "berlin", ["music"]),
        "UPDATE r9 20 oslo film",
        "REMOVE r9",
        "MATCH r9 2",
        "FILTER 20 10 any any",
        "ROLLBACK 5",
        update("r1", 32, "porto", ["chess", "travel"]),
        "ROLLBACK 1",
        "REMOVE r1",
        "ROLLBACK 1",
        "REPORT",
        "EXIT",
    ]
    cases.append(("18_err_domain_recovery", "error_handling", "Domain errors leave state intact for later recovery.", recovery))

    stress = []
    for i in range(80):
        pid = f"u{i:03d}"
        stress.append(register(pid, RNG.randint(18, 65), RNG.choice(cities),
                               RNG.sample(pool, RNG.randint(2, 6))))
    for i in range(80):
        pid = f"u{i:03d}"
        stress.append(update(pid, RNG.randint(18, 80), RNG.choice(cities),
                             RNG.sample(pool, RNG.randint(1, 5))))
    for i in range(80):
        stress.append(f"MATCH u{i:03d} {RNG.randint(1, 10)}")
    for i in range(80):
        low = RNG.randint(18, 50)
        stress.append(f"FILTER {low} {low + 20} {RNG.choice(cities + ['any'])} "
                      f"{RNG.choice(pool + ['any'])}")
    for _ in range(80):
        stress.append("REPORT")
    for i in range(40):
        stress.append(f"REMOVE u{i:03d}")
    for _ in range(40):
        stress.append(f"ROLLBACK {RNG.randint(0, 4)}")
    for i in range(80):
        stress.append(register(f"v{i:03d}", RNG.randint(18, 70), RNG.choice(cities),
                               RNG.sample(pool, RNG.randint(2, 5))))
    stress.append("REPORT")
    stress.append("EXIT")
    cases.append(("19_stress_scale", "stress", "600 mixed commands over 160 deterministic profiles.", stress))

    churn = []
    for i in range(40):
        churn.append(register(f"c{i:02d}", 18 + i, cities[i % 5],
                              RNG.sample(pool, RNG.randint(2, 5))))
    for cycle in range(20):
        first = f"c{(cycle % 30):02d}"
        second = f"c{((cycle + 10) % 35):02d}"
        churn.append(update(first, 18 + (cycle % 60), cities[cycle % 5],
                            RNG.sample(pool, RNG.randint(1, 5))))
        churn.append(f"MATCH {first} {RNG.randint(1, 6)}")
        churn.append(f"REMOVE {second}" if cycle % 4 else f"REMOVE missing{cycle}")
        churn.append("ROLLBACK 1")
        churn.append(f"FILTER {18 + cycle % 20} {40 + cycle % 40} any "
                     f"{RNG.choice(pool + ['any'])}")
    for cycle in range(20):
        churn.append(register(f"n{cycle:02d}", 25 + cycle % 40, cities[cycle % 5],
                              RNG.sample(pool, 3)))
        churn.append("REPORT" if cycle % 5 == 0 else "ROLLBACK 0")
    churn.append("EXIT")
    cases.append(("20_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback, and query cycles.", churn))
    return cases


def write_cases():
    cases_dir = ROOT / "cases"
    cases_dir.mkdir(parents=True, exist_ok=True)
    entries = []
    for case_id, tag, description, lines in build_cases():
        in_file = f"cases/{case_id}.in"
        out_file = f"cases/{case_id}.out"
        (ROOT / in_file).write_text("\n".join(lines) + "\n", encoding="utf-8")
        entries.append({
            "id": case_id, "tag": tag, "in_file": in_file, "out_file": out_file,
            "expected_exit_code": 0, "timeout_ms": 2000,
            "description": description,
        })
    manifest = {
        "schema_version": "2.0", "task_id": "p500_friendmatch",
        "default_timeout_ms": 2000, "float_tol": None, "cases": entries,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    return len(entries)


if __name__ == "__main__":
    count = write_cases()
    print(f"generated {count} cases")
