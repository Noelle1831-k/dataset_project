"""Deterministic generator for the SportGame progress tracker test corpus.

Writes tests/cases/*.in and tests/manifest.json. The expected outputs are
recorded separately by `smoke_runner.py --record-oracle`, so this script only
owns the inputs and the manifest metadata.
"""

import json
import os
import random

ROOT = os.path.dirname(os.path.abspath(__file__))
CASES_DIR = os.path.join(ROOT, "cases")
MANIFEST = os.path.join(ROOT, "manifest.json")
RNG = random.Random(2026)
ENTRIES = []


def emit(cid, tag, description, body, timeout_ms=2000):
    """Persist one input case and register its manifest record."""
    os.makedirs(CASES_DIR, exist_ok=True)
    text = body
    if not text.endswith("\n"):
        text = text + "\n"
    with open(os.path.join(CASES_DIR, cid + ".in"), "w", encoding="utf-8") as fh:
        fh.write(text)
    ENTRIES.append({
        "id": cid,
        "tag": tag,
        "in_file": "cases/" + cid + ".in",
        "out_file": "cases/" + cid + ".out",
        "expected_exit_code": 0,
        "timeout_ms": timeout_ms,
        "description": description,
    })


def build_scale(limit):
    """Interleaved CRUD / undo / rank workload with a monotonic id supply."""
    sports = ["tennis", "swim", "track"]
    games = {
        "tennis": ["singles", "doubles"],
        "swim": ["freestyle", "butterfly"],
        "track": ["sprint", "relay"],
    }
    lines = ["INIT"]
    live = []
    nxt = 1
    produced = 0
    while produced < limit:
        roll = RNG.randrange(100)
        if roll < 46 and nxt <= 400:
            sid = nxt
            nxt += 1
            sport = sports[RNG.randrange(3)]
            game = games[sport][RNG.randrange(2)]
            lines.append("ADD %d %s %s %d %d %d" % (
                sid, sport, game, RNG.randrange(0, 1001),
                RNG.randrange(0, 601), RNG.randrange(0, 101)))
            live.append(sid)
        elif roll < 62 and len(live) > 0:
            sid = live[RNG.randrange(len(live))]
            lines.append("UPD %d %d %d %d" % (
                sid, RNG.randrange(0, 1001),
                RNG.randrange(0, 601), RNG.randrange(0, 101)))
        elif roll < 74 and len(live) > 0:
            sid = live.pop(RNG.randrange(len(live)))
            lines.append("DEL %d" % sid)
        elif roll < 84:
            lines.append("UNDO")
        elif roll < 95:
            sport = sports[RNG.randrange(3)]
            if RNG.randrange(2) == 0:
                lines.append("RANK %s %d" % (sport, RNG.randrange(1, 50)))
            else:
                lines.append("RANK %s %s %d" % (
                    sport, games[sport][RNG.randrange(2)], RNG.randrange(1, 20)))
        else:
            lines.append("STATS %s" % sports[RNG.randrange(3)])
        produced += 1
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


def build_churn(limit):
    """Adversarial churn: tight undo/delete/re-add cycles across four sports."""
    sports = ["golf", "rugby", "darts", "chess"]
    lines = []
    live = []
    nxt = 1
    produced = 0
    while produced < limit:
        roll = RNG.randrange(100)
        if roll < 40 and nxt <= 260:
            sid = nxt
            nxt += 1
            sport = sports[RNG.randrange(4)]
            lines.append("ADD %d %s round %d %d %d" % (
                sid, sport, RNG.randrange(0, 1001),
                RNG.randrange(0, 601), RNG.randrange(0, 101)))
            live.append(sid)
        elif roll < 56 and len(live) > 0:
            sid = live[RNG.randrange(len(live))]
            lines.append("UPD %d %d %d %d" % (
                sid, RNG.randrange(0, 1001),
                RNG.randrange(0, 601), RNG.randrange(0, 101)))
        elif roll < 70 and len(live) > 0:
            sid = live.pop(RNG.randrange(len(live)))
            lines.append("DEL %d" % sid)
        elif roll < 88:
            lines.append("UNDO")
        else:
            sport = sports[RNG.randrange(4)]
            lines.append("STATS %s" % sport)
        produced += 1
    lines.append("RANK golf 1000")
    lines.append("QUIT")
    return "\n".join(lines) + "\n"


emit("01_smoke_basic", "smoke", "Two adds, a leaderboard and an aggregate line.",
     "ADD 1 tennis singles 640 55 42\n"
     "ADD 2 tennis singles 880 70 55\n"
     "RANK tennis 2\n"
     "STATS tennis\n"
     "QUIT\n")

