"""Generate the deterministic Model-B protocol fixture suite."""
import json
import random
from pathlib import Path

HERE = Path(__file__).resolve().parent
CASES = HERE / "cases"
RNG = random.Random(7777)
CASES.mkdir(parents=True, exist_ok=True)
CASE_ROWS = []


def add(case_id, tag, lines, description):
    """Write one newline-terminated input file and manifest metadata."""
    CASES.joinpath(case_id + ".in").write_text("\n".join(lines) + "\n", encoding="utf-8")
    CASE_ROWS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "DEFINE id=alpha name=Main cols=x,y",
    "APPEND id=alpha vals=1,2",
    "APPEND id=alpha vals=3,4",
    "REPORT id=alpha",
    "LEADERBOARD metric=rows top=5",
    "EXIT",
], "define, append, report, and ranked output")

add("02_smoke_workflow", "smoke", [
    "DEFINE id=alpha name=Main cols=x,y",
    "DEFINE id=beta name=Side cols=u,v",
    "APPEND id=alpha vals=-5,8",
    "APPEND id=beta vals=4,4",
    "FILTER id=alpha col=0 min=-4 max=9",
    "FORMAT id=beta action=dedupe",
    "ROLLBACK id=alpha steps=1",
    "REPORT id=alpha",
    "LEADERBOARD metric=unique top=2",
    "QUIT",
], "cross-command workflow ending at QUIT")

add("03_func_define_append", "functional", [
    "DEFINE id=orders name=Orders cols=id,units,price",
    "APPEND id=orders vals=1,5,120",
    "APPEND id=orders vals=2,0,95",
    "APPEND id=orders vals=3,7,310",
    "REPORT id=orders",
    "DEFINE id=empty_set name=Scratch cols=a",
    "REPORT id=empty_set",
    "LEADERBOARD metric=sum top=4",
    "EXIT",
], "multi-column schema and append width")

add("04_func_filter_bounds", "functional", [
    "DEFINE id=f name=Filtered cols=n,label",
    "APPEND id=f vals=-10,-1",
    "APPEND id=f vals=-2,0",
    "APPEND id=f vals=0,1",
    "APPEND id=f vals=7,2",
    "APPEND id=f vals=9,3",
    "FILTER id=f col=0 min=-2 max=7",
    "REPORT id=f",
    "FILTER id=f col=1 min=1 max=2",
    "FILTER id=f col=0 min=99 max=100",
    "REPORT id=f",
    "EXIT",
], "inclusive filters on two different columns")

add("05_func_format_sort", "functional", [
    "DEFINE id=s name=SortMe cols=a,b",
    "APPEND id=s vals=3,1",
    "APPEND id=s vals=1,9",
    "APPEND id=s vals=3,0",
    "APPEND id=s vals=-1,4",
    "FORMAT id=s action=sort col=0",
    "REPORT id=s",
    "FORMAT id=s action=sort col=1",
    "REPORT id=s",
    "EXIT",
], "stable multi-key sorting with duplicate sort keys")

add("06_func_format_dedupe_reverse", "functional", [
    "DEFINE id=d name=Dedupe cols=a,b",
    "APPEND id=d vals=1,2",
    "APPEND id=d vals=1,2",
    "APPEND id=d vals=-3,4",
    "APPEND id=d vals=1,2",
    "FORMAT id=d action=dedupe",
    "REPORT id=d",
    "FORMAT id=d action=reverse",
    "FORMAT id=d action=reverse",
    "ROLLBACK id=d steps=2",
    "REPORT id=d",
    "EXIT",
], "first-occurrence dedupe and double reversal")

add("07_func_rollback_chain", "functional", [
    "DEFINE id=r name=Rewind cols=x",
    "APPEND id=r vals=1",
    "APPEND id=r vals=2",
    "APPEND id=r vals=3",
    "APPEND id=r vals=4",
    "ROLLBACK id=r steps=2",
    "APPEND id=r vals=9",
    "REPORT id=r",
    "FILTER id=r col=0 min=2 max=3",
    "ROLLBACK id=r steps=1",
    "ROLLBACK id=r steps=3",
    "REPORT id=r",
    "EXIT",
], "nested rollback chains after append and filter mutations")

add("08_func_report_stats", "functional", [
    "DEFINE id=m name=Stats cols=a,b",
    "APPEND id=m vals=-9,4",
    "APPEND id=m vals=2,4",
    "APPEND id=m vals=5,-8",
    "APPEND id=m vals=0,1",
    "REPORT id=m",
    "FORMAT id=m action=sort col=0",
    "REPORT id=m",
    "EXIT",
], "odd and even medians with negative values")

