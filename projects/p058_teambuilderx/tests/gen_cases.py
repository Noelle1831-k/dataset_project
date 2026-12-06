"""Generate deterministic semantic-preservation fixtures for TeamBuilderX."""

import json
import random
from pathlib import Path

ROOT = Path(__file__).resolve().parent
CASES = ROOT / "cases"
CASES.mkdir(exist_ok=True)
SEED = 2026


def body(lines):
    return "\n".join(lines) + "\n"


def add_case(case_id, tag, text, description):
    if text and not text.endswith("\n"):
        text += "\n"
    (CASES / (case_id + ".in")).write_text(text, encoding="utf-8")
    return {
        "id": case_id,
        "tag": tag,
        "in_file": "cases/" + case_id + ".in",
        "out_file": "cases/" + case_id + ".out",
        "expected_exit_code": 0,
        "timeout_ms": 2000,
        "description": description,
    }


def stress_scale():
    rng = random.Random(SEED)
    lines = []
    teams = []
    sports = ["soccer", "basketball", "hockey", "tennis"]
    for i in range(10):
        team_id = "ST{:02d}".format(i + 1)
        teams.append(team_id)
        lines.append("INIT {} Club{} {} 7000000".format(
            team_id, i + 1, sports[i % len(sports)]))
    players = []
    counter = 0
    for team_id in teams:
        for slot in range(3):
            counter += 1
            player_id = "SP{:03d}".format(counter)
            players.append(player_id)
            lines.append("SIGN {} {} Athlete{} {} 70000 {}".format(
                team_id, player_id, counter,
                ["GK", "DEF", "MID", "FWD"][slot], 48 + counter % 40))
    while len(lines) < 700:
        choice = rng.randrange(10)
        if choice == 0:
            counter += 1
            player_id = "SP{:03d}".format(counter)
            players.append(player_id)
            team_id = teams[rng.randrange(len(teams))]
            lines.append("SIGN {} {} Athlete{} {} {} {}".format(
                team_id, player_id, counter,
                ["GK", "DEF", "MID", "FWD"][counter % 4],
                rng.randrange(0, 90001), rng.randrange(20, 96)))
        elif choice == 1:
            lines.append("TRAIN {} {}".format(
                players[rng.randrange(len(players))], rng.randrange(1, 11)))
        elif choice == 2:
            lines.append("RELEASE {}".format(
                players[rng.randrange(len(players))]))
        elif choice == 3:
            lines.append("MATCH {} {}".format(
                teams[rng.randrange(len(teams))],
                teams[rng.randrange(len(teams))]))
        elif choice == 4:
            lines.append("QUERY TEAM {}".format(
                teams[rng.randrange(len(teams))]))
        elif choice == 5:
            lines.append("QUERY STATS {}".format(
                teams[rng.randrange(len(teams))]))
        elif choice == 6:
            sport = sports[rng.randrange(len(sports))]
            if rng.randrange(5) == 0:
                sport = "ALL"
            lines.append("QUERY RANK {} {}".format(
                sport, rng.randrange(1, 6)))
        elif choice == 7:
            lines.append("UNDO {}".format(rng.randrange(1, 4)))
        elif choice == 8:
            team_id = "ST{:02d}".format(11 + rng.randrange(0, 8))
            if team_id not in teams:
                teams.append(team_id)
                lines.append("INIT {} ClubX {} 3000000".format(
                    team_id, sports[rng.randrange(len(sports))]))
            else:
                lines.append("QUERY RANK ALL 4")
        else:
            lines.append("QUERY PLAYER {}".format(
                players[rng.randrange(len(players))]))
    lines.append("QUIT")
    return body(lines)


def stress_churn():
    rng = random.Random(SEED + 17)
    lines = []
    teams = ["CA", "CB", "CC", "CD"]
    for index, team_id in enumerate(teams):
        lines.append("INIT {} Churn{} {} 4500000".format(
            team_id, index, ["soccer", "basketball"][index % 2]))
    players = []
    for index in range(12):
        player_id = "CP{:02d}".format(index + 1)
        players.append(player_id)
        lines.append("SIGN {} {} Player{} {} 90000 {}".format(
            teams[index % len(teams)], player_id, index,
            ["GK", "DEF", "MID", "FWD"][index % 4], 45 + index * 3))
    while len(lines) < 675:
        phase = len(lines) % 12
        if phase in (0, 5, 9):
            new_id = "CP{:02d}".format(len(players) + 1)
            players.append(new_id)
            lines.append("SIGN {} {} Player{} FWD 40000 {}".format(
                teams[rng.randrange(len(teams))], new_id,
                rng.randrange(100, 140), rng.randrange(30, 90)))
        elif phase in (1, 6, 10):
            lines.append("TRAIN {} {}".format(
                rng.choice(players), rng.randrange(1, 8)))
        elif phase in (2, 7):
            lines.append("RELEASE {}".format(rng.choice(players)))
        elif phase == 3:
            lines.append("MATCH {} {}".format(
                rng.choice(teams), rng.choice(teams)))
        elif phase == 4:
            lines.append("UNDO {}".format(rng.randrange(1, 4)))
        elif phase == 8:
            lines.append("QUERY STATS {}".format(rng.choice(teams)))
        elif phase == 11:
            command = rng.randrange(4)
            if command == 0:
                lines.append("QUERY TEAM {}".format(rng.choice(teams)))
            elif command == 1:
                lines.append("QUERY RANK ALL 5")
            elif command == 2:
                lines.append("QUERY PLAYER {}".format(rng.choice(players)))
            else:
                lines.append("MATCH {} {}".format(
                    rng.choice(teams), rng.choice(teams)))
    lines.append("QUIT")
    return body(lines)


