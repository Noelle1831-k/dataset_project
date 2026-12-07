"use strict";

const { parseDate } = require("./parser");
const { selectRange } = require("./query");

function medianValue(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function pickExtreme(records, wantBest) {
  let chosen = records[0];
  for (let index = 1; index < records.length; index += 1) {
    const record = records[index];
    const score = record.score();
    const chosenScore = chosen.score();
    if (wantBest) {
      if (score > chosenScore ||
          (score === chosenScore && record.id < chosen.id)) {
        chosen = record;
      }
    } else {
      if (score < chosenScore ||
          (score === chosenScore && record.id < chosen.id)) {
        chosen = record;
      }
    }
  }
  return chosen;
}

function cmdStats(state, args) {
  if (args.length !== 2) {
    return ["ERR ARG"];
  }
  const start = parseDate(args[0]);
  const end = parseDate(args[1]);
  if (start === null || end === null) {
    return ["ERR DATE"];
  }
  if (start > end) {
    return ["ERR RANGE"];
  }
  const rows = selectRange(state, start, end);
  if (rows.length === 0) {
    return ["STATS 0"];
  }
  let totalSteps = 0;
  let totalSleep = 0;
  let totalCalories = 0;
  let totalStress = 0;
  let totalScore = 0;
  const stepValues = [];
  for (const item of rows) {
    totalSteps += item.steps;
    totalSleep += item.sleep;
    totalCalories += item.calories;
    totalStress += item.stress;
    totalScore += item.score();
    stepValues.push(item.steps);
  }
  const count = rows.length;
  const averageSteps = Math.floor(totalSteps / count);
  const averageScore = Math.floor(totalScore / count);
  let outliers = 0;
  for (const item of rows) {
    if (item.steps * 2 > averageSteps * 3) {
      outliers += 1;
    }
  }
  const best = pickExtreme(rows, true);
  const worst = pickExtreme(rows, false);
  return [
    "STATS " + count,
    "TOTAL steps " + totalSteps,
    "TOTAL sleep " + totalSleep,
    "TOTAL calories " + totalCalories,
    "TOTAL stress " + totalStress,
    "AVG steps " + averageSteps,
    "AVG score " + averageScore,
    "MEDIAN steps " + medianValue(stepValues),
    "OUTLIERS steps " + outliers,
    "BEST score " + best.id + " " + best.score(),
    "WORST score " + worst.id + " " + worst.score()
  ];
}

module.exports = { medianValue, cmdStats };
