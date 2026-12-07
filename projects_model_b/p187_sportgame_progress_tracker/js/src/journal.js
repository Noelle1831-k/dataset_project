"use strict";

const REGISTER = "REGISTER";
const LOG = "LOG";
const UPDATE = "UPDATE";
const REMOVE = "REMOVE";

function createJournal() {
  const entries = [];

  function record(entry) {
    entries.push(entry);
  }

  function popLatest() {
    if (entries.length === 0) {
      return undefined;
    }
    return entries.pop();
  }

  function replayPayloads() {
    return entries.map((entry) => Object.assign({}, entry));
  }

  return {
    entries,
    depth: () => entries.length,
    record,
    popLatest,
    replayPayloads,
  };
}

module.exports = { REGISTER, LOG, UPDATE, REMOVE, createJournal };
