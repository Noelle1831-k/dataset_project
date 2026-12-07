"""Generate the deterministic 20-case sleep-tracker conformance corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
manifest = {"schema_version": "2.0", "task_id": "p275_personalized_sleep_tracker",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}

def add(cid, tag, lines, desc):
    """Write one input file and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    name = f"{cid}.in"
    (CASES / name).write_text("\n".join(lines) + "\n")
    manifest["cases"].append({"id": cid, "tag": tag, "in_file": f"cases/{name}",
        "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": desc})

add("01_smoke_basic", "smoke", [
    "REGISTER user=alice bed=2300 wake=0700 goal=480",
    "LOG user=alice date=20250101 quality=80 caffeine=2 exercise=5",
    "QUERY user=alice", "REPORT user=alice", "EXIT"], "basic registration, log and inspection")
add("02_smoke_workflow", "smoke", [
    "REGISTER user=a bed=2230 wake=0630 goal=480",
    "REGISTER user=b bed=0000 wake=0800 goal=450",
    "LOG user=a date=20250102 quality=75 caffeine=1 exercise=4",
    "QUERY scope=all sort=score order=desc limit=2",
    "REPORT scope=all", "QUIT"], "two-profile query and cohort summary")
add("03_func_register_lookup", "functional", [
    "REGISTER user=zoe bed=2145 wake=0545 goal=480", "REGISTER user=amy bed=2330 wake=0730 goal=450",
    "QUERY user=zoe", "QUERY user=amy", "REPORT user=zoe",
    "QUERY scope=all sort=user order=asc", "EXIT"], "registration plus identifier ordering")
add("04_func_log_scores", "functional", [
    "REGISTER user=c bed=2200 wake=0600 goal=480",
    "LOG user=c date=20250103 quality=90 caffeine=0 exercise=8",
    "LOG user=c date=20250104 quality=40 caffeine=7 exercise=2",
    "LOG user=c date=20250105 quality=65 caffeine=3 exercise=6",
    "QUERY user=c", "REPORT user=c", "EXIT"], "latest-log score and advice branches")
add("05_func_update_policy", "functional", [
    "REGISTER user=d bed=2300 wake=0700 goal=480",
    "UPDATE user=d goal=420", "QUERY user=d",
    "UPDATE user=d bed=0100 wake=0900", "QUERY user=d",
    "UPDATE user=d wake=0645", "REPORT user=d", "EXIT"], "schedule updates alter duration and advice")
add("06_func_remove_history", "functional", [
    "REGISTER user=e bed=2300 wake=0700 goal=480",
    "LOG user=e date=20250106 quality=70 caffeine=2 exercise=5",
    "REGISTER user=f bed=2200 wake=0600 goal=480", "REMOVE user=e",
    "QUERY user=e", "LOG user=e date=20250107 quality=50 caffeine=1 exercise=4",
    "QUERY scope=all", "REPORT scope=all", "EXIT"], "removal deletes profile and nightly history")
add("07_func_rollback_chains", "functional", [
    "REGISTER user=a bed=2300 wake=0700 goal=480",
    "LOG user=a date=20250101 quality=80 caffeine=2 exercise=5",
    "REGISTER user=b bed=2200 wake=0600 goal=450",
    "UPDATE user=a goal=420", "ROLLBACK steps=2", "QUERY user=b",
    "QUERY user=a", "ROLLBACK steps=2", "REPORT scope=all",
    "REGISTER user=c bed=2330 wake=0730 goal=480", "ROLLBACK steps=1",
    "QUERY scope=all", "EXIT"], "multi-version rollback followed by recovery")
add("08_func_query_sort", "functional", [
    "REGISTER user=aa bed=2200 wake=0600 goal=480",
    "REGISTER user=bb bed=2300 wake=0700 goal=450",
    "REGISTER user=cc bed=0000 wake=0800 goal=420",
    "LOG user=aa date=20250101 quality=60 caffeine=3 exercise=4",
    "LOG user=bb date=20250101 quality=80 caffeine=1 exercise=6",
    "LOG user=cc date=20250101 quality=70 caffeine=5 exercise=2",
    "QUERY scope=all sort=duration order=asc limit=5",
    "QUERY scope=all sort=quality order=desc limit=2",
    "QUERY scope=all sort=user order=desc limit=3", "EXIT"], "all sort keys and limit handling")
add("09_func_query_filter", "functional", [
    "REGISTER user=p bed=2200 wake=0600 goal=480",
    "REGISTER user=q bed=2300 wake=0700 goal=450",
    "REGISTER user=r bed=0000 wake=0800 goal=420",
    "LOG user=p date=20250101 quality=91 caffeine=9 exercise=1",
    "LOG user=q date=20250101 quality=55 caffeine=2 exercise=5",
    "LOG user=r date=20250101 quality=35 caffeine=6 exercise=0",
    "QUERY scope=all min_quality=60 sort=score limit=3",
    "QUERY scope=all max_caffeine=4 order=asc",
    "QUERY scope=all min_quality=99 max_caffeine=0", "EXIT"], "predicate filters and empty selection")
