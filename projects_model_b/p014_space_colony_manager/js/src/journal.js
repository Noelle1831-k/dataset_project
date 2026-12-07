"use strict";

function createJournal() {
  let events = [];
  let history = [];
  let sequence = 0;

  function reset() {
    events = [];
    history = [];
    sequence = 0;
  }

  function record(turn, action, detail) {
    sequence += 1;
    events.push({ seq: sequence, turn, action, detail });
  }

  function push(snapshot) {
    history.push(snapshot);
  }

  function rewind(steps) {
    if (steps < 1 || steps > history.length) {
      return null;
    }
    const index = history.length - steps;
    const chosen = history[index];
    history = history.slice(0, index);
    return chosen;
  }

  function recent(limit) {
    const count = limit === undefined ? 3 : limit;
    if (count <= 0 || events.length === 0) {
      return [];
    }
    return events.slice(-count);
  }

  return {
    reset,
    record,
    push,
    rewind,
    recent,
    eventCount: () => events.length,
  };
}

module.exports = { createJournal };
