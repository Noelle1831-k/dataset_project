"use strict";

function createJournal() {
  const histories = Object.create(null);
  const counters = { pushes: 0 };

  function ensure(projectId) {
    if (!Object.prototype.hasOwnProperty.call(histories, projectId)) {
      histories[projectId] = [];
    }
  }

  function push(projectId, pairs) {
    ensure(projectId);
    histories[projectId].push(pairs.map(([hex, weight]) => [hex, weight]));
    counters.pushes += 1;
    return histories[projectId].length;
  }

  function depth(projectId) {
    ensure(projectId);
    return histories[projectId].length;
  }

  function rewind(projectId, steps) {
    ensure(projectId);
    const history = histories[projectId];
    if (steps <= 0) {
      return { target: null, remaining: history.length };
    }
    if (steps >= history.length) {
      history.length = 0;
      return { target: [], remaining: 0 };
    }
    let target = null;
    for (let i = 0; i < steps; i += 1) {
      target = history.pop();
    }
    return { target, remaining: history.length };
  }

  function clear(projectId) {
    histories[projectId] = [];
  }

  return { ensure, push, depth, rewind, clear, counters };
}

module.exports = { createJournal };
