import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
MANIFEST = []


def add(cid, tag, lines, description):
    CASES.mkdir(exist_ok=True)
    path = CASES / f"{cid}.in"
    path.write_text("\n".join(lines) + "\n", encoding="utf-8")
    MANIFEST.append({
        "id": cid, "tag": tag, "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out", "expected_exit_code": 0,
        "timeout_ms": 2000, "description": description,
    })


add("01_smoke_basic", "smoke", [
    "REGISTER file=F1 lang=py loc=120",
    "RAISE issue=I1 file=F1 rule=NAMING severity=LOW line=10",
    "RAISE issue=I2 file=F1 rule=COMPLEXITY severity=CRITICAL line=45",
    "FILTER file=F1 sort=risk",
    "REPORT mode=summary", "EXIT",
], "Register one Python file, raise two findings, filter and summarize.")

add("02_smoke_workflow", "smoke", [
    "REGISTER file=F1 lang=py loc=80", "REGISTER file=F2 lang=js loc=60",
    "RAISE issue=I1 file=F1 rule=NAMING severity=HIGH line=9",
    "RAISE issue=I2 file=F2 rule=COMPLEXITY severity=LOW line=22",
    "RAISE issue=I3 file=F2 rule=SECURITY severity=CRITICAL line=50",
    "AMEND issue=I2 severity=HIGH line=30", "REMOVE issue=I3",
    "ROLLBACK rev=6", "REPORT mode=summary", "FILTER sort=line", "EXIT",
], "Full lifecycle with an amendment, removal and rollback.")

add("03_func_register_lookup", "functional", [
    "REGISTER file=F1 lang=py loc=200", "REGISTER file=F2 lang=js loc=90",
    "REGISTER file=F3 lang=cpp loc=300",
    "RAISE issue=I1 file=F1 rule=NAMING severity=LOW line=5",
    "RAISE issue=I2 file=F2 rule=SECURITY severity=HIGH line=40",
    "FILTER lang=js", "FILTER lang=cpp", "REPORT mode=inspect issue=I2",
    "FILTER severity=HIGH sort=id", "EXIT",
], "Lookup by language and inspect a single finding.")

add("04_func_amend_roundtrip", "functional", [
    "REGISTER file=F1 lang=c loc=100",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=4",
    "AMEND issue=I1 severity=CRITICAL", "REPORT mode=inspect issue=I1",
    "AMEND issue=I1 line=77", "AMEND issue=I1 severity=MEDIUM line=12",
    "REPORT mode=summary", "EXIT",
], "Exercise each mutable AMEND branch.")

add("05_func_remove_visibility", "functional", [
    "REGISTER file=F1 lang=py loc=50", "REGISTER file=F2 lang=py loc=50",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=3",
    "RAISE issue=I2 file=F2 rule=BUGS severity=HIGH line=44",
    "REMOVE issue=I1", "FILTER sort=id", "REPORT mode=leaderboard top=5",
    "AMEND issue=I1 severity=LOW", "REMOVE issue=I1", "REPORT mode=summary", "EXIT",
], "Removed findings vanish from queries and recover with ERR NOTFOUND.")

add("06_func_rollback_chain", "functional", [
    "REGISTER file=F1 lang=py loc=90",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=8",
    "RAISE issue=I2 file=F1 rule=BUGS severity=HIGH line=40",
    "AMEND issue=I1 severity=HIGH", "ROLLBACK rev=2",
    "AMEND issue=I1 severity=CRITICAL", "REMOVE issue=I1",
    "ROLLBACK rev=5", "REPORT mode=summary", "FILTER sort=risk", "EXIT",
], "Two rollback chains restore snapshots and create fresh revisions.")

add("07_func_filter_ranges", "functional", [
    "REGISTER file=F1 lang=py loc=120", "REGISTER file=F2 lang=js loc=120",
    "RAISE issue=I1 file=F1 rule=TESTS severity=LOW line=1",
    "RAISE issue=I2 file=F1 rule=STYLE severity=HIGH line=10",
    "RAISE issue=I3 file=F2 rule=SECURITY severity=CRITICAL line=99",
    "RAISE issue=I4 file=F2 rule=BUGS severity=MEDIUM line=50",
    "FILTER minline=10 maxline=99 sort=line limit=2",
    "FILTER severity=HIGH sort=risk", "FILTER minline=100", "EXIT",
], "Range predicates, sort modes and top-K limits.")

