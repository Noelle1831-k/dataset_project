"use strict";

const parser = require("./parser");

function medianOf(scores) {
  const n = scores.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return scores[mid];
  }
  return Math.floor((scores[mid - 1] + scores[mid]) / 2);
}

function meanOf(scores) {
  let total = 0;
  for (let i = 0; i < scores.length; i += 1) {
    total += scores[i];
  }
  return Math.floor(total / scores.length);
}

function classCounts(st) {
  const counts = {};
  for (let i = 0; i < parser.CLASS_NAMES.length; i += 1) {
    counts[parser.CLASS_NAMES[i]] = 0;
  }
  const records = st.all();
  for (let i = 0; i < records.length; i += 1) {
    counts[records[i].cls] += 1;
  }
  return counts;
}

function summaryLine(st) {
  const scores = st.scores();
  if (scores.length === 0) {
    return "STATS count=0 avg=0 median=0 max=0 min=0 quarantined=0";
  }
  scores.sort(function (a, b) {
    return a - b;
  });
  let quarantined = 0;
  const records = st.all();
  for (let i = 0; i < records.length; i += 1) {
    if (records[i].quarantined) {
      quarantined += 1;
    }
  }
  return "STATS count=" + String(scores.length) +
    " avg=" + String(meanOf(scores)) +
    " median=" + String(medianOf(scores)) +
    " max=" + String(scores[scores.length - 1]) +
    " min=" + String(scores[0]) +
    " quarantined=" + String(quarantined);
}

function classLine(st) {
  const counts = classCounts(st);
  const parts = [];
  for (let i = 0; i < parser.CLASS_NAMES.length; i += 1) {
    const cls = parser.CLASS_NAMES[i];
    parts.push(cls + "=" + String(counts[cls]));
  }
  return "CLASS " + parts.join(" ");
}

function cmdStats(tokens, st) {
  if (!parser.validateArity(tokens, 1)) {
    return parser.errorLine("ARG_COUNT");
  }
  return [summaryLine(st), classLine(st)];
}

module.exports = { medianOf, meanOf, classCounts, summaryLine, classLine, cmdStats };
