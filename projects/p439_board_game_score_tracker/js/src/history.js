"use strict";

const MAX_HISTORY = 1024;

function scoreAction(index, player, turn) {
  return {
    kind: "score",
    index: index,
    prevTotal: player.total,
    prevPlays: player.plays,
    prevBest: player.best,
    prevLast: player.last,
    prevTurn: turn,
  };
}

function ruleAction(state) {
  return {
    kind: "rule",
    prevEnabled: state.ruleEnabled,
    prevThreshold: state.threshold,
    prevBonus: state.bonus,
    prevTurn: state.turn,
  };
}

function pushAction(state, action) {
  if (state.history.length >= MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push(action);
}

function undoActions(state, count) {
  let done = 0;
  while (done < count && state.history.length > 0) {
    const action = state.history.pop();
    if (action.kind === "score") {
      const player = state.players[action.index];
      player.total = action.prevTotal;
      player.plays = action.prevPlays;
      player.best = action.prevBest;
      player.last = action.prevLast;
    } else {
      state.ruleEnabled = action.prevEnabled;
      state.threshold = action.prevThreshold;
      state.bonus = action.prevBonus;
    }
    state.turn = action.prevTurn;
    done += 1;
  }
  return done;
}

module.exports = { MAX_HISTORY, scoreAction, ruleAction, pushAction, undoActions };
