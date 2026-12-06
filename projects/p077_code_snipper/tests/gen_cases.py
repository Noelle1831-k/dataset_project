"""Deterministic case generator for the CodeSnipper CLI (seed 2026)."""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES = os.path.join(ROOT, "cases")

LANGS = ["py", "js", "cpp", "c", "go", "rs", "java", "sh"]
TAGS = ["cli", "api", "io", "util", "core", "ds", "net", "fmt", "perf", "bug"]
BODIES = [
    ("def solve(n):~    total = 0~    for i in range(n):~        total += i~    return total", "py"),
    ("const clamp=(v,lo,hi)=>Math.max(lo,Math.min(hi,v));", "js"),
    ("int add(int a, int b) {~    return a + b;~}", "cpp"),
    ("#include <stdio.h>~int main(void) {~    printf(\"ok\");~    return 0;~}", "c"),
    ("func Sum(xs []int) int {~    t := 0~    for _, v := range xs {~        t += v~    }~    return t~}", "go"),
    ("fn gcd(a: u64, b: u64) -> u64 {~    if b == 0 { a } else { gcd(b, a % b) }~}", "rs"),
    ("public static int max(int[] a) {~    int m = a[0];~    for (int v : a) if (v > m) m = v;~    return m;~}", "java"),
    ("for f in *.txt; do~    echo \"$f\"~done", "sh"),
]

CASES_LIST = []


def write_case(cid, tag, text, desc):
    with open(os.path.join(CASES, cid + ".in"), "w", encoding="utf-8") as handle:
        handle.write(text)
    CASES_LIST.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": desc,
    })


def build_smoke():
    lines = [
        "ADD a1 py core,io Inline_adder def f(x):~    return x + 1",
        "ADD b2 js util Doubler const twice=(x)=>x*2;",
        "ADD c3 c fmt Pointer_swap void swap(int *a, int *b) {~    int t = *a;~    *a = *b;~    *b = t;~}",
        "LIST *",
        "STATS",
        "RANK 3 score",
        "FMT a1 24 hl",
        "SEARCH swap",
        "QUIT",
    ]
    write_case("01_smoke_basic", "smoke", "\n".join(lines) + "\n",
               "Three adds then list, stats, rank, format and search.")
    lines = [
        "ADD s1 py api Fetch_rows def load(rows):~    return [r for r in rows if r]",
        "ADD s2 js api Render const view=(x)=>`<b>${x}</b>`;",
        "UPDATE s1 tags api,core,io",
        "FMT s1 0 plain",
        "RANK 2 tags",
        "SEARCH core",
        "DEL s2",
        "LIST *",
        "UNDO 1",
        "LIST *",
        "UPDATE s2 body const view=(x)=>`<i>${x}</i>`;",
        "FMT s2 18 hl",
        "STATS",
    ]
    write_case("02_smoke_workflow", "smoke", "\n".join(lines) + "\n",
               "Add, retag, delete, undo restore then re-update the body.")


