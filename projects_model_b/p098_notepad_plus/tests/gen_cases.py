#!/usr/bin/env python3
"""Generate the deterministic Model-B behavioral corpus (seed 7777)."""
import json
import os
import random

HERE = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(HERE, "cases")
RNG = random.Random(7777)
WORDS = ["alpha", "beta", "gamma", "delta", "code", "editor", "notepad", "syntax", "theme", "buffer"]
TITLES = ["Notes", "Draft", "Scratch", "Readme", "Ideas", "Todo", "Sketch", "Journal"]
THEMES = ["light", "dark", "solar", "mono"]
cases = []
os.makedirs(CASES, exist_ok=True)


def enc(text):
    return text.replace(" ", "_").replace("\n", "~")


def phrase(count=3):
    return " ".join(RNG.choice(WORDS) for _ in range(count))


def add_case(case_id, tag, lines, description):
    path = os.path.join(CASES, case_id + ".in")
    with open(path, "w", encoding="utf-8") as handle:
        handle.write("\n".join(lines) + "\n")
    cases.append({
        "id": case_id, "tag": tag, "in_file": "cases/%s.in" % case_id,
        "out_file": "cases/%s.out" % case_id, "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description})


def build_static():
    add_case("01_smoke_basic", "smoke", [
        "CREATE id=hello title=Notes theme=dark text=hello_world",
        "REPORT id=hello",
        "SEARCH query=hello",
        "EXIT"], "create, inspect, and search one document")
    add_case("02_smoke_workflow", "smoke", [
        "CREATE id=flow title=Draft theme=solar text=first_draft",
        "EDIT id=flow mode=append text=_more",
        "EDIT id=flow mode=prepend text=prefix_",
        "REPORT",
        "LEADERBOARD metric=score limit=3",
        "EXIT"], "small end-to-end editor workflow")
    add_case("03_func_create_edit", "functional", [
        "CREATE id=one title=Alpha theme=light text=abc",
        "EDIT id=one mode=append text=def",
        "EDIT id=one mode=prepend text=zero_",
        "EDIT id=one mode=insert pos=2 text=XY",
        "REPORT id=one",
        "SEARCH query=abc sort=chars order=desc",
        "EXIT"], "append, prepend, insert and inspect")
    add_case("04_func_replace_delete", "functional", [
        "CREATE id=two title=Beta theme=mono text=foo_bar_foo_baz",
        "EDIT id=two mode=replace find=foo with=qux",
        "EDIT id=two mode=replace find=bar with=longer",
        "EDIT id=two mode=delete count=3",
        "REPORT id=two",
        "SEARCH query=qux",
        "EXIT"], "first-occurrence replacement and suffix deletion")
    add_case("05_func_undo_chain", "functional", [
        "CREATE id=hist title=History theme=dark text=a",
        "EDIT id=hist mode=append text=bb",
        "EDIT id=hist mode=append text=ccc",
        "UNDO id=hist",
        "REPORT id=hist",
        "UNDO id=hist steps=2",
        "REPORT id=hist",
        "EXIT"], "single and multi-step rollback replay")
    add_case("06_func_remove_recreate", "functional", [
        "CREATE id=gone title=Temp theme=light text=old",
        "CREATE id=keep title=Keep theme=dark text=stable",
        "REMOVE id=gone",
        "SEARCH",
        "CREATE id=gone title=Fresh theme=solar text=new",
        "REPORT",
        "LEADERBOARD metric=chars limit=2",
        "EXIT"], "hard removal then id reuse")
    add_case("07_func_search_matrix", "functional", [
        "CREATE id=s1 title=Alpha_One theme=dark text=syntax_highlight",
        "CREATE id=s2 title=Beta_Two theme=light text=code_search",
        "CREATE id=s3 title=Gamma_Three theme=dark text=plain_text",
        "CREATE id=s4 title=Alpha_Four theme=solar text=highlight_all",
        "SEARCH query=highlight theme=dark sort=words order=desc limit=1",
        "SEARCH theme=light sort=score order=asc",
        "SEARCH query=alpha status=active sort=id order=desc limit=2",
        "SEARCH query=missing",
        "EXIT"], "filters, stable sorting, limits, and misses")
    add_case("08_func_reports", "functional", [
        "CREATE id=r1 title=One theme=dark text=a_b_c",
        "CREATE id=r2 title=Two theme=light text=dd_ee",
        "CREATE id=r3 title=Three theme=mono text=fff",
        "EDIT id=r2 mode=append text=_gg",
        "REPORT",
        "REPORT id=r1",
        "REPORT id=r3",
        "EXIT"], "global aggregate and per-document reports")
    add_case("09_func_leaderboard", "functional", [
        "CREATE id=b1 title=Low theme=light text=x",
        "CREATE id=b2 title=Mid theme=dark text=xxxx",
        "CREATE id=b3 title=High theme=solar text=xxxxxxxx",
        "CREATE id=b4 title=Tie theme=dark text=xxxx",
        "LEADERBOARD metric=chars limit=3",
        "LEADERBOARD metric=words limit=5",
        "LEADERBOARD metric=revision theme=dark limit=1",
        "EXIT"], "metric variants and tie ordering")
    add_case("10_func_lifecycle", "functional", [
        "CREATE id=arc title=Archive theme=mono text=keep_this",
        "EDIT id=arc mode=archive",
        "SEARCH status=archived",
        "EDIT id=arc mode=append text=_nope",
        "REPORT id=arc",
        "EDIT id=arc mode=unarchive",
        "EDIT id=arc mode=replace find=this with=that",
        "SEARCH status=active sort=revision order=desc",
        "EXIT"], "archive policy followed by recovery")


def build_boundary():
    add_case("11_edge_empty", "boundary", [
        "REPORT",
        "SEARCH",
        "LEADERBOARD",
        "UNDO id=none steps=2",
        "REPORT id=none",
        "EXIT"], "empty registry operations and empty listings")
    token = "a" * 240
    add_case("12_edge_thresholds", "boundary", [
        "CREATE id=max title=%s theme=dark text=%s" % ("t" * 24, token),
        "EDIT id=max mode=append text=b",
        "EDIT id=max mode=delete count=240",
        "EDIT id=max mode=append text=ok",
        "SEARCH limit=50",
        "LEADERBOARD limit=20",
        "EXIT"], "content, title, position, and limit boundaries")
    add_case("13_edge_zero_neg_extremes", "boundary", [
        "CREATE id=neg title=Neg theme=light text=abcd",
        "EDIT id=neg mode=insert pos=-1 text=x",
        "EDIT id=neg mode=insert pos=5 text=x",
        "EDIT id=neg mode=delete count=0",
        "UNDO id=neg steps=0",
        "SEARCH limit=0",
        "LEADERBOARD limit=21",
        "EDIT id=neg mode=insert pos=0 text=Z",
        "EDIT id=neg mode=delete count=1",
        "EXIT"], "zero and out-of-range numeric arguments")
    add_case("14_edge_single_and_ties", "boundary", [
        "CREATE id=t1 title=Tie_One theme=dark text=same",
        "CREATE id=t2 title=Tie_Two theme=dark text=same",
        "CREATE id=t3 title=Tie_Three theme=dark text=same",
        "LEADERBOARD metric=score limit=2",
        "SEARCH sort=score order=desc limit=20",
        "SEARCH sort=score order=asc limit=1",
        "UNDO id=t1",
        "REPORT id=t3",
        "EXIT"], "single revision and equal-score tie breaking")


def build_control():
    add_case("15_cf_early_exits", "control_flow", [
        "CREATE id=early title=Early theme=solar text=one",
        "", "REPORT id=early", "", "EXIT",
        "CREATE id=ignored title=No theme=dark text=never",
        "THIS_WILL_NOT_RUN"], "exit short-circuits remaining input")
    add_case("16_cf_loop_continue_break", "control_flow", [
        "CREATE id=loop title=Loop theme=mono text=a_b",
        "SEARCH query=NO_MATCH_HERE",
        "", "EDIT id=loop mode=append text=c",
        "UNDO id=loop",
        "EDIT id=loop mode=delete count=99",
        "CREATE id=loop2 title=Loop2 theme=dark text=x_y_z",
        "SEARCH query=LOOP",
        "EDIT id=loop2 mode=replace find=x with=long",
        "QUIT",
        "CREATE id=late title=Late theme=light text=nope"], "blank-line continue and quit break")


def build_errors():
    add_case("17_err_syntax_args", "error_handling", [
        "CREATE id bad_no_equals",
        "CREATE id=x id=y title=Bad theme=dark",
        "BOGUS id=x",
        "CREATE id=x theme=dark",
        "CREATE id=x title=Bad theme=dark",
        "EDIT id=x mode=delete count=abc",
        "SEARCH limit=abc",
        "REPORT extra=1",
        "CREATE id=rec title=Good theme=light text=recovered",
        "REPORT id=rec",
        "EXIT"], "malformed fields and missing arguments then recovery")
    add_case("18_err_domain_recovery", "error_handling", [
        "CREATE id=dom title=Domain theme=dark text=hello_world",
        "CREATE id=dom title=Again theme=dark",
        "CREATE id=new title=New theme=neon",
        "EDIT id=missing mode=append text=x",
        "EDIT id=dom mode=replace find=absent with=x",
        "EDIT id=dom mode=archive",
        "EDIT id=dom mode=append text=_bad",
        "EDIT id=dom mode=unarchive",
        "EDIT id=dom mode=replace find=world with=editor",
        "REPORT id=dom",
        "EXIT"], "not-found, duplicate, domain, and archive errors")


def stress_document(index):
    return "CREATE id=d%02d title=%s_%02d theme=%s text=%s" % (
        index, RNG.choice(TITLES), index, RNG.choice(THEMES),
        enc(phrase(RNG.randint(1, 6))))


def build_stress():
    lines = [stress_document(i) for i in range(30)]
    active = ["d%02d" % i for i in range(30)]
    for step in range(620):
        roll = RNG.randrange(100)
        if roll < 12 or not active:
            new_id = "n%03d" % step
            lines.append("CREATE id=%s title=%s theme=%s text=%s" % (
                new_id, RNG.choice(TITLES), RNG.choice(THEMES), enc(phrase(RNG.randint(1, 8)))))
            active.append(new_id)
            continue
        doc = RNG.choice(active)
        if roll < 67:
            mode = RNG.choice(["append", "prepend", "insert", "replace", "delete"])
            if mode in ("append", "prepend"):
                lines.append("EDIT id=%s mode=%s text=%s" % (doc, mode, enc(phrase(1))))
            elif mode == "insert":
                lines.append("EDIT id=%s mode=insert pos=%d text=%s" % (doc, RNG.randint(0, 8), enc(phrase(1))))
            elif mode == "replace":
                lines.append("EDIT id=%s mode=replace find=%s with=%s" % (
                    doc, RNG.choice(WORDS), RNG.choice(WORDS)))
            else:
                lines.append("EDIT id=%s mode=delete count=%d" % (doc, RNG.randint(1, 5)))
        elif roll < 80:
            lines.append("SEARCH query=%s theme=%s sort=%s order=%s limit=%d" % (
                RNG.choice(WORDS), RNG.choice(THEMES), RNG.choice(["id", "chars", "score"]),
                RNG.choice(["asc", "desc"]), RNG.randint(1, 20)))
        elif roll < 88:
            lines.append("REPORT id=%s" % doc)
        elif roll < 96:
            lines.append("LEADERBOARD metric=%s theme=%s limit=%d" % (
                RNG.choice(["score", "chars", "words", "revision"]), RNG.choice(THEMES), RNG.randint(1, 10)))
        else:
            lines.append("UNDO id=%s steps=%d" % (doc, RNG.randint(1, 3)))
    lines.extend(["REPORT", "LEADERBOARD metric=score limit=10", "EXIT"])
    add_case("19_stress_scale", "stress", lines, "650-command mixed deterministic workload")

    churn = []
    active = []
    for step in range(490):
        roll = RNG.randrange(100)
        if roll < 20 or not active:
            doc = "c%03d" % step
            churn.append("CREATE id=%s title=%s theme=%s text=%s" % (
                doc, RNG.choice(TITLES), RNG.choice(THEMES), enc(phrase(RNG.randint(1, 5)))))
            active.append(doc)
        elif roll < 55:
            churn.append("EDIT id=%s mode=append text=%s" % (RNG.choice(active), enc(phrase(1))))
        elif roll < 67:
            churn.append("EDIT id=%s mode=prepend text=%s" % (RNG.choice(active), enc(phrase(1))))
        elif roll < 77:
            churn.append("UNDO id=%s steps=%d" % (RNG.choice(active), RNG.randint(1, 2)))
        elif roll < 84:
            victim = RNG.choice(active)
            churn.append("REMOVE id=%s" % victim)
            active.remove(victim)
        elif roll < 91:
            churn.append("SEARCH query=%s sort=%s order=%s limit=%d" % (
                RNG.choice(WORDS), RNG.choice(["id", "score", "revision"]),
                RNG.choice(["asc", "desc"]), RNG.randint(1, 12)))
        elif roll < 96:
            churn.append("REPORT")
        else:
            churn.append("LEADERBOARD metric=%s limit=%d" % (
                RNG.choice(["score", "chars", "revision"]), RNG.randint(1, 8)))
    churn.extend(["REPORT", "EXIT"])
    add_case("20_stress_adversarial_churn", "stress", churn,
             "490-command churn with create/edit/undo/remove/query interleaving")


build_static()
build_boundary()
build_control()
build_errors()
build_stress()
manifest = {"schema_version": "2.0", "task_id": "p098_notepad_plus",
            "default_timeout_ms": 2000, "float_tol": None, "cases": cases}
with open(os.path.join(HERE, "manifest.json"), "w", encoding="utf-8") as handle:
    json.dump(manifest, handle, indent=2)
    handle.write("\n")
print("generated %d cases" % len(cases))
