"use strict";

/** Filtering, range predicates, deterministic ranking, and top-K slices. */

const { parseInteger, speciesCode } = require("./lexer");

const FILTER_OPS = ["eq", "ge", "le", "gt", "lt"];
const STAT_INDEX = { power: 0, speed: 1, bond: 2, total: 3 };

function statValue(pet, stat) {
  if (stat === 0) return pet.power;
  if (stat === 1) return pet.speed;
  if (stat === 2) return pet.bond;
  return pet.total;
}

function matches(value, op, threshold) {
  if (op === "eq") return value === threshold;
  if (op === "ge") return value >= threshold;
  if (op === "le") return value <= threshold;
  if (op === "gt") return value > threshold;
  return value < threshold;
}

function compareRank(left, right) {
  if (left.total !== right.total) return right.total - left.total;
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function ranked(pets) {
  return pets.slice().sort(compareRank);
}

function applyFilter(registry, args) {
  if (args.length !== 4) return "ERR SYNTAX";
  const [speciesRaw, statRaw, opRaw, valueRaw] = args;
  const normalizedSpecies = speciesRaw.toLowerCase();
  const species = normalizedSpecies === "all" ? -1 : speciesCode(normalizedSpecies);
  if (normalizedSpecies !== "all" && species < 0) return "ERR SPECIES";
  const stat = STAT_INDEX[statRaw.toLowerCase()];
  const op = opRaw.toLowerCase();
  if (stat === undefined || !FILTER_OPS.includes(op)) return "ERR RANGE";
  const parsed = parseInteger(valueRaw);
  if (!parsed.ok) return "ERR NUMBER";
  if (parsed.value < 0 || parsed.value > 30000) return "ERR RANGE";
  const chosen = registry.list().filter((pet) => {
    if (species >= 0 && pet.species !== species) return false;
    return matches(statValue(pet, stat), op, parsed.value);
  });
  const ordered = ranked(chosen);
  const ids = ordered.length > 0 ? ordered.map((pet) => pet.id).join(",") : "-";
  return `OK FILTER count=${ordered.length} ids=${ids}`;
}

function leaderboard(registry, args) {
  if (args.length !== 1) return "ERR SYNTAX";
  const parsed = parseInteger(args[0]);
  if (!parsed.ok) return "ERR NUMBER";
  if (parsed.value < 1 || parsed.value > 1000) return "ERR RANGE";
  const chosen = ranked(registry.list()).slice(0, parsed.value);
  const entries = chosen.length > 0
    ? chosen.map((pet) => `${pet.id}:${pet.total}`).join(",")
    : "-";
  return `OK LEADERBOARD count=${chosen.length} entries=${entries}`;
}

module.exports = { statValue, matches, ranked, applyFilter, leaderboard };
