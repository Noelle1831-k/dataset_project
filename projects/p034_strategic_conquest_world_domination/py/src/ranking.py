"""Integer score calculation and deterministic multi-key owner ranking."""

from store import get_faction, find_region


def owner_defense(game, owner):
    total = 0
    for region in game["regions"]:
        if region["owner"] == owner:
            total += region["defense"]
    return total


def owner_totals(game, owner):
    faction = get_faction(game, owner)
    if faction is None:
        return None
    totals = {"owner": owner, "gold": faction["gold"], "territories": faction["territories"],
              "troops": faction["troops"], "income": faction["income"]}
    totals["defense"] = owner_defense(game, owner)
    totals["score"] = (totals["territories"] * 120 + totals["troops"] * 3 +
                       totals["income"] * 9 + totals["defense"] * 2 + totals["gold"] // 2)
    return totals


def ranked_owners(game):
    rows = [owner_totals(game, name) for name in ("P1", "A1", "A2")]
    rows = [row for row in rows if row is not None]
    rows.sort(key=lambda row: (-row["score"], -row["territories"], row["owner"]))
    return rows


def ranking_lines(game, limit):
    rows = ranked_owners(game)
    lines = ["RANK count=" + str(len(rows))]
    position = 1
    for row in rows[:limit]:
        lines.append("R pos=" + str(position) + " owner=" + row["owner"] + " score=" + str(row["score"]) +
                     " territories=" + str(row["territories"]) + " troops=" + str(row["troops"]))
        position += 1
    return lines


def score_line(game, owner):
    row = owner_totals(game, owner)
    if row is None:
        return None
    return ("EVAL owner=" + owner + " score=" + str(row["score"]) + " territories=" +
            str(row["territories"]) + " troops=" + str(row["troops"]) + " income=" +
            str(row["income"]) + " gold=" + str(row["gold"]))


def owner_region_ids(game, owner):
    return [region["id"] for region in game["regions"] if region["owner"] == owner]


def located_owner(game, region_id):
    region = find_region(game, region_id)
    return region["owner"] if region is not None else None
