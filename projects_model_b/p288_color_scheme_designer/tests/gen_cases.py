"""Generate the fixed 20-case Model-B protocol corpus."""
import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
RNG = random.Random(7777)
ROLES = ("primary", "accent", "neutral", "background", "text")


def one(ident, tag, description, commands):
    return {
        "id": ident,
        "tag": tag,
        "description": description,
        "commands": commands,
    }


def hex_color():
    return f"#{RNG.randrange(1 << 24):06X}"


def stress_scale():
    lines = []
    ids = [f"c{index:02d}" for index in range(24)]
    for step in range(600):
        pick = RNG.randrange(100)
        ident = RNG.choice(ids)
        if pick < 40:
            lines.append(f"DEFINE {ident} {hex_color()} {RNG.choice(ROLES)}")
        elif pick < 60:
            lines.append(f"UPDATE {ident} {hex_color()}")
        elif pick < 72:
            lines.append(f"REMOVE {ident}")
        elif pick < 83:
            role = "ALL" if pick % 2 == 0 else RNG.choice(ROLES)
            low = RNG.randrange(0, 8001)
            high = RNG.randrange(low, 10001)
            lines.append(f"FILTER {role} {low} {high}")
        elif pick < 91:
            lines.append(f"LEADERBOARD {RNG.randrange(1, 9)}")
        elif pick < 96:
            lines.append("REPORT")
        else:
            lines.append(f"ROLLBACK {RNG.randrange(1, 5)}")
    lines.extend(["REPORT", "EXIT"])
    return "\n".join(lines)


def stress_churn():
    lines = ["DEFINE base0 #102030 primary", "DEFINE base1 #E0C080 background"]
    roles = list(ROLES)
    for round_no in range(34):
        index = round_no + 2
        lines.append(f"DEFINE s{index:02d} {hex_color()} {roles[round_no % 5]}")
        lines.append(f"UPDATE base{round_no % 2} {hex_color()}")
        lines.append(f"REMOVE s{max(2, index - 3):02d}")
        lines.append(f"ROLLBACK {1 + (round_no % 3)}")
        lines.append("FILTER ALL 0 10000")
        lines.append(f"LEADERBOARD {1 + (round_no % 4)}")
        if round_no % 6 == 0:
            lines.append("REPORT")
        lines.append(f"DEFINE churn{round_no:02d} {hex_color()} text")
    lines.append("REPORT")
    lines.append("EXIT")
    return "\n".join(lines)


