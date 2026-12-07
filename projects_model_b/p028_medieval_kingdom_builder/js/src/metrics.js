"use strict";

const { kindName, kingdomDefense, kingdomScore, structureScore } = require("./domain");

function formatState(realm) {
  return (
    "turn=" + realm.turn +
    " gold=" + realm.gold +
    " food=" + realm.food +
    " wood=" + realm.wood +
    " stone=" + realm.stone +
    " pop=" + realm.pop +
    " army=" + realm.army +
    " defense=" + kingdomDefense(realm) +
    " structures=" + realm.structures.length +
    " score=" + kingdomScore(realm)
  );
}

function summarize(items) {
  const count = items.length;
  if (count === 0) {
    return {
      matched: 0,
      totalScore: 0,
      meanLevelX10: 0,
      medianScore: 0,
      maxScore: 0,
    };
  }
  const scores = items.map((item) => structureScore(item)).sort((a, b) => a - b);
  let levelTotal = 0;
  for (let index = 0; index < items.length; index += 1) {
    levelTotal += items[index].level;
  }
  const middle = Math.floor(count / 2);
  let median;
  if (count % 2 === 1) {
    median = scores[middle];
  } else {
    median = Math.floor((scores[middle - 1] + scores[middle]) / 2);
  }
  let total = 0;
  for (let index = 0; index < scores.length; index += 1) {
    total += scores[index];
  }
  return {
    matched: count,
    totalScore: total,
    meanLevelX10: Math.floor((levelTotal * 10) / count),
    medianScore: median,
    maxScore: scores[scores.length - 1],
  };
}

function formatHeader(summary, shown) {
  return (
    "REPORT ok=1 matched=" + summary.matched +
    " shown=" + shown +
    " total_score=" + summary.totalScore +
    " mean_level_x10=" + summary.meanLevelX10 +
    " median_score=" + summary.medianScore +
    " max_score=" + summary.maxScore
  );
}

function formatRow(item) {
  return (
    "ROW id=" + item.sid +
    " type=" + kindName(item.kind) +
    " level=" + item.level +
    " score=" + structureScore(item)
  );
}

module.exports = { formatState, summarize, formatHeader, formatRow };