def build_functional():
    lines = ["ADD z%d %s t%d,z%d Note_%d %s" % (i, lang, i, i + 1, i, body)
             for i, (body, lang) in enumerate(BODIES)]
    lines += ["LIST *", "STATS", "RANK 8 score", "RANK 8 lines"]
    write_case("03_func_add_all_langs", "functional", "\n".join(lines) + "\n",
               "Every supported language is inserted, listed and ranked.")
    lines = [
        "ADD u1 c old Alpha_one int a = 1;",
        "UPDATE u1 lang cpp",
        "UPDATE u1 tags core,new",
        "UPDATE u1 title Beta_two",
        "UPDATE u1 body int b = 2;~int c = b + 1;",
        "LIST *",
        "STATS",
        "FMT u1 40 plain",
        "RANK 1 score",
    ]
    write_case("04_func_update_fields", "functional", "\n".join(lines) + "\n",
               "All four updatable fields are replaced in sequence.")
    lines = [
        "ADD d1 py a One def one():~    return 1",
        "ADD d2 py b Two def two():~    return 2",
        "ADD d3 js c Three const three=()=>3;",
        "DEL d2",
        "DEL d3",
        "LIST *",
        "UNDO 1",
        "LIST *",
        "UNDO 1",
        "LIST *",
        "UNDO 5",
        "LIST *",
        "STATS",
    ]
    write_case("05_func_del_undo_replay", "functional", "\n".join(lines) + "\n",
               "Deletions are replayed in strict reverse order by undo.")
    lines = ["LIST *"] + ["LIST " + lang for lang in LANGS]
    lines += ["LIST nope", "ADD q1 py a Q1 def q():~    pass", "LIST py", "LIST *"]
    write_case("06_func_list_filter", "functional", "\n".join(lines) + "\n",
               "Language filtering across eight empty buckets then a real row.")
    lines = [
        "ADD s1 py api,net Http_get def fetch(url):~    return url",
        "ADD s2 js fmt Render_view const render=(x)=>x;",
        "SEARCH http",
        "SEARCH HTTP",
        "SEARCH render",
        "SEARCH net",
        "SEARCH url",
        "SEARCH missing",
        "SEARCH re",
        "STATS",
    ]
    write_case("07_func_search_terms", "functional", "\n".join(lines) + "\n",
               "Search covers title, tags and body text case-insensitively.")
    lines = [
        "ADD w1 py fmt Wrap_demo def f(a, b, c):~	return a + b + c + a + b + c",
        "FMT w1 12 plain",
        "FMT w1 20 plain",
        "FMT w1 0 plain",
        "FMT w1 8 plain",
        "ADD w2 js fmt Blank_runs const a=1;~~const b=2;~~~const c=3;",
        "FMT w2 40 plain",
        "UPDATE w2 body    const pad = 1;   ~    ~        const tail = 2;   ",
        "FMT w2 10 plain",
    ]
    write_case("08_func_fmt_wrap", "functional", "\n".join(lines) + "\n",
               "Tab expansion, trailing blanks, blank collapsing and wrapping.")
    lines = []
    for i, (body, lang) in enumerate(BODIES):
        lines.append("ADD h%d %s k%d H_%d %s" % (i, lang, i, i, body))
    for i in range(len(BODIES)):
        lines.append("FMT h%d 0 hl" % i)
    lines.append("FMT h0 15 hl")
    write_case("09_func_fmt_highlight", "functional", "\n".join(lines) + "\n",
               "Lexical highlighting for keywords, strings, numbers and comments.")
    lines = [
        "ADD t1 py a Tie_a def a():~    return 1",
        "ADD t2 py a Tie_b def b():~    return 1",
        "ADD t3 py a Tie_c def c():~    return 2",
        "ADD t4 py a,b Tie_d def d():~    return 2~~~",
        "RANK 4 lines",
        "RANK 4 tags",
        "RANK 4 score",
        "RANK 10 score",
        "RANK 1 score",
    ]
    write_case("10_func_rank_ties", "functional", "\n".join(lines) + "\n",
               "Ties break by ascending id for all three metrics.")
    lines = [
        "STATS",
        "ADD a1 py x A1 def a():~    return 1",
        "STATS",
        "ADD a2 py y A2 def b():~    return 2~    return 3",
        "STATS",
        "ADD a3 js z A3 const c=()=>4;",
        "STATS",
        "DEL a3",
        "STATS",
        "UNDO 4",
        "STATS",
    ]
    write_case("11_func_stats_aggregates", "functional", "\n".join(lines) + "\n",
               "Integer mean and median over empty, odd and even populations.")
    lines = ["ADD a1 py r R1 def a():~    return 1",
             "ADD a2 py r R2 def b():~    return 2",
             "ADD a3 py r R3 def c():~    return 3"]
    lines += ["UPDATE a%d title X%d_y" % (i, i) for i in (1, 2, 3)]
    lines += ["DEL a2", "UNDO 2", "LIST *", "UNDO 6", "LIST *", "STATS", "UNDO 20"]
    write_case("12_func_undo_depth", "functional", "\n".join(lines) + "\n",
               "Deep undo walks past deletions and updates back to empty.")
    return


