"use strict";

function createJournal() {
  const stacks = new Map();
  let pushes = 0;
  let replays = 0;

  function record(cid, snapshot) {
    let stack = stacks.get(cid);
    if (stack === undefined) {
      stack = [];
      stacks.set(cid, stack);
    }
    stack.push(snapshot);
    pushes += 1;
  }

  function replay(cid) {
    const stack = stacks.get(cid);
    if (stack === undefined || stack.length === 0) {
      return null;
    }
    replays += 1;
    return stack.pop();
  }

  function depth(cid) {
    const stack = stacks.get(cid);
    return stack === undefined ? 0 : stack.length;
  }

  function totalDepth() {
    let total = 0;
    for (const stack of stacks.values()) {
      total += stack.length;
    }
    return total;
  }

  function busiest() {
    let bestId = null;
    let bestDepth = 0;
    const keys = Array.from(stacks.keys()).sort();
    for (const cid of keys) {
      const stack = stacks.get(cid);
      if (stack.length > bestDepth) {
        bestDepth = stack.length;
        bestId = cid;
      }
    }
    return bestId;
  }

  return {
    stacks,
    record,
    replay,
    depth,
    totalDepth,
    busiest,
    pushCount: () => pushes,
    replayCount: () => replays,
  };
}

module.exports = { createJournal };
