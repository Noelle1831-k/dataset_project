"use strict";

const SPECIES = {
  dragon: { baseHue: 0, favored: "head" },
  sylph: { baseHue: 120, favored: "wings" },
  kraken: { baseHue: 200, favored: "body" },
  wyrm: { baseHue: 300, favored: "tail" },
  sprite: { baseHue: 90, favored: "pattern" },
};
const PARTS = ["head", "body", "wings", "tail"];
const TIER_MIN = 1;
const TIER_MAX = 9;
const PATTERN_MAX = 5;
const HUE_MAX = 359;

function speciesKnown(name) {
  return Object.prototype.hasOwnProperty.call(SPECIES, name);
}

function partKnown(part) {
  return PARTS.includes(part);
}

function createCreature(cid, name, species, head, body, wings, tail, pattern, hue) {
  return { cid, name, species, head, body, wings, tail, pattern, hue, gen: 1 };
}

function cloneCreature(creature) {
  const copy = Object.assign({}, creature);
  return copy;
}

function partTier(creature, part) {
  if (part === "head") {
    return creature.head;
  }
  if (part === "body") {
    return creature.body;
  }
  if (part === "wings") {
    return creature.wings;
  }
  return creature.tail;
}

function raiseTier(creature, part) {
  if (part === "head") {
    creature.head += 1;
  } else if (part === "body") {
    creature.body += 1;
  } else if (part === "wings") {
    creature.wings += 1;
  } else if (part === "tail") {
    creature.tail += 1;
  }
  creature.gen += 1;
}

function symmetryBp(creature) {
  const penalty = 900 * Math.abs(creature.head - creature.tail)
    + 700 * Math.abs(creature.body - creature.wings);
  return 10000 - Math.min(10000, penalty);
}

function hueBp(creature) {
  const base = SPECIES[creature.species].baseHue;
  let distance = Math.abs(creature.hue - base);
  distance = Math.min(distance, 360 - distance);
  return 10000 - Math.min(10000, 25 * distance);
}

function power(creature) {
  const favored = SPECIES[creature.species].favored;
  const bonus = favored === "pattern"
    ? 3 * creature.pattern
    : 3 * partTier(creature, favored);
  return 7 * creature.head + 5 * creature.body + 6 * creature.wings
    + 4 * creature.tail + 2 * creature.pattern
    + (creature.hue % 11) + bonus;
}

function rarity(creature) {
  const tiers = creature.head + creature.body + creature.wings + creature.tail;
  return 11 * tiers + 7 * creature.pattern + (creature.hue % 13) + 5 * creature.gen;
}

function score(creature) {
  return power(creature) * 100 + Math.floor(symmetryBp(creature) / 10)
    + Math.floor(hueBp(creature) / 20) + rarity(creature);
}

function describe(creature) {
  const parts = [
    `CREATURE id=${creature.cid}`,
    `name=${creature.name}`,
    `species=${creature.species}`,
    `score=${score(creature)}`,
    `rarity=${rarity(creature)}`,
    `gen=${creature.gen}`,
    `head=${creature.head}`,
    `body=${creature.body}`,
    `wings=${creature.wings}`,
    `tail=${creature.tail}`,
    `pattern=${creature.pattern}`,
    `hue=${creature.hue}`,
  ];
  return parts.join(" ");
}

module.exports = {
  SPECIES,
  PARTS,
  TIER_MIN,
  TIER_MAX,
  PATTERN_MAX,
  HUE_MAX,
  speciesKnown,
  partKnown,
  createCreature,
  cloneCreature,
  partTier,
  raiseTier,
  symmetryBp,
  hueBp,
  power,
  rarity,
  score,
  describe,
};
