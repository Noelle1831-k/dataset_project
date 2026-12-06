"use strict";

const { collect, distinctCount } = require("./query");
const { analyze } = require("./ranking");

function statistics(store) {
  const sessions = collect(store);
  const count = sessions.length;
  let totalNotes = 0;
  let totalDistinct = 0;
  const confidences = [];
  let majorCount = 0;
  let minorCount = 0;
  for (const session of sessions) {
    totalNotes += session.notes.length;
    totalDistinct += distinctCount(session.notes);
    const result = analyze(session.notes);
    confidences.push(result.confidence);
    if (result.mode === "major") {
      majorCount += 1;
    } else {
      minorCount += 1;
    }
  }
  if (count === 0) {
    return {
      count: 0,
      notes: 0,
      distinct: 0,
      average: 0,
      median: 0,
      minimum: 0,
      maximum: 0,
      major: 0,
      minor: 0,
    };
  }
  confidences.sort((left, right) => left - right);
  let totalConfidence = 0;
  for (const value of confidences) {
    totalConfidence += value;
  }
  const average = Math.floor(totalConfidence / count);
  const midpoint = Math.floor(count / 2);
  let median = confidences[midpoint];
  if (count % 2 === 0) {
    median = Math.floor((confidences[midpoint - 1] + confidences[midpoint]) / 2);
  }
  return {
    count,
    notes: totalNotes,
    distinct: totalDistinct,
    average,
    median,
    minimum: confidences[0],
    maximum: confidences[confidences.length - 1],
    major: majorCount,
    minor: minorCount,
  };
}

function statsLine(stats) {
  return `STATS ${stats.count} ${stats.notes} ${stats.average} ${stats.median} ${stats.minimum} ${stats.maximum} ${stats.major} ${stats.minor}`;
}

module.exports = { statistics, statsLine };