cases = []

cases.append(add_case(
    "01_smoke_basic", "smoke",
    body([
        "INIT ARG Argentina soccer 1000000",
        "SIGN ARG M10 Striker FWD 200000 88",
        "QUERY TEAM ARG",
        "QUERY PLAYER M10",
        "QUERY STATS ARG",
        "QUIT",
    ]),
    "Create a club, recruit an athlete, and query team, player and stats."))

cases.append(add_case(
    "02_smoke_workflow", "smoke",
    body([
        "INIT NORTH North soccer 900000",
        "INIT SOUTH South soccer 900000",
        "SIGN NORTH N1 Nia MID 100000 70",
        "SIGN SOUTH S1 Sam DEF 100000 70",
        "MATCH NORTH SOUTH",
        "QUERY RANK soccer 2",
        "UNDO 1",
        "QUERY STATS NORTH",
        "QUIT",
    ]),
    "Two-club match, ranking, undo and aggregate recovery."))

cases.append(add_case(
    "03_func_recruit_roster", "functional",
    body([
        "INIT RED Reds soccer 500000",
        "INIT BLU Blues soccer 500000",
        "SIGN RED A1 Ana FWD 100000 72",
        "SIGN RED M1 Mia MID 80000 68",
        "SIGN RED G1 Gia GK 40000 61",
        "SIGN BLU B1 Ben DEF 90000 70",
        "QUERY TEAM RED",
        "QUERY PLAYER M1",
        "QUIT",
    ]),
    "Recruitment, global player lookup and rating-descending roster listing."))

cases.append(add_case(
    "04_func_training_budget", "functional",
    body([
        "INIT TRAINERS Trainers soccer 200000",
        "SIGN TRAINERS P1 Prospect FWD 0 40",
        "TRAIN P1 3",
        "TRAIN P1 10",
        "QUERY STATS TRAINERS",
        "QUERY PLAYER P1",
        "QUIT",
    ]),
    "Training cost, rating growth, cap and aggregate payroll update."))

cases.append(add_case(
    "05_func_release_refund", "functional",
    body([
        "INIT SELL Sellers soccer 300000",
        "SIGN SELL P9 Veteran DEF 120000 75",
        "SIGN SELL P10 Rookie MID 0 52",
        "RELEASE P9",
        "QUERY TEAM SELL",
        "QUERY PLAYER P9",
        "QUERY STATS SELL",
        "QUIT",
    ]),
    "Release refund, roster deletion and missing-player query after release."))

cases.append(add_case(
    "06_func_match_outcomes", "functional",
    body([
        "INIT E1 EqualOne soccer 500000",
        "INIT E2 EqualTwo soccer 500000",
        "INIT H1 StrongHome soccer 500000",
        "INIT W1 WeakAway soccer 500000",
        "SIGN E1 A1 Ace FWD 0 94",
        "SIGN E2 B1 Bolt FWD 0 94",
        "SIGN H1 C1 Cannon FWD 0 100",
        "SIGN H1 C2 Caddy MID 0 44",
        "SIGN W1 D1 Drift DEF 0 39",
        "MATCH E1 E2",
        "MATCH H1 E1",
        "MATCH W1 E2",
        "QUERY RANK soccer 4",
        "QUIT",
    ]),
    "Draw, home-win and away-win branches of the deterministic match model."))

cases.append(add_case(
    "07_func_rank_ties", "functional",
    body([
        "INIT AA Alpha soccer 100000",
        "INIT BB Beta soccer 100000",
        "INIT CC Gamma soccer 100000",
        "SIGN AA A1 A FWD 0 70",
        "SIGN BB B1 B FWD 0 70",
        "SIGN CC C1 C FWD 0 70",
        "QUERY RANK soccer 3",
        "MATCH AA BB",
        "MATCH BB CC",
        "QUERY RANK soccer 2",
        "QUIT",
    ]),
    "Lexicographic ID tie-breaking and top-K clipping before and after matches."))

