"use strict";

const { MAX_TOKENS, isValidId, validTokens } = require("./parser");

function snapshot(history, kind, dsId, dataset) {
  if (dataset === undefined) {
    history.record(kind, dsId, false, []);
  } else {
    history.record(kind, dsId, true, dataset.copyTokens());
  }
}

function doAdd(store, history, args) {
  if (args.length < 1) {
    return ["ERR SYNTAX"];
  }
  const dsId = args[0];
  const tokens = args.slice(1);
  if (!isValidId(dsId)) {
    return ["ERR ARG"];
  }
  if (tokens.length > 0 && !validTokens(tokens)) {
    return ["ERR ARG"];
  }
  let dataset = store.get(dsId);
  if (dataset === undefined) {
    if (!store.canCreate()) {
      return ["ERR CAP"];
    }
    snapshot(history, "ADD", dsId, undefined);
    dataset = store.create(dsId);
  } else {
    if (dataset.tokens.length + tokens.length > MAX_TOKENS) {
      return ["ERR CAP"];
    }
    snapshot(history, "ADD", dsId, dataset);
  }
  for (const token of tokens) {
    dataset.tokens.push(token);
  }
  return ["OK " + dsId + " " + dataset.total()];
}

function doDel(store, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const dsId = args[0];
  if (!isValidId(dsId)) {
    return ["ERR ARG"];
  }
  const dataset = store.get(dsId);
  if (dataset === undefined) {
    return ["ERR NOENT"];
  }
  const removed = dataset.total();
  snapshot(history, "DEL", dsId, dataset);
  store.remove(dsId);
  return ["OK " + dsId + " " + removed];
}

function doMerge(store, history, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const dstId = args[0];
  const srcId = args[1];
  if (!isValidId(dstId) || !isValidId(srcId)) {
    return ["ERR ARG"];
  }
  if (dstId === srcId) {
    return ["ERR SAME"];
  }
  const dst = store.get(dstId);
  const src = store.get(srcId);
  if (dst === undefined || src === undefined) {
    return ["ERR NOENT"];
  }
  if (dst.total() + src.total() > MAX_TOKENS) {
    return ["ERR CAP"];
  }
  snapshot(history, "MERGE", dstId, dst);
  for (const token of src.tokens) {
    dst.tokens.push(token);
  }
  return ["OK " + dstId + " " + dst.total()];
}

function replaceFromHistory(store, dsId, existed, tokens) {
  if (!existed) {
    store.remove(dsId);
    return true;
  }
  let dataset = store.get(dsId);
  if (dataset === undefined) {
    dataset = store.create(dsId);
    if (dataset === undefined) {
      return false;
    }
  }
  dataset.tokens = tokens.slice();
  return true;
}

module.exports = { doAdd, doDel, doMerge, replaceFromHistory };
