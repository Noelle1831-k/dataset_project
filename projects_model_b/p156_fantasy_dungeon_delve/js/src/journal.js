// Transaction history, snapshot capture and rollback replay.
const domain = require("./domain");

function createJournal() {
  const stacks = new Map();
  let counter = 0;

  function record(ident, op, snapshot) {
    counter += 1;
    let stack = stacks.get(ident);
    if (stack === undefined) {
      stack = [];
      stacks.set(ident, stack);
    }
    stack.push({ seq: counter, op, snapshot });
    while (stack.length > domain.JOURNAL_LIMIT) {
      stack.shift();
    }
  }

  function pop(ident) {
    const stack = stacks.get(ident);
    if (stack === undefined || stack.length === 0) {
      return undefined;
    }
    return stack.pop();
  }

  function size(ident) {
    const stack = stacks.get(ident);
    if (stack === undefined) {
      return 0;
    }
    return stack.length;
  }

  function listing(ident) {
    const stack = stacks.get(ident);
    if (stack === undefined) {
      return [];
    }
    return stack.map((item) => ({ seq: item.seq, op: item.op }));
  }

  return { record, pop, size, listing };
}

function replay(dungeon, entry) {
  if (entry === undefined || entry === null) {
    return false;
  }
  dungeon.restore(entry.snapshot);
  return true;
}

module.exports = { createJournal, replay };
