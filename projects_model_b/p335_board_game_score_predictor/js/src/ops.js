"use strict";

const { applyScore, projection, STRATEGY_ORDER } = require("./domain");

function opRegister(registry, journal, playerId, gameCode, skillBp, strategy) {
  if (registry.has(playerId)) {
    return "ERR DUP";
  }
  if (STRATEGY_ORDER.indexOf(strategy) < 0) {
    return "ERR ARG";
  }
  const player = registry.add(playerId, gameCode, skillBp, strategy);
  if (player === null) {
    return "ERR DUP";
  }
  journal.recordRegister(playerId);
  return `OK REGISTER ${playerId} ${gameCode}`;
}

function opRecord(registry, journal, playerId, score, tableSize) {
  const player = registry.find(playerId);
  if (player === undefined) {
    return "ERR NOTFOUND";
  }
  const oldMatches = player.matches;
  const oldTotal = player.total;
  const oldBest = player.best;
  const oldLast = player.last;
  if (!applyScore(player, score, tableSize)) {
    return "ERR RANGE";
  }
  registry.appendScore(player.gameCode, score);
  journal.recordScore(player.playerId, player.gameCode, score,
    oldMatches, oldTotal, oldBest, oldLast);
  const average = Math.floor(player.total / player.matches);
  return `OK RECORD ${player.playerId} ${score} matches=${player.matches} avg=${average}`;
}

function opPredict(registry, playerId, tableSize) {
  const player = registry.find(playerId);
  if (player === undefined) {
    return "ERR NOTFOUND";
  }
  if (tableSize < 2 || tableSize > 8) {
    return "ERR RANGE";
  }
  return `PREDICT ${playerId} ${player.gameCode} ${projection(player, tableSize)}`;
}

function recordFieldsValid(player) {
  return player.matches >= 0 && player.total >= 0 && player.best >= 0;
}

module.exports = { opRegister, opRecord, opPredict, recordFieldsValid };
