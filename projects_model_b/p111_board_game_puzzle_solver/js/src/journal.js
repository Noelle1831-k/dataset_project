"use strict";

const { InputError } = require("./lexer");
const MAX_SNAPSHOTS = 1000;

function createJournal() {
  const snapshots = [];
  const events = [];

  function reset() {
    snapshots.length = 0;
    events.length = 0;
  }

  function record(action, pieceId, tick) {
    events.push({ action, pieceId, tick });
    if (events.length > 2000) {
      events.splice(0, events.length - 2000);
    }
  }

  function push(frame) {
    if (snapshots.length >= MAX_SNAPSHOTS) {
      throw new InputError("CAPACITY");
    }
    snapshots.push(frame);
  }

  function pop() {
    return snapshots.length ? snapshots.pop() : undefined;
  }

  function depth() {
    return snapshots.length;
  }

  return { reset, record, push, pop, depth };
}

module.exports = { createJournal, MAX_SNAPSHOTS };