emit("02_smoke_workflow", "smoke", "Log, update, rank, delete and undo one session.",
     "INIT\n"
     "ADD 7 swim freestyle 300 25 18\n"
     "UPD 7 450 30 25\n"
     "RANK swim 5\n"
     "STATS swim\n"
     "DEL 7\n"
     "UNDO\n"
     "STATS swim\n"
     "QUIT\n")

emit("03_func_add_valid", "functional", "Whitespace noise, explicit plus signs and mixed games.",
     "ADD  1  tennis  singles  640  55  42\n"
     "ADD +2 tennis singles 880 70 55\n"
     "ADD 3 tennis doubles 1000 0 100\n"
     "STATS tennis\n"
     "RANK tennis 3\n")

emit("04_func_update_recompute", "functional", "Updates that shift the pace term, including zero minutes.",
     "ADD 70 pace a 500 100 20\n"
     "UPD 70 500 50 20\n"
     "UPD 70 500 0 20\n"
     "UPD 70 1000 600 100\n"
     "STATS pace\n"
     "RANK pace 2\n")

emit("05_func_delete_lookup", "functional", "Delete, miss, then re-add the same id.",
     "ADD 20 pool free 300 30 10\n"
     "ADD 21 pool free 300 30 10\n"
     "DEL 20\n"
     "RANK pool 5\n"
     "DEL 20\n"
     "ADD 20 pool free 300 30 10\n"
     "RANK pool 5\n"
     "STATS pool\n")

emit("06_func_rank_tiebreak", "functional", "Equal composites resolved by minutes then sid.",
     "ADD 10 tie alpha 0 30 20\n"
     "ADD 11 tie alpha 0 20 20\n"
     "ADD 12 tie alpha 0 20 20\n"
     "ADD 13 tie alpha 0 600 20\n"
     "RANK tie 4\n"
     "RANK tie 2\n")

emit("07_func_rank_game_filter", "functional", "Per-game filtering, oversized k and absent game.",
     "ADD 30 swim freestyle 500 50 20\n"
     "ADD 31 swim butterfly 500 50 20\n"
     "ADD 32 swim freestyle 400 40 10\n"
     "RANK swim 5\n"
     "RANK swim freestyle 5\n"
     "RANK swim backstroke 3\n"
     "STATS swim\n")

emit("08_func_stats_integer_median", "functional", "Even and odd medians with floor division.",
     "ADD 1 hoop a 401 40 5\n"
     "ADD 2 hoop b 500 50 5\n"
     "ADD 3 hoop c 700 70 5\n"
     "ADD 4 hoop d 900 90 5\n"
     "STATS hoop\n"
     "ADD 5 hoop e 601 60 5\n"
     "STATS hoop\n")

emit("09_func_undo_chain", "functional", "Four nested undos drain the history.",
     "ADD 50 chain a 600 60 20\n"
     "ADD 51 chain a 700 70 25\n"
     "UPD 50 800 80 30\n"
     "DEL 51\n"
     "UNDO\n"
     "UNDO\n"
     "UNDO\n"
     "UNDO\n"
     "RANK chain 5\n"
     "STATS chain\n"
     "UNDO\n")

emit("10_func_init_undo_restore", "functional", "INIT snapshots the store and one UNDO restores it.",
     "ADD 60 init a 100 10 5\n"
     "ADD 61 init b 200 20 10\n"
     "RANK init 5\n"
     "INIT\n"
     "STATS init\n"
     "UNDO\n"
     "RANK init 5\n"
     "STATS init\n"
     "UNDO\n"
     "STATS init\n")

emit("21_func_cross_command_state", "functional", "Delete, undo, re-add and re-update across commands.",
     "ADD 80 cross x 600 60 30\n"
     "ADD 81 cross y 600 60 30\n"
     "DEL 80\n"
     "STATS cross\n"
     "UNDO\n"
     "RANK cross 3\n"
     "ADD 80 cross x 900 90 40\n"
     "RANK cross 3\n"
     "UPD 81 200 20 10\n"
     "UNDO\n"
     "STATS cross\n")

emit("11_edge_empty", "boundary", "Whitespace-only stdin terminates cleanly at EOF.",
     "   \n"
     "\t\n"
     "\n"
     "  \n")

emit("12_edge_thresholds", "boundary", "Elite boundary at 800 and extreme k values.",
     "ADD 1 pitch football 799 0 100\n"
     "ADD 2 pitch football 800 1 100\n"
     "ADD 3 pitch football 1000 600 0\n"
     "STATS pitch\n"
     "RANK pitch 1000\n"
     "UPD 1 800 600 0\n"
     "UPD 1 1000 0 100\n"
     "RANK pitch 1\n"
     "STATS pitch\n")

