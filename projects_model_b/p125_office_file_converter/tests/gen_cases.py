"""Generate the deterministic Model-B protocol case suite."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
CASES = os.path.join(HERE, "cases")
TASK_ID = "p125_office_file_converter"
RNG = random.Random(7777)
CASES_LIST = []


def add(name, tag, lines, description):
    text = "\n".join(lines) + "\n"
    path = os.path.join(CASES, name + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append({
        "id": name, "tag": tag, "in_file": "cases/" + name + ".in",
        "out_file": "cases/" + name + ".out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description})


def make_ops_scale(count=600):
    lines, live = [], []
    for n in range(count):
        roll = RNG.random()
        ident = "s%d" % n
        if roll < 0.36:
            kind = RNG.choice(["doc", "sheet", "slide", "image"])
            src, dst = RNG.choice({
                "doc": [("docx", "pdf"), ("pdf", "docx")],
                "sheet": [("xlsx", "csv"), ("csv", "xlsx")],
                "slide": [("pptx", "pdf"), ("pdf", "pptx")],
                "image": [("png", "jpg"), ("jpg", "png")]}[kind])
            lines.append("REGISTER %s %s %s %s %d %d" %
                         (ident, kind, src, dst, RNG.randint(1, 999999), RNG.randint(0, 5)))
            live.append(ident)
        elif roll < 0.58 and live:
            target = RNG.choice(live)
            field = RNG.choice(["priority", "size", "status", "dst"])
            if field == "priority":
                value = str(RNG.randint(0, 5))
            elif field == "size":
                value = str(RNG.randint(1, 1000000))
            elif field == "status":
                value = RNG.choice(["queued", "failed"])
            else:
                value = RNG.choice(["pdf", "csv", "png", "docx"])
            lines.append("UPDATE %s %s=%s" % (target, field, value))
        elif roll < 0.76 and live:
            lines.append("CONVERT %s %s" %
                         (RNG.choice(live), RNG.choice(["fast", "balanced", "quality"])))
        elif roll < 0.86:
            lines.append("FILTER sort=%s order=%s top=%d" %
                         (RNG.choice(["id", "size", "score", "priority"]),
                          RNG.choice(["asc", "desc"]), RNG.randint(0, 20)))
        elif roll < 0.93:
            lines.append("REPORT")
        elif roll < 0.98:
            lines.append("ROLLBACK %d" % RNG.randint(1, 3))
        else:
            lines.append("INSPECT %s" % (RNG.choice(live) if live else "missing"))
    return lines + ["REPORT", "EXIT"]


def make_churn(count=600):
    lines = ["REGISTER seed doc docx pdf 100 1", "REGISTER seed2 sheet xlsx csv 900 2"]
    live = ["seed", "seed2"]
    for n in range(count):
        roll = RNG.random()
        ident = "c%d" % n
        if roll < 0.25:
            lines.append("REGISTER %s image png jpg %d %d" %
                         (ident, RNG.randint(1, 500), RNG.randint(0, 3)))
            live.append(ident)
        elif roll < 0.48 and live:
            target = RNG.choice(live)
            lines.append("UPDATE %s priority=%d" % (target, RNG.randint(0, 5)))
        elif roll < 0.68 and live:
            lines.append("CONVERT %s" % RNG.choice(live))
        elif roll < 0.80 and live:
            target = RNG.choice(live)
            lines.append("REMOVE " + target)
            if target in live:
                live.remove(target)
        elif roll < 0.90:
            lines.append("ROLLBACK %d" % RNG.randint(1, 2))
            if RNG.random() < 0.3 and live:
                live.append(RNG.choice(live))
        else:
            lines.append("FILTER kind=image sort=score order=desc top=5")
    return lines + ["REPORT", "FILTER top=3", "EXIT"]


def main():
    os.makedirs(CASES, exist_ok=True)
    add("01_smoke_basic", "smoke", [
        "REGISTER a doc docx pdf 120 2", "REGISTER b sheet xlsx csv 45",
        "INSPECT a", "CONVERT a fast", "REPORT", "EXIT"], "Two jobs, inspect and convert.")
    add("02_smoke_workflow", "smoke", [
        "REGISTER j1 slide pptx pdf 800 3", "REGISTER j2 image png jpg 15 5",
        "UPDATE j1 priority=1", "CONVERT j2 quality", "ROLLBACK 1",
        "FILTER sort=id", "REPORT", "EXIT"], "Full mutation rollback workflow.")
    add("03_func_register_inspect", "functional", [
        "REGISTER d1 doc docx pdf 10", "REGISTER s1 sheet xlsx csv 20 4",
        "REGISTER p1 slide pptx pdf 30 1", "REGISTER i1 image png jpg 40 5",
        "INSPECT d1", "INSPECT s1", "INSPECT nope", "EXIT"], "Register every kind then inspect.")
    add("04_func_update_convert", "functional", [
        "REGISTER d1 doc docx pdf 100 2", "UPDATE d1 priority=5 size=2500",
        "UPDATE d1 dst=docx status=failed", "CONVERT d1 quality",
        "UPDATE d1 status=queued", "FILTER sort=score order=desc", "EXIT"],
        "Updates, failure state and quality conversion.")
    add("05_func_remove", "functional", [
        "REGISTER a doc docx pdf 10", "REGISTER b sheet xlsx csv 20",
        "REMOVE a", "REMOVE a", "INSPECT a", "FILTER", "REPORT", "EXIT"],
        "Removal plus duplicate-removal recovery.")
    add("06_func_filter", "functional", [
        "REGISTER a doc docx pdf 10 1", "REGISTER b sheet xlsx csv 4000 4",
        "REGISTER c sheet xlsx csv 20 2", "REGISTER d image png jpg 300 3",
        "FILTER kind=sheet", "FILTER min_size=100 max_size=4000",
        "FILTER dst=csv sort=size order=desc top=1", "FILTER min_score=0 top=0",
        "EXIT"], "Predicate combinations, sorting and top-K.")
    add("07_func_report", "functional", [
        "REPORT", "REGISTER a doc docx pdf 1", "REGISTER b image png jpg 1000",
        "REGISTER c sheet xlsx csv 3000 5", "CONVERT c quality", "REPORT", "EXIT"],
        "Empty and populated aggregate report.")
    add("08_func_rollback", "functional", [
        "REGISTER a doc docx pdf 10", "UPDATE a priority=4", "REMOVE a",
        "ROLLBACK 2", "REPORT", "ROLLBACK 1", "REPORT", "ROLLBACK", "EXIT"],
        "Multi-step rollback chain and empty journal.")
    add("09_func_format_matrix", "functional", [
        "REGISTER d doc docx pdf 7", "REGISTER s sheet csv xlsx 9",
        "REGISTER p slide pdf pptx 11", "REGISTER i image jpg png 13",
        "CONVERT d fast", "CONVERT s", "CONVERT p quality", "CONVERT i quality",
        "INSPECT d", "INSPECT p", "EXIT"], "All format pairs and all profiles.")
    add("10_func_ties_sort", "functional", [
        "REGISTER e doc docx pdf 100 2", "REGISTER c doc docx pdf 100 2",
        "REGISTER a doc docx pdf 100 2", "REGISTER b doc docx pdf 200 1",
        "FILTER sort=size order=desc", "FILTER sort=priority order=desc",
        "FILTER sort=size order=desc top=2", "FILTER sort=id order=desc", "EXIT"],
        "Explicit id tie-breaks under descending primary sorts.")
    add("11_edge_empty", "boundary", [
        "", "   ", "FILTER", "REPORT", "ROLLBACK", "FILTER top=0", "EXIT"],
        "Blank input, empty registry and empty journal.")
    add("12_edge_thresholds", "boundary", [
        "REGISTER lo doc docx pdf 1 0", "REGISTER hi image png jpg 1000000 5",
        "CONVERT lo fast", "CONVERT hi balanced",
        "FILTER min_size=1 max_size=1", "FILTER min_size=1000000",
        "FILTER top=0", "FILTER top=100", "UPDATE lo priority=6",
        "UPDATE lo priority=5", "EXIT"], "Inclusive size bounds and score clamps.")
    add("13_edge_zero_neg_extremes", "boundary", [
        "REGISTER z doc docx pdf 0", "REGISTER n doc docx pdf -1",
        "REGISTER p doc docx pdf 1 -1", "REGISTER q doc docx pdf 1 6",
        "CONVERT missing", "CONVERT z bad", "ROLLBACK 0", "ROLLBACK 99",
        "REGISTER ok doc docx pdf 1", "CONVERT ok fast", "REPORT", "EXIT"],
        "Zero, negatives, overflow-like values and recovery.")
    add("14_edge_single_and_ties", "boundary", [
        "REGISTER only sheet xlsx csv 999999 3", "CONVERT only",
        "FILTER sort=score order=desc", "FILTER sort=score order=desc top=0",
        "FILTER sort=score order=desc top=1", "ROLLBACK 1", "REPORT", "EXIT"],
        "Single record and top-K boundary ties.")
    add("15_cf_early_exits", "control_flow", [
        "EXIT extra", "REGISTER a doc docx pdf 5", "REMOVE", "REMOVE a b",
        "FILTER kind=", "REPORT now", "INSPECT a", "QUIT"], "ERROR guards precede exit.")
    add("16_cf_loop_continue_break", "control_flow", [
        "REGISTER a doc docx pdf 50", "REGISTER b image png jpg 60",
        "UNKNOWN command", "FILTER kind=doc min_size=10 max_size=100",
        "FILTER status=queued sort=score order=desc top=2",
        "ROLLBACK 1", "FILTER top=1", "EXIT"], "Continue after errors; conditional filters.")
    add("17_err_syntax_args", "error_handling", [
        "REGISTER", "REGISTER a doc docx", "UPDATE", "REMOVE a b", "INSPECT",
        "CONVERT", "ROLLBACK 1 2", "FILTER =x", "FILTER kind",
        "REPORT ok", "REGISTER a doc docx pdf 10", "INSPECT a", "EXIT"],
        "Malformed arity and assignments followed by valid recovery.")
    add("18_err_domain_recovery", "error_handling", [
        "REGISTER a doc xlsx pdf 10", "REGISTER b sheet xlsx docx 10",
        "REGISTER c tool docx pdf 10", "REGISTER d doc docx pdf 10",
        "REGISTER d image png jpg 20", "UPDATE d size=0", "UPDATE d nope=1",
        "UPDATE d status=broken", "CONVERT d slow", "INSPECT ghost",
        "UPDATE z priority=1", "CONVERT d quality", "FILTER kind=doc", "EXIT"],
        "Domain validation errors followed by successful conversion.")
    add("19_stress_scale", "stress", make_ops_scale(), "600 deterministic mixed commands.")
    add("20_stress_adversarial_churn", "stress", make_churn(),
        "Interleaved create/update/remove/rollback/query churn.")
    with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump({"schema_version": "2.0", "task_id": TASK_ID, "default_timeout_ms": 2000,
                   "float_tol": None, "cases": CASES_LIST}, handle, indent=2)
        handle.write("\n")
    print("generated", len(CASES_LIST), "cases")


if __name__ == "__main__":
    main()
