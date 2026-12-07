"use strict";

const analytics = require("./analytics");

function compareItems(left, right) {
  const scoreDelta = analytics.calcScore(right) - analytics.calcScore(left);
  if (scoreDelta !== 0) {
    return scoreDelta;
  }
  if (left.cx !== right.cx) {
    return left.cx - right.cx;
  }
  if (left.ident === right.ident) {
    return 0;
  }
  return left.ident < right.ident ? -1 : 1;
}

function rankItems(items, limit) {
  const ordered = items.slice().sort(compareItems);
  if (ordered.length > limit) {
    return ordered.slice(0, limit);
  }
  return ordered;
}

function rankLine(position, item) {
  const score = analytics.calcScore(item);
  return "#" + position + " " + item.ident + " score=" + score +
    " grade=" + analytics.gradeOf(score);
}

function trialGain(item, field, value) {
  const base = analytics.calcScore(item);
  const trial = item.copy();
  trial.setField(field, value);
  return analytics.calcScore(trial) - base;
}

function recommendationCandidates(item) {
  const halfCx = Math.floor(item.cx / 2);
  const trimmedDup = item.dup - Math.floor(item.dup / 4);
  let raisedCov = item.cov + 1000;
  if (raisedCov > 10000) {
    raisedCov = 10000;
  }
  return [
    [trialGain(item, "cx", halfCx), "SPLIT_MODULE"],
    [trialGain(item, "dup", trimmedDup), "DEDUPE"],
    [trialGain(item, "cov", raisedCov), "ADD_TESTS"],
    [trialGain(item, "style", 0), "FIX_STYLE"],
  ];
}

function recommendations(item) {
  const actionable = [];
  for (const candidate of recommendationCandidates(item)) {
    if (candidate[0] > 0) {
      actionable.push([candidate[1], candidate[0]]);
    }
  }
  if (actionable.length === 0) {
    return [["MAINTAIN", 0]];
  }
  actionable.sort((left, right) => {
    if (left[1] !== right[1]) {
      return right[1] - left[1];
    }
    return left[0] < right[0] ? -1 : 1;
  });
  return actionable;
}

module.exports = { compareItems, rankItems, rankLine, recommendations };
