"use strict";

const { MAX_ID, MAX_BYTES, MAX_PORT, classifyError, expectCount, parseBounded } = require("./parser");
const { riskBand, riskScore } = require("./store");

function showFlow(store, tokens) {
  if (!expectCount(tokens, 2)) {
    return ["ERR ARGS"];
  }
  const flowId = parseBounded(tokens, 1, 1, MAX_ID);
  if (flowId === null) {
    return [classifyError(tokens, 1, 1, MAX_ID)];
  }
  const flow = store.get(flowId);
  if (flow === undefined) {
    return ["ERR NOENT"];
  }
  const score = riskScore(flow);
  const line =
    "FLOW " +
    flow.id +
    " " +
    flow.src +
    " " +
    flow.dst +
    " " +
    flow.port +
    " " +
    flow.bytes +
    " " +
    flow.flags +
    " " +
    score +
    " " +
    riskBand(score);
  return [line];
}

function filterFlows(store, tokens) {
  if (!expectCount(tokens, 3)) {
    return ["ERR ARGS"];
  }
  let port = null;
  if (tokens[1] !== "ALL") {
    port = parseBounded(tokens, 1, 1, MAX_PORT);
    if (port === null) {
      return [classifyError(tokens, 1, 1, MAX_PORT)];
    }
  }
  const minBytes = parseBounded(tokens, 2, 0, MAX_BYTES);
  if (minBytes === null) {
    return [classifyError(tokens, 2, 0, MAX_BYTES)];
  }
  const matches = [];
  const ids = store.idList();
  for (let i = 0; i < ids.length; i += 1) {
    const flow = store.get(ids[i]);
    if (flow.bytes < minBytes) {
      continue;
    }
    if (port !== null && flow.port !== port) {
      continue;
    }
    matches.push(flow);
  }
  const lines = ["Q " + matches.length];
  for (let i = 0; i < matches.length; i += 1) {
    const flow = matches[i];
    const score = riskScore(flow);
    lines.push("ROW " + flow.id + " " + flow.src + " " + flow.port + " " + flow.bytes + " " + score);
  }
  return lines;
}

module.exports = { showFlow, filterFlows };