cases.append(add_case(
    "08_func_stats_aggregates", "functional",
    body([
        "INIT EVEN Even soccer 1000000",
        "SIGN EVEN P1 One GK 50000 60",
        "SIGN EVEN P2 Two DEF 60000 70",
        "SIGN EVEN P3 Three MID 70000 80",
        "SIGN EVEN P4 Four FWD 80000 90",
        "QUERY STATS EVEN",
        "INIT ODD Odd soccer 1000000",
        "SIGN ODD P5 Five GK 110000 51",
        "QUERY STATS ODD",
        "QUIT",
    ]),
    "Integer average and lower-middle even median across four ratings."))

cases.append(add_case(
    "09_func_undo_mutations", "functional",
    body([
        "INIT U1 Undoers soccer 400000",
        "SIGN U1 P1 Patient FWD 120000 55",
        "TRAIN P1 5",
        "RELEASE P1",
        "QUERY TEAM U1",
        "UNDO 1",
        "QUERY PLAYER P1",
        "UNDO 1",
        "QUERY PLAYER P1",
        "UNDO 1",
        "QUERY TEAM U1",
        "UNDO 1",
        "QUERY TEAM U1",
        "QUIT",
    ]),
    "Stepwise inverse replay of release, training, signing and initialization."))

cases.append(add_case(
    "10_func_cross_state", "functional",
    body([
        "INIT X1 CrossOne soccer 800000",
        "INIT X2 CrossTwo soccer 800000",
        "SIGN X1 A1 Alpha FWD 90000 76",
        "SIGN X1 A2 Beta MID 50000 63",
        "SIGN X2 B1 Gamma DEF 70000 74",
        "MATCH X1 X2",
        "QUERY STATS X1",
        "TRAIN A2 4",
        "RELEASE B1",
        "MATCH X1 X2",
        "QUERY RANK soccer 2",
        "QUERY STATS X2",
        "QUIT",
    ]),
    "Cross-command state change across match, train, release and re-match."))

cases.append(add_case(
    "11_func_multi_sport_rank", "functional",
    body([
        "INIT SC1 SoccerOne soccer 600000",
        "INIT SC2 SoccerTwo soccer 600000",
        "INIT BB1 Hoops basketball 600000",
        "INIT HK1 Ice hockey 600000",
        "SIGN SC1 S1 Foot FWD 0 80",
        "SIGN SC2 S2 Boot DEF 0 70",
        "SIGN BB1 B1 Guard GK 0 90",
        "SIGN HK1 H1 Skate MID 0 85",
        "MATCH SC2 SC1",
        "MATCH BB1 HK1",
        "QUERY RANK soccer 5",
        "QUERY RANK ALL 4",
        "QUERY RANK tennis 3",
        "QUIT",
    ]),
    "Sport filtering, ALL ranking, and empty-sport fallback."))

cases.append(add_case(
    "12_edge_empty", "boundary", " \n\t\n", 
    "Whitespace-only input produces no output and exits zero."))

cases.append(add_case(
    "13_edge_thresholds", "boundary",
    body([
        "INIT LOW Low soccer 0",
        "SIGN LOW P1 Min FWD 0 1",
        "SIGN LOW P2 Max GK 0 100",
        "TRAIN P2 10",
        "TRAIN P2 11",
        "QUERY RANK ALL 100",
        "UNDO 1024",
        "UNDO 1025",
        "QUERY STATS LOW",
        "QUIT",
    ]),
    "Exact minimum/maximum rating, zero salary, unit and undo boundaries."))

cases.append(add_case(
    "14_edge_zero_neg_extremes", "boundary",
    body([
        "INIT Z Zero soccer 0",
        "SIGN Z P1 Free FWD 0 50",
        "SIGN Z P2 NegSalary MID -1 50",
        "SIGN Z P3 ZeroRating DEF 0 0",
        "SIGN Z P4 HighRating GK 0 101",
        "TRAIN P1 -2",
        "TRAIN P1 0",
        "QUERY RANK ALL 0",
        "INIT N Negative soccer -5",
        "SIGN Z P5 Huge FWD 999999999999999999999 55",
        "QUERY STATS Z",
        "QUIT",
    ]),
    "Negative and zero domain values, overflow-sized integer and recovery."))

