"use strict";

const RACES = ["HUMAN", "ELF", "DWARF", "ORC"];
const CLASSES = ["WARRIOR", "MAGE", "ROGUE", "CLERIC"];
const STATS = ["STR", "AGI", "INT", "VIT"];
const SLOTS = ["WEAPON", "ARMOR", "TRINKET"];
const MAX_LEVEL = 20;

const RACE_BASE = {
  HUMAN: [5, 5, 5, 5], ELF: [3, 7, 7, 3],
  DWARF: [7, 3, 3, 7], ORC: [8, 4, 2, 6],
};
const CLASS_BONUS = {
  WARRIOR: [3, 0, 0, 1], MAGE: [0, 1, 5, 0],
  ROGUE: [2, 2, 0, 0], CLERIC: [0, 0, 2, 4],
};
const ITEMS = {
  SWORD: ["WEAPON", "STR", 4], BOW: ["WEAPON", "AGI", 3],
  STAFF: ["WEAPON", "INT", 5], SHIELD: ["ARMOR", "VIT", 3],
  ROBE: ["ARMOR", "INT", 2], CHARM: ["TRINKET", "AGI", 2],
  AMULET: ["TRINKET", "VIT", 1],
};

function createCharacter(id, name, race, klass) {
  const stats = {};
  RACE_BASE[race].forEach((base, index) => {
    stats[STATS[index]] = base + CLASS_BONUS[klass][index];
  });
  const equipment = {};
  SLOTS.forEach((slot) => { equipment[slot] = "NONE"; });
  return { id, name, race, klass, level: 1, xp: 0, points: 3, stats, equipment };
}

function itemBonus(item) {
  if (item === "NONE") return null;
  return ITEMS[item];
}

function score(character) {
  const weights = { STR: 8, AGI: 6, INT: 7, VIT: 5 };
  let total = character.level * 100 + Math.floor(character.xp / 10);
  for (const stat of STATS) total += character.stats[stat] * weights[stat];
  return total;
}

function cloneCharacter(character) {
  return {
    id: character.id, name: character.name, race: character.race,
    klass: character.klass, level: character.level, xp: character.xp,
    points: character.points, stats: { ...character.stats },
    equipment: { ...character.equipment },
  };
}

function levelThreshold(level) {
  return 100 * level;
}

function applyExperience(character, gain) {
  character.xp += gain;
  while (character.level < MAX_LEVEL &&
         character.xp >= levelThreshold(character.level)) {
    character.xp -= levelThreshold(character.level);
    character.level += 1;
    character.points += 2;
  }
  if (character.level >= MAX_LEVEL) character.xp = Math.min(character.xp, 10000);
  return character.level;
}

function validateItemForSlot(item, slot) {
  if (item === "NONE") return true;
  const entry = ITEMS[item];
  return entry !== undefined && entry[0] === slot;
}

module.exports = {
  RACES, CLASSES, STATS, SLOTS, MAX_LEVEL, ITEMS,
  createCharacter, itemBonus, score, cloneCharacter,
  levelThreshold, applyExperience, validateItemForSlot,
};
