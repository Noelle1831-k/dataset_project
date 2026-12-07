"""Predicate matching, filtering and stable PET record formatting."""

from parser import parse_int, parse_species
import ranking


def format_pet(pet):
    score = ranking.overall_score(pet)
    return "PET %s %s %d %d %d %d %d %d %d %d %d %d" % (
        pet.pet_id, pet.species, pet.power, pet.speed, pet.wisdom,
        pet.fly, pet.race, pet.battle, pet.energy, pet.wins, pet.losses, score)


def select_pets(pets, species, minimum):
    chosen = []
    for pet in pets:
        if species != "all" and pet.species != species:
            continue
        if minimum is not None and ranking.overall_score(pet) < minimum:
            continue
        chosen.append(pet)
    return ranking.rank_pets(chosen)


def run_query(game, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR SYNTAX"]
    species = parse_species(args[0], True)
    if species is None:
        return ["ERR SPECIES"]
    minimum = None
    if len(args) == 2:
        minimum = parse_int(args[1], -100000, 100000)
        if minimum is None:
            return ["ERR RANGE"]
    chosen = select_pets(game.all_pets(), species, minimum)
    lines = ["COUNT %d" % len(chosen)]
    for pet in chosen:
        lines.append(format_pet(pet))
    return lines
