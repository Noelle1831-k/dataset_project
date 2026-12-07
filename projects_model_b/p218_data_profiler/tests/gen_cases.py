"""Generate the deterministic 20-case profiler conformance corpus."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(parents=True, exist_ok=True)
RNG = random.Random(7777)
records = []


def emit(ident, tag, description, lines):
    """Write one input file and append its manifest entry."""
    text = "\n".join(lines).rstrip() + "\n"
    path = CASES / (ident + ".in")
    path.write_text(text, encoding="utf-8")
    records.append({
        "id": ident,
        "tag": tag,
        "in_file": "cases/" + ident + ".in",
        "out_file": "cases/" + ident + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def dataset_commands(ident, label, group, values):
    """Build register and append commands for a fixture dataset."""
    out = ["REGISTER id={} name={} group={}".format(ident, label, group)]
    for value in values:
        out.append("UPDATE id={} add={}".format(ident, "NA" if value is None else value))
    return out


emit("01_smoke_basic", "smoke", "Register, append, profile, filter and rank.", [
    "REGISTER id=alpha name=Alpha group=core",
    "UPDATE id=alpha add=10",
    "UPDATE id=alpha add=20",
    "UPDATE id=alpha add=NA",
    "PROFILE id=alpha band=5",
    "FILTER group=core",
    "RANK metric=mean top=2",
    "EXIT",
])

emit("02_smoke_workflow", "smoke", "Two datasets, removal and one-step recovery.", [
    "REGISTER id=d1 name=Orders group=sales",
    "REGISTER id=d2 name=Clicks group=web",
    "UPDATE id=d1 add=5",
    "UPDATE id=d1 add=7",
    "UPDATE id=d1 add=NA",
    "UPDATE id=d2 add=0",
    "UPDATE id=d2 add=0",
    "UPDATE id=d2 add=10",
    "PROFILE id=d1 band=1",
    "PROFILE id=d2 band=5",
    "REMOVE id=d2",
    "ROLLBACK steps=1",
    "FILTER max_missing_bp=2500",
    "RANK metric=missing top=5",
    "EXIT",
])

emit("03_func_create_edit", "functional", "Append and indexed replacement with NA.", [
    "REGISTER id=edit name=EditSet group=qa",
    "UPDATE id=edit add=4",
    "UPDATE id=edit add=9",
    "UPDATE id=edit add=16",
    "UPDATE id=edit add=25",
    "UPDATE id=edit index=2 value=100",
    "UPDATE id=edit index=4 value=NA",
    "PROFILE id=edit band=20",
    "PROFILE id=edit band=39",
    "FILTER group=qa min_count=4 max_missing_bp=2500",
    "EXIT",
])

emit("04_func_remove_lifecycle", "functional", "Remove, re-register and layered rollback.", [
    "REGISTER id=temp name=Temp group=tmp",
    "UPDATE id=temp add=5",
    "UPDATE id=temp add=7",
    "REMOVE id=temp",
    "PROFILE id=temp",
    "REGISTER id=temp name=Temp group=redo",
    "PROFILE id=temp",
    "ROLLBACK steps=1",
    "PROFILE id=temp",
    "REMOVE id=temp",
    "ROLLBACK steps=2",
    "PROFILE id=temp",
    "EXIT",
])

emit("05_func_even_profile", "functional", "Even median, missing basis points and outliers.", [
    "REGISTER id=even name=Batch group=stats",
    "UPDATE id=even add=0",
    "UPDATE id=even add=2",
    "UPDATE id=even add=100",
    "UPDATE id=even add=102",
    "UPDATE id=even add=NA",
    "PROFILE id=even band=48",
    "PROFILE id=even band=51",
    "FILTER min_mean_x100=5000 max_missing_bp=2000",
    "RANK metric=median top=1",
    "EXIT",
])

emit("06_func_odd_negative", "functional", "Negative odd median and truncation toward zero.", [
    "REGISTER id=neg name=Losses group=finance",
    "UPDATE id=neg add=-900",
    "UPDATE id=neg add=-400",
    "UPDATE id=neg add=-100",
    "UPDATE id=neg add=NA",
    "PROFILE id=neg band=0",
    "FILTER min_mean_x100=-50000 max_missing_bp=2500",
    "RANK metric=mean top=1",
    "RANK metric=median top=1",
    "EXIT",
])

emit("07_func_rank_ties", "functional", "Descending metrics with ascending id tie-breaks.", [
    "REGISTER id=zeta name=Zeta group=g1",
    "REGISTER id=beta name=Beta group=g1",
    "REGISTER id=alpha name=Alpha group=g1",
    "REGISTER id=gamma name=Gamma group=g2",
    "UPDATE id=zeta add=NA",
    "UPDATE id=alpha add=10",
    "UPDATE id=alpha add=20",
    "UPDATE id=beta add=30",
    "UPDATE id=gamma add=30",
    "UPDATE id=gamma add=30",
    "RANK metric=mean top=8",
    "RANK metric=median top=3",
    "RANK metric=missing top=2",
    "RANK metric=range top=3",
    "EXIT",
])

emit("08_func_filter_predicates", "functional", "Metadata, count, missingness and mean scans.", [
    "REGISTER id=f1 name=CoreA group=core",
    "REGISTER id=f2 name=CoreB group=core",
    "REGISTER id=f3 name=WebA group=web",
    "UPDATE id=f1 add=1",
    "UPDATE id=f1 add=3",
    "UPDATE id=f1 add=NA",
    "UPDATE id=f2 add=10",
    "UPDATE id=f2 add=12",
    "UPDATE id=f3 add=-5",
    "UPDATE id=f3 add=5",
    "FILTER group=core min_count=2 max_missing_bp=334",
    "FILTER group=core max_missing_bp=332",
    "FILTER min_mean_x100=0",
    "FILTER group=web min_mean_x100=-50000",
    "EXIT",
])

emit("09_func_rollback_chain", "functional", "Multi-step snapshots across a removed dataset.", [
    "REGISTER id=a name=A group=chain",
    "UPDATE id=a add=1",
    "UPDATE id=a add=2",
    "UPDATE id=a add=3",
    "REGISTER id=b name=B group=chain",
    "UPDATE id=b add=40",
    "REMOVE id=a",
    "ROLLBACK steps=1",
    "FILTER group=chain",
    "ROLLBACK steps=2",
    "FILTER group=chain",
    "ROLLBACK steps=3",
    "FILTER group=chain",
    "ROLLBACK steps=3",
    "FILTER group=chain",
    "ROLLBACK steps=3",
    "EXIT",
])

emit("10_func_cross_state", "functional", "Many state transitions followed by aggregate queries.", [
    "REGISTER id=m1 name=Measure group=lab",
    "REGISTER id=m2 name=Measure2 group=lab",
    "UPDATE id=m1 add=8",
    "UPDATE id=m1 add=12",
    "UPDATE id=m1 add=NA",
    "UPDATE id=m2 add=8",
    "UPDATE id=m2 add=12",
    "UPDATE id=m2 add=NA",
    "UPDATE id=m2 index=1 value=20",
    "PROFILE id=m1 band=2",
    "PROFILE id=m2 band=4",
    "RANK metric=mean top=2",
    "FILTER group=lab min_count=3",
    "REMOVE id=m1",
    "ROLLBACK steps=3",
    "RANK metric=mean top=2",
    "PROFILE id=m1 band=2",
    "FILTER group=lab max_missing_bp=4000",
    "EXIT",
])

emit("11_edge_empty", "boundary", "Empty dataset profiling and empty scans.", [
    "REGISTER id=empty name=Empty group=none",
    "PROFILE id=empty band=0",
    "FILTER group=none min_count=0 max_missing_bp=0",
    "RANK metric=mean top=5",
    "REMOVE id=empty",
    "FILTER",
    "RANK metric=missing top=5",
    "PROFILE id=empty",
    "ROLLBACK steps=1",
    "PROFILE id=empty band=9",
    "EXIT",
])

emit("12_edge_thresholds", "boundary", "Exact band, missing-basis-point and count boundaries.", [
    "REGISTER id=th name=Threshold group=audit",
    "UPDATE id=th add=10",
    "UPDATE id=th add=20",
    "UPDATE id=th add=30",
    "UPDATE id=th add=NA",
    "PROFILE id=th band=10",
    "PROFILE id=th band=9",
    "FILTER max_missing_bp=2500",
    "FILTER max_missing_bp=2499",
    "FILTER min_count=4",
    "FILTER min_count=5",
    "RANK metric=outliers top=1",
    "EXIT",
])

emit("13_edge_zero_neg_extremes", "boundary", "Signed integer extrema and replacement at the edge.", [
    "REGISTER id=ex name=Extremes group=edge",
    "UPDATE id=ex add=-1000000000",
    "UPDATE id=ex add=1000000000",
    "UPDATE id=ex add=0",
    "UPDATE id=ex add=-1",
    "UPDATE id=ex add=1",
    "PROFILE id=ex band=0",
    "PROFILE id=ex band=1000000000",
    "UPDATE id=ex index=5 value=-1000000000",
    "PROFILE id=ex band=0",
    "RANK metric=range top=1",
    "EXIT",
])

emit("14_edge_single_and_ties", "boundary", "Single-sample profiles and leaderboard ties.", [
    "REGISTER id=s1 name=Single1 group=single",
    "REGISTER id=s2 name=Single2 group=single",
    "REGISTER id=s0 name=Empty group=single",
    "UPDATE id=s1 add=5",
    "UPDATE id=s2 add=5",
    "PROFILE id=s1 band=0",
    "PROFILE id=s0 band=0",
    "FILTER group=single min_count=0 max_missing_bp=0",
    "RANK metric=mean top=2",
    "RANK metric=missing top=3",
    "UPDATE id=s1 add=NA",
    "PROFILE id=s1 band=0",
    "RANK metric=missing top=3",
    "EXIT",
])

emit("15_cf_early_exits", "control_flow", "Blank lines, explicit exit and ignored trailing input.", [
    "",
    "REGISTER id=early name=Early group=cf",
    "UPDATE id=early add=9",
    "",
    "UPDATE id=early add=3",
    "PROFILE id=early band=1",
    "",
    "EXIT",
    "UPDATE id=early add=99",
    "PROFILE id=early",
    "THIS_SHOULD_NOT_RUN",
])

lines16 = ["REGISTER id=loop name=Loop group=cf"]
for index in range(18):
    value = RNG.randint(-100, 100)
    if index % 6 == 3:
        value = "NA"
    lines16.append("UPDATE id=loop add={}".format(value))
    if index % 4 == 0:
        lines16.append("")
    if index % 5 == 1:
        lines16.append("RANK top=0")
    if index % 7 == 2:
        lines16.append("FILTER group=cf min_count=1")
lines16.extend(["PROFILE id=loop band=15", "RANK metric=range top=1", "EXIT"])
emit("16_cf_loop_continue_break", "control_flow", "Alternating guards, blank-line continuation and recovery.", lines16)

emit("17_err_syntax_args", "error_handling", "Syntax, type, duplicate and missing-key recovery.", [
    "REGISTER id=x name=Good",
    "REGISTER id=x",
    "REGISTER id=y name=Bad extra=1",
    "UPDATE id=x add=1.5",
    "UPDATE id=x add=abc",
    "UPDATE id=x index=0 value=2",
    "UPDATE id=x index=1 value=2 add=3",
    "UPDATE id=x index=99 value=2",
    "UPDATE id=x",
    "UPDATE id=x add",
    "UPDATE id=x add=",
    "REGISTER id=x name=Dup",
    "BOGUS id=x",
    "UPDATE id=x add=7",
    "PROFILE id=x band=-1",
    "FILTER max_missing_bp=10001",
    "FILTER min_count=-1",
    "RANK metric=nope",
    "RANK top=0",
    "RANK metric=range top=101",
    "ROLLBACK steps=0",
    "PROFILE id=x band=1",
    "RANK metric=mean top=1",
    "EXIT",
])

emit("18_err_domain_recovery", "error_handling", "Domain misses and empty history followed by recovery.", [
    "ROLLBACK steps=1",
    "REGISTER id=d name=D group=err",
    "REGISTER id=d name=Dup group=err",
    "UPDATE id=missing add=4",
    "REMOVE id=missing",
    "PROFILE id=missing",
    "ROLLBACK steps=1",
    "PROFILE id=d",
    "REGISTER id=d name=D group=err",
    "UPDATE id=d add=1",
    "UPDATE id=d add=2",
    "UPDATE id=d add=3",
    "REMOVE id=d",
    "ROLLBACK steps=1",
    "PROFILE id=d band=1",
    "FILTER group=err",
    "RANK metric=mean top=1",
    "UPDATE id=d add=4",
    "PROFILE id=d band=2",
    "EXIT",
])

lines19 = []
for index in range(24):
    ident = "s{:02d}".format(index)
    group = ("core", "web", "lab")[index % 3]
    lines19.append("REGISTER id={} name=Scale{} group={}".format(ident, index, group))
    for slot in range(20):
        if (index * 20 + slot) % 17 == 0:
            value = "NA"
        else:
            value = RNG.randint(-500, 500)
        lines19.append("UPDATE id={} add={}".format(ident, value))
    lines19.append("PROFILE id={} band=25".format(ident))
    lines19.append("UPDATE id={} index={} value={}".format(ident, 1 + (index % 20), RNG.randint(-200, 200)))
for index in range(40):
    group = ("core", "web", "lab")[index % 3]
    lines19.append("FILTER group={} min_count=20 max_missing_bp=1000".format(group))
for index in range(40):
    metric = ("mean", "median", "missing", "range", "outliers")[index % 5]
    lines19.append("RANK metric={} top=3".format(metric))
lines19.append("ROLLBACK steps=7")
lines19.append("RANK metric=mean top=5")
lines19.append("EXIT")
emit("19_stress_scale", "stress", "634 mixed commands over 24 datasets and 480 samples.", lines19)

lines20 = []
for cycle in range(70):
    ident = "t{:02d}".format(cycle)
    lines20.append("REGISTER id={} name=Churn{} group=churn".format(ident, cycle))
    for slot in range(3):
        value = RNG.randint(-80, 80)
        lines20.append("UPDATE id={} add={}".format(ident, value))
    lines20.append("UPDATE id={} index={} value={}".format(ident, 1 + cycle % 3, RNG.randint(-40, 40)))
    lines20.append("PROFILE id={} band=12".format(ident))
    lines20.append("RANK metric=range top=3")
    if cycle % 3 == 0:
        lines20.append("FILTER group=churn max_missing_bp=5000")
    if cycle % 5 == 0:
        victim = "t{:02d}".format(cycle // 2)
        lines20.append("REMOVE id={}".format(victim))
    if cycle % 11 == 0:
        lines20.append("ROLLBACK steps=1")
lines20.extend(["FILTER group=churn", "RANK metric=mean top=5", "EXIT"])
emit("20_stress_adversarial_churn", "stress", "Interleaved create, edit, remove, rollback and query cycles.", lines20)

manifest = {
    "schema_version": "2.0",
    "task_id": "p218_data_profiler",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated {} cases".format(len(records)))
