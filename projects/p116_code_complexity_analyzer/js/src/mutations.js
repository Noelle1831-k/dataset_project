"use strict";

const parser = require("./parser");
const history = require("./history");
const storeModule = require("./store");

const FIELD_RANGE = {
  loc: [1, 100000],
  branches: [0, 10000],
  loops: [0, 10000],
  depth: [0, 200],
  dupes: [0, 100]
};

const ADD_RANGES = [[1, 100000], [0, 10000], [0, 10000], [0, 200], [0, 100]];

function cyclomatic(item) {
  return 1 + item.branches + item.loops;
}

function penaltyOf(item) {
  return item.depth * item.depth;
}

function scoreOf(item) {
  return 10 * cyclomatic(item) + 4 * penaltyOf(item) + item.dupes;
}

function gradeOf(score) {
  if (score >= 150) {
    return "CRITICAL";
  }
  if (score >= 90) {
    return "HIGH";
  }
  if (score >= 50) {
    return "MEDIUM";
  }
  if (score >= 20) {
    return "LOW";
  }
  return "SIMPLE";
}

function hintsOf(item) {
  const parts = [];
  if (cyclomatic(item) >= 12) {
    parts.push("SPLIT_FUNCTIONS");
  }
  if (item.depth >= 4) {
    parts.push("REDUCE_NESTING");
  }
  if (item.dupes >= 25) {
    parts.push("EXTRACT_HELPERS");
  }
  if (item.loops >= 4) {
    parts.push("LIMIT_LOOPS");
  }
  if (item.loc >= 400) {
    parts.push("MODULARIZE");
  }
  if (parts.length === 0) {
    return "NONE";
  }
  return parts.join("+");
}

function addSnippet(registry, hist, tokens) {
  if (!parser.needArgs(tokens, 8)) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  const name = tokens[2];
  if (!parser.validId(ident)) {
    return ["ERR BAD_ID"];
  }
  if (!parser.validName(name)) {
    return ["ERR BAD_ARGS"];
  }
  const values = [];
  for (let idx = 0; idx < 5; idx += 1) {
    const range = ADD_RANGES[idx];
    const parsed = parser.parseInteger(tokens[3 + idx], range[0], range[1]);
    if (parsed.status !== "OK") {
      return ["ERR " + parsed.status];
    }
    values.push(parsed.value);
  }
  if (registry.has(ident)) {
    return ["ERR DUPLICATE_ID"];
  }
  const item = new storeModule.Item(ident, name, values[0], values[1],
    values[2], values[3], values[4]);
  if (!registry.put(item)) {
    return ["ERR CAPACITY"];
  }
  hist.push(new history.Action("add", ident));
  const score = scoreOf(item);
  return ["OK ADD " + ident + " " + score + " " + gradeOf(score)];
}

function updateSnippet(registry, hist, tokens) {
  if (!parser.needArgs(tokens, 4)) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  const field = tokens[2];
  if (!parser.validId(ident)) {
    return ["ERR BAD_ID"];
  }
  if (!Object.prototype.hasOwnProperty.call(FIELD_RANGE, field)) {
    return ["ERR BAD_FIELD"];
  }
  const range = FIELD_RANGE[field];
  const parsed = parser.parseInteger(tokens[3], range[0], range[1]);
  if (parsed.status !== "OK") {
    return ["ERR " + parsed.status];
  }
  const item = registry.get(ident);
  if (item === null) {
    return ["ERR NOT_FOUND"];
  }
  const oldValue = item.field(field);
  item.setField(field, parsed.value);
  hist.push(new history.Action("update", ident, null, field, oldValue));
  const score = scoreOf(item);
  return ["OK UPDATE " + ident + " " + score + " " + gradeOf(score)];
}

function deleteSnippet(registry, hist, tokens) {
  if (!parser.needArgs(tokens, 2)) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  if (!parser.validId(ident)) {
    return ["ERR BAD_ID"];
  }
  const item = registry.get(ident);
  if (item === null) {
    return ["ERR NOT_FOUND"];
  }
  registry.remove(ident);
  hist.push(new history.Action("del", ident, item.clone()));
  return ["OK DEL " + ident];
}

function computeSnippet(registry, tokens) {
  if (!parser.needArgs(tokens, 2)) {
    return ["ERR BAD_ARGS"];
  }
  const ident = tokens[1];
  if (!parser.validId(ident)) {
    return ["ERR BAD_ID"];
  }
  const item = registry.get(ident);
  if (item === null) {
    return ["ERR NOT_FOUND"];
  }
  const score = scoreOf(item);
  const line = ["COMPLEX", ident, cyclomatic(item), item.loc, item.depth,
    item.dupes, score, gradeOf(score), hintsOf(item)].join(" ");
  return [line];
}

module.exports = {
  FIELD_RANGE, cyclomatic, penaltyOf, scoreOf, gradeOf, hintsOf,
  addSnippet, updateSnippet, deleteSnippet, computeSnippet
};
