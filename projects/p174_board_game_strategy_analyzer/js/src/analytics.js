"use strict";

const { scoreOf, winrateBp, medianPower, spread } = require("./ranking");

function formatEval(strat) {
  return "OK EVAL " + strat.sid + " " + scoreOf(strat) + " " + winrateBp(strat);
}

function formatState(strat) {
  const fields = [strat.sid, strat.name, strat.lane, strat.power, strat.games, strat.wins, strat.turns, scoreOf(strat)];
  return "STATE " + fields.join(" ");
}

function summary(store) {
  const items = store.ordered();
  let games = 0;
  let wins = 0;
  const powers = [];
  for (const strat of items) {
    games += strat.games;
    wins += strat.wins;
    powers.push(strat.power);
  }
  let rate = 0;
  if (games > 0) {
    rate = Math.floor((wins * 10000) / games);
  }
  let mean = 0;
  if (items.length > 0) {
    mean = Math.floor(store.totalPower() / items.length);
  }
  const stats = spread(powers);
  return {
    total: items.length,
    games: games,
    wins: wins,
    rate: rate,
    mean: mean,
    median: medianPower(powers),
    high: stats.high,
    low: stats.low,
  };
}

function formatStats(store) {
  const data = summary(store);
  return "STATS " + data.total + " " + data.games + " " + data.wins + " " + data.rate + " " +
    data.mean + " " + data.median + " " + data.high + " " + data.low;
}

module.exports = { formatEval, formatState, summary, formatStats };
