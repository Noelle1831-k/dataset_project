"use strict";

const { documentScore } = require("./domain");
const { fail, parseId, parsePairs } = require("./lexer");

function percentileIndex(count, percent) {
  let index = Math.floor((count * percent + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index > count - 1) {
    index = count - 1;
  }
  return index;
}

function medianOf(sortedValues) {
  const count = sortedValues.length;
  if (count % 2 === 1) {
    return sortedValues[(count - 1) / 2];
  }
  return Math.floor(
    (sortedValues[count / 2 - 1] + sortedValues[count / 2]) / 2,
  );
}

function summarize(registry) {
  const docs = registry.allDocs();
  const count = docs.length;
  if (count === 0) {
    return {
      count: 0,
      totalWords: 0,
      meanWords: 0,
      medianWords: 0,
      p90Words: 0,
      outliers: 0,
      totalScore: 0,
      meanScore: 0,
    };
  }
  const words = docs.map((doc) => doc.words).sort((left, right) => left - right);
  const total = words.reduce((sum, value) => sum + value, 0);
  const mean = Math.floor(total / count);
  const outliers = words.filter((value) => value > 2 * mean).length;
  const totalScore = docs.reduce((sum, doc) => sum + documentScore(doc), 0);
  return {
    count: count,
    totalWords: total,
    meanWords: mean,
    medianWords: medianOf(words),
    p90Words: words[percentileIndex(count, 90)],
    outliers: outliers,
    totalScore: totalScore,
    meanScore: Math.floor(totalScore / count),
  };
}

function applyReport(registry) {
  const data = summarize(registry);
  return [
    "OK report count=" + data.count,
    "STAT total_words=" + data.totalWords +
      " mean_words=" + data.meanWords +
      " median_words=" + data.medianWords +
      " p90_words=" + data.p90Words +
      " outliers=" + data.outliers +
      " total_score=" + data.totalScore +
      " mean_score=" + data.meanScore,
  ];
}

function applyInspect(registry, args) {
  const pairs = parsePairs(args, ["id"]);
  if (!Object.prototype.hasOwnProperty.call(pairs, "id")) {
    fail("syntax");
  }
  const docId = parseId(pairs.id);
  const doc = registry.find(docId);
  if (doc === undefined) {
    fail("not_found");
  }
  return [
    "OK inspect id=" + doc.docId +
      " kind=" + doc.kind +
      " style=" + doc.style +
      " words=" + doc.words +
      " tables=" + doc.tables +
      " images=" + doc.images +
      " score=" + documentScore(doc) +
      " created=" + doc.created +
      " updated=" + doc.updated,
  ];
}

module.exports = { percentileIndex, medianOf, summarize, applyReport, applyInspect };
