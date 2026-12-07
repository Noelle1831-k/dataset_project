"""Validated state transitions for creation, training and competitions."""

from parser import parse_id, parse_int, parse_species, parse_skill, MODES
from store import Pet
import history
import ranking


def add_pet(game, args):
    if len(args) != 5:
        return "ERR SYNTAX"
    pet_id = parse_id(args[0])
    if pet_id is None:
        return "ERR ID"
    if not game.has_room():
        return "ERR RANGE"
    if game.find(pet_id) is not None:
        return "ERR DUPLICATE"
    species = parse_species(args[1])
    if species is None:
        return "ERR SPECIES"
    power = parse_int(args[2], 1, 100)
    speed = parse_int(args[3], 1, 100)
    wisdom = parse_int(args[4], 1, 100)
    if power is None or speed is None or wisdom is None:
        return "ERR RANGE"
    history.record(game)
    game.insert(Pet(pet_id, species, power, speed, wisdom))
    return "OK ADD " + pet_id


def train_pet(game, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    pet_id = parse_id(args[0])
    if pet_id is None:
        return "ERR ID"
    pet = game.find(pet_id)
    if pet is None:
        return "ERR UNKNOWN_PET"
    skill = parse_skill(args[1])
    if skill is None:
        return "ERR SKILL"
    amount = parse_int(args[2], 1, 20)
    if amount is None:
        return "ERR RANGE"
    cost = 2 * amount
    if pet.energy < cost:
        return "ERR ENERGY"
    history.record(game)
    pet.energy -= cost
    if skill == "fly":
        pet.fly += amount
    elif skill == "race":
        pet.race += amount
    else:
        pet.battle += amount
    value = getattr(pet, skill)
    return "OK TRAIN %s %s %d %d" % (pet_id, skill, value, pet.energy)


def run_contest(game, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    mode = args[0]
    if mode not in MODES:
        return "ERR ARG"
    first_id = parse_id(args[1])
    second_id = parse_id(args[2])
    if first_id is None or second_id is None:
        return "ERR ID"
    if first_id == second_id:
        return "ERR SAME_PET"
    first = game.find(first_id)
    second = game.find(second_id)
    if first is None or second is None:
        return "ERR UNKNOWN_PET"
    if first.energy < 8 or second.energy < 8:
        return "ERR ENERGY"
    history.record(game)
    winner_id, loser_id, score1, score2 = ranking.contest_winner(first, second, mode)
    winner = game.find(winner_id)
    loser = game.find(loser_id)
    winner.wins += 1
    loser.losses += 1
    winner.energy -= 8
    loser.energy -= 8
    return "OK CONTEST %s %s %d %d" % (mode, winner_id, score1, score2)


def run_tournament(game, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    species = parse_species(args[0])
    if species is None:
        return "ERR SPECIES"
    contenders = [pet for pet in game.all_pets()
                  if pet.species == species and pet.energy >= 10]
    if not contenders:
        if not any(pet.species == species for pet in game.all_pets()):
            return "ERR EMPTY"
        return "ERR ENERGY"
    history.record(game)
    ranked = ranking.rank_pets(contenders)
    winner = ranked[0]
    winner.wins += 3
    for pet in ranked[1:]:
        pet.losses += 1
    for pet in ranked:
        pet.energy -= 10
    return "OK TOURNAMENT %s %s %d %d" % (
        species, winner.pet_id, len(ranked), ranking.overall_score(winner))