def build_boundary():
    write_case("13_edge_empty", "boundary", "\n   \n\t\n\n",
               "Whitespace and blank lines only, terminated by EOF.")
    body40 = "~".join(["l%d" % i for i in range(1, 41)])
    body41 = "~".join(["l%d" % i for i in range(1, 42)])
    tags8 = ",".join("t%d" % i for i in range(1, 9))
    tags9 = ",".join("t%d" % i for i in range(1, 10))
    lines = [
        "ADD b1 py - Forty %s" % body40,
        "ADD b2 py - FortyOne %s" % body41,
        "ADD b3 py %s Eight %s" % (tags8, body40),
        "ADD b4 py %s Nine x" % tags9,
        "ADD b5 py - %s x" % ("T" * 31),
        "ADD b6 py - %s x" % ("T" * 32),
        "ADD b7 py - %s x" % ("T" * 33),
        "FMT b1 0 plain",
        "FMT b1 200 plain",
        "FMT b1 201 plain",
        "UNDO 256",
        "UNDO 257",
        "RANK 1 score",
        "RANK 512 score",
        "RANK 513 score",
        "LIST *",
    ]
    write_case("14_edge_thresholds", "boundary", "\n".join(lines) + "\n",
               "Exact inclusive limits for body, tags, title, width, undo and k.")
    lines = [
        "ADD n1 py - Zero_w width",
        "FMT n1 -5 plain",
        "FMT n1 0 plain",
        "FMT n1 +12 plain",
        "FMT n1 0012 plain",
        "FMT n1 999999999 plain",
        "RANK -1 score",
        "RANK 0 score",
        "UNDO -3",
        "UNDO 0",
        "ADD n2 py - Neg_int x",
        "UPDATE n2 tags -",
        "UPDATE n2 title T",
        "STATS",
    ]
    write_case("15_edge_zero_neg_extremes", "boundary", "\n".join(lines) + "\n",
               "Negative, signed, padded and oversized integers are rejected.")
    lines = [
        "ADD only py solo Single def f():~    return 1",
        "LIST *",
        "RANK 1 lines",
        "RANK 1 tags",
        "RANK 1 score",
        "STATS",
        "DEL only",
        "STATS",
        "RANK 5 score",
        "FMT only 10 plain",
    ]
    write_case("16_edge_single_and_ties", "boundary", "\n".join(lines) + "\n",
               "Single-row library, then an empty one, with tie-heavy ranks.")
    return


def build_control_flow():
    lines = [
        "ADD e1 py a Early def a():~    return 1",
        "BOGUS arg",
        "ADD e2 py b Early def b():~    return 2",
        "QUIT",
        "ADD e3 py c Never def c():~    return 3",
        "STATS",
    ]
    write_case("17_cf_early_exits", "control_flow", "\n".join(lines) + "\n",
               "Unknown verb guard and QUIT short-circuit the remaining input.")
    lines = ["ADD c1 py a Loop def a():~        return 1~~~    ",
             "FMT c1 6 plain"]
    lines += ["", "   ", "FMT c1 6 plain", "FMT c1 6 hl"]
    lines += ["ADD c2 cpp b Alt int f() {~    if (1) {~        return 1;~    } else {~        return 2;~    }~}",
              "FMT c2 14 hl", "FMT c2 30 plain"]
    lines += ["SEARCH return", "SEARCH if", "SEARCH else", "UNDO 1", "LIST *"]
    write_case("18_cf_loop_continue_break", "control_flow", "\n".join(lines) + "\n",
               "Blank-run skipping, wrap loops and alternating branches.")
    return


def build_errors():
    lines = [
        "ADD", "ADD a1", "ADD a1 py", "ADD a1 py t", "UPDATE", "UPDATE a1",
        "DEL", "UNDO x", "LIST", "RANK 2", "RANK x score", "FMT a1 10",
        "FMT a1 x plain", "STATS extra", "ADD a1 py - T t extra",
        "ADD a2 py - Good def g():~    return 1",
        "LIST *",
        "UNDO 1",
        "STATS",
    ]
    write_case("19_err_syntax_args", "error_handling", "\n".join(lines) + "\n",
               "Arity and integer failures, each followed by a recovery command.")
    lines = [
        "ADD d1 py - Dup one",
        "ADD d1 py - Dup two",
        "ADD d2 zz - Bad_lang x",
        "ADD d3 py Bad_Tag x",
        "ADD d4 py a,,b Bad_tags x",
        "ADD d5 py - Nine %s" % ("y" * 121),
        "ADD d6 py - Deep %s" % "~".join(["q"] * 41),
        "ADD d7 py - !bad x",
        "DEL ghost", "UPDATE ghost title x", "FMT ghost 10 plain",
        "ADD ok py good Fine def ok():~    return 1",
        "LIST *",
        "STATS",
    ]
    write_case("20_err_domain_recovery", "error_handling", "\n".join(lines) + "\n",
               "Duplicate, language, tag, body and identity domain errors.")
    lines = [
        "ADD f1 py - Field int a = 1;",
        "UPDATE f1 bogus x",
        "UPDATE f1 lang py",
        "UPDATE f1 lang cpp",
        "UPDATE f1 tags -",
        "UPDATE f1 body int b = 2;",
        "ADD Ab1 py - Upper x",
        "ADD -bad py - Dash x",
        "ADD toolongidentifier_xx py - Long x",
        "ADD ok1 py - Fine y",
        "FMT ok1 5 nope",
        "FMT ok1 5 PLAIN",
        "LIST *",
        "RANK 1 bogus",
        "STATS",
    ]
    write_case("21_err_field_capacity", "error_handling", "\n".join(lines) + "\n",
               "Field names, identifier shape, widths and modes are validated.")
    return


