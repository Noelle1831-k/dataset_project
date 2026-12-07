"use strict";

const { rankedEntries } = require("./ranking");

function sortedScores(state) {
  const values = [];
  for (const entry of state.leaderboard) {
    values.push(entry.score);
  }
  values.sort((left, right) => left - right);
  return values;
}

function meanScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  return Math.floor(total / scores.length);
}

function medianScore(scores) {
  const count = scores.length;
  if (count === 0) {
    return 0;
  }
  if (count % 2 === 1) {
    return scores[Math.floor(count / 2)];
  }
  const left = scores[count / 2 - 1];
  const right = scores[count / 2];
  return Math.floor((left + right) / 2);
}

function cmdStats(state, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  const scores = sortedScores(state);
  const games = scores.length;
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  const best = games > 0 ? scores[games - 1] : 0;
  const worst = games > 0 ? scores[0] : 0;
  const mean = meanScore(scores);
  const median = medianScore(scores);
  return [
    "STATS games=" + games + " total=" + total + " best=" + best +
      " worst=" + worst + " mean=" + mean + " median=" + median,
  ];
}

module.exports = { sortedScores, meanScore, medianScore, cmdStats, rankedEntries };
