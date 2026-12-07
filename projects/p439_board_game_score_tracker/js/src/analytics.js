"use strict";

const ranking = require("./ranking");
const store = require("./store");

function truncDiv(numerator, denominator) {
  if (denominator === 0) {
    return 0;
  }
  const magnitude = Math.floor(Math.abs(numerator) / denominator);
  if (numerator < 0) {
    return -magnitude;
  }
  return magnitude;
}

function lowerMedian(values) {
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  if (ordered.length === 0) {
    return 0;
  }
  const middle = Math.floor((ordered.length - 1) / 2);
  return ordered[middle];
}

function statsLine(state) {
  const totals = [];
  for (let index = 0; index < state.players.length; index += 1) {
    totals.push(state.players[index].total);
  }
  const total = store.totalScore(state);
  const mean = truncDiv(total, state.turn);
  const median = lowerMedian(totals);
  let high = totals[0];
  for (let index = 1; index < totals.length; index += 1) {
    if (totals[index] > high) {
      high = totals[index];
    }
  }
  const lead = ranking.leaderIndex(state);
  const leader = state.players[lead].name;
  const rule = state.ruleEnabled ? "ON" : "OFF";
  const threshold = state.ruleEnabled ? state.threshold : 0;
  const bonus = state.ruleEnabled ? state.bonus : 0;
  return (
    "OK STATS players=" + state.players.length + " turns=" + state.turn +
    " total=" + total + " mean=" + mean + " median=" + median +
    " high=" + high + " leader=" + leader + " rule=" + rule +
    " threshold=" + threshold + " bonus=" + bonus
  );
}

module.exports = { truncDiv, lowerMedian, statsLine };
