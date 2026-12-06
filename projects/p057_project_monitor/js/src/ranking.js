"use strict";

const query = require("./query");
const store = require("./store");

const DONE_BONUS = 400;
const LATE_PENALTY = 400;
const SCORE_UNIT = 5;

function scoreOf(proj) {
  let score = Math.floor((proj.progress * proj.priority) / SCORE_UNIT);
  if (proj.status === store.STATUS_DONE) {
    score += DONE_BONUS;
  } else if (proj.status === store.STATUS_LATE) {
    score -= LATE_PENALTY;
  }
  if (score < 0) {
    score = 0;
  }
  return score;
}

function rankedRows(state) {
  const rows = query.liveProjects(state);
  rows.sort((left, right) => {
    const leftScore = scoreOf(left);
    const rightScore = scoreOf(right);
    if (leftScore !== rightScore) {
      return rightScore - leftScore;
    }
    if (left.progress !== right.progress) {
      return right.progress - left.progress;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return rows;
}

function topK(state, limit) {
  const ordered = rankedRows(state);
  if (limit <= 0 || limit >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

function bestRow(state) {
  const ordered = rankedRows(state);
  if (ordered.length === 0) {
    return null;
  }
  return ordered[0];
}

module.exports = { scoreOf: scoreOf, rankedRows: rankedRows, topK: topK, bestRow: bestRow };
