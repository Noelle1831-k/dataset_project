"use strict";

const GRADE_LETTERS = ["A", "B", "C", "D", "F"];
const GRADE_BANDS = [[8500, "A"], [7000, "B"], [5500, "C"], [4000, "D"]];

function clamp(value, ceiling) {
  return value < ceiling ? value : ceiling;
}

function complexityPoints(cx) {
  return 10000 - clamp(cx * 100, 10000);
}

function duplicationPoints(dup) {
  return 10000 - clamp(dup, 10000);
}

function coveragePoints(cov) {
  return clamp(cov, 10000);
}

function stylePoints(style) {
  return 10000 - clamp(style * 250, 10000);
}

function calcScore(item) {
  let total = complexityPoints(item.cx) + duplicationPoints(item.dup);
  total += coveragePoints(item.cov) + stylePoints(item.style);
  return Math.floor(total / 4);
}

function gradeOf(score) {
  for (let index = 0; index < GRADE_BANDS.length; index += 1) {
    const band = GRADE_BANDS[index];
    if (score >= band[0]) {
      return band[1];
    }
  }
  return "F";
}

function flagsOf(item) {
  const flags = [];
  if (item.cx > 20) {
    flags.push("COMPLEXITY_HIGH");
  }
  if (item.dup > 3000) {
    flags.push("DUP_HIGH");
  }
  if (item.cov < 6000) {
    flags.push("COVERAGE_LOW");
  }
  if (item.style > 12) {
    flags.push("STYLE_DEBT");
  }
  flags.sort();
  return flags;
}

function flagsText(item) {
  const flags = flagsOf(item);
  if (flags.length === 0) {
    return "NONE";
  }
  return flags.join(",");
}

function metricValue(item, field) {
  if (field === "score") {
    return calcScore(item);
  }
  return item.valueOf(field);
}

function summarize(items, field) {
  if (items.length === 0) {
    return [0, 0, 0, 0, 0, 0];
  }
  const values = items.map((item) => metricValue(item, field)).sort((a, b) => a - b);
  const count = values.length;
  const total = values.reduce((acc, value) => acc + value, 0);
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  let median;
  if (count % 2 === 0) {
    median = Math.floor((values[middle - 1] + values[middle]) / 2);
  } else {
    median = values[middle];
  }
  return [count, total, mean, median, values[0], values[count - 1]];
}

function formatStats(field, items) {
  const summary = summarize(items, field);
  return "STATS " + field + " count=" + summary[0] + " sum=" + summary[1] +
    " mean=" + summary[2] + " median=" + summary[3] +
    " min=" + summary[4] + " max=" + summary[5];
}

function formatReport(items) {
  if (items.length === 0) {
    return "REPORT count=0 mean_score=0 gradeA=0 gradeB=0 gradeC=0 gradeD=0 gradeF=0 worst=NONE best=NONE";
  }
  const count = items.length;
  let total = 0;
  const tally = { A: 0, B: 0, C: 0, D: 0, F: 0 };
  for (const item of items) {
    const score = calcScore(item);
    total += score;
    tally[gradeOf(score)] += 1;
  }
  const ordered = items.slice().sort((left, right) => {
    const delta = calcScore(right) - calcScore(left);
    if (delta !== 0) {
      return delta;
    }
    if (left.cx !== right.cx) {
      return left.cx - right.cx;
    }
    if (left.ident === right.ident) {
      return 0;
    }
    return left.ident < right.ident ? -1 : 1;
  });
  const best = ordered[0].ident;
  const worst = ordered[ordered.length - 1].ident;
  let line = "REPORT count=" + count + " mean_score=" + Math.floor(total / count);
  for (const letter of GRADE_LETTERS) {
    line += " grade" + letter + "=" + tally[letter];
  }
  return line + " worst=" + worst + " best=" + best;
}

module.exports = {
  GRADE_LETTERS,
  complexityPoints,
  duplicationPoints,
  coveragePoints,
  stylePoints,
  calcScore,
  gradeOf,
  flagsOf,
  flagsText,
  metricValue,
  summarize,
  formatStats,
  formatReport,
};
