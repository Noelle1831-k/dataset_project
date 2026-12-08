"use strict";
const { LexError } = require("./lexer");

function createJournal() {
  let budget = 0;
  let seats = 0;
  let events = [];
  let active = false;

  function start(nextBudget, nextSeats) {
    budget = nextBudget;
    seats = nextSeats;
    events = [];
    active = true;
  }
  function record(tokens) {
    events.push(tokens.map((token) => token));
  }
  function rollback(count) {
    if (!active) throw new LexError("NO_INIT");
    if (count < 1 || count > events.length) throw new LexError("RANGE");
    events = events.slice(0, events.length - count);
    return events.length;
  }
  function baseline() {
    if (!active) throw new LexError("NO_INIT");
    return [budget, seats];
  }
  return {
    start, record, rollback, baseline,
    getEvents: () => events,
    get length() { return events.length; },
  };
}

module.exports = { createJournal };
