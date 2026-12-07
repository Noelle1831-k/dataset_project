"""Aggregate statistics, comparison verdicts and fixed report formatting."""

import parser
import query

RATING_GOAL = 300
RATING_ASSIST = 200
RATING_SHOT = 50


def aggregate(st, tid):
    games = st.games_of(tid)
    count = len(games)
    total_goals = 0
    total_assists = 0
    total_shots = 0
    total_poss = 0
    for game in games:
        total_goals += game.goals
        total_assists += game.assists
        total_shots += game.shots
        total_poss += game.poss
    if count == 0:
        return {
            "games": 0, "goals": 0, "assists": 0, "shots": 0,
            "mean_poss": 0, "rating": 0, "best": "-",
        }
    mean_goals = total_goals // count
    mean_assists = total_assists // count
    mean_shots = total_shots // count
    mean_poss = total_poss // count
    rating = mean_goals * RATING_GOAL + mean_assists * RATING_ASSIST
    rating += mean_shots * RATING_SHOT + mean_poss // 100
    best = None
    for game in query.sort_by_gid(games):
        if best is None:
            best = game
            continue
        left = (game.goals, game.assists, game.shots, game.poss)
        right = (best.goals, best.assists, best.shots, best.poss)
        if left > right:
            best = game
    return {
        "games": count,
        "goals": total_goals,
        "assists": total_assists,
        "shots": total_shots,
        "mean_poss": mean_poss,
        "rating": rating,
        "best": best.gid if best is not None else "-",
    }


def stats_line(tid, agg):
    line = "STATS " + tid + " games=" + str(agg["games"])
    line += " goals=" + str(agg["goals"]) + " assists=" + str(agg["assists"])
    line += " shots=" + str(agg["shots"]) + " poss=" + str(agg["mean_poss"])
    line += " rating=" + str(agg["rating"]) + " best=" + agg["best"]
    return line


def verdict(left, right):
    if left["rating"] > right["rating"]:
        return "A"
    if left["rating"] < right["rating"]:
        return "B"
    if left["goals"] > right["goals"]:
        return "A"
    if left["goals"] < right["goals"]:
        return "B"
    if left["mean_poss"] > right["mean_poss"]:
        return "A"
    if left["mean_poss"] < right["mean_poss"]:
        return "B"
    return "TIE"


def cmd_stats(st, args):
    if len(args) != 1 and len(args) != 2:
        return ["ERR USAGE"]
    for tid in args:
        if not parser.valid_id(tid):
            return ["ERR BAD_ID"]
    for tid in args:
        if st.find_team(tid) is None:
            return ["ERR NO_TEAM"]
    left = aggregate(st, args[0])
    lines = [stats_line(args[0], left)]
    if len(args) == 1:
        return lines
    right = aggregate(st, args[1])
    lines.append(stats_line(args[1], right))
    line = "CMP " + args[0] + " " + args[1]
    line += " rating_diff=" + str(left["rating"] - right["rating"])
    line += " goals_diff=" + str(left["goals"] - right["goals"])
    line += " poss_diff=" + str(left["mean_poss"] - right["mean_poss"])
    line += " verdict=" + verdict(left, right)
    lines.append(line)
    return lines
