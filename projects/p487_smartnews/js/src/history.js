"use strict";
const st = require("./store");
const LIMIT = 16;

function newHistory() {
  return { states: [], labels: [] };
}

function begin(hist, catalog, label) {
  if (hist.labels.length >= LIMIT) {
    hist.states.shift();
    hist.labels.shift();
  }
  hist.states.push(st.cloneState(catalog));
  hist.labels.push(label);
}

function abort(hist) {
  if (hist.labels.length === 0) {
    return false;
  }
  hist.labels.pop();
  hist.states.pop();
  return true;
}

function depth(hist) {
  return hist.labels.length;
}

function undo(hist, catalog) {
  if (hist.labels.length === 0) {
    return "ERR EMPTY";
  }
  const label = hist.labels.pop();
  const snapshot = hist.states.pop();
  st.restoreState(catalog, snapshot);
  return "OK UNDO " + label;
}

module.exports = { LIMIT, newHistory, begin, abort, depth, undo };
