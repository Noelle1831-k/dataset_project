"use strict";

const {
  parseId, parseInteger, parseSpecies, parseSkill, MODES,
} = require("./parser");
const { Pet } = require("./store");
const history = require("./history");
const ranking = require("./ranking");

function addPet(game, args) {
  if (args.length !== 5) {
    return "ERR SYNTAX";
  }
  const petId = parseId(args[0]);
  if (petId === null) {
    return "ERR ID";
  }
  if (!game.hasRoom()) {
    return "ERR RANGE";
  }
  if (game.find(petId) !== undefined) {
    return "ERR DUPLICATE";
  }
  const species = parseSpecies(args[1], false);
  if (species === null) {
    return "ERR SPECIES";
  }
  const power = parseInteger(args[2], 1, 100);
  const speed = parseInteger(args[3], 1, 100);
  const wisdom = parseInteger(args[4], 1, 100);
  if (power === null || speed === null || wisdom === null) {
    return "ERR RANGE";
  }
  history.record(game);
  game.insert(new Pet(petId, species, power, speed, wisdom));
  return "OK ADD " + petId;
}

function trainPet(game, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const petId = parseId(args[0]);
  if (petId === null) {
    return "ERR ID";
  }
  const pet = game.find(petId);
  if (pet === undefined) {
    return "ERR UNKNOWN_PET";
  }
  const skill = parseSkill(args[1]);
  if (skill === null) {
    return "ERR SKILL";
  }
  const amount = parseInteger(args[2], 1, 20);
  if (amount === null) {
    return "ERR RANGE";
  }
  const cost = 2 * amount;
  if (pet.energy < cost) {
    return "ERR ENERGY";
  }
  history.record(game);
  pet.energy -= cost;
  if (skill === "fly") {
    pet.fly += amount;
  } else if (skill === "race") {
    pet.race += amount;
  } else {
    pet.battle += amount;
  }
  return "OK TRAIN " + petId + " " + skill + " " + pet[skill] + " " + pet.energy;
}

function runContest(game, args) {
  if (args.length !== 3) {
    return "ERR SYNTAX";
  }
  const mode = args[0];
  if (!MODES.includes(mode)) {
    return "ERR ARG";
  }
  const firstId = parseId(args[1]);
  const secondId = parseId(args[2]);
  if (firstId === null || secondId === null) {
    return "ERR ID";
  }
  if (firstId === secondId) {
    return "ERR SAME_PET";
  }
  const first = game.find(firstId);
  const second = game.find(secondId);
  if (first === undefined || second === undefined) {
    return "ERR UNKNOWN_PET";
  }
  if (first.energy < 8 || second.energy < 8) {
    return "ERR ENERGY";
  }
  history.record(game);
  const outcome = ranking.contestWinner(first, second, mode);
  const winner = game.find(outcome[0]);
  const loser = game.find(outcome[1]);
  winner.wins += 1;
  loser.losses += 1;
  winner.energy -= 8;
  loser.energy -= 8;
  return "OK CONTEST " + mode + " " + outcome[0] + " " +
    outcome[2] + " " + outcome[3];
}

function runTournament(game, args) {
  if (args.length !== 1) {
    return "ERR SYNTAX";
  }
  const species = parseSpecies(args[0], false);
  if (species === null) {
    return "ERR SPECIES";
  }
  const all = game.allPets();
  const contenders = all.filter((pet) => pet.species === species && pet.energy >= 10);
  if (contenders.length === 0) {
    if (!all.some((pet) => pet.species === species)) {
      return "ERR EMPTY";
    }
    return "ERR ENERGY";
  }
  history.record(game);
  const ranked = ranking.rankPets(contenders);
  const winner = ranked[0];
  winner.wins += 3;
  for (let i = 1; i < ranked.length; i += 1) {
    ranked[i].losses += 1;
  }
  for (const pet of ranked) {
    pet.energy -= 10;
  }
  const result = [
    "OK TOURNAMENT", species, winner.petId, ranked.length,
    ranking.overallScore(winner),
  ];
  return result.join(" ");
}

module.exports = { addPet, trainPet, runContest, runTournament };