add("09_func_leaderboard_ties", "functional", [
    "DEFINE id=t2 name=T2 cols=x",
    "DEFINE id=t1 name=T1 cols=x",
    "DEFINE id=t0 name=T0 cols=x",
    "APPEND id=t2 vals=5",
    "APPEND id=t1 vals=5",
    "APPEND id=t0 vals=5",
    "LEADERBOARD metric=sum top=2",
    "LEADERBOARD metric=rows top=3",
    "APPEND id=t0 vals=1",
    "LEADERBOARD metric=sum top=3",
    "EXIT",
], "aggregate ties resolved by ascending identifier")

add("10_func_multi_dataset", "functional", [
    "DEFINE id=left name=Left cols=a,b",
    "DEFINE id=right name=Right cols=a,b",
    "APPEND id=left vals=4,4",
    "APPEND id=right vals=-2,7",
    "APPEND id=right vals=-2,7",
    "FILTER id=right col=1 min=0 max=9",
    "FORMAT id=left action=sort col=1",
    "ROLLBACK id=right steps=1",
    "REPORT id=left",
    "REPORT id=right",
    "LEADERBOARD metric=unique top=5",
    "LEADERBOARD metric=sum top=5",
    "EXIT",
], "independent state across two registered tables")

add("11_edge_empty", "boundary", [
    "DEFINE id=e name=Empty cols=a,b",
    "REPORT id=e",
    "FILTER id=e col=0 min=-1000000000 max=1000000000",
    "FORMAT id=e action=dedupe",
    "REPORT id=e",
    "ROLLBACK id=e steps=0",
    "ROLLBACK id=e steps=1",
    "LEADERBOARD metric=rows top=1",
    "REPORT id=e",
    "EXIT",
], "empty-table statistics and no-snapshot rollback")

add("12_edge_thresholds", "boundary", [
    "DEFINE id=b name=Bounds cols=a,b",
    "APPEND id=b vals=-1000000000,1000000000",
    "APPEND id=b vals=-1,0",
    "APPEND id=b vals=0,1",
    "APPEND id=b vals=1,2",
    "FILTER id=b col=0 min=-1 max=1",
    "FILTER id=b col=1 min=0 max=1",
    "FILTER id=b col=0 min=2 max=1",
    "FILTER id=b col=0 min=0 max=0",
    "FILTER id=b col=0 min=-1000000000 max=1000000000",
    "REPORT id=b",
    "LEADERBOARD metric=rows top=20",
    "LEADERBOARD metric=rows top=1",
    "EXIT",
], "exact inclusive bounds, range limits, and inverted range")

add("13_edge_zero_neg_extremes", "boundary", [
    "DEFINE id=z name=Neg cols=n",
    "APPEND id=z vals=-1000000000",
    "APPEND id=z vals=1000000000",
    "APPEND id=z vals=-999999999",
    "APPEND id=z vals=0",
    "REPORT id=z",
    "FORMAT id=z action=sort col=0",
    "REPORT id=z",
    "APPEND id=z vals=-1000000000",
    "FORMAT id=z action=sort col=0",
    "REPORT id=z",
    "EXIT",
], "signed extremes, zero, and negative medians")

add("14_edge_single_and_ties", "boundary", [
    "DEFINE id=one name=One cols=only",
    "APPEND id=one vals=7",
    "REPORT id=one",
    "APPEND id=one vals=7",
    "APPEND id=one vals=7",
    "FORMAT id=one action=sort col=0",
    "FORMAT id=one action=dedupe",
    "REPORT id=one",
    "DEFINE id=two name=Two cols=only",
    "APPEND id=two vals=7",
    "LEADERBOARD metric=sum top=20",
    "EXIT",
], "single-cell tables, exact ties, and top-K boundary")

add("15_cf_early_exits", "control_flow", [
    "DEFINE id=x name=Early cols=a",
    "APPEND id=x vals=3",
    "REPORT id=x",
    "EXIT",
    "APPEND id=x vals=999",
    "REPORT id=x",
], "EXIT must stop immediately and ignore trailing lines")

add("16_cf_loop_continue_break", "control_flow", [
    "",
    "DEFINE id=l name=Loop cols=a,b",
    "APPEND id=l vals=1,2",
    "APPEND id=l vals=3,4",
    "APPEND id=l vals=5,6",
    "FILTER id=l col=1 min=2 max=6",
    "FILTER id=l col=0 min=0 max=1",
    "FILTER id=l col=0 min=9 max=10",
    "FORMAT id=l action=sort col=0",
    "REPORT id=l",
    "",
    "ROLLBACK id=l steps=2",
    "REPORT id=l",
    "LEADERBOARD metric=sum top=2",
    "QUIT",
], "blank lines, repeated branch selection, and QUIT")

