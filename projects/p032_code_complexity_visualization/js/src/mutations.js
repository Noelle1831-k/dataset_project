"use strict";

const history = require("./history");
const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

const MAX_HISTORY = 4096;

function record(state, action, snap) {
  const stack = state.undo;
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push({ action, snap });
  return stack.length;
}

function canUndo(state) {
  return state.undo.length > 0;
}

function pending(state) {
  if (!canUndo(state)) {
    return null;
  }
  return state.undo[state.undo.length - 1].action;
}

function undo(state) {
  if (!canUndo(state)) {
    return "ERR UNDO";
  }
  const entry = state.undo.pop();
  store.restore(state, entry.snap);
  return "OK UNDO " + entry.action;
}

function add(state, tokens) {
  if (tokens.length !== 7) {
    return "ERR SYNTAX";
  }
  const id = parser.parseIntStrict(tokens[1]);
  if (id === null) {
    return "ERR SYNTAX";
  }
  if (id < 1 || id > 1000000) {
    return "ERR VALUE";
  }
  let parent = 0;
  if (tokens[2] !== "-") {
    parent = parser.parseIntStrict(tokens[2]);
    if (parent === null) {
      return "ERR SYNTAX";
    }
    if (parent < 1 || parent > 1000000) {
      return "ERR VALUE";
    }
  }
  if (!parser.validName(tokens[3])) {
    return "ERR SYNTAX";
  }
  const parsed = parser.metrics(tokens.slice(4, 7));
  if (parsed === null) {
    return "ERR SYNTAX";
  }
  if (parsed === "VALUE") {
    return "ERR VALUE";
  }
  if (store.getItem(state, id) !== null) {
    return "ERR DUP_ID";
  }
  if (parent !== 0 && store.getItem(state, parent) === null) {
    return "ERR PARENT";
  }
  history.record(state, "ADD", store.snapshot(state));
  const item = store.createItem(state, id, parent, tokens[3], parsed[0], parsed[1], parsed[2]);
  return "OK ADD " + id + " " + ranking.score(state, item);
}

function update(state, tokens) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  const id = parser.parseIntStrict(tokens[1]);
  if (id === null) {
    return "ERR SYNTAX";
  }
  if (id < 1 || id > 1000000) {
    return "ERR VALUE";
  }
  const parsed = parser.metrics(tokens.slice(2, 5));
  if (parsed === null) {
    return "ERR SYNTAX";
  }
  if (parsed === "VALUE") {
    return "ERR VALUE";
  }
  const item = store.getItem(state, id);
  if (item === null) {
    return "ERR NOT_FOUND";
  }
  history.record(state, "UPDATE", store.snapshot(state));
  item.loc = parsed[0];
  item.cc = parsed[1];
  item.dup = parsed[2];
  return "OK UPDATE " + id + " " + ranking.score(state, item);
}

function remove(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const id = parser.parseIntStrict(tokens[1]);
  if (id === null) {
    return "ERR SYNTAX";
  }
  if (id < 1 || id > 1000000) {
    return "ERR VALUE";
  }
  if (store.getItem(state, id) === null) {
    return "ERR NOT_FOUND";
  }
  if (store.hasChildren(state, id)) {
    return "ERR CHILDREN";
  }
  history.record(state, "DELETE", store.snapshot(state));
  store.deleteItem(state, id);
  return "OK DELETE " + id;
}

module.exports = { add, update, remove: remove };