def build_stress():
    rng = random.Random(2026)
    cmds = []
    live = []
    counter = 0
    for step in range(700):
        op = rng.randint(0, 99)
        if op < 38 or not live:
            counter += 1
            sid = "s%03d" % (counter % 90 + 1)
            lang = rng.choice(LANGS)
            body = BODIES[rng.randrange(len(BODIES))][0]
            tags = ",".join(rng.sample(TAGS, rng.randint(0, 3))) or "-"
            title = "T%d_%d" % (step % 17, rng.randint(1, 40))
            cmds.append("ADD %s %s %s %s %s" % (sid, lang, tags, title, body))
            if sid not in live:
                live.append(sid)
        elif op < 60:
            sid = live[rng.randrange(len(live))]
            field = rng.choice(["title", "tags", "body", "lang"])
            if field == "title":
                val = "U%d_%d" % (step % 11, rng.randint(1, 9))
            elif field == "tags":
                val = ",".join(rng.sample(TAGS, rng.randint(0, 4))) or "-"
            elif field == "lang":
                val = rng.choice(LANGS)
            else:
                val = BODIES[rng.randrange(len(BODIES))][0]
            cmds.append("UPDATE %s %s %s" % (sid, field, val))
        elif op < 70:
            sid = live[rng.randrange(len(live))]
            cmds.append("DEL " + sid)
        elif op < 80:
            cmds.append("UNDO %d" % rng.randint(1, 4))
        elif op < 86:
            cmds.append("LIST " + rng.choice(LANGS + ["*"]))
        elif op < 91:
            cmds.append("RANK %d %s" % (rng.randint(1, 12), rng.choice(["lines", "tags", "score"])))
        elif op < 95:
            cmds.append("STATS")
        elif op < 98:
            cmds.append("SEARCH " + rng.choice(TAGS))
        else:
            sid = live[rng.randrange(len(live))]
            cmds.append("FMT %s %d %s" % (sid, rng.choice([0, 10, 16, 24, 40]),
                                          rng.choice(["plain", "hl"])))
    cmds.append("LIST *")
    cmds.append("STATS")
    write_case("22_stress_scale", "stress", "\n".join(cmds) + "\n",
               "Seven hundred deterministic mixed operations over ninety ids.")
    rng = random.Random(77)
    cmds = []
    for cycle in range(30):
        sid = "k%02d" % cycle
        lang = LANGS[cycle % len(LANGS)]
        cmds.append("ADD %s %s c%d,cx C%d_x %s" % (sid, lang, cycle, cycle,
                                                    BODIES[cycle % len(BODIES)][0]))
        cmds.append("UPDATE %s tags c%d,cy,cz" % (sid, cycle))
        cmds.append("ADD m%02d py m%d M%d %s" % (cycle, cycle, cycle,
                                                 "def m%d():~    return %d" % (cycle, cycle)))
        cmds.append("DEL m%02d" % cycle)
        cmds.append("UNDO 1")
        cmds.append("UPDATE %s body def churn%d():~    return %d" % (sid, cycle, cycle + 1))
        cmds.append("FMT %s %d %s" % (sid, 12 + cycle % 3, "hl" if cycle % 2 else "plain"))
        cmds.append("LIST *")
        cmds.append("RANK 3 score")
        if cycle % 5 == 0:
            cmds.append("UNDO 3")
            cmds.append("STATS")
    write_case("23_stress_adversarial_churn", "stress", "\n".join(cmds) + "\n",
               "Add, update, delete and undo interleaved with queries per cycle.")
    return


def main():
    if not os.path.isdir(CASES):
        os.makedirs(CASES)
    build_smoke()
    build_functional()
    build_boundary()
    build_control_flow()
    build_errors()
    build_stress()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p077_code_snipper",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": CASES_LIST,
    }
    with open(os.path.join(ROOT, "manifest.json"), "w", encoding="utf-8") as handle:
        json.dump(manifest, handle, indent=2)
        handle.write("\n")
    print("cases=%d" % len(CASES_LIST))


if __name__ == "__main__":
    main()
