"use strict";

// Deterministic 0/1 knapsack planning and score ranking.
const analytics = require("./analytics");
const parser = require("./parser");

function selectPlan(state, athlete, budget) {
  const items = state.exercisesOf(athlete.sport);
  if (items.length === 0) {
    return { ids: [], secs: 0, value: 0 };
  }
  const dp = new Array(budget + 1).fill(0);
  const choice = [];
  for (let idx = 0; idx < items.length; idx += 1) {
    const exercise = items[idx];
    const weight = exercise.secs;
    const value = exercise.load * 100 + Math.floor(exercise.secs / 10);
    const row = new Uint8Array(budget + 1);
    let cap = budget;
    while (cap >= weight) {
      const candidate = dp[cap - weight] + value;
      if (candidate > dp[cap]) {
        dp[cap] = candidate;
        row[cap] = 1;
      }
      cap -= 1;
    }
    choice.push(row);
  }
  const ids = [];
  let cap = budget;
  for (let idx = items.length - 1; idx >= 0; idx -= 1) {
    if (choice[idx][cap] === 1) {
      ids.push(items[idx].eid);
      cap -= items[idx].secs;
    }
  }
  ids.reverse();
  let totalSecs = 0;
  for (const eid of ids) {
    totalSecs += state.getExercise(eid).secs;
  }
  return { ids, secs: totalSecs, value: dp[budget] };
}

function rankScores(state, sport, limit) {
  const scores = [];
  for (const athlete of state.athletesOf(sport)) {
    const injuries = state.injuriesOf(athlete.aid);
    scores.push({ score: analytics.scoreOf(athlete, injuries), aid: athlete.aid });
  }
  scores.sort((left, right) => {
    if (right.score !== left.score) {
      return right.score - left.score;
    }
    return storeCompare(left.aid, right.aid);
  });
  return scores.slice(0, limit);
}

function storeCompare(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function formatScores(scores) {
  if (scores.length === 0) {
    return "-";
  }
  return scores.map((entry) => entry.aid + ":" + entry.score).join(",");
}

function rankLine(state, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR ARG";
  }
  const sport = tokens[1];
  const limit = parser.parseInteger(tokens[2], 1, 100);
  if (!parser.isName(sport) || limit === null) {
    return "ERR ARG";
  }
  const scores = rankScores(state, sport, limit);
  return "RANK " + sport + " " + scores.length + " " + formatScores(scores);
}

module.exports = { selectPlan, rankScores, formatScores, rankLine };
