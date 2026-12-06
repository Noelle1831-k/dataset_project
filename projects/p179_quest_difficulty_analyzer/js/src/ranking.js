"use strict";

const { filtered } = require("./query");
const { questScore, questGrade } = require("./store");

function orderKey(left, right) {
  const leftScore = questScore(left);
  const rightScore = questScore(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.qid < right.qid) {
    return -1;
  }
  if (left.qid > right.qid) {
    return 1;
  }
  return 0;
}

function ranked(roster, width, grade) {
  const candidates = filtered(roster, grade);
  candidates.sort(orderKey);
  return candidates.slice(0, width);
}

function topLines(roster, width, grade) {
  const selected = ranked(roster, width, grade);
  const lines = ["TOP " + selected.length];
  let rank = 1;
  for (let i = 0; i < selected.length; i += 1) {
    const score = questScore(selected[i]);
    lines.push(rank + " " + selected[i].qid + " " + score + " " + questGrade(score));
    rank += 1;
  }
  return lines;
}

module.exports = { orderKey, ranked, topLines };
