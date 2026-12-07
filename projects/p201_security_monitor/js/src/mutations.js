"use strict";

const {
  MAX_ID,
  MAX_BYTES,
  MAX_PORT,
  MAX_FLAGS,
  classifyError,
  expectCount,
  isName,
  parseBounded,
} = require("./parser");
const { makeFlow, riskScore } = require("./store");

function rejection(code) {
  return { code: code, id: 0, score: 0 };
}

function fieldError(tokens, index, low, high) {
  const code = classifyError(tokens, index, low, high);
  if (code === null) {
    return rejection("ERR RANGE");
  }
  return rejection(code);
}

function addFlow(store, journal, tokens) {
  if (!expectCount(tokens, 7)) {
    return rejection("ERR ARGS");
  }
  const flowId = parseBounded(tokens, 1, 1, MAX_ID);
  if (flowId === null) {
    return fieldError(tokens, 1, 1, MAX_ID);
  }
  const src = tokens[2];
  if (!isName(src)) {
    return rejection("ERR NAME");
  }
  const dst = tokens[3];
  if (!isName(dst)) {
    return rejection("ERR NAME");
  }
  const port = parseBounded(tokens, 4, 1, MAX_PORT);
  if (port === null) {
    return fieldError(tokens, 4, 1, MAX_PORT);
  }
  const nbytes = parseBounded(tokens, 5, 0, MAX_BYTES);
  if (nbytes === null) {
    return fieldError(tokens, 5, 0, MAX_BYTES);
  }
  const flags = parseBounded(tokens, 6, 0, MAX_FLAGS);
  if (flags === null) {
    return fieldError(tokens, 6, 0, MAX_FLAGS);
  }
  if (store.has(flowId)) {
    return rejection("ERR DUP");
  }
  const flow = makeFlow(flowId, src, dst, port, nbytes, flags);
  store.insert(flow);
  journal.recordAdd(flow);
  return { code: null, id: flowId, score: riskScore(flow) };
}

function updateFlow(store, journal, tokens) {
  if (!expectCount(tokens, 4)) {
    return rejection("ERR ARGS");
  }
  const flowId = parseBounded(tokens, 1, 1, MAX_ID);
  if (flowId === null) {
    return fieldError(tokens, 1, 1, MAX_ID);
  }
  const flow = store.get(flowId);
  if (flow === undefined) {
    return rejection("ERR NOENT");
  }
  const nbytes = parseBounded(tokens, 2, 0, MAX_BYTES);
  if (nbytes === null) {
    return fieldError(tokens, 2, 0, MAX_BYTES);
  }
  const flags = parseBounded(tokens, 3, 0, MAX_FLAGS);
  if (flags === null) {
    return fieldError(tokens, 3, 0, MAX_FLAGS);
  }
  journal.recordUpdate(flowId, flow.bytes, flow.flags);
  flow.bytes = nbytes;
  flow.flags = flags;
  return { code: null, id: flowId, score: riskScore(flow) };
}

function deleteFlow(store, journal, tokens) {
  if (!expectCount(tokens, 2)) {
    return rejection("ERR ARGS");
  }
  const flowId = parseBounded(tokens, 1, 1, MAX_ID);
  if (flowId === null) {
    return fieldError(tokens, 1, 1, MAX_ID);
  }
  const flow = store.get(flowId);
  if (flow === undefined) {
    return rejection("ERR NOENT");
  }
  journal.recordDelete(flow);
  store.remove(flowId);
  return { code: null, id: flowId, score: 0 };
}

module.exports = { addFlow, updateFlow, deleteFlow };