emit("13_edge_zero_neg_extremes", "boundary", "Zeros, signed tokens, id and metric extremes.",
     "ADD 1 zero zero 0 0 0\n"
     "STATS zero\n"
     "ADD 2 zero zero -5 10 3\n"
     "ADD 3 zero zero 10 -5 3\n"
     "ADD 4 zero zero 10 10 -3\n"
     "ADD 5 zero zero +42 +0 +7\n"
     "ADD 999999 big big 1000 600 100\n"
     "ADD 1000000 big big 5 5 5\n"
     "ADD 0 big big 5 5 5\n"
     "ADD 6 big big 1001 5 5\n"
     "ADD 7 big big 5 601 5\n"
     "ADD 8 big big 5 5 101\n"
     "RANK zero 10\n"
     "STATS big\n")

emit("14_edge_single_and_ties", "boundary", "Single entry, exact ties and an empty sport.",
     "ADD 42 solo solo 500 50 10\n"
     "RANK solo 1\n"
     "STATS solo\n"
     "ADD 43 mirror mirror 500 50 10\n"
     "ADD 44 mirror mirror 500 50 10\n"
     "ADD 45 mirror mirror 500 50 10\n"
     "RANK mirror 3\n"
     "STATS mirror\n"
     "STATS ghost\n"
     "RANK ghost 4\n")

emit("22_boundary_capacity_rank_limits", "boundary", "Id bounds, k bounds and post-INIT emptiness.",
     "ADD 1 lim edge 1000 0 100\n"
     "ADD 999999 lim edge 1000 0 100\n"
     "RANK lim 1000\n"
     "STATS lim\n"
     "UPD 999999 0 600 0\n"
     "RANK lim 1\n"
     "STATS lim\n"
     "INIT\n"
     "RANK lim 1\n"
     "STATS lim\n")

emit("15_cf_early_exits", "control_flow", "QUIT stops the loop before later commands run.",
     "INIT\n"
     "ADD 90 flow a 300 30 10\n"
     "QUIT\n"
     "ADD 91 flow b 400 40 10\n"
     "STATS flow\n")

emit("16_cf_guard_alternation", "control_flow", "Alternating accepted and rejected guards, then undo drain.",
     "ADD 100 alt a 400 40 20\n"
     "ADD 100 alt a 500 50 20\n"
     "UPD 100 600 60 25\n"
     "UPD 999 600 60 25\n"
     "DEL 100\n"
     "DEL 100\n"
     "UNDO\n"
     "UNDO\n"
     "UNDO\n"
     "UNDO\n"
     "RANK alt 2\n"
     "STATS alt\n")

emit("17_err_syntax_args", "error_handling", "Every arity, type and case-sensitivity violation.",
     "ADD 1\n"
     "ADD 1 a b\n"
     "ADD 1 a b 1 1 1 1\n"
     "UPD 1 2 3\n"
     "DEL\n"
     "RANK\n"
     "RANK a\n"
     "RANK a b\n"
     "RANK a b c d\n"
     "STATS\n"
     "INIT 5\n"
     "UNDO 7\n"
     "nope 1 2\n"
     "Rank a 3\n"
     "ADD 2 a b 1.5 10 2\n"
     "ADD 3 a b ten 10 2\n"
     "ADD 4 a b 5 5 5 extra\n")

emit("18_err_domain_recovery", "error_handling", "Bad sport/game tokens followed by valid recovery lines.",
     "ADD 1 Tennis cup 500 50 20\n"
     "ADD 2 tennis Cup 500 50 20\n"
     "ADD 3 tennis cup1 500 50 20\n"
     "ADD 4 tennis abcdefghijklm 500 50 20\n"
     "ADD 5 tennis -cup 500 50 20\n"
     "ADD 6 tennis c9p 500 50 20\n"
     "ADD 7 tennis c9p 500 50 20\n"
     "STATS tennis\n"
     "RANK tennis 2\n"
     "UPD 7 600 55 22\n"
     "STATS tennis\n"
     "UNDO\n"
     "STATS tennis\n")

emit("19_stress_scale", "stress", "600 mixed CRUD/undo/rank commands over three sports.",
     build_scale(600), timeout_ms=3000)

emit("20_stress_adversarial_churn", "stress", "480 churn commands plus a full leaderboard drain.",
     build_churn(480), timeout_ms=3000)

manifest = {
    "schema_version": "2.0",
    "task_id": "p187_sportgame_progress_tracker",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": ENTRIES,
}

with open(MANIFEST, "w", encoding="utf-8") as fh:
    json.dump(manifest, fh, indent=2)
    fh.write("\n")

print("generated %d cases" % len(ENTRIES))
