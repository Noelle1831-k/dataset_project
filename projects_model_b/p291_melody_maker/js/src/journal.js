"use strict";

const MAX_SNAPSHOTS = 128;
const { cloneTrack } = require("./domain");

function createJournal() {
  const stacks = new Map();
  let captures = 0;

  function capture(track) {
    if (!stacks.has(track.ident)) stacks.set(track.ident, []);
    const stack = stacks.get(track.ident);
    if (stack.length >= MAX_SNAPSHOTS) {
      stack.shift();
    }
    stack.push(cloneTrack(track));
    captures += 1;
  }

  function canRollback(ident) {
    const stack = stacks.get(ident);
    return stack !== undefined && stack.length > 0;
  }

  function rollback(ident) {
    const stack = stacks.get(ident);
    if (stack === undefined || stack.length === 0) {
      return null;
    }
    const restored = stack.pop();
    captures += 1;
    return restored;
  }

  function depth(ident) {
    const stack = stacks.get(ident);
    return stack === undefined ? 0 : stack.length;
  }

  function totalCaptures() {
    return captures;
  }

  return { capture, canRollback, rollback, depth, totalCaptures };
}

module.exports = { createJournal };