add("08_func_leaderboard_ties", "functional", [
    "REGISTER file=F1 lang=py loc=20", "REGISTER file=F2 lang=js loc=20",
    "REGISTER file=F3 lang=c loc=20", "REGISTER file=F4 lang=cpp loc=20",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=1",
    "RAISE issue=I2 file=F1 rule=TESTS severity=LOW line=2",
    "RAISE issue=I3 file=F2 rule=BUGS severity=MEDIUM line=1",
    "RAISE issue=I4 file=F3 rule=STYLE severity=LOW line=1",
    "RAISE issue=I5 file=F3 rule=TESTS severity=LOW line=2",
    "RAISE issue=I6 file=F4 rule=SECURITY severity=CRITICAL line=1",
    "REPORT mode=leaderboard top=10", "EXIT",
], "Risk and open-count ties break by file id.")

add("09_func_report_metrics", "functional", [
    "REGISTER file=F1 lang=py loc=80", "REGISTER file=F2 lang=js loc=80",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=1",
    "RAISE issue=I2 file=F1 rule=TESTS severity=MEDIUM line=2",
    "RAISE issue=I3 file=F1 rule=BUGS severity=HIGH line=3",
    "RAISE issue=I4 file=F1 rule=SECURITY severity=CRITICAL line=4",
    "RAISE issue=I5 file=F2 rule=STYLE severity=LOW line=5",
    "RAISE issue=I6 file=F2 rule=STYLE severity=LOW line=6",
    "RAISE issue=I7 file=F2 rule=STYLE severity=LOW line=7",
    "REPORT mode=summary", "REPORT mode=leaderboard top=2", "EXIT",
], "Median, nearest-rank p90 and critical counts.")

add("10_func_cross_state", "functional", [
    "REGISTER file=F1 lang=py loc=40", "REGISTER file=F2 lang=js loc=40",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=5",
    "RAISE issue=I2 file=F2 rule=BUGS severity=HIGH line=6",
    "AMEND issue=I1 severity=CRITICAL", "ROLLBACK rev=3",
    "RAISE issue=I2 file=F2 rule=SECURITY severity=MEDIUM line=33",
    "REPORT mode=leaderboard top=5", "REPORT mode=inspect issue=I1",
    "REPORT mode=summary", "EXIT",
], "Cross-command state after rollback and identifier reuse.")

add("11_edge_empty", "boundary", [
    "", "   ", "FILTER", "REPORT mode=summary",
    "REPORT mode=leaderboard top=1", "ROLLBACK rev=0", "FILTER sort=risk", "EXIT",
], "Empty registry queries, zero metrics and revision-zero rollback.")

add("12_edge_thresholds", "boundary", [
    "REGISTER file=F1 lang=py loc=1", "REGISTER file=F2 lang=js loc=1000000",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=1",
    "RAISE issue=I2 file=F2 rule=BUGS severity=CRITICAL line=1000000",
    "FILTER minline=0 maxline=1000000 sort=line",
    "RAISE issue=I3 file=F1 rule=TESTS severity=HIGH line=2",
    "AMEND issue=I1 line=2", "REPORT mode=summary", "EXIT",
], "Exact loc and line boundaries followed by one-past failures.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER file=F0 lang=py loc=0", "REGISTER file=F1 lang=py loc=-5",
    "REGISTER file=F2 lang=py loc=10", "RAISE issue=I0 file=F2 rule=STYLE severity=LOW line=0",
    "RAISE issue=I1 file=F2 rule=BUGS severity=HIGH line=-2",
    "RAISE issue=I1 file=F2 rule=BUGS severity=HIGH line=5",
    "FILTER minline=-1", "REPORT mode=leaderboard top=0", "FILTER limit=0",
    "AMEND issue=I1 severity=CRITICAL line=10", "REPORT mode=summary", "EXIT",
], "Zero and negative integer sweep with valid recovery.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER file=F1 lang=py loc=9", "REGISTER file=F2 lang=js loc=9",
    "REGISTER file=F3 lang=c loc=9", "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=1",
    "RAISE issue=I2 file=F2 rule=TESTS severity=LOW line=1",
    "RAISE issue=I3 file=F3 rule=BUGS severity=MEDIUM line=1",
    "FILTER sort=risk", "REPORT mode=leaderboard top=3", "REPORT mode=summary", "EXIT",
], "Single records and equal scores verify deterministic ordering.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER file=F1 lang=py loc=30", "raise issue=I1 file=F1 rule=STYLE severity=LOW line=1",
    "AMEND issue=I1 severity=HIGH", "EXIT extra=1", "REPORT mode=summary",
    "FILTER sort=id", "QUIT", "RAISE issue=I9 file=F1 rule=BUGS severity=LOW line=2",
], "Lowercase commands, invalid EXIT arguments and QUIT termination.")

add("16_cf_loop_continue_break", "control_flow", [
    "REGISTER file=F1 lang=py loc=40", "REGISTER file=F2 lang=js loc=40",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=1",
    "RAISE issue=I2 file=F2 rule=BUGS severity=CRITICAL line=40",
    "FILTER severity=HIGH", "FILTER file=F1 sort=line limit=1",
    "REPORT mode=bogus", "FILTER severity=CRITICAL sort=risk",
    "REPORT mode=inspect issue=I2", "EXIT",
], "Guard clauses, no-match continuation and alternating branches.")

