"""Generate deterministic Model-B protocol cases and manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES_DIR = ROOT / "cases"
RNG = random.Random(7777)
CASES = []


def add(case_id, tag, lines, description):
    """Register one case, normalizing blank-line preservation."""
    CASES.append({
        "id": case_id,
        "tag": tag,
        "lines": list(lines),
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "",
    "REGISTER id=a title=First body=hello tags=greet,doc desc=intro",
    "REGISTER id=b title=Second body=world! tags=doc",
    "INSPECT id=a",
    "SEARCH tag=doc",
    "REPORT",
    "EXIT",
], "Core registration, inspection, filtering and report on two snippets.")

add("02_smoke_workflow", "smoke", [
    "REGISTER id=a title=Alpha body=one tags=base",
    "REGISTER id=b title=Beta body=two tags=base",
    "REGISTER id=c title=Gamma body=three tags=other",
    "UPDATE id=a title=Alpha2 tags=base,edited",
    "REMOVE id=c",
    "ROLLBACK steps=2",
    "INSPECT id=a",
    "INSPECT id=c",
    "REPORT top=2",
], "Mixed CRUD followed by a two-step rollback and state verification.")

add("03_func_register_inspect", "functional", [
    "REGISTER id=z1 title=Zeta body=abc tags=Beta,alpha,Beta desc=desc",
    "INSPECT id=z1",
    "REGISTER id=z1 title=Copy body=dup tags=alpha",
    "REGISTER id=z2 title=NoBody tags=alpha",
    "REGISTER id=!bad title=X body=y tags=alpha",
    "REGISTER id=z3 title=NoBody body=y tags=alpha",
    "SEARCH tag=alpha sort=id order=asc",
], "Tag normalization/deduplication, exact inspect fields and registration errors.")

add("04_func_update_chain", "functional", [
    "REGISTER id=u1 title=One body=aaa tags=red",
    "UPDATE id=u1 title=Two",
    "UPDATE id=u1 body=bbbb tags=red,blue desc=notes",
    "UPDATE id=u1",
    "UPDATE id=u1 unknown=value",
    "UPDATE id=u1 title=Three body=ccccc tags=blue desc=final",
    "INSPECT id=u1",
    "SEARCH sort=score order=asc",
], "Successive full and partial updates, retries and revision accounting.")

add("05_func_remove_rollback", "functional", [
    "REGISTER id=r1 title=R1 body=aaa tags=keep",
    "REGISTER id=r2 title=R2 body=bbb tags=keep",
    "REGISTER id=r3 title=R3 body=ccc tags=drop",
    "REMOVE id=r2",
    "SEARCH",
    "ROLLBACK steps=1",
    "INSPECT id=r2",
    "REMOVE id=r3",
    "ROLLBACK steps=2",
    "REPORT top=3",
], "Remove/restore cycles and an inverse replay spanning registration and removal.")

add("06_func_rollback_chain", "functional", [
    "REGISTER id=a title=A body=aa tags=t",
    "REGISTER id=b title=B body=bb tags=t",
    "UPDATE id=a title=A2 body=aaa",
    "UPDATE id=b title=B2 body=bbb",
    "REMOVE id=a",
    "ROLLBACK steps=4",
    "INSPECT id=a",
    "INSPECT id=b",
    "ROLLBACK steps=1",
    "REPORT",
], "A four-step inverse replay crossing two updates, one delete and one create.")

add("07_func_search_filters", "functional", [
    "REGISTER id=f1 title=Keynote body=short tags=work desc=key_alpha",
    "REGISTER id=f2 title=LongKey body=abcdefghij tags=work,key",
    "REGISTER id=f3 title=Notes body=abcdefghijklmno tags=home desc=key_beta",
    "REGISTER id=f4 title=Key body=abcde tags=work desc=other",
    "REGISTER id=f5 title=Blank body=zzzzzzzzzzzzzzzzzzzz tags=key",
    "SEARCH term=key min_len=5 max_len=20 tag=work sort=len order=asc limit=3",
    "SEARCH term=key min_len=5 max_len=20 tag=work sort=len order=desc",
    "SEARCH min_len=10 max_len=9",
    "SEARCH max_len=0",
], "Combined substring, tag and inclusive length filters across branches.")

add("08_func_sort_ties", "functional", [
    "REGISTER id=t3 title=Tie body=same tags=one desc=d",
    "REGISTER id=t1 title=Tie body=same tags=one desc=d",
    "REGISTER id=t5 title=Tie body=same tags=one desc=d",
    "REGISTER id=t2 title=Tie body=same tags=one desc=d",
    "REGISTER id=t4 title=Tie body=same tags=one desc=d",
    "REGISTER id=big title=Big body=longer_body tags=one,extra desc=d",
    "SEARCH sort=id order=asc limit=4",
    "SEARCH sort=id order=desc limit=4",
    "SEARCH sort=score order=desc limit=6",
    "SEARCH sort=title order=asc",
], "Identical-score ties, ascending-id tie-breaks and every sort direction.")

add("09_func_report_stats", "functional", [
    "REGISTER id=m1 title=A body=a tags=alpha",
    "REGISTER id=m2 title=BB body=bb tags=alpha,beta",
    "REGISTER id=m3 title=CCC body=ccc tags=beta,gamma",
    "REGISTER id=m4 title=DDDD body=ddd tags=beta",
    "REGISTER id=m5 title=EEEEE body=eeeee tags=gamma",
    "REGISTER id=huge title=" + "H" * 80 + " body=" + "B" * 80 +
    " tags=alpha,beta,gamma,delta",
    "UPDATE id=m5 body=eeeeeeeeeeeeeeeeeeee",
    "REPORT top=4",
], "Percentiles, mean, tag leader, outlier threshold and top-K ranking.")

add("10_func_cross_state", "functional", [
    "REGISTER id=x1 title=One body=first tags=old",
    "REGISTER id=x2 title=Two body=second tags=old,keep",
    "UPDATE id=x1 body=changed tags=old,new desc=edited",
    "REMOVE id=x2",
    "ROLLBACK steps=1",
    "SEARCH tag=old sort=score order=desc",
    "UPDATE id=x2 title=TwoB body=second tags=keep",
    "REMOVE id=x1",
    "ROLLBACK steps=2",
    "REPORT top=2",
    "INSPECT id=x1",
], "Cross-command mutable state with rollback windows and ranked queries.")

add("11_edge_empty", "boundary", [
    "",
    "",
    "REPORT",
    "SEARCH",
    "SEARCH tag=none",
    "ROLLBACK",
    "ROLLBACK steps=0",
    "INSPECT id=missing",
    "UPDATE id=missing title=No",
    "REMOVE id=missing",
], "Empty catalog reads, impossible rollbacks and missing-id errors.")

add("12_edge_thresholds", "boundary", [
    "REGISTER id=e3 title=E3 body=aaa tags=x",
    "REGISTER id=e5 title=E5 body=bbbbb tags=x",
    "REGISTER id=e7 title=E7 body=ccccccc tags=x,y",
    "SEARCH min_len=5 max_len=5",
    "SEARCH min_len=6 max_len=5",
    "SEARCH min_len=0 max_len=1000 sort=len order=asc",
    "SEARCH limit=0",
    "SEARCH limit=100",
    "SEARCH min_len=-1",
    "SEARCH max_len=1001",
    "REPORT top=0",
    "REPORT top=20",
    "ROLLBACK steps=0",
    "ROLLBACK steps=257",
    "ROLLBACK steps=3",
], "Exact inclusive length sweeps, zero/max limits and rollback range edges.")

add("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER id=zero title=Z body=z tags=t",
    "REGISTER id=neg title=N body=n tags=t desc=-",
    "SEARCH min_len=0 max_len=0",
    "SEARCH limit=001",
    "SEARCH limit=-1",
    "REPORT top=999999999999999999999",
    "ROLLBACK steps=-1",
    "ROLLBACK steps=00001",
    "REGISTER id=empty title=E body= tags=t",
    "REGISTER id=empty2 title=E body=x tags=",
    "REGISTER id=" + "q" * 17 + " title=Q body=q tags=q",
    "UPDATE id=zero title=Zero",
    "INSPECT id=zero",
], "Zeros, leading zeros, negative and oversized integers plus empty fields.")

add("14_edge_single_and_ties", "boundary", [
    "REGISTER id=solo title=Solo body=only tags=single desc=x",
    "REPORT top=1",
    "INSPECT id=solo",
    "ROLLBACK steps=1",
    "REPORT",
    "SEARCH",
    "REGISTER id=u2 title=U body=u tags=same desc=x",
    "REGISTER id=u1 title=U body=u tags=same desc=x",
    "REGISTER id=u3 title=U body=u tags=same desc=x",
    "SEARCH sort=score order=desc",
    "REPORT top=2",
], "Single-record percentiles, full rollback to empty and equal-score id ties.")

add("15_cf_early_exits", "control_flow", [
    "REGISTER id=live title=Live body=yes tags=ok",
    "REPORT top=1",
    "EXIT now=ignored",
    "REGISTER id=dead title=Dead body=no tags=bad",
    "SEARCH",
    "THIS IS NOT A COMMAND",
    "",
], "An early EXIT must stop the loop before malformed and mutating lines.")

add("16_cf_loop_continue_break", "control_flow", [
    *["" for _ in range(4)],
    "REGISTER id=loop title=Loop body=seed tags=cycle",
    "BADTOKEN",
    "SEARCH limit=0",
    "ROLLBACK",
    *[f"UPDATE id=loop body={('x' * ((i % 11) + 1))} tags=cycle,t{i % 4}" for i in range(40)],
    *["SEARCH tag=cycle sort=len order=asc limit=2" for _ in range(40)],
    "INSPECT id=loop",
    "QUIT",
    "REPORT",
], "Blank-line continues, repeated guards and an explicit QUIT break.")

add("17_err_syntax_args", "error_handling", [
    "REGISTER id=q1 title=Q body=b tags=t",
    "REGISTER id=q1 title=Q2 body=b2 tags=t broken",
    "REGISTER id=q2 id=q3 title=Q body=b tags=t",
    "BADCOMMAND foo=bar",
    "REGISTER id=q4 title=Q body=b tags=t extra=1",
    "UPDATE id=q1 title=Q3 bad",
    "SEARCH sort=bogus",
    "REPORT top=-2",
    "INSPECT id=q1",
    "SEARCH sort=id order=asc",
], "Malformed tokens, duplicate keys, unknown commands and recovery reads.")

add("18_err_domain_recovery", "error_handling", [
    "REGISTER id=d1 title=D body=abc tags=ok",
    "REGISTER id=d1 title=Dup body=dup tags=ok",
    "REMOVE id=none",
    "UPDATE id=none title=X",
    "REGISTER id=d2 title=D2 body=b tags=bad!,good",
    "REGISTER id=d3 title=D3 body=b tags=one,two,three,four,five,six,seven,eight,nine",
    "REGISTER id=d4 title=D4 body=" + "z" * 81 + " tags=ok",
    "ROLLBACK steps=999",
    "REGISTER id=d5 title=Recovered body=fine tags=ok",
    "UPDATE id=d1 title=Updated tags=ok,recovered",
    "SEARCH tag=ok sort=score order=desc",
    "INSPECT id=d1",
    "ROLLBACK steps=2",
    "REPORT",
], "Domain, capacity-adjacent and journal errors followed by valid recovery.")

scale = []
for i in range(120):
    scale.append("REGISTER id=s%03d title=T%d body=%s tags=%s desc=n%d" % (
        i, i, "x" * (4 + i % 17), "alpha,beta" if i % 3 else "beta,gamma", i))
for i in range(120):
    scale.append("UPDATE id=s%03d body=%s tags=%s" % (
        i, "y" * (6 + i % 23), "alpha,gamma" if i % 2 else "beta,delta"))
for i in range(120):
    scale.append("SEARCH tag=%s sort=%s order=%s limit=3" % (
        ("alpha", "beta", "gamma", "delta")[i % 4],
        ("score", "id", "len", "title")[i % 4], ("asc", "desc")[i % 2]))
for i in range(120):
    scale.append("REPORT top=%d" % (i % 6))
for i in range(60):
    scale.append("INSPECT id=s%03d" % (i * 2))
for i in range(60):
    scale.append("REMOVE id=s%03d" % (i * 2))
add("19_stress_scale", "stress", scale + ["EXIT"],
    "Six hundred deterministic register/update/query/report/remove commands.")

churn = []
for cycle in range(50):
    base = cycle * 3
    for j in range(3):
        ident = "k%03d" % (base + j)
        churn.append("REGISTER id=%s title=C%d_%d body=%s tags=%s" % (
            ident, cycle, j, "q" * (5 + j + cycle % 7), ("red", "blue", "green")[cycle % 3]))
    churn.append("UPDATE id=k%03d body=%s tags=red,blue" % (base, "u" * (7 + cycle % 9)))
    churn.append("UPDATE id=k%03d desc=cycle%d" % (base + 1, cycle))
    churn.append("SEARCH tag=%s sort=score order=desc limit=2" % ("alpha", "red", "blue", "green")[cycle % 4])
    churn.append("REPORT top=1")
    churn.append("REMOVE id=k%03d" % base)
    churn.append("ROLLBACK steps=2")
    churn.append("INSPECT id=k%03d" % base)
    pick = RNG.randrange(4)
    if pick == 0:
        churn.append("REGISTER id=k%03d title=Dup body=x tags=dup" % (base + 2))
    elif pick == 1:
        churn.append("INSPECT id=missing%d" % cycle)
    elif pick == 2:
        churn.append("SEARCH limit=0")
    else:
        churn.append("REPORT top=0")
    churn.append(("SEARCH tag=red limit=1", "SEARCH tag=blue limit=1",
                  "SEARCH tag=green limit=1", "SEARCH tag=alpha limit=1")[cycle % 4])
churn.append("REPORT top=5")
add("20_stress_adversarial_churn", "stress", churn,
    "Interleaved create/update/remove/rollback/query cycles over 600 commands.")


def main():
    """Write input files and a schema-v2 manifest without expected outputs."""
    CASES_DIR.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_path = CASES_DIR / (case["id"] + ".in")
        in_path.write_text("\n".join(case["lines"]) + "\n", encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + case["id"] + ".in",
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p371_text_snippet_organizer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n",
                                        encoding="utf-8")
    print("generated %d cases" % len(CASES))


if __name__ == "__main__":
    main()
