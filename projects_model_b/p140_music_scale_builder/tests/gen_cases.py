"""Deterministic case builder for the Music Scale Builder protocol."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
RECORDS = []


def add_case(case_id, tag, description, lines):
    """Register one input file and its manifest entry."""
    CASES.mkdir(parents=True, exist_ok=True)
    text = "\n".join(lines)
    if not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="ascii")
    RECORDS.append({
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    })


def smoke_cases():
    add_case("01_smoke_basic", "smoke", "Single scale define, add, inspect and report.", [
        "DEFINE id=s1 name=Major root=60 octaves=2",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=64 label=E",
        "ADD id=s1 pitch=67 label=G",
        "INSPECT id=s1",
        "FILTER id=s1 min=60 max=64",
        "LEADERBOARD limit=3",
        "REPORT id=s1",
        "EXIT",
    ])
    add_case("02_smoke_workflow", "smoke", "Two scales, reports, ranking and rollback.", [
        "DEFINE id=s1 name=Major root=60 octaves=2",
        "DEFINE id=s2 name=Dorian root=62 octaves=1",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=64",
        "ADD id=s1 pitch=67",
        "ADD id=s2 pitch=62",
        "ADD id=s2 pitch=65",
        "ADD id=s2 pitch=69",
        "REPORT id=s1",
        "REPORT id=s2",
        "LEADERBOARD limit=2",
        "ROLLBACK id=s1",
        "INSPECT id=s1",
        "EXIT",
    ])


def functional_cases():
    add_case("03_func_define", "functional", "Definition, duplicate guard and registry inspection.", [
        "DEFINE id=s1 name=Major root=60 octaves=2",
        "DEFINE id=s1 name=Other root=61 octaves=1",
        "DEFINE id=s2 name=Minor root=57 octaves=3",
        "INSPECT id=s1",
        "INSPECT id=s2",
        "LEADERBOARD limit=5",
        "EXIT",
    ])
    add_case("04_func_add", "functional", "Default labels, explicit labels and duplicate pitch.", [
        "DEFINE id=s1 name=Major root=60 octaves=2",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=61 label=C#",
        "ADD id=s1 pitch=64 label=E",
        "ADD id=s1 pitch=60 label=A",
        "INSPECT id=s1",
        "REPORT id=s1",
        "EXIT",
    ])
    add_case("05_func_remove", "functional", "Remove a middle pitch, miss, then restore it.", [
        "DEFINE id=s1 name=Major root=60 octaves=1",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=64",
        "ADD id=s1 pitch=67",
        "REMOVE id=s1 pitch=64",
        "INSPECT id=s1",
        "REMOVE id=s1 pitch=70",
        "ADD id=s1 pitch=64",
        "REPORT id=s1",
        "EXIT",
    ])
    add_case("06_func_filter", "functional", "Inclusive ranges, open bounds and reversed bounds.", [
        "DEFINE id=s1 name=Cluster root=60 octaves=2",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=62",
        "ADD id=s1 pitch=64",
        "ADD id=s1 pitch=67",
        "ADD id=s1 pitch=72",
        "FILTER id=s1 min=62 max=67",
        "FILTER id=s1 min=64",
        "FILTER id=s1 max=62",
        "FILTER id=s1 min=65 max=64",
        "EXIT",
    ])
    add_case("07_func_report", "functional", "Even median, duplicate labels and one-octave outlier.", [
        "DEFINE id=s1 name=Spread root=60 octaves=2",
        "ADD id=s1 pitch=60 label=A",
        "ADD id=s1 pitch=61 label=A",
        "ADD id=s1 pitch=62 label=B",
        "ADD id=s1 pitch=88 label=C",
        "REPORT id=s1",
        "EXIT",
    ])
    add_case("08_func_leaderboard", "functional", "Count, span, root and identifier tie-breaking.", [
        "DEFINE id=s3 name=Rich root=60 octaves=2",
        "DEFINE id=s2 name=PairA root=60 octaves=1",
        "DEFINE id=s10 name=PairB root=62 octaves=1",
        "ADD id=s3 pitch=60",
        "ADD id=s3 pitch=64",
        "ADD id=s3 pitch=67",
        "ADD id=s2 pitch=60",
        "ADD id=s2 pitch=62",
        "ADD id=s10 pitch=62",
        "ADD id=s10 pitch=64",
        "LEADERBOARD limit=10",
        "EXIT",
    ])
    add_case("09_func_rollback", "functional", "Four-frame rollback chain and exhausted journal.", [
        "DEFINE id=s1 name=Rewind root=60 octaves=2",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=62",
        "ADD id=s1 pitch=64",
        "REMOVE id=s1 pitch=62",
        "ROLLBACK id=s1",
        "ROLLBACK id=s1",
        "ROLLBACK id=s1",
        "ROLLBACK id=s1",
        "ROLLBACK id=s1",
        "REPORT id=s1",
        "EXIT",
    ])
    add_case("10_func_cross", "functional", "Cross-command state shared by two scales.", [
        "DEFINE id=s1 name=Alpha root=57 octaves=3",
        "ADD id=s1 pitch=57",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=64",
        "ADD id=s1 pitch=69",
        "DEFINE id=s2 name=Beta root=55 octaves=2",
        "ADD id=s2 pitch=55",
        "ADD id=s2 pitch=58",
        "ADD id=s2 pitch=62",
        "REMOVE id=s1 pitch=64",
        "FILTER id=s2 min=56 max=63",
        "REPORT id=s1",
        "ROLLBACK id=s1",
        "LEADERBOARD limit=3",
        "INSPECT id=s1",
        "EXIT",
    ])


def boundary_cases():
    add_case("11_edge_empty", "boundary", "Empty registry, empty scale and empty journal.", [
        "",
        "   ",
        "LEADERBOARD",
        "DEFINE id=e name=Empty root=60 octaves=1",
        "REPORT id=e",
        "FILTER id=e",
        "INSPECT id=e",
        "ROLLBACK id=e",
        "EXIT",
    ])
    add_case("12_edge_thresholds", "boundary", "Exact pitch, root and octave boundaries.", [
        "DEFINE id=lows name=Low root=0 octaves=1",
        "DEFINE id=highs name=High root=127 octaves=8",
        "ADD id=lows pitch=0",
        "ADD id=lows pitch=127",
        "ADD id=highs pitch=127 label=B",
        "FILTER id=lows min=0 max=127",
        "FILTER id=lows min=127 max=0",
        "ADD id=lows pitch=-1",
        "ADD id=lows pitch=128",
        "DEFINE id=o0 name=Zero root=60 octaves=0",
        "DEFINE id=o9 name=Nine root=60 octaves=9",
        "REPORT id=lows",
        "LEADERBOARD limit=50",
        "EXIT",
    ])
    add_case("13_edge_zero_neg_extremes", "boundary", "Signed zero, leading plus, extreme doubles.", [
        "DEFINE id=z name=Z root=-0 octaves=+1",
        "ADD id=z pitch=+0 label=A#",
        "ADD id=z pitch=001 label=B",
        "ADD id=z pitch=127 label=C",
        "ADD id=z pitch=--1",
        "ADD id=z pitch=1.0",
        "ADD id=z pitch=",
        "FILTER id=z min=-0 max=+127",
        "REPORT id=z",
        "EXIT",
    ])
    add_case("14_edge_single_and_ties", "boundary", "One-pitch statistics and full ranking ties.", [
        "DEFINE id=solo name=Solo root=60 octaves=1",
        "ADD id=solo pitch=60",
        "REPORT id=solo",
        "DEFINE id=t1 name=T1 root=60 octaves=1",
        "ADD id=t1 pitch=60",
        "ADD id=t1 pitch=62",
        "DEFINE id=t2 name=T2 root=60 octaves=1",
        "ADD id=t2 pitch=60",
        "ADD id=t2 pitch=62",
        "DEFINE id=t0 name=T0 root=55 octaves=1",
        "ADD id=t0 pitch=55",
        "ADD id=t0 pitch=57",
        "LEADERBOARD limit=4",
        "EXIT",
    ])
    add_case("15_edge_boundary_args", "boundary", "Identifier, label, name and limit widths.", [
        "DEFINE id=abcdefghijklmnop name=Name root=60 octaves=1",
        "ADD id=abcdefghijklmnop pitch=60 label=ABCDEFGH",
        "ADD id=abcdefghijklmnop pitch=61 label=ABCDEFGHI",
        "DEFINE id=abcdefghijklmnopq name=Long root=60 octaves=1",
        "DEFINE id=n2 name=abcdefghijklmnopqrstuvwx root=60 octaves=1",
        "DEFINE id=n3 name=abcdefghijklmnopqrstuvwxy root=60 octaves=1",
        "DEFINE id=dup name=X name=Y root=60 octaves=1",
        "DEFINE id=unk name=X root=60 octaves=1 extra=1",
        "LEADERBOARD limit=0",
        "LEADERBOARD limit=50",
        "LEADERBOARD limit=51",
        "INSPECT id=abcdefghijklmnop",
        "EXIT",
    ])


def control_cases():
    add_case("16_cf_early_exits", "control_flow", "EXIT short-circuits a long trailing command list.", [
        "DEFINE id=s1 name=Stop root=60 octaves=2",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=64",
        "REPORT id=s1",
        "EXIT",
        "ADD id=s1 pitch=67",
        "DEFINE id=ghost name=Ghost root=61 octaves=1",
        "BOGUS",
    ])
    add_case("17_cf_loop_continue_break", "control_flow", "Blank lines and lowercase commands continue the loop.", [
        "",
        "define id=s1 name=Loop root=60 octaves=1",
        "add id=s1 pitch=60",
        "   ",
        "inspect id=s1",
        "junk",
        "add id=s1 pitch=64",
        "filter id=s1 min=60 max=64",
        "leaderboard limit=1",
    ])
    add_case("18_cf_alternating", "control_flow", "Alternating failures and valid state transitions.", [
        "DEFINE id=s1 name=Alt root=60 octaves=2",
        "DEFINE id=s1 name=Again root=61 octaves=1",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=60",
        "REPORT id=s1",
        "REMOVE id=s1 pitch=61",
        "REMOVE id=s1 pitch=60",
        "ROLLBACK id=s1",
        "INSPECT id=s1",
        "ROLLBACK id=s1",
        "FILTER id=s1 min=65 max=64",
        "FILTER id=s1 min=60 max=65",
        "REPORT id=s1",
        "ADD id=s1 pitch=62",
        "REPORT id=s1",
        "EXIT",
    ])


def error_cases():
    add_case("19_err_syntax_args", "error_handling", "Malformed fields, types, keys and missing state.", [
        "DEFINE id=s1 name=Base root=60 octaves=2",
        "DEFINE",
        "DEFINE id= name=X root=60 octaves=1",
        "DEFINE id=s3 name=X root=abc octaves=2",
        "ADD id=s1 pitch=60 pitch=61",
        "ADD id=s1 tone=60",
        "ADD id=s1 pitch=60 label=toolonglabel",
        "REMOVE id=s1 pitch=61",
        "REPORT id=s1",
        "ROLLBACK id=s1",
        "HELLO id=s1",
        "EXIT",
    ])
    add_case("20_err_domain_recovery", "error_handling", "Every domain failure is followed by recovery.", [
        "ADD id=s1 pitch=60",
        "DEFINE id=s1 name=Recover root=60 octaves=2",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=60",
        "ADD id=s1 pitch=64 label=E",
        "FILTER id=s1 min=70 max=60",
        "FILTER id=s1 min=60 max=70",
        "REPORT id=s1",
        "ROLLBACK id=s1",
        "INSPECT id=s1",
        "ROLLBACK id=s1",
        "BOGUS",
        "INSPECT id=s1",
        "EXIT",
    ])


def stress_cases():
    scales = ["k" + str(i) for i in range(12)]
    lines = []
    known = {}
    for index, sid in enumerate(scales):
        lines.append("DEFINE id=" + sid + " name=S" + str(index) + " root=" + str(48 + index) + " octaves=3")
        known[sid] = []
    for step in range(560):
        sid = scales[step % len(scales)]
        action = ("ADD", "REMOVE", "FILTER", "REPORT", "ROLLBACK", "INSPECT")[step % 6]
        if action == "ADD":
            pitch = RNG.randint(45, 84)
            label = "L" + str(pitch % 12)
            lines.append("ADD id=" + sid + " pitch=" + str(pitch) + " label=" + label)
            if pitch not in known[sid]:
                known[sid].append(pitch)
        elif action == "REMOVE":
            pool = known[sid]
            pitch = RNG.choice(pool) if pool else RNG.randint(45, 84)
            lines.append("REMOVE id=" + sid + " pitch=" + str(pitch))
            if pitch in known[sid]:
                known[sid].remove(pitch)
        elif action == "FILTER":
            low = RNG.randint(45, 70)
            lines.append("FILTER id=" + sid + " min=" + str(low) + " max=" + str(low + 14))
        elif action == "REPORT":
            lines.append("REPORT id=" + sid)
        elif action == "ROLLBACK":
            lines.append("ROLLBACK id=" + sid)
        else:
            lines.append("INSPECT id=" + sid)
    lines.append("LEADERBOARD limit=8")
    lines.append("EXIT")
    add_case("21_stress_scale", "stress", "Twelve scales through 560 deterministic mutation/query rounds.", lines)

    lines = []
    for cycle in range(10):
        sid = "c" + str(cycle)
        lines.append("DEFINE id=" + sid + " name=Cycle" + str(cycle) + " root=" + str(50 + cycle) + " octaves=2")
        for offset in range(5):
            lines.append("ADD id=" + sid + " pitch=" + str(50 + cycle + offset * 3))
        lines.append("FILTER id=" + sid + " min=52 max=70")
        for inner in range(4):
            pitch = 50 + cycle + inner * 5
            lines.append("ADD id=" + sid + " pitch=" + str(pitch) + " label=C" + str(inner))
            lines.append("ROLLBACK id=" + sid)
        lines.append("REMOVE id=" + sid + " pitch=" + str(50 + cycle))
        lines.append("REPORT id=" + sid)
        lines.append("LEADERBOARD limit=4")
        lines.append("INSPECT id=" + sid)
        lines.append("ROLLBACK id=" + sid)
    lines.append("EXIT")
    add_case("22_stress_adversarial_churn", "stress", "Interleaved create, update, remove, rollback and query cycles.", lines)


def main():
    smoke_cases()
    functional_cases()
    boundary_cases()
    control_cases()
    error_cases()
    stress_cases()
    manifest = {
        "schema_version": "2.0",
        "task_id": "p140_music_scale_builder",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": RECORDS,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="ascii")
    print("generated", len(RECORDS), "cases")


if __name__ == "__main__":
    main()