CASES_LIST = [
    one("01_smoke_basic", "smoke", "Define three role families and report.",
        "DEFINE ember #FF6A33 primary\nDEFINE slate #334455 neutral\nDEFINE paper #F4F0E8 background\nREPORT\nLEADERBOARD 2\nEXIT"),
    one("02_smoke_workflow", "smoke", "Create, update, query, rollback, and quit.",
        "DEFINE sun #FFAA00 accent\nDEFINE sea #0066CC accent\nDEFINE moss #557733 neutral\nUPDATE sun #FF8800 primary\nFILTER accent 0 10000\nLEADERBOARD 3\nROLLBACK 1\nREPORT\nQUIT"),
    one("03_func_define_families", "functional", "Define every supported role.",
        "DEFINE p #D04040 primary\nDEFINE a #40C080 accent\nDEFINE n #7C7C70 neutral\nDEFINE b #101820 background\nDEFINE t #EEEEEE text\nREPORT\nFILTER ALL 0 10000\nEXIT"),
    one("04_func_update_replace", "functional", "Hex-only and role-changing updates.",
        "DEFINE tone #447799 neutral\nUPDATE tone #88BBDD\nUPDATE tone #FFFFFF text\nUPDATE tone #000000\nFILTER ALL 0 5000\nFILTER text 8000 10000\nLEADERBOARD 2\nEXIT"),
    one("05_func_remove_absent", "functional", "Remove entries and query survivors.",
        "DEFINE k1 #112233 primary\nDEFINE k2 #223344 accent\nDEFINE k3 #334455 text\nREMOVE k1\nREMOVE k3\nREMOVE missing\nLEADERBOARD 5\nREPORT\nEXIT"),
    one("06_func_filter_ranges", "functional", "Role and luminance interval filters.",
        "DEFINE z #000000 text\nDEFINE g #00FF00 text\nDEFINE r #FF0000 primary\nDEFINE m #808080 neutral\nFILTER text 0 3000\nFILTER all 3000 6000\nFILTER primary 2000 2100\nFILTER ALL 9999 10000\nFILTER accent 0 10000\nEXIT"),
    one("07_func_leaderboard_ties", "functional", "Identical scores break ties by ID.",
        "DEFINE zeta #445566 primary\nDEFINE alpha #445566 primary\nDEFINE mike #445566 primary\nDEFINE beta #FFFFFF text\nLEADERBOARD 3\nLEADERBOARD 10\nUPDATE zeta #000000\nLEADERBOARD 2\nEXIT"),
    one("08_func_rollback_chain", "functional", "Nested mutation snapshots unwind in order.",
        "DEFINE a #010203 primary\nDEFINE b #040506 accent\nUPDATE a #0A0B0C neutral\nREMOVE b\nDEFINE c #AABBCC text\nROLLBACK 2\nREPORT\nROLLBACK 50\nFILTER ALL 0 10000\nEXIT"),
    one("09_func_report_stats", "functional", "Exercise mean, median, and percentile rollups.",
        "DEFINE q1 #010101 background\nDEFINE q2 #404040 neutral\nDEFINE q3 #9A9A9A accent\nDEFINE q4 #FEFEFE text\nREPORT\nFILTER neutral 0 10000\nLEADERBOARD 4\nEXIT"),
    one("10_func_mixed_state", "functional", "Cross-command state with role preservation.",
        "DEFINE core #204060 primary\nUPDATE core #306080\nDEFINE assist #708090 background\nREMOVE assist\nDEFINE assist #909090 accent\nFILTER primary 0 10000\nROLLBACK 1\nFILTER ALL 0 10000\nREPORT\nEXIT"),
    one("11_edge_empty", "boundary", "Empty palette queries and empty rollback.", "\n# only a comment\nREPORT\nLEADERBOARD 3\nFILTER ALL 0 10000\nROLLBACK 1\nEXIT"),
    one("12_edge_thresholds", "boundary", "Exact luminance endpoint comparisons.",
        "DEFINE black #000000 text\nDEFINE white #FFFFFF text\nDEFINE mid #808080 text\nFILTER ALL 0 0\nFILTER ALL 1 9999\nFILTER ALL 10000 10000\nFILTER ALL 0 10000\nEXIT"),
    one("13_edge_zero_neg_extremes", "boundary", "Zero, negative, and out-of-range arguments.",
        "LEADERBOARD 0\nROLLBACK -3\nFILTER ALL -1 10000\nFILTER ALL 0 10001\nFILTER NO_ROLE 0 10000\nDEFINE bad #12345 text\nDEFINE good #123456 text\nLEADERBOARD 1\nREPORT\nEXIT"),
    one("14_edge_single_and_ties", "boundary", "Single entry plus exact score ties.",
        "DEFINE solo #ABCDEF primary\nLEADERBOARD 1\nFILTER ALL 0 10000\nREMOVE solo\nDEFINE aa #445566 accent\nDEFINE bb #445566 accent\nLEADERBOARD 2\nLEADERBOARD 9\nREPORT\nEXIT"),
    one("15_cf_early_exits", "control_flow", "Exit stops parsing and ignores trailing lines.",
        "DEFINE keep #000000 text\nREPORT\nEXIT\nDEFINE leaked #FFFFFF primary\nREPORT"),
    one("16_cf_loop_continue_break", "control_flow", "Blank lines, comments, and errors continue the loop.",
        "\nCOMMENT_NOT_A_COMMAND\n# ignored\nDEFINE loop #FF00FF accent\nFILTER ALL 0 10000\n\nFAULT x y z\nROLLBACK 1\nQUIT\nREPORT"),
    one("17_err_syntax_args", "error_handling", "Syntax and arity failures followed by recovery.",
        "DEFINE\nDEFINE a #112233\nDEFINE a #112233 primary extra\nUPDATE onlyid\nFILTER ALL 5\nLEADERBOARD\nREPORT extra\nEXIT now\nNOPE 1 2\nDEFINE recovered #112233 primary\nREPORT\nEXIT"),
    one("18_err_domain_recovery", "error_handling", "Domain validation failures recover cleanly.",
        "ROLLBACK 1\nDEFINE shade #123456 primary\nDEFINE shade #654321 text\nUPDATE absent #111111\nREMOVE absent\nDEFINE Bad-ID #111111 text\nDEFINE badhex #12G456 text\nDEFINE badrole #123456 glow\nUPDATE shade #ABCDEF\nREMOVE shade\nROLLBACK 2\nREPORT\nEXIT"),
    one("19_stress_scale", "stress", "Six hundred deterministic mixed operations.", stress_scale()),
    one("20_stress_adversarial_churn", "stress", "Interleaved create/update/remove/rollback cycles.", stress_churn()),
]


def main():
    CASES.mkdir(parents=True, exist_ok=True)
    manifest = {
        "schema_version": "2.0",
        "task_id": "p288_color_scheme_designer",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": [],
    }
    for entry in CASES_LIST:
        name = entry["id"]
        text = entry["commands"].strip("\n") + "\n"
        (CASES / f"{name}.in").write_text(text, encoding="utf-8")
        clean_desc = " ".join(entry["description"].split())
        manifest["cases"].append({
            "id": name,
            "tag": entry["tag"],
            "in_file": f"cases/{name}.in",
            "out_file": f"cases/{name}.out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": clean_desc,
        })
    (ROOT / "manifest.json").write_text(
        json.dumps(manifest, indent=2) + "\n", encoding="utf-8"
    )
    print(f"generated {len(CASES_LIST)} cases")


if __name__ == "__main__":
    main()
