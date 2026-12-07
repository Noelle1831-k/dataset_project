"use strict";

function overallScore(pet) {
  const skillTotal = pet.fly + pet.race + pet.battle;
  const base = 2 * skillTotal + 3 * pet.power + 2 * pet.speed + 2 * pet.wisdom;
  return base + 8 * pet.wins - 4 * pet.losses;
}

function contestScore(pet, mode) {
  const common = 3 * pet.wins - 2 * pet.losses + Math.floor(pet.energy / 10);
  if (mode === "fly") {
    return 4 * pet.fly + 2 * pet.wisdom + pet.speed + common;
  }
  if (mode === "race") {
    return 4 * pet.race + 2 * pet.speed + pet.power + common;
  }
  return 4 * pet.battle + 2 * pet.power + pet.wisdom + common;
}

function rankPets(pets) {
  return pets.slice().sort((first, second) => {
    const gap = overallScore(second) - overallScore(first);
    if (gap !== 0) {
      return gap;
    }
    if (first.petId < second.petId) {
      return -1;
    }
    if (first.petId > second.petId) {
      return 1;
    }
    return 0;
  });
}

function rankSpecies(pets, species) {
  const selected = [];
  for (const pet of pets) {
    if (pet.species === species) {
      selected.push(pet);
    }
  }
  return rankPets(selected);
}

function contestWinner(first, second, mode) {
  const firstScore = contestScore(first, mode);
  const secondScore = contestScore(second, mode);
  if (firstScore > secondScore) {
    return [first.petId, second.petId, firstScore, secondScore];
  }
  if (secondScore > firstScore) {
    return [second.petId, first.petId, firstScore, secondScore];
  }
  if (first.petId < second.petId) {
    return [first.petId, second.petId, firstScore, secondScore];
  }
  return [second.petId, first.petId, firstScore, secondScore];
}

module.exports = {
  overallScore, contestScore, rankPets, rankSpecies, contestWinner,
};
