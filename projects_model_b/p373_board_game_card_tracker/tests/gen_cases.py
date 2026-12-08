"""Generate deterministic Model-B protocol cases and manifest (seed 7777)."""
from __future__ import annotations

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
CONDS = ("MINT", "NEAR_MINT", "EXCELLENT", "GOOD", "PLAYED")
FOLDERS = ("box", "binder", "deck", "trade", "wish")
TAGS = ("ramp", "control", "land", "combo", "rare", "staple")


def case(cid: str, tag: str, lines: list[str], description: str, timeout: int = 2000) -> dict:
    """Write one input file and return its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{cid}.in"
    path.write_text("".join(line + "\n" for line in lines), encoding="utf-8")
    return {
        "id": cid,
        "tag": tag,
        "in_file": f"cases/{cid}.in",
        "out_file": f"cases/{cid}.out",
        "expected_exit_code": 0,
        "timeout_ms": timeout,
        "description": description,
    }


records: list[dict] = []
records.append(case("01_smoke_basic", "smoke", [
    "REGISTER c001 SolRing 3 MINT binder ramp 95",
    "REGISTER c002 Forest 8 GOOD deck land 2",
    "SEARCH tag=ramp",
    "REPORT",
    "QUIT",
], "Register twice, filter one tag, summarize, and exit."))
records.append(case("02_smoke_workflow", "smoke", [
    "REGISTER d1 Counterspell 2 EXCELLENT blue control 40",
    "REGISTER d2 Island 10 PLAYED blue land 0",
    "UPDATE d1 condition NEAR_MINT",
    "UPDATE d2 qty 12",
    "SEARCH folder=blue sort=qty order=desc",
    "ROLLBACK 1",
    "REPORT",
    "QUIT",
], "Full register-update-search-rollback-report workflow."))
records.append(case("03_func_register_update", "functional", [
    "REGISTER a Alpha 4 GOOD box ramp 25",
    "UPDATE a qty 7",
    "UPDATE a condition MINT",
    "UPDATE a folder binder",
    "UPDATE a tag combo",
    "UPDATE a value 30",
    "SEARCH id=a",
    "REPORT",
], "Every update field is applied and reflected in score."))
records.append(case("04_func_remove_rollback", "functional", [
    "REGISTER r1 Relic 2 EXCELLENT trade rare 80",
    "REGISTER r2 RelicTwo 1 MINT trade rare 150",
    "REGISTER r3 Spare 5 PLAYED box staple 3",
    "REMOVE r2",
    "REMOVE r3",
    "ROLLBACK 2",
    "SEARCH sort=id",
    "ROLLBACK 1",
    "REPORT",
], "Remove then restore records with correct condition counts."))
records.append(case("05_func_search_exact", "functional", [
    "REGISTER x1 Mentor 2 MINT binder control 60",
    "REGISTER x2 Mentee 3 GOOD binder control 20",
    "REGISTER x3 Island 9 PLAYED deck land 1",
    "SEARCH folder=binder",
    "SEARCH folder=binder cond=GOOD",
    "SEARCH tag=control name=Mentor",
    "SEARCH id=x3",
], "Exact filters compose and return ordered matches."))
records.append(case("06_func_search_ranges", "functional", [
    "REGISTER v0 Zero 1 MINT box rare 0",
    "REGISTER v1 Low 2 GOOD box rare 12",
    "REGISTER v2 Mid 5 EXCELLENT binder staple 45",
    "REGISTER v3 High 9 NEAR_MINT binder staple 120",
    "SEARCH minqty=2 maxqty=5",
    "SEARCH minvalue=12 maxvalue=45",
    "SEARCH minqty=5 maxvalue=12",
    "SEARCH minvalue=45 sort=value order=desc",
], "Quantity and unit-value ranges use inclusive bounds."))
records.append(case("07_func_search_sort_ties", "functional", [
    "REGISTER t1 TieA 2 GOOD deck land 100",
    "REGISTER t2 TieB 3 GOOD deck land 100",
    "REGISTER t3 TieC 2 EXCELLENT deck land 100",
    "REGISTER t4 TieD 4 PLAYED deck land 100",
    "SEARCH sort=score order=desc",
    "SEARCH sort=score order=asc",
    "SEARCH sort=qty order=desc limit=3",
    "SEARCH sort=name order=desc",
], "Tie groups fall back to ascending identifier order."))
records.append(case("08_func_report_leaderboard", "functional", [
    "REGISTER p1 Power 1 MINT box rare 999",
    "REGISTER p2 PowerTwo 2 NEAR_MINT box rare 400",
    "REGISTER p3 PowerThree 3 EXCELLENT binder staple 300",
    "REGISTER p4 PowerFour 4 GOOD deck land 200",
    "REGISTER p5 PowerFive 5 PLAYED trade common 100",
    "REPORT",
    "UPDATE p5 value 900",
    "REPORT",
], "Report aggregates and top-three leaderboard update live."))
records.append(case("09_func_rollback_chain", "functional", [
    "REGISTER a A 1 MINT f t 100",
    "REGISTER b B 2 GOOD f t 50",
    "UPDATE a qty 4",
    "UPDATE a condition GOOD",
    "ROLLBACK 2",
    "ROLLBACK 1",
    "REPORT",
    "UPDATE a value 200",
    "ROLLBACK 1",
    "SEARCH",
], "Nested rollback chains reverse updates before registrations."))
records.append(case("10_func_cross_command", "functional", [
    "REGISTER k1 Kite 3 GOOD deck land 10",
    "UPDATE k1 condition EXCELLENT",
    "SEARCH minvalue=10 sort=score",
    "REMOVE k1",
    "SEARCH id=k1",
    "ROLLBACK 2",
    "UPDATE k1 folder trade",
    "SEARCH folder=trade",
    "REPORT",
], "Cross-command state remains coherent after delete and restore."))
records.append(case("11_edge_empty", "boundary", [
    "",
    "   ",
    "SEARCH",
    "REPORT",
    "ROLLBACK 1",
    "UPDATE ghost qty 2",
    "SEARCH tag=absent",
], "Empty collection queries and mutation errors remain graceful."))
records.append(case("12_edge_thresholds", "boundary", [
    "REGISTER q1 EdgeOne 1 MINT f t 0",
    "REGISTER q999 EdgeMax 999 PLAYED g u 1",
    "REGISTER q2 EdgeTwo 2 GOOD f t 1000",
    "SEARCH minqty=999",
    "SEARCH maxqty=1",
    "SEARCH minqty=2 maxqty=2",
    "SEARCH minvalue=1000 maxvalue=1000",
    "SEARCH maxvalue=0",
    "SEARCH minqty=1 maxqty=998",
    "UPDATE q1 value 0",
    "ROLLBACK 0",
    "REPORT",
], "Exact inclusive quantity/value boundaries and zero limits."))
records.append(case("13_edge_zero_neg_extremes", "boundary", [
    "REGISTER z Zero 1 MINT f t 0",
    "REGISTER hi Max 999 MINT bulk max 9999",
    "SEARCH minqty=999 maxqty=999 minvalue=9999 maxvalue=9999",
    "REPORT",
    "REGISTER bad0 Neg 0 MINT f t 1",
    "REGISTER bad1 Neg 1 MINT f t -1",
    "REGISTER bad2 Neg 1000 MINT f t 1",
    "SEARCH minvalue=0 maxvalue=0",
], "Zero values, maximum integers, and negative/overflow rejection."))
records.append(case("14_edge_single_and_ties", "boundary", [
    "REGISTER only Solo 1 MINT box rare 1",
    "SEARCH sort=score order=desc",
    "REPORT",
    "ROLLBACK 1",
    "REPORT",
    "REGISTER eq1 EqA 2 GOOD deck land 10",
    "REGISTER eq2 EqB 3 GOOD deck land 10",
    "SEARCH sort=score order=desc limit=1",
], "Single-record state, empty report, and equal-score limit ties."))
records.append(case("15_cf_early_exits", "control_flow", [
    "REGISTER e1 Early 1 MINT box rare 5",
    "REPORT",
    "QUIT",
    "REGISTER ignored Never 9 MINT box rare 9",
    "SEARCH",
], "QUIT short-circuits the loop and ignores trailing lines."))
records.append(case("16_cf_loop_continue_break", "control_flow", [
    "REGISTER c1 Continue 2 GOOD box ramp 10",
    "SEARCH tag=ramp",
    "UPDATE missing qty 2",
    "FOO",
    "",
    "SEARCH sort=score order=desc",
    "ROLLBACK 1",
    "REPORT",
    "EXIT",
    "REPORT",
], "Invalid lines are skipped, empty lines continue, EXIT breaks."))
records.append(case("17_err_syntax_args", "error_handling", [
    "REGISTER c1 Mist 2 MINT box ramp 10",
    "REGISTER c2",
    "REGISTER c3 T 1 MINT box ramp 10 extra",
    "UPDATE c1",
    "UPDATE c1 qty 0",
    "UPDATE c1 rarity rare",
    "UPDATE missing qty 2",
    "REGISTER c1 Again 1 GOOD box x 5",
    "SEARCH tag",
    "SEARCH bogus=yes",
    "NOPE",
    "REPORT extra",
    "ROLLBACK nope",
    "SEARCH sort=score order=desc",
    "REPORT",
], "Syntax/type/duplicate errors each followed by a recovery query."))
records.append(case("18_err_domain_recovery", "error_handling", [
    "ROLLBACK 1",
    "REGISTER a A 0 MINT f t 1",
    "REGISTER b B 1 RARE f t 1",
    "REGISTER c C 1 MINT f t 1",
    "REGISTER c C2 1 GOOD f t 2",
    "REGISTER d D 1 MINT f t 1",
    "UPDATE c qty 999",
    "UPDATE c value 9999",
    "ROLLBACK 4",
    "REMOVE eee",
    "ROLLBACK 2",
    "SEARCH",
    "REPORT",
], "Domain failures, oversized rollback, then valid recovery."))
scale: list[str] = []
for index in range(320):
    ident = f"s{index:03d}"
    qty = 1 + (index * 7) % 20
    cond = CONDS[index % len(CONDS)]
    folder = FOLDERS[index % len(FOLDERS)]
    tag = TAGS[(index * 3) % len(TAGS)]
    value = (index * 17) % 500
    scale.append(f"REGISTER {ident} N{index:03d} {qty} {cond} {folder} {tag} {value}")
for index in range(180):
    ident = f"s{RNG.randrange(320):03d}"
    field = ("qty", "condition", "value", "folder", "tag")[index % 5]
    if field == "qty":
        value = str(RNG.randint(1, 999))
    elif field == "condition":
        value = CONDS[RNG.randrange(len(CONDS))]
    elif field == "value":
        value = str(RNG.randint(0, 9999))
    elif field == "folder":
        value = FOLDERS[RNG.randrange(len(FOLDERS))]
    else:
        value = TAGS[RNG.randrange(len(TAGS))]
    scale.append(f"UPDATE {ident} {field} {value}")
for index in range(80):
    folder = FOLDERS[RNG.randrange(len(FOLDERS))]
    tag = TAGS[RNG.randrange(len(TAGS))]
    order = ("asc", "desc")[index % 2]
    sort = ("score", "value", "qty", "id", "name")[index % 5]
    limit = 1 + (index * 3) % 25
    scale.append(f"SEARCH folder={folder} tag={tag} sort={sort} order={order} limit={limit}")
for _ in range(20):
    scale.append("REPORT")
for index in range(220, 320):
    scale.append(f"REMOVE s{index:03d}")
scale.append("QUIT")
records.append(case("19_stress_scale", "stress", scale,
                   "Seven hundred mixed commands over 320 indexed cards.", 3000))
churn: list[str] = []
for index in range(120):
    ident = f"k{index:03d}"
    cond = CONDS[index % len(CONDS)]
    folder = FOLDERS[index % len(FOLDERS)]
    tag = TAGS[(index * 5) % len(TAGS)]
    churn.append(f"REGISTER {ident} C{index:03d} {1 + index % 9} {cond} {folder} {tag} {index % 300}")
    churn.append(f"UPDATE {ident} qty {1 + (index * 3) % 30}")
    churn.append(f"SEARCH id={ident}")
    if index % 3 == 0:
        churn.append(f"REMOVE {ident}")
        churn.append("ROLLBACK 2")
        churn.append(f"UPDATE {ident} folder {FOLDERS[(index + 2) % len(FOLDERS)]}")
    else:
        churn.append("ROLLBACK 1")
        churn.append(f"SEARCH folder={folder} sort=id limit=5")
    if index in (20, 40, 60, 80, 100):
        churn.append("REPORT")
churn.append("QUIT")
records.append(case("20_stress_adversarial_churn", "stress", churn,
                   "Interleaved create/update/search/remove/rollback cycles.", 3000))

manifest = {
    "schema_version": "2.0",
    "task_id": "p373_board_game_card_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": records,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(records)} cases")
