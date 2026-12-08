'use strict';

/** Transaction history log holding registry snapshots for replay. */

function createJournal() {
  const entries = [];
  const labels = [];

  function depth() {
    return entries.length;
  }

  function push(label, snapshot) {
    entries.push(snapshot);
    labels.push(label);
    return depth();
  }

  function rollback(steps) {
    if (steps < 1 || steps > entries.length) {
      return null;
    }
    let snapshot = null;
    for (let i = 0; i < steps; i += 1) {
      snapshot = entries.pop();
      labels.pop();
    }
    return snapshot;
  }

  function trail() {
    return labels.slice();
  }

  function recent(limit) {
    if (limit < 1) {
      return [];
    }
    return labels.slice(-limit).reverse();
  }

  function summary() {
    const tail = labels.slice(-6);
    return tail.length > 0 ? tail.join(' ') : 'EMPTY';
  }

  return { depth, push, recent, rollback, summary, trail };
}

module.exports = { createJournal };
