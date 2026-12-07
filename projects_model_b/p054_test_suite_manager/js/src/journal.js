"use strict";

const domain = require("./domain");

function createJournal(limit) {
  const capacity = limit === undefined ? domain.JOURNAL_LIMIT : limit;
  const states = [];

  function push(snapshot) {
    states.push(snapshot);
    if (states.length > 4 * capacity) {
      states.shift();
    }
  }

  function length() {
    return states.length;
  }

  function isEmpty() {
    return states.length === 0;
  }

  function rewind(steps) {
    const index = states.length - steps;
    const target = states[index];
    states.splice(index, steps);
    return target;
  }

  return { push, length, isEmpty, rewind };
}

module.exports = { createJournal };