add("10_func_report_cohort", "functional", [
    "REGISTER user=s1 bed=2200 wake=0600 goal=480", "REGISTER user=s2 bed=2300 wake=0700 goal=480",
    "REGISTER user=s3 bed=0000 wake=0800 goal=480", "REGISTER user=s4 bed=2100 wake=0500 goal=480",
    "LOG user=s1 date=20250101 quality=10 caffeine=10 exercise=0",
    "LOG user=s2 date=20250101 quality=50 caffeine=5 exercise=3",
    "LOG user=s3 date=20250101 quality=90 caffeine=0 exercise=9",
    "LOG user=s4 date=20250101 quality=100 caffeine=1 exercise=10",
    "REPORT scope=all", "QUERY scope=all sort=score limit=4",
    "REPORT user=s2", "EXIT"], "mean, median, percentile and outlier rollup")
add("11_edge_empty", "boundary", ["", "   ", "\t", "QUERY scope=all", "REPORT scope=all",
    "ROLLBACK steps=1", "EXIT"], "empty state and ignored whitespace")
add("12_edge_thresholds", "boundary", [
    "REGISTER user=lo bed=0000 wake=0000 goal=240",
    "REGISTER user=hi bed=2359 wake=0000 goal=720",
    "LOG user=lo date=20000101 quality=0 caffeine=0 exercise=0",
    "LOG user=hi date=21001231 quality=100 caffeine=10 exercise=10",
    "UPDATE user=lo goal=240", "UPDATE user=hi goal=719",
    "QUERY scope=all min_quality=0 max_caffeine=10 limit=50",
    "REPORT user=lo", "REPORT user=hi", "EXIT"], "inclusive range endpoints and goal sweeps")
add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER user=zero bed=1200 wake=1200 goal=240",
    "LOG user=zero date=20250101 quality=0 caffeine=0 exercise=0",
    "REGISTER user=neg bed=0001 wake=0000 goal=720",
    "LOG user=neg date=20250101 quality=100 caffeine=10 exercise=10",
    "QUERY user=zero", "QUERY user=neg",
    "QUERY scope=all sort=duration order=asc limit=2",
    "REPORT scope=all", "EXIT"], "zero duration, midnight wrap and extreme habits")
add("14_edge_single_and_ties", "boundary", [
    "REGISTER user=t1 bed=2300 wake=0700 goal=480",
    "REGISTER user=t2 bed=2300 wake=0700 goal=480",
    "REGISTER user=t3 bed=2300 wake=0700 goal=480",
    "LOG user=t3 date=20250101 quality=80 caffeine=2 exercise=5",
    "LOG user=t2 date=20250101 quality=80 caffeine=2 exercise=5",
    "LOG user=t1 date=20250101 quality=80 caffeine=2 exercise=5",
    "QUERY scope=all sort=score order=desc",
    "QUERY scope=all sort=user order=asc limit=1", "REPORT scope=all", "EXIT"], "complete tie and limit-one handling")
add("15_cf_early_exits", "control_flow", [
    "REGISTER user=early bed=2200 wake=0600 goal=480",
    "QUERY user=early",
    "EXIT", "REGISTER user=never bed=2300 wake=0700 goal=480",
    "LOG user=never date=20250101 quality=80 caffeine=0 exercise=5"], "EXIT short-circuits remaining input")
add("16_cf_loop_continue_break", "control_flow", [
    "REGISTER user=loop bed=2200 wake=0600 goal=480",
    "LOG user=loop date=20250101 quality=60 caffeine=5 exercise=2",
    "UPDATE user=loop goal=480",
    "LOG user=loop date=20250102 quality=61 caffeine=4 exercise=3",
    "UPDATE user=loop bed=2215",
    "LOG user=loop date=20250103 quality=62 caffeine=3 exercise=4",
    "QUERY user=loop", "REPORT user=loop", "QUIT", "REPORT scope=all"], "alternating command loop and QUIT guard")
add("17_err_syntax_args", "error_handling", [
    "REGISTER", "REGISTER user=x bed=2300 wake=0700 goal=480 extra=1",
    "REGISTER user=x bed=2300 wake=0700",
    "REGISTER user=x bed=2300 wake=700 goal=480",
    "BOGUS user=x", "LOG user=x date=20250101 quality=80 caffeine=2 exercise=5",
    "EXIT now", "EXIT"], "malformed arity, fields, values and command recovery")
