"use strict";

function scoreSummary(scores) {
  const count = scores.length;
  if (count === 0) {
    return { count: 0, mean: 0, median: 0, p90: 0, maximum: 0, minimum: 0 };
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  let total = 0;
  for (const score of ordered) total += score;
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ordered[middle]
    : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  let p90Index = Math.floor((count * 9 + 9) / 10) - 1;
  if (p90Index < 0) p90Index = 0;
  if (p90Index >= count) p90Index = count - 1;
  return {
    count, mean, median, p90: ordered[p90Index],
    maximum: ordered[count - 1], minimum: ordered[0],
  };
}

function buildReport(registry) {
  const summary = scoreSummary(registry.allItems().map((item) => item.score));
  summary.fields = registry.fieldCount();
  return summary;
}

function formatConcept(concept) {
  return `CONCEPT ${concept.conceptId} ${concept.fieldName} ${concept.difficulty} `
    + `${concept.depth} ${concept.score} ${concept.title}`;
}

function formatReport(summary) {
  return `REPORT count=${summary.count} fields=${summary.fields} `
    + `avgScore=${summary.mean} medianScore=${summary.median} `
    + `p90Score=${summary.p90} maxScore=${summary.maximum} `
    + `minScore=${summary.minimum}`;
}

module.exports = { scoreSummary, buildReport, formatConcept, formatReport };
