"use strict";

const store = require("./store");

const MAX_DEPTH = 64;

function push(b) {
  b.stack.push([b.lines.slice(), b.rev]);
  if (b.stack.length > MAX_DEPTH) {
    b.stack.shift();
  }
}

function depth(b) {
  return b.stack.length;
}

function undo(e, bid, n) {
  const b = store.getBuffer(e, bid);
  if (b === undefined) {
    return [false, "NO_BUF", 0, 0];
  }
  if (n < 1 || n > MAX_DEPTH) {
    return [false, "RANGE", 0, 0];
  }
  if (n > b.stack.length) {
    return [false, "NO_HISTORY", 0, 0];
  }
  let step = 0;
  while (step < n) {
    const snap = b.stack.pop();
    b.lines = snap[0].slice();
    b.rev = snap[1];
    step += 1;
  }
  return [true, "", b.rev, b.lines.length];
}

module.exports = { MAX_DEPTH, push, depth, undo };
