"""Deterministic case generator for the TaskOrganizer Model-B cohort."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
MANIFEST = {"schema_version": "2.0", "task_id": "p282_taskorganizer", "default_timeout_ms": 2000,
            "float_tol": None, "cases": []}


def add(case_id, tag, text, description):
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text.strip() + "\n")
    MANIFEST["cases"].append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description})
    return path


def base():
    return "\n".join([
        "REGISTER id=a pri=1 start=0 dur=30",
        "REGISTER id=b pri=3 start=100 dur=40",
        "REGISTER id=c pri=5 start=300 dur=60 done=1",
        "FILTER status=pending sort=score limit=5",
        "REPORT"])


def build():
    add("01_smoke_basic", "smoke", "REPORT\nFILTER\nLEADERBOARD\nEXIT", "empty-state smoke")
    add("02_smoke_workflow", "smoke", base() + "\nEXIT", "register and inspect workflow")
    add("03_func_register", "functional", "\n".join([
        "REGISTER id=alpha pri=2 start=10 dur=25",
        "REGISTER id=beta pri=4 start=40 dur=20",
        "REGISTER id=alpha pri=1 start=400 dur=10",
        "REGISTER id=gamma pri=2 start=20 dur=15",
        "REGISTER id=delta pri=3 start=80 dur=10 done=1",
        "REGISTER id=epsilon pri=2 start=35 dur=15 done=1",
        "REMOVE id=beta",
        "REGISTER id=beta pri=5 start=900 dur=20",
        "FILTER sort=id limit=20", "EXIT"]), "registration, duplicates, overlaps and reuse")
    add("04_func_update", "functional", "\n".join([
        "REGISTER id=u1 pri=4 start=0 dur=50",
        "UPDATE id=u1 pri=2",
        "UPDATE id=u1 start=100 dur=80",
        "UPDATE id=u1 done=1 start=0 dur=50",
        "REGISTER id=u2 pri=3 start=10 dur=20",
        "UPDATE id=u1 done=0 pri=3 start=0 dur=10",
        "UPDATE id=u1 done=0 start=5 dur=15",
        "UPDATE id=u2",
        "UPDATE id=missing pri=1",
        "UPDATE id=u1 pri=9",
        "FILTER sort=start limit=20", "EXIT"]), "field updates, overlap policy and recovery")
    add("05_func_remove", "functional", "\n".join([
        "REGISTER id=r1 pri=1 start=0 dur=10",
        "REGISTER id=r2 pri=2 start=20 dur=10",
        "REMOVE id=r2",
        "REMOVE id=r2",
        "REMOVE id=bad!",
        "REMOVE id=r1",
        "FILTER", "REPORT", "EXIT"]), "removal and missing-id behavior")
    add("06_func_rollback_chain", "functional", "\n".join([
        "REGISTER id=a pri=1 start=0 dur=10",
        "REGISTER id=b pri=2 start=20 dur=10",
        "UPDATE id=a pri=5",
        "REMOVE id=b",
        "ROLLBACK steps=1", "REPORT", "ROLLBACK steps=2", "REPORT",
        "ROLLBACK steps=3", "REPORT", "ROLLBACK steps=100", "EXIT"]),
        "multi-step snapshot rollback chain")
    add("07_func_filter_status", "functional", "\n".join([
        "REGISTER id=p1 pri=1 start=0 dur=10",
        "REGISTER id=p2 pri=2 start=10 dur=10",
        "REGISTER id=d1 pri=1 start=20 dur=10 done=1",
        "REGISTER id=d2 pri=5 start=30 dur=10 done=1",
        "FILTER status=pending", "FILTER status=done", "FILTER pri_min=2 pri_max=4",
        "FILTER start_from=10 start_to=20", "EXIT"]), "predicate branches")
    add("08_func_filter_sort", "functional", "\n".join([
        "REGISTER id=z pri=2 start=10 dur=20",
        "REGISTER id=a pri=2 start=10 dur=20 done=1",
        "REGISTER id=m pri=1 start=50 dur=10",
        "REGISTER id=q pri=5 start=0 dur=100",
        "FILTER sort=score limit=20", "FILTER sort=start limit=3",
        "FILTER sort=pri limit=20", "FILTER sort=id limit=2", "LEADERBOARD limit=20", "EXIT"]),
        "all deterministic sort modes and limits")
    add("09_func_leaderboard", "functional", "\n".join([
        "REGISTER id=s1 pri=1 start=100 dur=50",
        "REGISTER id=s2 pri=1 start=100 dur=50 done=1",
        "REGISTER id=s3 pri=2 start=100 dur=50",
        "REGISTER id=s4 pri=1 start=0 dur=10",
        "REGISTER id=s5 pri=1 start=0 dur=10 done=1",
        "LEADERBOARD", "LEADERBOARD limit=1", "LEADERBOARD limit=20", "EXIT"]),
        "leaderboard ranking and pending-only policy")
    add("10_func_report", "functional", "\n".join([
        "REPORT",
        "REGISTER id=a pri=1 start=0 dur=10",
        "REGISTER id=b pri=2 start=100 dur=20",
        "REGISTER id=c pri=3 start=300 dur=30 done=1",
        "REPORT", "UPDATE id=b done=1", "REPORT", "EXIT"]), "report statistics transitions")
    add("11_edge_empty", "boundary", "\n\nREPORT\nFILTER\nLEADERBOARD\nROLLBACK steps=1\nREMOVE id=x\n\nEXIT",
        "empty registry and boundary requests")
    add("12_edge_thresholds", "boundary", "\n".join([
        "REGISTER id=lo pri=1 start=0 dur=1",
        "REGISTER id=hi pri=5 start=1000 dur=500",
        "REGISTER id=mid pri=2 start=999 dur=1",
        "REGISTER id=last pri=4 start=500 dur=500 done=1",
        "FILTER pri_min=1 pri_max=1", "FILTER pri_min=5 pri_max=5",
        "FILTER start_to=0", "FILTER start_from=1000",
        "FILTER start_from=999 start_to=999",
        "UPDATE id=hi start=0 dur=1",
        "FILTER start_to=1000 limit=20", "EXIT"]), "inclusive numeric thresholds")
    add("13_edge_zero_neg_extremes", "boundary", "\n".join([
        "REGISTER id=n pri=0 start=0 dur=1",
        "REGISTER id=n pri=6 start=0 dur=1",
        "REGISTER id=n pri=1 start=-1 dur=1",
        "REGISTER id=n pri=1 start=1001 dur=1",
        "REGISTER id=n pri=1 start=0 dur=0",
        "REGISTER id=n pri=1 start=0 dur=501",
        "REGISTER id=n pri=1 start=0 dur=1 done=-1",
        "REGISTER id=ok pri=1 start=0 dur=1",
        "UPDATE id=ok done=2",
        "UPDATE id=ok done=0 start=0 dur=500",
        "REPORT", "EXIT"]), "negative and maximum boundary rejection")
    add("14_edge_single_and_ties", "boundary", "\n".join([
        "REGISTER id=zeta pri=3 start=100 dur=100",
        "REGISTER id=alpha pri=3 start=200 dur=50",
        "REGISTER id=middle pri=3 start=200 dur=50 done=1",
        "FILTER sort=score limit=20", "LEADERBOARD limit=20",
        "FILTER status=done", "EXIT"]), "single-task and equal-score tie breaks")
    add("15_cf_early_exits", "control_flow", "\n".join([
        "BOGUS x=1", "REGISTER id=e1 pri=1 start=0 dur=10", "EXIT",
        "REGISTER id=never pri=1 start=100 dur=10", "REPORT"]), "early EXIT short-circuits later lines")
    add("16_cf_loop_continue_break", "control_flow", "\n".join([
        "NOPE", "REGISTER id=a", "REGISTER id=b pri=x start=0 dur=1",
        "REGISTER id=c pri=1 start=0 dur=10", "REGISTER id=d pri=2 start=5 dur=10",
        "UPDATE id=c pri=3 done=0", "REMOVE id=missing", "FILTER sort=bogus",
        "FILTER sort=start", "LEADERBOARD limit=0", "REPORT", "QUIT",
        "REPORT"]), "invalid lines continue until QUIT")
    add("17_err_syntax_args", "error_handling", "\n".join([
        "register", "REGISTER id=a", "REGISTER id=a pri=1 start=0 dur=1 extra=2",
        "REGISTER id=a pri=one start=0 dur=1", "REGISTER id=a pri=1 start=0 dur=1 x",
        "UPDATE", "UPDATE id=x", "REMOVE", "ROLLBACK", "ROLLBACK steps=abc",
        "REPORT id=x", "FILTER sort=nope", "FILTER limit=0", "LEADERBOARD k=2",
        "REGISTER id=ok pri=2 start=50 dur=10", "REPORT", "EXIT"]), "syntax, types, argument arity")
    add("18_err_domain_recovery", "error_handling", "\n".join([
        "REGISTER id=a pri=1 start=0 dur=10",
        "REGISTER id=a pri=2 start=50 dur=10",
        "REGISTER id=b pri=1 start=5 dur=10",
        "UPDATE id=missing pri=2", "UPDATE id=a done=7",
        "ROLLBACK steps=100", "ROLLBACK steps=0",
        "FILTER pri_min=4 pri_max=2", "FILTER start_from=10 start_to=5",
        "REMOVE id=a", "FILTER", "REGISTER id=c pri=4 start=100 dur=20",
        "LEADERBOARD", "REPORT", "EXIT"]), "domain errors followed by valid recovery")
    lines = []
    for i in range(100):
        lines.append("REGISTER id=t%03d pri=%d start=%d dur=6" % (i, i % 5 + 1, i * 8))
    for i in range(500):
        kind = i % 5
        if kind == 0:
            lines.append("UPDATE id=t%03d pri=%d" % (i % 100, (i + 2) % 5 + 1))
        elif kind == 1:
            lines.append("FILTER pri_min=%d pri_max=5 sort=score limit=%d" % (i % 4 + 1, i % 20 + 1))
        elif kind == 2:
            lines.append("LEADERBOARD limit=%d" % (i % 20 + 1))
        elif kind == 3:
            lines.append("REPORT")
        else:
            lines.append("UPDATE id=t%03d done=%d" % (i % 100, (i // 5) % 2))
    add("19_stress_scale", "stress", "\n".join(lines + ["REPORT", "EXIT"]), "600 deterministic commands")
    lines = []
    for i in range(40):
        ident = "x%03d" % i
        start = (i * 7) % 900
        lines.extend([
            "REGISTER id=%s pri=%d start=%d dur=5" % (ident, i % 5 + 1, start),
            "UPDATE id=%s pri=%d done=%d" % (ident, (i + 1) % 5 + 1, i % 2),
            "FILTER status=%s sort=%s limit=5" % ("done" if i % 2 else "pending", "score"),
            "ROLLBACK steps=1",
            "REMOVE id=%s" % ident,
            "REPORT"])
    add("20_stress_adversarial_churn", "stress", "\n".join(lines + ["LEADERBOARD limit=20", "EXIT"]),
        "240 interleaved churn and rollback commands")
    add("21_func_cross_state", "functional", "\n".join([
        "REGISTER id=k1 pri=2 start=0 dur=20",
        "REGISTER id=k2 pri=1 start=25 dur=20",
        "FILTER status=pending sort=score",
        "UPDATE id=k2 done=1",
        "ROLLBACK steps=1",
        "LEADERBOARD limit=2",
        "UPDATE id=k1 start=24",
        "REGISTER id=k3 pri=3 start=60 dur=10",
        "ROLLBACK steps=2",
        "REPORT",
        "FILTER sort=start", "EXIT"]), "cross-command state and rollback interaction")
    add("22_edge_precedence", "boundary", "\n".join([
        "REGISTER id=a pri=1 start=0 dur=10",
        "REGISTER id=b pri=2 start=10 dur=10 done=1",
        "FILTER status=pending pri_min=1 pri_max=5 start_from=0 start_to=1000 limit=20",
        "FILTER status=done pri_min=2 pri_max=2 start_from=10 start_to=10",
        "FILTER pri_min=5 pri_max=1",
        "FILTER start_from=20 start_to=10",
        "FILTER limit=21", "FILTER limit=1", "EXIT"]), "filter predicate precedence and range guards")
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(MANIFEST, handle, indent=2)
        handle.write("\n")


if __name__ == "__main__":
    os.makedirs(CASES, exist_ok=True)
    build()
    print("generated %d cases" % len(MANIFEST["cases"]))
