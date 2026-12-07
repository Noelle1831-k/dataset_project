"use strict";

const { validName, TOKEN_MAX, MAX_TOKENS } = require("./lexer");

const METRICS = ["jaccard", "cosine"];

function normalizeTokens(raw) {
  if (!Array.isArray(raw) || raw.length > MAX_TOKENS) {
    return null;
  }
  for (const token of raw) {
    if (!validName(token, TOKEN_MAX)) {
      return null;
    }
  }
  const unique = Array.from(new Set(raw));
  unique.sort();
  return unique.length > 0 ? unique : null;
}

function createDataset(name, raw) {
  if (!validName(name, 16)) {
    return null;
  }
  const tokens = normalizeTokens(raw);
  if (tokens === null) {
    return null;
  }
  return { name, tokens };
}

function validMetric(metric) {
  return METRICS.indexOf(metric) >= 0;
}

function intersectionSize(left, right) {
  const probe = new Set(left.tokens);
  let count = 0;
  for (const token of right.tokens) {
    if (probe.has(token)) {
      count += 1;
    }
  }
  return count;
}

function tokenCsv(dataset) {
  return dataset.tokens.join(",");
}

function datasetSize(dataset) {
  return dataset.tokens.length;
}

module.exports = {
  METRICS,
  normalizeTokens,
  createDataset,
  validMetric,
  intersectionSize,
  tokenCsv,
  datasetSize,
};
