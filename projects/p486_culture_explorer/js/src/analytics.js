"use strict";

const MEDIUMS = ["LIT", "MUS", "ART", "FILM"];

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort(function (a, b) {
    return a - b;
  });
  return ordered[(values.length - 1) >> 1];
}

function mean(total, count) {
  if (count === 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function summarize(store) {
  const recs = store.ordered();
  const total = recs.length;
  const cultures = store.cultures().size;
  let scoreSum = 0;
  const values = [];
  for (const rec of recs) {
    scoreSum += rec.score;
    values.push(rec.score);
  }
  let best = 0;
  if (values.length > 0) {
    best = Math.max.apply(null, values);
  }
  const lines = [
    "STATS " + total + " " + cultures + " " + scoreSum + " " + mean(scoreSum, total) + " " + median(values) + " " + best
  ];
  for (const code of MEDIUMS) {
    const group = recs.filter(function (rec) {
      return rec.medium === code;
    });
    let groupSum = 0;
    const groupValues = [];
    for (const rec of group) {
      groupSum += rec.score;
      groupValues.push(rec.score);
    }
    let groupBest = 0;
    if (groupValues.length > 0) {
      groupBest = Math.max.apply(null, groupValues);
    }
    lines.push(
      "M " + code + " " + group.length + " " + groupSum + " " + mean(groupSum, group.length) + " " + median(groupValues) + " " + groupBest
    );
  }
  return lines;
}

module.exports = { median, mean, summarize };