add("18_err_domain_recovery", "error_handling", [
    "REGISTER user=one bed=2300 wake=0700 goal=480",
    "REGISTER user=one bed=2200 wake=0600 goal=450",
    "LOG user=one date=20250101 quality=101 caffeine=2 exercise=5",
    "LOG user=missing date=20250101 quality=80 caffeine=2 exercise=5",
    "UPDATE user=one field=goal goal=500",
    "UPDATE user=missing goal=500", "ROLLBACK steps=0", "ROLLBACK steps=9",
    "LOG user=one date=20250101 quality=80 caffeine=2 exercise=5",
    "UPDATE user=one goal=450", "ROLLBACK steps=1", "QUERY user=one",
    "REGISTER user=two bed=0100 wake=0900 goal=480", "REPORT scope=all", "EXIT"],
    "domain errors followed by successful recovery and rollback")

for i in range(24):
    uid = f"u{i:02d}"
    add_lines = [f"REGISTER user={uid} bed={2200 + i % 3 * 30:04d} wake={600 + i % 4 * 15:04d} goal={420 + i % 5 * 30}"]
    for j in range(6):
        add_lines.append(f"LOG user={uid} date=202501{j + 1:02d} quality={(i * 7 + j * 11) % 101} "
                         f"caffeine={(i + j) % 11} exercise={(i * 2 + j) % 11}")
    manifest["_pending_stress"] = manifest.get("_pending_stress", []) + add_lines
stress = ["REGISTER user=seed bed=2300 wake=0700 goal=480"]
for i in range(24):
    uid = f"u{i:02d}"
    stress.append(f"REGISTER user={uid} bed={2200 + i % 3 * 30:04d} wake={600 + i % 4 * 15:04d} goal={420 + i % 5 * 30}")
    for j in range(6):
        stress.append(f"LOG user={uid} date=202501{j + 1:02d} quality={(i * 7 + j * 11) % 101} "
                      f"caffeine={(i + j) % 11} exercise={(i * 2 + j) % 11}")
for i in range(24):
    stress.append(f"UPDATE user=u{i:02d} goal={450 + i % 6 * 30}")
for i in range(0, 24, 4):
    stress.append(f"REMOVE user=u{i:02d}")
    stress.append("ROLLBACK steps=2")
while len(stress) < 560:
    pick = RNG.randrange(18)
    if len(stress) % 5 == 0:
        stress.append(f"REPORT user=u{pick:02d}")
    elif len(stress) % 7 == 0:
        stress.append(f"QUERY scope=all sort={RNG.choice(['score', 'quality', 'duration', 'user'])} "
                      f"order={RNG.choice(['asc', 'desc'])} limit={RNG.randint(1, 12)}")
    elif len(stress) % 11 == 0:
        stress.append(f"QUERY user=u{pick:02d}")
    else:
        stress.append(f"LOG user=u{pick:02d} date=202502{(len(stress) % 20) + 1:02d} "
                      f"quality={(pick * 13 + len(stress)) % 101} caffeine={pick % 11} exercise={(pick + 3) % 11}")
stress += ["REPORT scope=all", "QUERY scope=all sort=score order=desc limit=10", "EXIT"]
add("19_stress_scale", "stress", stress, "deterministic scale run near 600 commands")

churn = []
for i in range(8):
    churn.append(f"REGISTER user=c{i} bed={2000 + i * 20:04d} wake={500 + i * 20:04d} goal={450 + i * 20}")
for cycle in range(70):
    uid = f"c{cycle % 8}"
    churn.append(f"LOG user={uid} date=202503{(cycle % 20) + 1:02d} quality={(cycle * 9) % 101} "
                 f"caffeine={cycle % 11} exercise={(cycle * 3) % 11}")
    churn.append(f"UPDATE user={uid} goal={420 + (cycle * 30) % 300}")
    if cycle % 9 == 0:
        churn.append("ROLLBACK steps=1")
    if cycle % 7 == 0:
        churn.append(f"REMOVE user={uid}")
        churn.append(f"REGISTER user={uid} bed=2200 wake=0600 goal=480")
    churn.append(f"QUERY scope=all sort={RNG.choice(['score', 'quality', 'duration'])} "
                 f"order={RNG.choice(['asc', 'desc'])} limit={RNG.randint(1, 8)}")
    if cycle % 5 == 0:
        churn.append("REPORT scope=all")
churn += ["QUERY scope=all sort=user order=asc limit=8", "REPORT scope=all", "EXIT"]
add("20_stress_adversarial_churn", "stress", churn, "interleaved create, update, remove, rollback and queries")

manifest.pop("_pending_stress", None)
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(f"generated={len(manifest['cases'])} tags={sorted({c['tag'] for c in manifest['cases']})}")
