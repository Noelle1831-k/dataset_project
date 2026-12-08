"use strict";

/** Pet entity builders and shared domain limits. */

const MAX_STAT = 10000;
const MAX_TRAIN = 1000;
const MILESTONE = 9000;
const SPECIES_NAMES = ["dragon", "unicorn", "phoenix"];
const SKILL_NAMES = ["power", "speed", "bond"];
const SKILL_FIELDS = ["power", "speed", "bond"];

function clampStat(value) {
  if (value < 0) return 0;
  if (value > MAX_STAT) return MAX_STAT;
  return value;
}

function createPet(petId, species, power, speed, bond) {
  if (species < 0 || species >= SPECIES_NAMES.length) return null;
  if ([power, speed, bond].some((value) => value < 0 || value > MAX_STAT)) {
    return null;
  }
  return {
    id: petId,
    species,
    power,
    speed,
    bond,
    total: power + speed + bond,
  };
}

function skillValue(pet, skill) {
  if (skill === 0) return pet.power;
  if (skill === 1) return pet.speed;
  return pet.bond;
}

function withSkill(pet, skill, value) {
  const values = [pet.power, pet.speed, pet.bond];
  values[skill] = clampStat(value);
  return createPet(pet.id, pet.species, values[0], values[1], values[2]);
}

function speciesName(code) {
  return code >= 0 && code < SPECIES_NAMES.length ? SPECIES_NAMES[code] : "-";
}

function skillName(code) {
  return code >= 0 && code < SKILL_NAMES.length ? SKILL_NAMES[code] : "-";
}

module.exports = {
  MAX_STAT, MAX_TRAIN, MILESTONE, SPECIES_NAMES, SKILL_NAMES, SKILL_FIELDS,
  clampStat, createPet, skillValue, withSkill, speciesName, skillName,
};
