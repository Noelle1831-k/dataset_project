"""Generate deterministic conquest CLI cases and their manifest."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
rng = random.Random(7777)
entries = []
TERRAINS = ("plains", "hills", "forest", "fortress")


def add(case_id, tag, lines, description):
    """Write one input stream and append its manifest record."""
    CASES.mkdir(parents=True, exist_ok=True)
    path = CASES / f"{case_id}.in"
    path.write_text("\n".join(lines).rstrip() + "\n", encoding="utf-8")
    entries.append({
        "id": case_id,
        "tag": tag,
        "in_file": f"cases/{case_id}.in",
        "out_file": f"cases/{case_id}.out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


add("01_smoke_basic", "smoke", [
    "INIT provinces=3", "FILTER", "REPORT", "EXIT",
], "Initialize a small map, inspect it, and report empty owner scores.")

add("02_smoke_workflow", "smoke", [
    "INIT provinces=5", "REGISTER army=alpha owner=blue strength=18",
    "ACT army=alpha target=P1", "ACT army=alpha target=P2",
    "FILTER owner=blue", "REPORT top=2", "EXIT",
], "Register, capture two provinces, filter, and rank.")

add("03_func_init_register", "functional", [
    "INIT provinces=6",
    "REGISTER army=archer owner=amber strength=14",
    "REGISTER army=sword owner=amber strength=27",
    "REGISTER army=wolf owner=crimson strength=23",
    "FILTER status=neutral", "REPORT", "EXIT",
], "Exercise initialization, multi-army registration, neutral filtering, and reporting.")

add("04_func_combat_terrain", "functional", [
    "INIT provinces=8",
    "REGISTER army=vanguard owner=green strength=30",
    "ACT army=vanguard target=P1", "ACT army=vanguard target=P3",
    "ACT army=vanguard target=P4", "FILTER owner=green",
    "REPORT top=1", "EXIT",
], "Fight across plains, forest, and fortress terrain with a strong army.")

add("05_func_reinforce_remove", "functional", [
    "INIT provinces=5",
    "REGISTER army=first owner=gold strength=26",
    "ACT army=first target=P1",
    "REGISTER army=second owner=gold strength=9",
    "ACT army=second target=P1", "FILTER owner=gold", "REPORT",
    "ROLLBACK steps=2", "REPORT", "EXIT",
], "Capture a province, consume a reinforcement army, then rewind two mutations.")

add("06_func_rollback_chain", "functional", [
    "INIT provinces=6",
    "REGISTER army=A1 owner=red strength=22",
    "ACT army=A1 target=P1", "ACT army=A1 target=P2",
    "ACT army=A1 target=P3", "ROLLBACK steps=1", "REPORT",
    "ROLLBACK steps=3", "FILTER", "EXIT",
], "Replay nested rollback snapshots after a three-turn campaign.")

add("07_func_filter_matrix", "functional", [
    "INIT provinces=8",
    "REGISTER army=red1 owner=red strength=31",
    "REGISTER army=blue1 owner=blue strength=28",
    "ACT army=red1 target=P3", "ACT army=blue1 target=P4",
    "ACT army=red1 target=P5", "ACT army=blue1 target=P6",
    "FILTER owner=red", "FILTER terrain=hills status=held",
    "FILTER min_garrison=5", "FILTER status=neutral terrain=forest",
    "EXIT",
], "Run all filter predicates across captured and neutral provinces.")

add("08_func_report_ranking", "functional", [
    "INIT provinces=7",
    "REGISTER army=red1 owner=red strength=13",
    "REGISTER army=red2 owner=red strength=17",
    "REGISTER army=blue1 owner=blue strength=25",
    "ACT army=red1 target=P1", "ACT army=blue1 target=P4",
    "REPORT", "REPORT top=1", "FILTER owner=blue",
    "ROLLBACK steps=2", "REPORT top=2", "EXIT",
], "Compare ranking statistics, top truncation, and post-rollback scores.")

add("09_func_register_combat", "functional", [
    "INIT provinces=5",
    "REGISTER army=m1 owner=teal strength=8",
    "ACT army=m1 target=P2", "REGISTER army=m2 owner=rust strength=35",
    "ACT army=m2 target=P3", "ACT army=m2 target=P5",
    "FILTER terrain=fortress", "REPORT top=4", "EXIT",
], "Mix weak and strong attacks against varied neutral garrisons.")

add("10_func_cross_command", "functional", [
    "INIT provinces=4",
    "REGISTER army=X owner=red strength=18", "ACT army=X target=P1",
    "ROLLBACK steps=1", "REGISTER army=X owner=blue strength=22",
    "ACT army=X target=P1", "ACT army=X target=P2",
    "REPORT", "FILTER owner=blue", "EXIT",
], "Re-create an army id after rollback and chain state across commands.")

add("11_edge_empty", "boundary", ["", "   ", "\t", "EXIT"], "Blank-only stream exits cleanly with no output.")

add("12_edge_thresholds", "boundary", [
    "INIT provinces=5",
    "REGISTER army=eq1 owner=red strength=7",
    "ACT army=eq1 target=P1",
    "REGISTER army=eq2 owner=blue strength=10",
    "ACT army=eq2 target=P2",
    "REGISTER army=below owner=green strength=6",
    "ACT army=below target=P3",
    "REGISTER army=high owner=gold strength=999",
    "ACT army=high target=P4", "REPORT", "EXIT",
], "Sweep exact attack-defense ties, one-point losses, and maximum strength.")

add("13_edge_zero_neg_extremes", "boundary", [
    "INIT provinces=2",
    "REGISTER army=zero owner=red strength=0",
    "REGISTER army=neg owner=red strength=-5",
    "REGISTER army=noneowner owner=none strength=8",
    "FILTER min_garrison=-1", "FILTER min_garrison=999",
    "REPORT top=999", "ACT army=ghost target=P1",
    "ROLLBACK steps=13", "REPORT top=0", "EXIT",
], "Probe zero, negative, missing, and upper bounds without state corruption.")

add("14_edge_single_ties", "boundary", [
    "INIT provinces=3",
    "REGISTER army=a1 owner=zeta strength=10",
    "REGISTER army=b1 owner=alpha strength=10",
    "REPORT", "REPORT top=2", "FILTER status=neutral",
    "ROLLBACK steps=1", "REPORT top=1", "EXIT",
], "Rank equal-score owners by name and inspect single-map ties.")

add("15_cf_early_exits", "control_flow", [
    "INIT provinces=3", "REGISTER army=stop owner=red strength=19",
    "EXIT", "ACT army=stop target=P1", "REPORT", "BOGUS",
], "EXIT must stop the loop before trailing valid and invalid commands.")

add("16_cf_loop_continue_break", "control_flow", [
    "", "BOGUS", "INIT provinces=3", "not-a-pair",
    "FILTER", "REGISTER army=R1 owner=red strength=12",
    "ACT army=R1 target=P1", "FILTER owner=red",
    "REPORT top=1", "QUIT", "REPORT", "EXIT",
], "Blank and invalid lines continue, while QUIT breaks the stream.")

add("17_err_syntax_args", "error_handling", [
    "INIT provinces=2", "INIT provinces=3", "INIT provinces=99",
    "REGISTER army=A1 owner=red strength=abc",
    "REGISTER army=A1 owner=red",
    "REGISTER army=A1 owner=red strength=20 extra=1",
    "ACT army=A1 target=P1 now=1", "ACT army=A1 target=P1 extra=oops",
    "FILTER terrain=swamp", "FILTER min_garrison=-2",
    "REPORT top=99", "ROLLBACK steps=0",
    "REGISTER army=A1 owner=red strength=20", "ACT army=A1 target=P1",
    "ROLLBACK steps=1", "ROLLBACK steps=1", "ROLLBACK steps=1",
    "REPORT", "EXIT",
], "Malformed fields, bad bounds, and exhausted history followed by recovery.")

add("18_err_domain_recovery", "error_handling", [
    "INIT provinces=5",
    "REGISTER army=A1 owner=red strength=18",
    "REGISTER army=A1 owner=blue strength=20",
    "ACT army=Z9 target=P1", "ACT army=A1 target=P9",
    "REGISTER army=A2 owner=none strength=5",
    "REGISTER army=A2 owner=blue strength=0",
    "FILTER owner=none", "REPORT", "ROLLBACK steps=4",
    "ACT army=A1 target=P1", "ROLLBACK steps=1", "REPORT", "EXIT",
], "Duplicate ids, unknown entities, reserved owners, and range errors recover.")

lines = ["INIT provinces=12"]
for index in range(12):
    lines.append(f"REGISTER army=S{index} owner=team{index % 4} strength={9 + index * 2}")
for _ in range(560):
    roll = rng.randrange(100)
    if roll < 62:
        lines.append(f"ACT army=S{rng.randrange(12)} target=P{rng.randrange(1, 13)}")
    elif roll < 74:
        lines.append(f"REGISTER army=Z{rng.randrange(1000, 9999)} owner=team{rng.randrange(4)} strength={rng.randrange(1, 60)}")
    elif roll < 87:
        choice = rng.randrange(4)
        lines.append(("FILTER", "FILTER owner=team1",
                      "FILTER terrain=forest", "FILTER min_garrison=4")[choice])
    elif roll < 95:
        lines.append(f"REPORT top={rng.randrange(0, 5)}")
    else:
        lines.append(f"ROLLBACK steps={rng.randrange(1, 4)}")
lines.append("EXIT")
add("19_stress_scale", "stress", lines, "Large deterministic 570-command campaign with mixed queries.")

lines = ["INIT provinces=10"]
counter = 0
for cycle in range(18):
    owner = f"fx{cycle % 4}"
    for slot in range(2):
        counter += 1
        lines.append(f"REGISTER army=C{counter} owner={owner} strength={rng.randrange(6, 41)}")
        lines.append(f"ACT army=C{counter} target=P{rng.randrange(1, 11)}")
    lines.append(f"ACT army=C{counter - 1} target=P{rng.randrange(1, 11)}")
    if cycle % 3 == 0:
        lines.append(f"ROLLBACK steps={rng.randrange(1, 4)}")
    else:
        lines.append("FILTER status=held terrain=" + TERRAINS[cycle % 4])
    lines.append("REPORT top=" + str(rng.randrange(0, 4)))
    if cycle % 2 == 0:
        lines.append("FILTER owner=" + owner)
lines.append("EXIT")
add("20_stress_adversarial_churn", "stress", lines, "Interleaved recruitment, combat, rollback, filter, and ranking churn cycles.")

manifest = {
    "schema_version": "2.0",
    "task_id": "p036_strategic_conquest",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": entries,
}
(ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print(f"generated {len(entries)} cases")
