"""Generate deterministic semantic-preservation cases and their manifest."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = []


def add(case_id, tag, text, description):
    CASES.append({
        "id": case_id,
        "tag": tag,
        "text": text if text.endswith("\n") else text + "\n",
        "description": description,
    })


add("01_smoke_basic", "smoke", """\
CREATE alpha Alpha 2 4 3 SCORE 10 5
MISSION alpha m1 5 1 0
PLAY alpha p1 10 0 -
QUERY alpha INFO
QUIT
""", "Create, add one mission, record a play and inspect the challenge.")

add("02_smoke_workflow", "smoke", """\
CREATE beta Beta 1 3 4 MISSIONS 30 12
MISSION beta scout 8 2 1
MISSION beta vault 7 3 1
MISSION beta bonus 4 1 0
PLAY beta p1 20 1 scout,vault
PLAY beta p2 28 1 scout,vault
QUERY beta MISSIONS
RANK beta 3
STATS beta
QUIT
""", "Mission-mode workflow with queries, ranking and aggregate statistics.")

add("03_func_create_info", "functional", """\
CREATE c1 First 2 5 2 SCORE 50 20
CREATE c2 Second 1 4 4 MISSIONS 60 30
QUERY c1 INFO
QUERY c2 INFO
RANK c1 1
STATS c1
QUIT
""", "Two independent challenges and empty read-only projections.")

add("04_func_missions", "functional", """\
CREATE m Mission 1 8 5 MISSIONS 25 8
MISSION m zeta 0 0 0
MISSION m alpha 100 5 1
MISSION m beta 7 2 0
QUERY m MISSIONS
QUERY m INFO
UNDO m
QUERY m INFO
QUIT
""", "Mission insertion order, zero-valued mission fields and mission undo.")

add("05_func_limit_undo", "functional", """\
CREATE l Limits 1 4 2 SCORE 10 20
MISSION l x 10 2 0
LIMIT l 3
PLAY l p 4 2 x
LIMIT l 10
PLAY l q 4 2 x
UNDO l
STATS l
UNDO l
QUERY l INFO
UNDO l
QUIT
""", "Budget updates, invalid overspend, play undo and restoring an old limit.")

add("06_func_scoring", "functional", """\
CREATE s Score 1 8 1 SCORE 25 100
MISSION s plus 20 10 0
MISSION s req 5 1 1
PLAY s low 5 0 -
PLAY s hit 25 0 -
PLAY s bonus 6 0 plus,req
PLAY s over 30 95 plus
QUERY s VALID
QUERY s INVALID
RANK s 10
STATS s
QUIT
""", "Raw score, mission bonuses, mission cost spend and budget boundaries.")

add("07_func_rank_tiebreak", "functional", """\
CREATE t Ties 1 8 1 SCORE 50 10
PLAY t p2 50 1 -
PLAY t p10 50 3 -
PLAY t p1 50 1 -
PLAY t p3 40 0 -
RANK t 4
RANK t 1
STATS t
QUIT
""", "Ranking uses total descending, spend ascending, then player id ascending.")

add("08_func_undo_chain", "functional", """\
CREATE u Undo 2 2 2 MISSIONS 20 5
MISSION u r1 5 1 1
MISSION u r2 5 1 1
PLAY u px 10 0 r1,r2
PLAY u py 20 0 -
UNDO u
QUERY u PLAYS
UNDO u
UNDO u
UNDO u
UNDO u
QUERY u INFO
QUIT
""", "Undo removes plays, missions and finally the challenge itself.")

add("09_func_missions_required", "functional", """\
CREATE rm Required 1 4 5 MISSIONS 10 9
MISSION rm a 5 1 1
MISSION rm b 5 1 1
PLAY rm p1 0 0 a
PLAY rm p2 0 0 a,b
PLAY rm p3 20 0 -
QUERY rm VALID
QUERY rm INVALID
RANK rm 5
QUIT
""", "Required missions gate validity independently of the score target.")

add("10_func_filter_queries", "functional", """\
CREATE f Filter 1 3 2 SCORE 5 100
MISSION f bump 5 9 0
PLAY f a 1 0 bump
PLAY f b 4 0 -
PLAY f c 5 100 -
PLAY f d 5 101 -
QUERY f PLAYS
QUERY f VALID
QUERY f INVALID
STATS f
QUIT
""", "All, valid-only and invalid-only playthrough projections.")

add("11_func_cross_state", "functional", """\
CREATE a A 1 2 1 SCORE 10 3
CREATE b B 2 4 2 MISSIONS 20 20
MISSION a x 1 1 0
MISSION b y 5 2 1
PLAY a p 9 0 x
PLAY b q 15 1 y
QUERY a INFO
QUERY b INFO
RANK a 2
RANK b 2
UNDO a
STATS a
STATS b
QUIT
""", "Interleaved challenges keep independent missions, plays and history.")

add("12_edge_empty", "boundary", "   \n\n\t\n  \n", "Whitespace-only stdin produces no output and exits cleanly.")

add("13_edge_thresholds", "boundary", """\
CREATE e Edge 1 1 1 SCORE 10 5
MISSION e m 0 5 0
PLAY e a 10 0 -
PLAY e b 9 0 -
PLAY e c 5 0 m
PLAY e d 5 5 m
PLAY e f 10 5 -
LIMIT e 6
PLAY e g 9 0 m
STATS e
QUIT
""", "Exact target, exact budget and one-less/one-more threshold sweeps.")

add("14_edge_zero_extremes", "boundary", """\
CREATE z Zero 1 8 5 SCORE 1 0
MISSION z free 0 0 1
PLAY z p 0 0 -
PLAY z q 1 0 free
LIMIT z 0
PLAY z r 5 0 free
QUERY z VALID
RANK z 2
STATS z
QUIT
""", "Zero costs, zero budget, zero score and a one-point target.")

add("15_edge_single_ties", "boundary", """\
CREATE one Only 1 1 1 SCORE 7 7
MISSION one m 1 1 1
PLAY one p 6 0 m
PLAY one q 7 1 -
PLAY one r 7 0 -
RANK one 3
STATS one
QUIT
""", "Single-player table with equal totals and a zero-spend tie winner.")

add("16_edge_max_values", "boundary", """\
CREATE abcdefghijklmnop Max 8 8 5 MISSIONS 1000000 1000000
MISSION abcdefghijklmnop m123456789012345 100000 100000 1
PLAY abcdefghijklmnop p123456789012345 900000 0 m123456789012345
PLAY abcdefghijklmnop q123456789012345 1000000 0 m123456789012345
LIMIT abcdefghijklmnop 0
STATS abcdefghijklmnop
QUERY abcdefghijklmnop INFO
QUIT
""", "Sixteen-character ids and maximum numeric domain values.")

add("17_cf_early_exits", "control_flow", """\
CREATE x Exit 1 2 1 SCORE 3 1
PLAY x a 3 0 -
QUIT
CREATE x Later 2 4 4 MISSIONS 9 9
MISSION x late 1 1 1
QUERY x INFO
""", "QUIT stops processing immediately even when later lines are valid.")

add("18_cf_guards_recovery", "control_flow", """\
CREATE q Guards 1 3 2 MISSIONS 8 4
MISSION q m1 2 1 0
MISSION q m2 3 1 1
PLAY q p1 2 0 m1
PLAY q p2 5 0 m2
LIMIT q 2
PLAY q p3 1 0 m1,m2
UNDO q
UNDO q
PLAY q p1 3 0 m2
QUERY q INVALID
QUERY q VALID
QUIT
""", "Guard failures, duplicate recovery, alternating undo and filtered scans.")

add("19_err_syntax_args", "error_handling", """\
CREATE
CREATE c1 N 1 2 3 SCORE 10 0 extra
CREATE c1 N x 2 3 SCORE 10 0
CREATE c1 N 2 1 3 SCORE 10 0
CREATE c1 N 1 2 9 SCORE 10 0
CREATE c1 N 1 2 3 MODE 10 0
CREATE bad! N 1 2 3 SCORE 10 0
CREATE c1 N 1 2 3 SCORE -1 0
QUERY c1 BADVIEW
RANK c1 0
MISSION c1 m 1 1 7
PLAY c1 p -1 0 -
QUIT
""", "Malformed arity, types, identifiers, ranges, mode, view, rank and flag.")

add("20_err_domain_recovery", "error_handling", """\
CREATE d Domain 1 8 1 SCORE 10 5
MISSION d m1 5 1 0
MISSION d m1 2 1 0
PLAY d p1 5 0 m1
PLAY d p1 9 0 -
MISSION d late 1 0 1
PLAY d p2 5 1 nope
PLAY d p3 5 0 m1,m1
PLAY d p4 5 1 m1
UNDO d
QUERY d PLAYS
STATS d
QUIT
""", "Domain errors followed by valid recovery commands and further undo.")

add("21_stress_scale", "stress", "", "Six hundred commands across twelve challenges.")
add("22_stress_adversarial_churn", "stress", "", "Six hundred interleaved add/update/play/query/undo operations.")

rng = random.Random(2026)
lines = []
for c in range(12):
    mode = "MISSIONS" if c % 3 == 0 else "SCORE"
    lines.append("CREATE c%d C%d 1 8 %d %s 100 50" % (c, c, 1 + c % 5, mode))
for c in range(12):
    for m in range(10):
        required = 1 if c % 3 == 0 else 0
        lines.append("MISSION c%d m%d %d %d %d" % (c, m, 5 + m % 4, 1, required))
play_index = 0
for step in range(300):
    c = step % 12
    claimed = "m%d,m%d" % (step % 10, (step + 3) % 10)
    if c % 3 == 0:
        claimed = claimed + ",m9"
    lines.append("PLAY c%d p%d %d 0 %s" % (c, play_index, 80 + step % 50, claimed))
    play_index += 1
views = ["INFO", "PLAYS", "VALID", "INVALID", "MISSIONS"]
for step in range(100):
    c = step % 12
    if step % 5 == 0:
        lines.append("RANK c%d %d" % (c, 1 + step % 7))
    elif step % 5 == 1:
        lines.append("STATS c%d" % c)
    else:
        lines.append("QUERY c%d %s" % (c, views[step % len(views)]))
for step in range(68):
    lines.append("UNDO c%d" % (step % 12))
CASES[20]["text"] = "\n".join(lines) + "\n"

lines = []
for c in range(8):
    lines.append("CREATE ch%d Ch%d 1 8 %d SCORE 30 7" % (c, c, 1 + c % 5))
for step in range(592):
    c = step % 8
    kind = step % 11
    if kind == 0:
        lines.append("MISSION ch%d mm%d %d 1 0" % (c, step, step % 6))
    elif kind == 1:
        lines.append("PLAY ch%d pp%d %d 0 -" % (c, step, 20 + step % 15))
    elif kind == 2:
        lines.append("LIMIT ch%d %d" % (c, 4 + step % 9))
    elif kind == 3:
        lines.append("QUERY ch%d %s" % (c, ["INFO", "PLAYS", "VALID", "INVALID", "MISSIONS"][step % 5]))
    elif kind == 4:
        lines.append("RANK ch%d %d" % (c, 1 + step % 6))
    elif kind == 5:
        lines.append("STATS ch%d" % c)
    elif kind == 6:
        lines.append("UNDO ch%d" % c)
    elif kind == 7:
        lines.append("PLAY ch%d pp%d 35 2 -" % (c, step))
    elif kind == 8:
        lines.append("RANK ch%d 0" % c)
    elif kind == 9:
        lines.append("QUERY ch%d NOPE" % c)
    else:
        lines.append("PLAY ch%d pp%d 10 9 -" % (c, step))
CASES[21]["text"] = "\n".join(lines) + "\n"


def main():
    case_dir = ROOT / "cases"
    case_dir.mkdir(parents=True, exist_ok=True)
    manifest_cases = []
    for case in CASES:
        in_name = case["id"] + ".in"
        (case_dir / in_name).write_text(case["text"], encoding="utf-8")
        manifest_cases.append({
            "id": case["id"],
            "tag": case["tag"],
            "in_file": "cases/" + in_name,
            "out_file": "cases/" + case["id"] + ".out",
            "expected_exit_code": 0,
            "timeout_ms": 2000,
            "description": case["description"],
        })
    manifest = {
        "schema_version": "2.0",
        "task_id": "p440_board_game_challenge_creator",
        "default_timeout_ms": 2000,
        "float_tol": None,
        "cases": manifest_cases,
    }
    (ROOT / "manifest.json").write_text(json.dumps(manifest, indent=2) + "\n", encoding="utf-8")


if __name__ == "__main__":
    main()
