"""Deterministic prediction formula and multi-key ranking."""

from parser import clamp, game_base, strategy_bonus, trunc_div


def weighted_value(player):
    return (player["skill"] * 3 + player["form"] * 2 + player["exp"] * 1) // 10


def bias_of(player):
    if player["games"] <= 0:
        return 0
    raw = trunc_div(player["residual"], player["games"])
    return clamp(raw, -100, 100)


def predict_score(player, gtype, count):
    score = game_base(gtype) + weighted_value(player)
    score += strategy_bonus(player["strategy"])
    score += bias_of(player)
    if count > 2:
        score -= 20 * (count - 2)
    return clamp(score, 0, 1000)


def rank_key(entry):
    return (-entry["score"], entry["player"]["pid"])


def rank_players(players, gtype, count):
    scored = []
    for player in players:
        scored.append({"player": player, "score": predict_score(player, gtype, count)})
    scored.sort(key=rank_key)
    return scored


def render_ranking(scored, gtype):
    lines = []
    rank = 1
    for entry in scored:
        player = entry["player"]
        lines.append(
            "RANK {} {} {} {}".format(rank, player["pid"], player["name"], entry["score"])
        )
        rank += 1
    lines.append("PREDICT count={} type={}".format(len(scored), gtype))
    return lines


def best_player(store, gtype):
    if not store["players"]:
        return 0
    scored = rank_players(store["players"], gtype, len(store["players"]))
    return scored[0]["player"]["pid"]
