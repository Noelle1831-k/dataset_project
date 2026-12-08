"use strict";

const AGGRO = "AGGRO";
const BALANCED = "BALANCED";
const DEFENSIVE = "DEFENSIVE";
const STRATEGY_ORDER = [AGGRO, BALANCED, DEFENSIVE];

function createPlayer(playerId, gameCode, skillBp, strategy) {
  return {
    playerId,
    gameCode,
    skillBp,
    strategy,
    matches: 0,
    total: 0,
    best: 0,
    last: 0
  };
}

function validProfileFields(playerId, gameCode, skillBp, strategy) {
  return Boolean(playerId) && Boolean(gameCode) &&
    skillBp >= 0 && skillBp <= 10000 &&
    STRATEGY_ORDER.indexOf(strategy) >= 0;
}

function applyScore(player, score, tableSize) {
  if (score < 0 || score > 1000 || tableSize < 2 || tableSize > 8) {
    return false;
  }
  player.matches += 1;
  player.total += score;
  player.last = score;
  if (player.matches === 1 || score > player.best) {
    player.best = score;
  }
  return true;
}

function projection(player, tableSize) {
  const skillPart = Math.floor(player.skillBp / 10);
  const history = player.matches > 0
    ? Math.floor(player.total / player.matches)
    : skillPart;
  const blend = Math.floor((3 * skillPart + 2 * history) / 5);
  let shift = 0;
  if (player.strategy === AGGRO) {
    shift = 10 + (tableSize - 2) * 7;
  } else if (player.strategy === BALANCED) {
    shift = (tableSize - 1) * 2;
  } else {
    shift = -((tableSize - 2) * 5);
  }
  return Math.max(0, Math.min(1000, blend + shift));
}

function strategyLabel(player) {
  return STRATEGY_ORDER.indexOf(player.strategy) >= 0
    ? player.strategy
    : BALANCED;
}

module.exports = {
  AGGRO,
  BALANCED,
  DEFENSIVE,
  STRATEGY_ORDER,
  createPlayer,
  validProfileFields,
  applyScore,
  projection,
  strategyLabel
};
