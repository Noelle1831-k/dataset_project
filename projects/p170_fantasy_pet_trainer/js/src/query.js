"use strict";

const { parseInteger, parseSpecies } = require("./parser");
const ranking = require("./ranking");

function formatPet(pet) {
  const score = ranking.overallScore(pet);
  const fields = [
    "PET", pet.petId, pet.species, pet.power, pet.speed, pet.wisdom,
    pet.fly, pet.race, pet.battle, pet.energy, pet.wins, pet.losses, score,
  ];
  return fields.join(" ");
}

function selectPets(pets, species, minimum) {
  const chosen = [];
  for (const pet of pets) {
    if (species !== "all" && pet.species !== species) {
      continue;
    }
    if (minimum !== null && ranking.overallScore(pet) < minimum) {
      continue;
    }
    chosen.push(pet);
  }
  return ranking.rankPets(chosen);
}

function runQuery(game, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR SYNTAX"];
  }
  const species = parseSpecies(args[0], true);
  if (species === null) {
    return ["ERR SPECIES"];
  }
  let minimum = null;
  if (args.length === 2) {
    minimum = parseInteger(args[1], -100000, 100000);
    if (minimum === null) {
      return ["ERR RANGE"];
    }
  }
  const chosen = selectPets(game.allPets(), species, minimum);
  const lines = ["COUNT " + chosen.length];
  for (const pet of chosen) {
    lines.push(formatPet(pet));
  }
  return lines;
}

module.exports = { formatPet, selectPets, runQuery };
