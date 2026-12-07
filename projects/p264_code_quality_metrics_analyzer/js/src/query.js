"use strict";

const analytics = require("./analytics");
const parser = require("./parser");

function formatMod(item) {
  const score = analytics.calcScore(item);
  return "MOD " + item.ident + " " + item.name +
    " loc=" + item.loc + " cx=" + item.cx + " dup=" + item.dup +
    " cov=" + item.cov + " style=" + item.style +
    " score=" + score + " grade=" + analytics.gradeOf(score) +
    " flags=" + analytics.flagsText(item);
}

function filterByScore(items, minScore) {
  if (minScore <= 0) {
    return items.slice();
  }
  return items.filter((item) => analytics.calcScore(item) >= minScore);
}

function scanRange(items, field, low, high) {
  if (parser.NUMERIC_FIELDS.indexOf(field) < 0) {
    return [];
  }
  const selected = [];
  for (let index = 0; index < items.length; index += 1) {
    const value = analytics.metricValue(items[index], field);
    if (value >= low && value <= high) {
      selected.push(items[index]);
    }
  }
  selected.sort((left, right) => {
    if (left.ident === right.ident) {
      return 0;
    }
    return left.ident < right.ident ? -1 : 1;
  });
  return selected;
}

module.exports = { formatMod, filterByScore, scanRange };
