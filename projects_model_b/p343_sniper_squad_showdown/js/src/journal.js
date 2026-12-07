"use strict";

const lexer = require("./lexer");

const JOURNAL_CAP = 512;

function createJournal() {
  const entries = [];
  let sequence = 0;

  function size() {
    return entries.length;
  }

  function record(command, arg) {
    sequence += 1;
    entries.push({ seq: sequence, command: command, arg: arg });
    if (entries.length > JOURNAL_CAP) {
      entries.shift();
    }
  }

  function tail(steps) {
    let limit = steps;
    if (limit > lexer.LIMITS.MAX_STEPS) {
      limit = lexer.LIMITS.MAX_STEPS;
    }
    if (limit <= 0 || entries.length === 0) {
      return [];
    }
    if (limit >= entries.length) {
      return entries.slice();
    }
    return entries.slice(entries.length - limit);
  }

  function snapshot() {
    return entries.slice();
  }

  return { size, record, tail, snapshot };
}

module.exports = { JOURNAL_CAP, createJournal };
