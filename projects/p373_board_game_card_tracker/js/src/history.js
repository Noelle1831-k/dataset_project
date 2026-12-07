"use strict";

const { MAX_HISTORY, cloneCard, deleteCard, putCard } = require("./store");

function pushHistory(state, kind, card, hadBefore) {
  if (state.history.length >= MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push({
    kind,
    id: card.id,
    card: cloneCard(card),
    had: hadBefore,
  });
}

function clearHistory(state) {
  state.history = [];
}

function undoLast(state) {
  if (!state.history.length) {
    return null;
  }
  const entry = state.history.pop();
  if (entry.kind === "ADD") {
    deleteCard(state, entry.id);
  } else {
    putCard(state, cloneCard(entry.card));
  }
  return { kind: entry.kind, id: entry.id };
}

function historyDepth(state) {
  return state.history.length;
}

module.exports = {
  pushHistory,
  clearHistory,
  undoLast,
  historyDepth,
};
