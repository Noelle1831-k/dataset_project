"use strict";

const store = require("./store");

const MAX_HISTORY = 64;

function push(stack, record) {
  stack.push(record);
  while (stack.length > MAX_HISTORY) {
    stack.shift();
  }
}

function pop_for(stack, vid) {
  let pos = stack.length - 1;
  while (pos >= 0) {
    if (stack[pos].vid === vid) {
      const record = stack[pos];
      stack.splice(pos, 1);
      return record;
    }
    pos -= 1;
  }
  return null;
}

function affected_count(record) {
  if (record.before.length > 0) {
    return record.before.length;
  }
  return record.after.length;
}

function undo(state, vid) {
  const record = pop_for(state.history, vid);
  if (record === null) {
    return null;
  }
  const video = store.lookup(state.store, vid);
  if (video === undefined) {
    return null;
  }
  for (const snap of record.after) {
    if (video.cues.has(snap[0])) {
      video.cues.delete(snap[0]);
    }
  }
  for (const snap of record.before) {
    store.restore(video, snap);
  }
  return [record.op, affected_count(record)];
}

module.exports = {
  MAX_HISTORY,
  push,
  pop_for,
  affected_count,
  undo
};
