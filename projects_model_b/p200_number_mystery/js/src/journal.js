"use strict";

const MAX_RECORDS = 256;

function createJournal() {
  const records = [];
  const actions = [];

  function clear() {
    records.length = 0;
    actions.length = 0;
  }

  function push(snapshot, action) {
    if (records.length >= MAX_RECORDS) {
      records.shift();
      actions.shift();
    }
    records.push(snapshot);
    actions.push(action);
  }

  function pop() {
    if (records.length === 0) {
      return null;
    }
    actions.pop();
    return records.pop();
  }

  function count() {
    return records.length;
  }

  function latestAction() {
    return actions.length > 0 ? actions[actions.length - 1] : "NONE";
  }

  return { records, actions, clear, push, pop, count, latestAction };
}

module.exports = { createJournal, MAX_RECORDS };
