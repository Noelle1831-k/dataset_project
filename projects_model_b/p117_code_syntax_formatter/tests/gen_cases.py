"""Generate deterministic formatter protocol cases and the manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
MANIFEST = {"schema_version": "2.0", "task_id": "p117_code_syntax_formatter",
            "default_timeout_ms": 2000, "float_tol": None, "cases": []}


def add(case_id, tag, commands, description):
    """Write one input file and append its manifest descriptor."""
    path = CASES / (case_id + ".in")
    path.write_text("\n".join(commands) + "\n", encoding="utf-8")
    MANIFEST["cases"].append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER id=alpha lang=c indent=4 code=if(x){y=1;}else{y=2;}returny;",
    "FORMAT id=alpha",
    "LEADERBOARD limit=2",
    "EXIT",
], "Register, format and rank one C-style document.")

add("02_smoke_workflow", "smoke", [
    "REGISTER id=beta lang=py indent=2 code=for(i=0;i<3;i++){s=s+i;}",
    "FORMAT id=beta",
    "UPDATE id=beta indent=4 code=while(x){x=x-1;}",
    "FORMAT id=beta",
    "REGISTER id=gamma lang=js indent=2 code=f(a,b);",
    "FORMAT id=gamma",
    "LEADERBOARD limit=3",
    "ROLLBACK id=beta steps=1",
    "EXIT",
], "Cross-command workflow with update, output and history.")

add("03_func_all_commands", "functional", [
    "REGISTER id=one lang=cpp indent=4 code=if(x){a;b;}",
    "UPDATE id=one code=if(x){a;b;c;}",
    "FORMAT id=one",
    "LEADERBOARD limit=1",
    "REMOVE id=one",
    "ROLLBACK id=one steps=1",
    "FORMAT id=one",
    "LEADERBOARD",
    "EXIT",
], "Exercise every non-exit command in order.")

add("04_func_update_versions", "functional", [
    "REGISTER id=v lang=py indent=2 code=a;b;c;",
    "FORMAT id=v",
    "UPDATE id=v code=if(a){b;}",
    "FORMAT id=v",
    "UPDATE id=v indent=8 code={x;y;}",
    "FORMAT id=v",
    "ROLLBACK id=v steps=2",
    "ROLLBACK id=v steps=1",
    "LEADERBOARD limit=2",
    "EXIT",
], "Version updates followed by a two-step rollback chain.")

add("05_func_remove_restore", "functional", [
    "REGISTER id=gone lang=js indent=2 code=x;y;",
    "FORMAT id=gone",
    "REMOVE id=gone",
    "LEADERBOARD",
    "ROLLBACK id=gone steps=1",
    "LEADERBOARD",
    "FORMAT id=gone",
    "REMOVE id=gone",
    "ROLLBACK id=gone steps=2",
    "EXIT",
], "Removal snapshots restore both formatted and raw state.")

add("06_func_rollback_chain", "functional", [
    "REGISTER id=chain lang=c indent=3 code=a;",
    "FORMAT id=chain",
    "UPDATE id=chain code=if(x){y;}",
    "FORMAT id=chain",
    "ROLLBACK id=chain steps=2",
    "ROLLBACK id=chain steps=1",
    "FORMAT id=chain",
    "LEADERBOARD limit=3",
    "EXIT",
], "Nested snapshots and repeated backward restoration.")

add("07_func_leaderboard_ties", "functional", [
    "REGISTER id=z1 lang=c indent=2 code=f();",
    "REGISTER id=a1 lang=c indent=2 code=g();",
    "REGISTER id=m1 lang=c indent=2 code=h();",
    "FORMAT id=z1", "FORMAT id=a1", "FORMAT id=m1",
    "REGISTER id=z2 lang=js indent=4 code=if(q){r;}",
    "FORMAT id=z2",
    "LEADERBOARD limit=4",
    "EXIT",
], "Descending score and ascending id tie-breaking.")

add("08_func_language_filter", "functional", [
    "REGISTER id=c_a lang=c indent=2 code=f();",
    "REGISTER id=py_a lang=py indent=2 code=g();",
    "REGISTER id=js_a lang=js indent=2 code=h();",
    "REGISTER id=cpp_a lang=cpp indent=2 code=i();",
    "FORMAT id=c_a", "FORMAT id=py_a", "FORMAT id=js_a", "FORMAT id=cpp_a",
    "LEADERBOARD lang=c limit=2",
    "LEADERBOARD lang=cpp limit=1",
    "LEADERBOARD lang=py",
    "EXIT",
], "Language predicates retain only matching records.")

add("09_func_grade_filter", "functional", [
    "REGISTER id=clean lang=c indent=2 code=f();",
    "REGISTER id=warn lang=js indent=4 code=if(a){if(b){c;d;}}",
    "REGISTER id=complex lang=py indent=8 code=if(a){if(b){if(c){a;b;c;d;e;f;}}}",
    "FORMAT id=clean", "FORMAT id=warn", "FORMAT id=complex",
    "LEADERBOARD grade=CLEAN",
    "LEADERBOARD grade=WARN",
    "LEADERBOARD grade=COMPLEX",
    "EXIT",
], "Grade filters across clean, warning and complex bands.")

add("10_func_format_shapes", "functional", [
    "REGISTER id=nest lang=c indent=2 code={a;{b;c;}}",
    "FORMAT id=nest",
    "REGISTER id=brace lang=cpp indent=3 code=if(x){y;}else{z;}",
    "FORMAT id=brace",
    "REGISTER id=bare lang=js indent=4 code=a;b;c;",
    "FORMAT id=bare",
    "REGISTER id=call lang=py indent=2 code=for(i=0;i<2;i++){f(i);}",
    "FORMAT id=call",
    "LEADERBOARD limit=4",
    "EXIT",
], "Nested braces, else joins, bare semicolons and loops.")

add("11_edge_empty", "boundary", [
    "",
    "   ",
    "LEADERBOARD",
    "FORMAT id=missing",
    "REMOVE id=missing",
    "ROLLBACK id=missing",
    "",
    "EXIT",
], "Empty state and absent identifiers remain recoverable.")

clean80 = "if(a){" + "a" * 17 + ";" + "b" * 17 + ";" + "c" * 17 + ";}"
warn50 = "if(a){if(b){if(c){" + "x" * 132 + ";y;z;w;}}}"
complex49 = "if(a){if(b){if(c){" + "x" * 91 + ";y;z;w;v;}}}"
add("12_edge_thresholds", "boundary", [
    "REGISTER id=exact80 lang=c indent=2 code=" + clean80,
    "REGISTER id=exact50 lang=cpp indent=2 code=" + warn50,
    "REGISTER id=below50 lang=js indent=2 code=" + complex49,
    "FORMAT id=exact80", "FORMAT id=exact50", "FORMAT id=below50",
    "LEADERBOARD grade=CLEAN",
    "LEADERBOARD grade=WARN",
    "LEADERBOARD grade=COMPLEX",
    "EXIT",
], "Exact 80 and 50 inclusive cutoffs with a below-50 score.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=min lang=c indent=2 code=;",
    "REGISTER id=max lang=py indent=8 code=" + "a" * 159 + ";",
    "REGISTER id=zero lang=js indent=0 code=f();",
    "REGISTER id=nine lang=cpp indent=9 code=g();",
    "ROLLBACK id=min steps=0",
    "ROLLBACK id=min steps=9",
    "LEADERBOARD limit=0",
    "LEADERBOARD limit=10",
    "FORMAT id=min",
    "FORMAT id=max",
    "EXIT",
], "Minimum/maximum indents, lengths and out-of-range integers.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER id=a1 lang=py indent=2 code=f();",
    "FORMAT id=a1",
    "LEADERBOARD limit=1",
    "REGISTER id=z1 lang=py indent=2 code=g();",
    "REGISTER id=m1 lang=py indent=2 code=h();",
    "FORMAT id=z1", "FORMAT id=m1",
    "REMOVE id=m1",
    "ROLLBACK id=m1 steps=1",
    "LEADERBOARD limit=2",
    "LEADERBOARD limit=10",
    "EXIT",
], "Single-record windows, ties and a restored middle key.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER id=x lang=c indent=2 code=f();",
    "FORMAT id=x",
    "EXIT extra=1",
    "FORMAT id=x",
    "QUIT",
    "LEADERBOARD",
], "Invalid exit arguments and an early quit suppress later work.")

add("16_cf_loop_continue_break", "control_flow", [
    "BOGUS",
    "REGISTER id=loop lang=js indent=2 code=a;b;",
    "FORMAT id=absent",
    "FORMAT id=loop",
    "UPDATE id=absent code=c;",
    "UPDATE id=loop code=if(a){b;}",
    "FORMat id=loop",
    "LEADERBOARD",
    "REMOVE id=loop",
    "remOVE id=absent",
    "ROLLBACK id=loop steps=1",
    "LEADERBOARD limit=2",
    "QUIT now=1",
], "Loop continues after errors, mixed case and guard failures.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER",
    "REGISTER id=x lang=c",
    "REGISTER id=x lang=ruby indent=4 code=f();",
    "REGISTER id=bad! lang=c indent=4 code=f();",
    "NOTE id=x",
    "FORMAT id=x extra=1",
    "UPDATE id=x",
    "ROLLBACK id=x steps=x",
    "LEADERBOARD limit=99",
    "EXIT",
], "Malformed tables, keys, types and unsupported languages.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER id=keep lang=c indent=4 code=f();",
    "FORMAT id=missing",
    "REGISTER id=keep lang=js indent=2 code=g();",
    "FORMAT id=keep",
    "REMOVE id=missing",
    "ROLLBACK id=keep steps=2",
    "UPDATE id=keep code=if(x){y;}",
    "FORMAT id=keep",
    "REMOVE id=keep",
    "ROLLBACK id=keep steps=1",
    "LEADERBOARD limit=3",
    "EXIT",
], "Domain errors are followed by successful recovery commands.")

scale = []
for index in range(150):
    ident = "d%03d" % index
    lang = RNG.choice(["py", "js", "cpp", "c"])
    indent = RNG.choice([2, 3, 4, 8])
    code = RNG.choice([
        "f(a,b);", "if(x){y=1;}", "for(i=0;i<3;i++){s=s+i;}",
        "if(a){if(b){c;}}", "while(n){n=n-1;}else{q;}",
    ])
    scale.append("REGISTER id=%s lang=%s indent=%d code=%s"
                 % (ident, lang, indent, code))
    scale.append("FORMAT id=" + ident)
    if index % 3 == 0:
        scale.append("UPDATE id=%s code=if(z){q=%d;}r;" % (ident, index))
        scale.append("FORMAT id=" + ident)
    else:
        scale.append("UPDATE id=%s indent=%d" % (ident, RNG.choice([2, 4, 6])))
        scale.append("FORMAT id=" + ident)
    if index % 10 == 9:
        scale.append("LEADERBOARD limit=5 lang=%s" % lang)
scale.append("LEADERBOARD limit=10")
scale.append("EXIT")
add("19_stress_scale", "stress", scale,
    "Six hundred deterministic scale operations plus periodic rankings.")

churn = []
ids = ["c%02d" % number for number in range(24)]
live = set()
for step in range(300):
    pick = RNG.choice(ids)
    action = RNG.randrange(10)
    if action < 3 or not live:
        if pick in live:
            churn.append("UPDATE id=%s code=f(%d);" % (pick, step))
        else:
            indent = RNG.choice([2, 4, 8])
            churn.append("REGISTER id=%s lang=%s indent=%d code=if(a){b;}"
                         % (pick, RNG.choice(["py", "js", "cpp", "c"]), indent))
            live.add(pick)
    elif action < 7:
        chosen = RNG.choice(sorted(live))
        churn.append("FORMAT id=" + chosen)
    elif action < 8:
        chosen = RNG.choice(sorted(live))
        churn.append("REMOVE id=" + chosen)
        live.discard(chosen)
    elif action < 9:
        churn.append("ROLLBACK id=%s steps=%d" % (pick, RNG.randint(1, 3)))
    else:
        churn.append("LEADERBOARD limit=4 lang=%s"
                     % RNG.choice(["py", "js", "cpp", "c"]))
churn.extend(["LEADERBOARD limit=10", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create, update, remove, rollback and query cycles.")

(ROOT / "manifest.json").write_text(json.dumps(MANIFEST, indent=2) + "\n",
                                  encoding="utf-8")
print("generated %d cases" % len(MANIFEST["cases"]))

