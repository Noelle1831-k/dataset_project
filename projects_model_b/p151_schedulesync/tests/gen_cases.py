"""Deterministic ScheduleSync case generator (seed 7777)."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
CASES_DATA = []


def case(case_id, tag, description, lines):
    CASES_DATA.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")


def functional_cases():
    case("03_func_register_filter", "functional",
         "Register a trio and exercise default and status filters.", [
             "REGISTER id=alpha title=alpha priority=4 start=0 duration=20",
             "REGISTER id=beta title=beta priority=2 start=120 duration=30",
             "REGISTER id=gamma title=gamma priority=5 start=240 duration=40",
             "FILTER",
             "FILTER status=PLANNED",
             "REPORT",
             "EXIT"])
    case("04_func_update_fields", "functional",
         "Update title, priority, and schedule fields with stable output.", [
             "REGISTER id=plan title=plan priority=2 start=420 duration=50",
             "UPDATE id=plan title=planning priority=5",
             "FILTER sort=priority",
             "UPDATE id=plan start=480 duration=25",
             "FILTER",
             "REPORT",
             "EXIT"])
    case("05_func_remove_report", "functional",
         "Remove a task, then verify filter and aggregate state.", [
             "REGISTER id=one title=one priority=1 start=0 duration=30",
             "REGISTER id=two title=two priority=3 start=100 duration=20",
             "REGISTER id=three title=three priority=2 start=200 duration=40",
             "FILTER",
             "REMOVE id=two",
             "FILTER",
             "REPORT",
             "EXIT"])
    case("06_func_rollback_single", "functional",
         "A single rollback restores the immediately prior registry.", [
             "REGISTER id=a title=a priority=3 start=0 duration=10",
             "REGISTER id=b title=b priority=4 start=20 duration=10",
             "REGISTER id=c title=c priority=2 start=40 duration=10",
             "FILTER",
             "ROLLBACK",
             "FILTER",
             "REPORT",
             "EXIT"])
    case("07_func_rollback_chain", "functional",
         "Two-step and one-step rollback replay distinct snapshots.", [
             "REGISTER id=a title=a priority=3 start=0 duration=20",
             "REGISTER id=b title=b priority=2 start=50 duration=20",
             "UPDATE id=a priority=5",
             "REMOVE id=b",
             "FILTER",
             "ROLLBACK steps=2",
             "FILTER",
             "ROLLBACK steps=1",
             "FILTER",
             "REPORT",
             "EXIT"])
    case("08_func_filter_sort", "functional",
         "Multi-key sorting, priority bounds, time windows, and limit.", [
             "REGISTER id=p1 title=p1 priority=5 start=0 duration=20",
             "REGISTER id=q1 title=q1 priority=3 start=100 duration=20",
             "REGISTER id=r1 title=r1 priority=1 start=200 duration=20",
             "REGISTER id=s1 title=s1 priority=5 start=300 duration=20",
             "REGISTER id=t1 title=t1 priority=3 start=400 duration=20",
             "FILTER sort=priority limit=2",
             "FILTER min_priority=3 max_priority=4 sort=id",
             "FILTER from=100 to=300",
             "FILTER status=ALL priority=3 limit=1",
             "REPORT",
             "EXIT"])
    case("09_func_report_stats", "functional",
         "Status counts, window report, lower median, p90, and completion.", [
             "REGISTER id=a title=a priority=4 start=0 duration=20",
             "REGISTER id=b title=b priority=2 start=30 duration=40",
             "REGISTER id=c title=c priority=5 start=80 duration=10",
             "UPDATE id=c status=DONE",
             "REGISTER id=d title=d priority=1 start=100 duration=30",
             "UPDATE id=d status=SKIPPED",
             "REGISTER id=e title=e priority=3 start=200 duration=50",
             "REPORT",
             "REPORT from=30 to=100",
             "FILTER status=DONE",
             "REPORT",
             "EXIT"])
    case("10_func_state_conflicts", "functional",
         "Overlap policy, transitions, reopen, and schedule mutation guards.", [
             "REGISTER id=a title=a priority=3 start=0 duration=60",
             "REGISTER id=b title=b priority=2 start=30 duration=30",
             "UPDATE id=a start=120",
             "UPDATE id=a status=DONE",
             "UPDATE id=a start=200 duration=10",
             "UPDATE id=a status=SKIPPED",
             "UPDATE id=a status=PLANNED",
             "REGISTER id=c title=c priority=1 start=30 duration=30",
             "UPDATE id=c start=60 duration=30",
             "UPDATE id=c start=90 duration=30",
             "UPDATE id=c start=90 duration=20",
             "FILTER",
             "REPORT",
             "EXIT"])


def boundary_cases():
    case("11_edge_empty", "boundary",
         "Empty registry, empty views, missing ids, and empty rollback.", [
             "",
             "FILTER",
             "REPORT",
             "FILTER status=ALL limit=1",
             "ROLLBACK",
             "UPDATE id=ghost",
             "REMOVE id=ghost",
             "REPORT from=999 to=1000",
             "EXIT"])
    case("12_edge_thresholds", "boundary",
         "Exact priority, start, and duration boundaries plus invalid sweeps.", [
             "REGISTER id=min title=min priority=1 start=0 duration=1",
             "REGISTER id=max title=max priority=5 start=1438 duration=1",
             "FILTER priority=1",
             "FILTER priority=5",
             "FILTER from=1438 to=1439",
             "REPORT from=0 to=1439",
             "REGISTER id=bad1 title=b1 priority=0 start=0 duration=1",
             "REGISTER id=bad2 title=b2 priority=6 start=0 duration=1",
             "REGISTER id=bad3 title=b3 priority=1 start=1440 duration=1",
             "REGISTER id=bad4 title=b4 priority=1 start=0 duration=0",
             "REGISTER id=bad5 title=b5 priority=1 start=0 duration=481",
             "UPDATE id=min priority=5",
             "FILTER limit=1",
             "EXIT"])
    case("13_edge_zero_neg_extremes", "boundary",
         "Zero report, negatives, oversized text numbers, and range guards.", [
             "REPORT",
             "REGISTER id=neg title=neg priority=-1 start=0 duration=1",
             "REGISTER id=big title=big priority=1 start=999999999999 duration=1",
             "FILTER limit=0",
             "FILTER from=10 to=5",
             "ROLLBACK steps=0",
             "ROLLBACK steps=999",
             "FILTER limit=999999999999",
             "FILTER status=PLANNED",
             "EXIT"])
    case("14_edge_single_and_ties", "boundary",
         "Single-record views and tied priorities with deterministic ids.", [
             "REGISTER id=c title=c priority=3 start=80 duration=20",
             "REGISTER id=a title=a priority=3 start=0 duration=20",
             "REGISTER id=b title=b priority=3 start=40 duration=20",
             "FILTER sort=id",
             "FILTER sort=priority limit=1",
             "FILTER priority=3 limit=2",
             "FILTER status=PLANNED",
             "REPORT from=0 to=0",
             "EXIT"])


def control_cases():
    case("15_cf_early_exits", "control_flow",
         "QUIT short-circuits the loop after producing partial output.", [
             "FILTER",
             "REGISTER id=early title=early priority=2 start=0 duration=10",
             "UPDATE id=early priority=4",
             "QUIT",
             "REGISTER id=late title=late priority=1 start=20 duration=10",
             "FILTER",
             "EXIT"])
    case("16_cf_loop_continue_break", "control_flow",
         "Blank lines and recoverable errors continue until EXIT breaks.", [
             "",
             "FILTER status=PLANNED",
             "FILTER broken",
             "BOGUS",
             "REGISTER id=loop title=loop priority=2 start=0 duration=20",
             "REGISTER id=loop title=loop priority=2 start=0 duration=20",
             "FILTER priority=2",
             "UPDATE id=loop status=DONE",
             "UPDATE id=loop status=SKIPPED",
             "FILTER status=DONE",
             "REPORT",
             "EXIT",
             "REGISTER id=after title=after priority=1 start=40 duration=10"])


def error_cases():
    case("17_err_syntax_args", "error_handling",
         "Malformed pairs, duplicate keys, bad types, unknown keys, then recovery.", [
             "REGISTER id=a title=x priority",
             "REGISTER id=a id=b title=x priority=1 start=0 duration=1",
             "BOGUS x=1",
             "REGISTER id=a title=x priority=abc start=0 duration=1",
             "REGISTER id=a title=x priority=1 start=0 duration=1 extra=9",
             "FILTER sort=nope",
             "FILTER status=done",
             "REPORT bad=1",
             "REGISTER id=recover title=recover priority=2 start=0 duration=20",
             "FILTER",
             "EXIT"])
    case("18_err_domain_recovery", "error_handling",
         "Domain errors followed by valid transitions and churn recovery.", [
             "REGISTER id=a title=a priority=2 start=0 duration=20",
             "REGISTER id=a title=a priority=2 start=0 duration=20",
             "REGISTER id=b title=b priority=1 start=10 duration=10",
             "REMOVE id=ghost",
             "ROLLBACK steps=99",
             "UPDATE id=a status=DONE",
             "UPDATE id=a start=10 duration=5",
             "REGISTER id=c title=c priority=4 start=30 duration=20",
             "UPDATE id=c status=SKIPPED",
             "UPDATE id=c status=DONE",
             "REPORT",
             "REGISTER id=d title=d priority=3 start=50 duration=10",
             "FILTER",
             "EXIT"])


def stress_cases():
    lines = []
    for i in range(600):
        task_id = "s{:03d}".format(i % 120)
        kind = i % 6
        if kind == 0:
            priority = rng.randint(1, 5)
            start = rng.randint(0, 1430)
            duration = rng.randint(1, 60)
            lines.append("REGISTER id={} title={} priority={} start={} duration={}"
                         .format(task_id, task_id, priority, start, duration))
        elif kind == 1:
            lines.append("FILTER limit=8 sort=priority")
        elif kind == 2:
            lines.append("UPDATE id={} priority={}".format(
                task_id, rng.randint(1, 5)))
        elif kind == 3:
            lines.append("REMOVE id={}".format(task_id))
        elif kind == 4:
            lines.append("REPORT from={} to={}".format(
                rng.randint(0, 700), rng.randint(700, 1439)))
        else:
            lines.append("ROLLBACK steps={}".format(rng.randint(1, 3)))
    lines.append("EXIT")
    case("19_stress_scale", "stress",
         "Six hundred deterministic mixed mutations, views, and reports.",
         lines)

    churn = []
    for cycle in range(99):
        task_id = "n{:03d}".format(cycle)
        churn.append("REGISTER id={} title={} priority={} start={} duration=5"
                     .format(task_id, task_id, (cycle % 5) + 1,
                             (cycle * 13) % 1435))
        churn.append("UPDATE id={} priority={}".format(
            task_id, ((cycle + 2) % 5) + 1))
        churn.append("FILTER limit=4 sort=priority")
        churn.append("REMOVE id={}".format(task_id))
        churn.append("ROLLBACK steps=1")
        churn.append("UPDATE id={} status=DONE".format(task_id))
        churn.append("REPORT")
    while len(churn) < 699:
        churn.append("FILTER from=100 to=900 sort=start limit=3")
    churn.append("EXIT")
    case("20_stress_adversarial_churn", "stress",
         "Interleaved create-update-remove-rollback-done cycles at scale.",
         churn)


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    case("01_smoke_basic", "smoke",
         "Two registrations, a full filter, and a report.", [
             "REGISTER id=focus title=focus priority=4 start=540 duration=60",
             "REGISTER id=review title=review priority=2 start=660 duration=30",
             "FILTER",
             "REPORT",
             "EXIT"])
    case("02_smoke_workflow", "smoke",
         "Register, update twice, filter by status, and report.", [
             "REGISTER id=standup title=standup priority=3 start=540 duration=30",
             "UPDATE id=standup priority=5",
             "UPDATE id=standup start=600 duration=45",
             "FILTER status=PLANNED",
             "REPORT",
             "EXIT"])
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p151_schedulesync",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_DATA,
    }
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
    print("generated {} cases".format(len(CASES_DATA)))


if __name__ == "__main__":
    main()
