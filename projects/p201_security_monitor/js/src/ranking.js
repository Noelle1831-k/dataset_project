"use strict";

const { MAX_COUNT, classifyError, expectCount, parseBounded } = require("./parser");
const { riskScore } = require("./store");

function compareFlows(left, right) {
  const leftScore = riskScore(left);
  const rightScore = riskScore(right);
  if (leftScore !== rightScore) {
    return rightScore - leftScore;
  }
  if (left.bytes !== right.bytes) {
    return right.bytes - left.bytes;
  }
  return left.id - right.id;
}

function rankedFlows(store, limit) {
  const flows = store.allFlows();
  flows.sort(compareFlows);
  if (limit < flows.length) {
    return flows.slice(0, limit);
  }
  return flows;
}

function topFlows(store, tokens) {
  if (!expectCount(tokens, 2)) {
    return ["ERR ARGS"];
  }
  const limit = parseBounded(tokens, 1, 1, MAX_COUNT);
  if (limit === null) {
    return [classifyError(tokens, 1, 1, MAX_COUNT)];
  }
  const flows = rankedFlows(store, limit);
  const lines = ["TOP " + flows.length];
  for (let i = 0; i < flows.length; i += 1) {
    const flow = flows[i];
    lines.push("RANK " + (i + 1) + " " + flow.id + " " + riskScore(flow) + " " + flow.bytes);
  }
  return lines;
}

module.exports = { compareFlows, rankedFlows, topFlows };
