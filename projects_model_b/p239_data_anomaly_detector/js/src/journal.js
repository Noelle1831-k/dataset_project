function createJournal(limit = 100) {
  const entries = [];

  function record(operation, snapshot) {
    if (entries.length >= limit) entries.shift();
    entries.push({ operation, snapshot });
    return entries.length;
  }

  function rollback() {
    if (entries.length === 0) return null;
    const entry = entries.pop();
    return { operation: entry.operation, snapshot: entry.snapshot.clone() };
  }

  function depth() {
    return entries.length;
  }

  function operations() {
    return entries.map((entry) => entry.operation);
  }

  function lastOperation() {
    if (entries.length === 0) return null;
    return entries[entries.length - 1].operation;
  }

  function capacity() {
    return limit;
  }

  function isFull() {
    return entries.length >= limit;
  }

  return { record, rollback, depth, operations, lastOperation, capacity, isFull };
}

module.exports = { createJournal };
