"use strict";

const { cloneCity, restoreCity } = require("./store");

const MAX_HISTORY = 100;

function makeHistory() {
  return { frames: [] };
}

function clearHistory(history) {
  history.frames = [];
}

function record(history, city) {
  history.frames.push(cloneCity(city));
  if (history.frames.length > MAX_HISTORY) {
    history.frames.shift();
  }
  return history.frames.length;
}

function rollback(history, city) {
  if (history.frames.length === 0) {
    return false;
  }
  const snapshot = history.frames.pop();
  restoreCity(city, snapshot);
  return true;
}

module.exports = { MAX_HISTORY, makeHistory, clearHistory, record, rollback };