add("17_err_syntax_args", "error_handling", [
    "BOGUS", "REGISTER file", "REGISTER file=F1 file=F2 lang=py loc=1",
    "REGISTER file=F1 lang=ruby loc=1", "REGISTER file=F1 lang=py",
    "REGISTER file=F1 lang=py loc=1 extra=x", "AMEND issue=I1",
    "REGISTER file=F1 lang=py loc=10", "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=4",
    "REPORT mode=summary", "EXIT",
], "Malformed tokens, duplicate keys, bad types and missing arguments recover.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER file=F1 lang=py loc=10",
    "REGISTER file=F1 lang=py loc=10",
    "RAISE issue=I1 file=F9 rule=STYLE severity=LOW line=1",
    "RAISE issue=I1 file=F1 rule=STYLE severity=LOW line=11",
    "RAISE issue=I1 file=F1 rule=STYLE severity=HUGE line=2",
    "ROLLBACK rev=999", "ROLLBACK rev=1",
    "RAISE issue=I1 file=F1 rule=BUGS severity=HIGH line=9",
    "REPORT mode=inspect issue=I1", "EXIT",
], "Duplicate, missing, range and revision failures followed by recovery.")

files = {}
langs = ("py", "js", "cpp", "c")
severities = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
stress = []
rev = 0
for i in range(1, 221):
    loc = 20 + (i * 7) % 480
    files[i] = loc
    stress.append(f"REGISTER file=F{i:03d} lang={langs[i % 4]} loc={loc}")
    rev += 1
for j in range(1, 301):
    fi = (j * 13) % 220 + 1
    line = 1 + (j * 11) % files[fi]
    stress.append(f"RAISE issue=I{j:04d} file=F{fi:03d} rule=R{j % 6} severity={severities[j % 4]} line={line}")
    rev += 1
for k in range(1, 61):
    fi = (k * 13) % 220 + 1
    line = 1 + (k * 5) % files[fi]
    stress.append(f"AMEND issue=I{k:04d} severity={severities[(k + 2) % 4]} line={line}")
    rev += 1
for k in range(261, 301):
    stress.append(f"REMOVE issue=I{k:04d}")
    rev += 1
for t in range(10):
    target = (t * 53) % max(1, rev - 1)
    stress.append(f"ROLLBACK rev={target}")
    rev += 1
for q in range(30):
    if q % 3 == 0:
        stress.append(f"FILTER sort={('id', 'risk', 'line')[q % 3]} limit={5 + q}")
    elif q % 3 == 1:
        stress.append("REPORT mode=leaderboard top=7")
    else:
        stress.append("REPORT mode=summary")
stress.append("EXIT")
add("19_stress_scale", "stress", stress, "Six hundred plus commands over 220 files and 300 findings.")

churn = []
for i in range(1, 51):
    churn.append(f"REGISTER file=C{i:03d} lang={langs[i % 4]} loc={10 + (i * 3) % 180}")
for j in range(1, 61):
    churn.append(f"RAISE issue=J{j:03d} file=C{(j % 50) + 1:03d} rule=R{j % 5} severity={severities[j % 4]} line=1")
rev = 110
for t in range(520):
    kind = t % 6
    if kind == 0:
        churn.append(f"AMEND issue=J{RNG.randrange(1, 61):03d} severity={severities[RNG.randrange(4)]} line={1 + RNG.randrange(1, 10)}")
    elif kind == 1:
        churn.append(f"REMOVE issue=J{RNG.randrange(1, 61):03d}")
    elif kind == 2:
        churn.append(f"RAISE issue=K{t:04d} file=C{RNG.randrange(1, 51):03d} rule=R{t % 5} severity={severities[t % 4]} line=1")
    elif kind == 3:
        churn.append(f"FILTER sort={('id', 'risk', 'line')[t % 3]} limit=9")
    elif kind == 4:
        churn.append(f"REPORT mode=leaderboard top={1 + t % 5}")
    else:
        target = max(0, rev - 20)
        churn.append(f"ROLLBACK rev={target}")
        rev += 1
for q in range(30):
    churn.append("REPORT mode=summary" if q % 2 else "FILTER sort=risk limit=12")
churn.append("EXIT")
add("20_stress_adversarial_churn", "stress", churn, "Interleaved creates, edits, removals, rollbacks and queries.")

manifest = {
    "schema_version": "2.0", "task_id": "p025_code_review_assistant",
    "default_timeout_ms": 2000, "float_tol": None, "cases": MANIFEST,
}
(HERE / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(MANIFEST)} cases")
