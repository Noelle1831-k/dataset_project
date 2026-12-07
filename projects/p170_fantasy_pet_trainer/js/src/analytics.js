"use strict";

const { parseSpecies } = require("./parser");
const ranking = require("./ranking");
const query = require("./query");

function medianValue(values) {
  const ordered = values.slice().sort((first, second) => first - second);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function summarize(pets) {
  if (pets.length === 0) {
    return "STATS 0 0 0 0 0 -";
  }
  const scores = [];
  let total = 0;
  for (const pet of pets) {
    const score = ranking.overallScore(pet);
    scores.push(score);
    total += score;
  }
  const count = scores.length;
  const average = Math.floor(total / count);
  const median = medianValue(scores);
  const maximum = Math.max(...scores);
  const topId = ranking.rankPets(pets)[0].petId;
  return ["STATS", count, total, average, median, maximum, topId].join(" ");
}

function runStats(game, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const species = parseSpecies(args[0], true);
  if (species === null) {
    return ["ERR SPECIES"];
  }
  const chosen = query.selectPets(game.allPets(), species, null);
  return [summarize(chosen)];
}

module.exports = { medianValue, summarize, runStats };
