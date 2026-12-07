"""Aggregate statistics with exact integer averages and medians."""

from parser import parse_species
import ranking
import query


def median_value(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    middle = count // 2
    if count % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def summarize(pets):
    if not pets:
        return "STATS 0 0 0 0 0 -"
    scores = [ranking.overall_score(pet) for pet in pets]
    total = sum(scores)
    count = len(scores)
    average = total // count
    median = median_value(scores)
    maximum = max(scores)
    ranked = ranking.rank_pets(pets)
    top_id = ranked[0].pet_id
    return "STATS %d %d %d %d %d %s" % (
        count, total, average, median, maximum, top_id)


def run_stats(game, args):
    if len(args) != 1:
        return ["ERR SYNTAX"]
    species = parse_species(args[0], True)
    if species is None:
        return ["ERR SPECIES"]
    chosen = query.select_pets(game.all_pets(), species, None)
    return [summarize(chosen)]
