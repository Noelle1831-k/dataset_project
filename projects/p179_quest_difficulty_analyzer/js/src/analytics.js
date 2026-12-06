"use strict";

const { questScore, questGrade } = require("./store");

function gradeCounts(roster) {
  const counts = { S: 0, A: 0, B: 0, C: 0, D: 0 };
  const rows = roster.snapshot();
  for (let i = 0; i < rows.length; i += 1) {
    const grade = questGrade(questScore(rows[i]));
    counts[grade] += 1;
  }
  return counts;
}

function statsLine(roster) {
  const rows = roster.snapshot();
  const count = rows.length;
  if (count === 0) {
    return "STATS count=0 total=0 avg=0 min=0 max=0 S=0 A=0 B=0 C=0 D=0";
  }
  let total = 0;
  let low = 1000000000;
  let high = -1;
  for (let i = 0; i < count; i += 1) {
    const score = questScore(rows[i]);
    total += score;
    if (score < low) {
      low = score;
    }
    if (score > high) {
      high = score;
    }
  }
  const average = Math.floor(total / count);
  const counts = gradeCounts(roster);
  return "STATS count=" + count + " total=" + total + " avg=" + average +
    " min=" + low + " max=" + high + " S=" + counts.S + " A=" + counts.A +
    " B=" + counts.B + " C=" + counts.C + " D=" + counts.D;
}

module.exports = { gradeCounts, statsLine };