add("17_err_syntax_args", "error_handling", [
    "DEFINE id=x name=n cols=a,b extra=1",
    "DEFINE id=x name=n cols=a,b",
    "APPEND id=x vals=1",
    "APPEND id=x vals=1,2,3",
    "APPEND id=x vals=one,2",
    "APPEND id=x vals=1,2",
    "APPEND id=x id=y vals=1,2",
    "APPEND id=x vals",
    "FILTER id=x col=2 min=0 max=1",
    "FILTER id=x col=0 min=5 max=1",
    "FILTER id=x col=0 min=0 max=4",
    "FORMAT id=x action=sort",
    "FORMAT id=x action=shuffle",
    "FORMAT id=x action=dedupe col=0",
    "ROLLBACK id=x steps=-1",
    "ROLLBACK id=x steps=9",
    "ROLLBACK id=x steps=0",
    "LEADERBOARD metric=bogus top=2",
    "LEADERBOARD metric=sum top=0",
    "DEFINE id=x name=dup cols=a,b",
    "DEFINE id=bad! name=n cols=a",
    "DEFINE id=z name=n cols=a,a",
    "BOGUS a=b",
    "EXIT extra=1",
    "REPORT id=x",
    "EXIT",
], "syntax, type, width, and option errors with recovery")

add("18_err_domain_recovery", "error_handling", [
    "DEFINE id=t name=T cols=a,b",
    "APPEND id=missing vals=1,2",
    "APPEND id=t vals=1,2",
    "REPORT id=missing",
    "REPORT id=t",
    "ROLLBACK id=t steps=1",
    "APPEND id=t vals=-3,4",
    "DEFINE id=t name=Again cols=x",
    "DEFINE id=u name=U cols=x",
    "APPEND id=u vals=8",
    "FILTER id=t col=9 min=0 max=1",
    "FILTER id=t col=0 min=-4 max=2",
    "FORMAT id=t action=shuffle",
    "FORMAT id=t action=reverse",
    "LEADERBOARD metric=bad top=2",
    "LEADERBOARD metric=unique top=2",
    "REPORT id=t",
    "REPORT id=u",
    "EXIT",
], "domain failures followed by successful recovery")

scale = ["DEFINE id=d%02d name=Set%02d cols=a,b,c" % (i, i) for i in range(12)]
ids = ["d%02d" % i for i in range(12)]
for i in ids:
    for _ in range(30):
        scale.append("APPEND id=%s vals=%d,%d,%d" % (i, RNG.randint(-100, 100), RNG.randint(-100, 100), RNG.randint(-100, 100)))
for _ in range(80):
    ident = RNG.choice(ids)
    low = RNG.randint(-80, 0)
    high = low + RNG.randint(0, 80)
    scale.append("FILTER id=%s col=%d min=%d max=%d" % (ident, RNG.randint(0, 2), low, high))
for _ in range(60):
    ident = RNG.choice(ids)
    action = RNG.choice(["sort", "dedupe", "reverse"])
    if action == "sort":
        scale.append("FORMAT id=%s action=sort col=%d" % (ident, RNG.randint(0, 2)))
    else:
        scale.append("FORMAT id=%s action=%s" % (ident, action))
for _ in range(80):
    scale.append("ROLLBACK id=%s steps=%d" % (RNG.choice(ids), RNG.randint(0, 3)))
for i in range(72):
    scale.append("REPORT id=%s" % ids[i % 12])
for i in range(20):
    scale.append("LEADERBOARD metric=%s top=%d" % (RNG.choice(["sum", "rows", "unique"]), RNG.randint(1, 12)))
scale.append("EXIT")
add("19_stress_scale", "stress", scale, "deterministic high-volume command and data scale")

churn = ["DEFINE id=c%d name=Churn%d cols=a,b" % (i, i) for i in range(6)]
for cycle in range(90):
    ident = "c%d" % (cycle % 6)
    churn.append("APPEND id=%s vals=%d,%d" % (ident, RNG.randint(-500, 500), RNG.randint(-500, 500)))
    a = RNG.randint(-300, 100)
    churn.append("FILTER id=%s col=%d min=%d max=%d" % (ident, cycle % 2, a, a + RNG.randint(0, 500)))
    action = ["sort", "dedupe", "reverse"][cycle % 3]
    if action == "sort":
        churn.append("FORMAT id=%s action=sort col=%d" % (ident, cycle % 2))
    else:
        churn.append("FORMAT id=%s action=%s" % (ident, action))
    churn.append("ROLLBACK id=%s steps=%d" % (ident, (cycle % 4) + 1))
    churn.append("REPORT id=%s" % ident)
    churn.append("LEADERBOARD metric=%s top=%d" % (["sum", "rows", "unique"][cycle % 3], (cycle % 5) + 1))
churn.extend(["REPORT id=c0", "LEADERBOARD metric=sum top=6", "EXIT"])
add("20_stress_adversarial_churn", "stress", churn, "interleaved create, mutate, rollback, and query cycles")

manifest = {
    "schema_version": "2.0",
    "task_id": "p403_data_formatter",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": CASE_ROWS,
}
HERE.joinpath("manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated %d cases" % len(CASE_ROWS))
