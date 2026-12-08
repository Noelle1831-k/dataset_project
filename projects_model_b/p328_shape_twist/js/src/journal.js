/* LIFO rollback journal of immutable state snapshots. */
function createJournal() {
  const stack = [];

  function clear() {
    stack.length = 0;
  }

  function record(snapshot) {
    stack.push(snapshot);
  }

  function depth() {
    return stack.length;
  }

  function rollback(steps) {
    if (stack.length === 0) {
      return null;
    }
    let applied = 0;
    let chosen = null;
    while (applied < steps && stack.length > 0) {
      chosen = stack.pop();
      applied += 1;
    }
    return { state: chosen, applied };
  }

  return { clear, record, depth, rollback };
}

module.exports = { createJournal };