cases.append(add_case(
    "15_edge_single_and_ties", "boundary",
    body([
        "INIT A Alpha soccer 100000",
        "INIT B Beta hockey 100000",
        "SIGN A P1 Solo FWD 0 70",
        "SIGN B P2 Twin FWD 0 70",
        "QUERY RANK ALL 1",
        "MATCH A A",
        "MATCH A B",
        "QUERY RANK ALL 10",
        "QUERY STATS A",
        "QUIT",
    ]),
    "Single-player clubs, k larger than result set, same-team and cross-sport guards."))

cases.append(add_case(
    "16_cf_early_exits", "control_flow",
    body([
        "",
        "QUERY",
        "QUERY TEAM",
        "QUERY BOGUS X",
        "INIT Q Quiet soccer 500000",
        "SIGN Q Q1 Quick FWD 0 80",
        "QUIT extra",
        "QUERY RANK ALL 1",
        "QUERY STATS Q",
        "QUIT",
    ]),
    "Blank lines, guard-clause arity exits, unknown subtype, and non-terminating QUIT."))

cases.append(add_case(
    "17_cf_loop_continue_break", "control_flow",
    body([
        "INIT L Loop soccer 300000",
        "SIGN L L1 Learner MID 0 45",
        "SIGN L L2 Second FWD 0 60",
        "TRAIN L1 0",
        "TRAIN L1 11",
        "TRAIN L1 1",
        "TRAIN L1 10",
        "TRAIN L2 3",
        "RELEASE L2",
        "UNDO 1",
        "TRAIN L2 3",
        "UNDO 2",
        "QUERY TEAM L",
        "MATCH L L",
        "QUERY STATS L",
        "QUIT",
    ]),
    "Loop bounds, continue-like invalid recovery, break-like QUIT and undo drains."))

cases.append(add_case(
    "18_cf_alternating_guards", "control_flow",
    body([
        "INIT G1 GuardOne soccer 100000",
        "INIT G2 GuardTwo soccer 100000",
        "INIT G3 GuardThree hockey 100000",
        "SIGN G1 P1 First FWD 40000 71",
        "MATCH G1 G2",
        "MATCH G1 G3",
        "SIGN G2 P2 Second DEF 40000 69",
        "MATCH G2 G1",
        "MATCH G1 G1",
        "QUERY RANK ALL 3",
        "QUERY STATS G2",
        "QUIT",
    ]),
    "Alternating roster, sport, same-team and successful match guards."))

cases.append(add_case(
    "19_err_syntax_args", "error_handling",
    body([
        "BOGUS command",
        "INIT",
        "INIT T TooFew soccer",
        "INIT T Name soccer ten",
        "SIGN T P1 Ann FWD abc 70",
        "SIGN T P1 Ann FWD 100 70 extra",
        "TRAIN P1 +",
        "QUERY TEAM T extra",
        "QUERY RANK ALL x",
        "UNDO",
        "UNDO 1.5",
        "INIT OK Valid soccer 1000000",
        "SIGN OK P2 Good MID 100000 70",
        "QUERY STATS OK",
        "QUIT",
    ]),
    "Arity, numeric syntax, sign tokens and unknown-command errors followed by recovery."))

cases.append(add_case(
    "20_err_domain_recovery", "error_handling",
    body([
        "INIT D Durable soccer 300000",
        "INIT D Duplicate soccer 300000",
        "SIGN NO_TEAM P1 Ghost FWD 0 60",
        "SIGN D P1 Hero FWD 100000 60",
        "SIGN D P1 Again FWD 0 60",
        "MATCH D MISSING",
        "MATCH D D",
        "INIT H Hockey hockey 300000",
        "MATCH D H",
        "SIGN D P2 Wrong WING 0 60",
        "SIGN D P3 TooRich GK 500000 60",
        "QUERY PLAYER P404",
        "UNKNOWN D",
    ] + [
        "SIGN D CA{} Bench{} GK 0 30".format(i, i) for i in range(1, 14)
    ] + [
        "RELEASE CA12",
        "SIGN D CA13 Bench13 GK 0 30",
        "MATCH D H",
        "QUERY TEAM D",
        "QUIT",
    ]),
    "Duplicate, missing, wrong-sport, wrong-position, budget and capacity errors with recovery."))

cases.append(add_case(
    "21_stress_scale", "stress", stress_scale(),
    "700 deterministic mixed commands over ten clubs and four sports."))

cases.append(add_case(
    "22_stress_adversarial_churn", "stress", stress_churn(),
    "675 interleaved additions, updates, releases, matches, undos and queries."))

manifest = {
    "schema_version": "2.0",
    "task_id": "p058_teambuilderx",
    "default_timeout_ms": 2000,
    "float_tol": None,
    "cases": cases,
}
(ROOT / "manifest.json").write_text(
    json.dumps(manifest, indent=2) + "\n", encoding="utf-8")
print("generated", len(cases), "cases")
