// Per-asset mutation journal with atomic snapshot replay.
const { snapshot } = require("./domain");

function createJournal() {
  const history = Object.create(null);

  function stackFor(id) {
    if (history[id] === undefined) history[id] = [];
    return history[id];
  }

  function record(id, existed, prior) {
    stackFor(id).push([existed, prior === null ? null : snapshot(prior)]);
  }

  function depth(id) {
    return history[id] === undefined ? 0 : history[id].length;
  }

  function rollback(id, steps, registry) {
    const stack = stackFor(id);
    if (steps < 1 || stack.length < steps) return false;
    for (let count = 0; count < steps; count += 1) {
      const [existed, prior] = stack.pop();
      if (existed && prior !== null) registry.put(prior);
      else registry.remove(id);
    }
    return true;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
