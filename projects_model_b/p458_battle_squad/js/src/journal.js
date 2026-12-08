"use strict";

const { copyUnit } = require("./domain");

const MAX_FRAMES = 96;

function capture(units, battle) {
  return {
    units: units.map(copyUnit),
    wins: battle.wins,
    losses: battle.losses,
    totalScore: battle.totalScore,
    bestScore: battle.bestScore,
    lastWave: battle.lastWave,
  };
}

function createJournal(units, battle) {
  const frames = [capture(units, battle)];

  function commit(currentUnits, currentBattle) {
    frames.push(capture(currentUnits, currentBattle));
    if (frames.length > MAX_FRAMES) {
      frames.shift();
    }
  }

  function rollback(steps) {
    if (steps < 1 || steps >= frames.length) {
      return null;
    }
    const target = frames.length - 1 - steps;
    const state = frames[target];
    const restored = {
      units: state.units.map(copyUnit),
      battle: {
        wins: state.wins,
        losses: state.losses,
        totalScore: state.totalScore,
        bestScore: state.bestScore,
        lastWave: state.lastWave,
      },
    };
    frames.splice(target + 1, frames.length - target - 1);
    return restored;
  }

  function depth() {
    return frames.length - 1;
  }

  return { commit, rollback, depth };
}

module.exports = { MAX_FRAMES, createJournal };
