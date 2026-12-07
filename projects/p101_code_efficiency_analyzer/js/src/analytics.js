"use strict";

const ranking = require("./ranking");

function floorMean(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const index = Math.floor((values.length - 1) / 2);
  return values[index];
}

function cmdStats(table, args) {
  if (args.length !== 0) {
    console.log("ERR SYNTAX");
    return;
  }
  const count = table.count();
  if (count === 0) {
    console.log("STATS count=0 ops_total=0 ops_mean=0 ops_median=0 space_total=0 " +
      "score_mean=0 score_median=0 score_min=0 score_max=0 " +
      "grade_a=0 grade_b=0 grade_c=0 grade_d=0 grade_e=0");
    return;
  }
  let opsTotal = 0;
  let spaceTotal = 0;
  let scoreTotal = 0;
  let scoreMin = 10000;
  let scoreMax = 0;
  const gradeCounts = [0, 0, 0, 0, 0];
  const opsValues = [];
  const scoreValues = [];
  for (const record of table.items) {
    const score = ranking.scoreOf(record);
    opsTotal += record.ops;
    spaceTotal += record.space;
    scoreTotal += score;
    scoreValues.push(score);
    opsValues.push(record.ops);
    if (score < scoreMin) {
      scoreMin = score;
    }
    if (score > scoreMax) {
      scoreMax = score;
    }
    const grade = ranking.gradeOf(record);
    const slot = grade.charCodeAt(0) - "A".charCodeAt(0);
    gradeCounts[slot] += 1;
  }
  opsValues.sort((left, right) => left - right);
  scoreValues.sort((left, right) => left - right);
  console.log(`STATS count=${count} ops_total=${opsTotal} ` +
    `ops_mean=${floorMean(opsTotal, count)} ops_median=${lowerMedian(opsValues)} ` +
    `space_total=${spaceTotal} score_mean=${floorMean(scoreTotal, count)} ` +
    `score_median=${lowerMedian(scoreValues)} score_min=${scoreMin} ` +
    `score_max=${scoreMax} grade_a=${gradeCounts[0]} grade_b=${gradeCounts[1]} ` +
    `grade_c=${gradeCounts[2]} grade_d=${gradeCounts[3]} grade_e=${gradeCounts[4]}`);
}

module.exports = { floorMean, lowerMedian, cmdStats };
