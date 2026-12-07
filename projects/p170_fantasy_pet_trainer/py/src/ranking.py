"""Deterministic scoring formulas and ordering rules."""


def overall_score(pet):
    skill_total = pet.fly + pet.race + pet.battle
    base = 2 * skill_total + 3 * pet.power + 2 * pet.speed + 2 * pet.wisdom
    return base + 8 * pet.wins - 4 * pet.losses


def contest_score(pet, mode):
    common = 3 * pet.wins - 2 * pet.losses + pet.energy // 10
    if mode == "fly":
        return 4 * pet.fly + 2 * pet.wisdom + pet.speed + common
    if mode == "race":
        return 4 * pet.race + 2 * pet.speed + pet.power + common
    return 4 * pet.battle + 2 * pet.power + pet.wisdom + common


def rank_pets(pets):
    return sorted(pets, key=lambda pet: (-overall_score(pet), pet.pet_id))


def rank_species(pets, species):
    selected = [pet for pet in pets if pet.species == species]
    return rank_pets(selected)


def contest_winner(first, second, mode):
    first_score = contest_score(first, mode)
    second_score = contest_score(second, mode)
    if first_score > second_score:
        return first.pet_id, second.pet_id, first_score, second_score
    if second_score > first_score:
        return second.pet_id, first.pet_id, first_score, second_score
    if first.pet_id < second.pet_id:
        return first.pet_id, second.pet_id, first_score, second_score
    return second.pet_id, first.pet_id, first_score, second_score
