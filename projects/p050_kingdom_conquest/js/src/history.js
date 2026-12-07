"use strict";

const store = require("./store");

function push(kingdom) {
  if (kingdom.history.length >= store.MAX_HISTORY) {
    kingdom.history.shift();
  }
  kingdom.history.push(kingdom.snapshot());
}

function depth(kingdom) {
  return kingdom.history.length;
}

function undo(kingdom, steps) {
  const available = kingdom.history.length;
  if (available === 0) {
    return 0;
  }
  const count = steps < available ? steps : available;
  let restored = null;
  let done = 0;
  while (done < count) {
    restored = kingdom.history.pop();
    done += 1;
  }
  kingdom.restore(restored);
  return count;
}

module.exports = { push, depth, undo };
