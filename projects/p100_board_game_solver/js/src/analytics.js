"use strict";

const store = require("./store");

function medianOf(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  if (count === 0) {
    return 0;
  }
  const mid = Math.floor(count / 2);
  if (count % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function extremes(values) {
  if (values.length === 0) {
    return { high: 0, low: 0 };
  }
  let low = values[0];
  let high = values[0];
  for (let index = 1; index < values.length; index += 1) {
    const value = values[index];
    if (value < low) {
      low = value;
    } else if (value > high) {
      high = value;
    }
  }
  return { high: high, low: low };
}

function bestCell(state) {
  let best = 0;
  for (let index = 0; index < state.cells.length; index += 1) {
    if (state.cells[index] > best) {
      best = state.cells[index];
    }
  }
  return best;
}

function totalOf(values) {
  let total = 0;
  for (let index = 0; index < values.length; index += 1) {
    total += values[index];
  }
  return total;
}

function statsLine(state) {
  const scores = [];
  for (const player of state.players.values()) {
    scores.push(player.score);
  }
  const count = scores.length;
  const total = totalOf(scores);
  const mean = count > 0 ? Math.floor(total / count) : 0;
  const median = medianOf(scores);
  const spread = extremes(scores);
  const parts = [
    "STATS",
    String(state.n),
    String(count),
    String(state.tick),
    String(total),
    String(mean),
    String(median),
    String(spread.high),
    String(spread.low),
    String(state.consumed),
    String(bestCell(state)),
  ];
  return parts.join(" ");
}

function cmdStats(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  return [statsLine(state)];
}

module.exports = { medianOf, extremes, bestCell, totalOf, statsLine, cmdStats };
