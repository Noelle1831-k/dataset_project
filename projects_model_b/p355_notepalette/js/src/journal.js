"use strict";

const { copyColors } = require("./domain");

function createJournal() {
  const chains = new Map();
  return {
    attach(pid) {
      chains.set(pid, [[]]);
    },
    record(pid, colors) {
      chains.get(pid).push(copyColors(colors));
    },
    depth(pid) {
      const chain = chains.get(pid);
      return chain ? chain.length - 1 : 0;
    },
    rollback(pid, steps) {
      const chain = chains.get(pid);
      if (!chain || steps < 1 || steps >= chain.length) return null;
      const target = chain.length - steps - 1;
      const state = copyColors(chain[target]);
      chain.length = target + 1;
      return state;
    },
    snapshotCount(pid) {
      const chain = chains.get(pid);
      return chain ? chain.length : 0;
    },
    discard(pid) {
      chains.delete(pid);
    },
  };
}

module.exports = { createJournal };
