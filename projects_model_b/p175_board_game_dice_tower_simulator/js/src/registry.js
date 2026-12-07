"use strict";

function createRegistry() {
  let config = null;
  let seed = 0;
  let rolls = [];
  let scores = [];

  function reset(nextConfig) {
    config = { ...nextConfig };
    seed = nextConfig.seed;
    rolls = [];
    scores = new Array(nextConfig.players).fill(0);
  }

  function isReady() {
    return config !== null;
  }

  function addRoll(record) {
    rolls.push(record);
    seed = record.seed_after;
    scores[record.player - 1] += record.total;
  }

  function undoRoll() {
    const record = rolls.pop();
    seed = record.seed_before;
    scores[record.player - 1] -= record.total;
    return record;
  }

  function count() {
    return rolls.length;
  }

  function nextPlayer() {
    return (rolls.length % config.players) + 1;
  }

  function nextRound() {
    return Math.floor(rolls.length / config.players) + 1;
  }

  function scoreText() {
    return scores.map((value) => String(value)).join(",");
  }

  function getSeed() {
    return seed;
  }

  function getConfig() {
    return config;
  }

  function getRolls() {
    return rolls;
  }

  return {
    reset,
    isReady,
    addRoll,
    undoRoll,
    count,
    nextPlayer,
    nextRound,
    scoreText,
    getSeed,
    getConfig,
    getRolls,
  };
}

module.exports = { createRegistry };
