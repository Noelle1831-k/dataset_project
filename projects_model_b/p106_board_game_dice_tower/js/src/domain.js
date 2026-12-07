"use strict";

const MAX_DICE = 6;
const MAX_SIDES = 12;
const MAX_SEED = 9999;

function createConfig(tower, dice, sides, seed) {
  return { tower, dice, sides, seed };
}

function createRoll(rollId, player, playerId, values, sides) {
  const total = values.reduce((sum, value) => sum + value, 0);
  const best = values.reduce((high, value) => (value > high ? value : high), 0);
  return {
    rollId,
    player,
    playerId,
    values: values.slice(),
    total,
    best,
    perfect: values.every((value) => value === sides),
  };
}

function deriveDie(config, sequence, playerId, dieIndex) {
  let raw = config.seed * 131 + sequence * 97 + playerId * 53;
  raw += dieIndex * 29 + config.tower.length * 17 + config.sides * 7;
  return (raw % config.sides) + 1;
}

function buildRoll(config, rollId, player, playerId, sequence) {
  const values = [];
  let index = 0;
  while (index < config.dice) {
    values.push(deriveDie(config, sequence, playerId, index));
    index += 1;
  }
  return createRoll(rollId, player, playerId, values, config.sides);
}

function rollCsv(roll) {
  return roll.values.join(",");
}

function validFace(face, sides) {
  return face >= 1 && face <= sides;
}

module.exports = {
  MAX_DICE, MAX_SIDES, MAX_SEED, createConfig, createRoll,
  deriveDie, buildRoll, rollCsv, validFace,
};
