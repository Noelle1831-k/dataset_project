"use strict";

const parser = require("./parser");

function rankKey(left, right) {
  const severityDelta = right.severity - left.severity;
  if (severityDelta !== 0) {
    return severityDelta;
  }
  const confidenceDelta = right.confidence - left.confidence;
  if (confidenceDelta !== 0) {
    return confidenceDelta;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function qualified(store, minimumConfidence) {
  const selected = [];
  for (const record of store.items) {
    if (record.confidence >= minimumConfidence) {
      selected.push(record);
    }
  }
  return selected;
}

function rank(store, args) {
  if (!parser.exactArgs(args, 2)) {
    return ["ERR ARGS"];
  }
  const [kText, confidenceText] = args;
  const k = parser.parseIntStrict(kText, 1, 1000);
  if (k === null) {
    return ["ERR K_RANGE"];
  }
  const minimumConfidence = parser.parseIntStrict(confidenceText, 0, 10000);
  if (minimumConfidence === null) {
    return ["ERR CONF_RANGE"];
  }
  const selected = qualified(store, minimumConfidence);
  selected.sort(rankKey);
  const shown = selected.slice(0, k);
  const lines = ["RANK " + shown.length];
  for (const record of shown) {
    lines.push([
      record.id, record.severity, record.confidence, record.source,
    ].join(" "));
  }
  return lines;
}

function best(store) {
  const selected = qualified(store, 0);
  if (selected.length === 0) {
    return undefined;
  }
  selected.sort(rankKey);
  return selected[0];
}

module.exports = { rankKey, qualified, rank, best };
