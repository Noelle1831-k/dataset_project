"""Match and team views built from filtering and listing predicates."""

from store import count_ejected, sport_name, team_index


def state_lines(match, undo_depth):
    home_score = match["score"][0]
    away_score = match["score"][1]
    line = "STATE sport=%s home=%s away=%s score=%d-%d players=%d plays=%d fouls=%d ejected=%d undo=%d" % (
        sport_name(match), match["teams"][0], match["teams"][1],
        home_score, away_score, len(match["players"]), match["plays"],
        match["fouls"], count_ejected(match), undo_depth)
    return [line]


def team_players(match, team):
    roster = []
    for player in match["players"]:
        if player["team"] == team:
            roster.append(player)
    return roster


def team_lines(match, name):
    team = team_index(match, name)
    if team < 0:
        return ["ERR TEAM"]
    roster = team_players(match, team)
    roster.sort(key=lambda p: p["name"])
    lines = ["TEAM %s score=%d players=%d" % (
        name, match["score"][team], len(roster))]
    for player in roster:
        flag = 1 if player["ejected"] else 0
        lines.append("P %s pts=%d fouls=%d yellow=%d ejected=%d" % (
            player["name"], player["pts"], player["fouls"], player["yellow"], flag))
    lines.append("END")
    return lines
