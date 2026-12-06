"use strict";

const TERRAINS = ["plains", "hills", "forest", "coast", "desert"];
const SCORE_BONUS = [100, 300, 250, 150, 50];
const ATTACK_BONUS = [1000, 400, 800, 600, 0];
const DEFENSE_BONUS = [2000, 4000, 3000, 1000, 0];

function splitTokens(line) {
  return line.trim().split(/\s+/).filter((token) => token.length > 0);
}

function parseInteger(text) {
  if (!text || !/^[+-]?[0-9]+$/.test(text)) {
    return null;
  }
  const value = Number(text);
  if (!Number.isSafeInteger(value) || value < -2147483648 || value > 2147483647) {
    return null;
  }
  return value;
}

function parseNonneg(text) {
  const value = parseInteger(text);
  if (value === null || value < 0) {
    return null;
  }
  return value;
}

function validName(text) {
  return /^[A-Za-z0-9_]{1,16}$/.test(text);
}

function terrainId(text) {
  if (text === "all") {
    return 5;
  }
  return TERRAINS.indexOf(text);
}

function terrainName(index) {
  if (index >= 0 && index < TERRAINS.length) {
    return TERRAINS[index];
  }
  return "all";
}

function terrainScore(index) {
  return index >= 0 && index < 5 ? SCORE_BONUS[index] : 0;
}

function territoryScore(power, loyalty, terrain) {
  return power * 3 + loyalty * 2 + terrainScore(terrain);
}

module.exports = {
  TERRAINS,
  ATTACK_BONUS,
  DEFENSE_BONUS,
  splitTokens,
  parseInteger,
  parseNonneg,
  validName,
  terrainId,
  terrainName,
  terrainScore,
  territoryScore
};
