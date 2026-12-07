"use strict";

function createJournal() {
  const histories = new Map();
  let pushTotal = 0;
  let popTotal = 0;

  function push(photoId, snapshot) {
    if (!histories.has(photoId)) {
      histories.set(photoId, []);
    }
    histories.get(photoId).push(snapshot);
    pushTotal += 1;
  }

  function pop(photoId) {
    const stack = histories.get(photoId);
    if (stack === undefined || stack.length === 0) {
      return undefined;
    }
    const snapshot = stack.pop();
    popTotal += 1;
    return snapshot;
  }

  function depth(photoId) {
    const stack = histories.get(photoId);
    return stack === undefined ? 0 : stack.length;
  }

  function totalDepth() {
    let total = 0;
    for (const stack of histories.values()) {
      total += stack.length;
    }
    return total;
  }

  function hasHistory(photoId) {
    return depth(photoId) > 0;
  }

  function discard(photoId) {
    histories.delete(photoId);
  }

  function summary() {
    return { pushes: pushTotal, pops: popTotal, depth: totalDepth() };
  }

  return {
    push,
    pop,
    depth,
    totalDepth,
    hasHistory,
    discard,
    summary,
    getPushTotal() { return pushTotal; },
    getPopTotal() { return popTotal; }
  };
}

module.exports = { createJournal };
