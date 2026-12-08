"use strict";

const { cloneImage } = require("./domain");

function createJournal() {
  const stacks = new Map();

  function depth(imageId) {
    const stack = stacks.get(imageId);
    return stack ? stack.length : 0;
  }

  function record(image) {
    let stack = stacks.get(image.id);
    if (!stack) {
      stack = [];
      stacks.set(image.id, stack);
    }
    stack.push(cloneImage(image));
    if (stack.length > 64) stack.shift();
  }

  function take(imageId, steps) {
    const stack = stacks.get(imageId);
    if (!stack || steps < 1 || steps > stack.length) return null;
    const snapshot = stack[stack.length - steps];
    stack.length -= steps;
    return snapshot;
  }

  function discard(imageId) {
    stacks.delete(imageId);
  }

  return { depth, record, take, discard };
}

module.exports = { createJournal };
