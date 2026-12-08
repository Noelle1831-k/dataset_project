// Append-only cell mutation journal with deterministic replay undo.
function createJournal() {
  const entries = new Map();

  function record(mid, cell, prev, next) {
    if (!entries.has(mid)) {
      entries.set(mid, []);
    }
    entries.get(mid).push({ cell, prev, next });
  }

  function depth(mid) {
    const stack = entries.get(mid);
    return stack === undefined ? 0 : stack.length;
  }

  function clear(mid) {
    if (entries.has(mid)) {
      entries.delete(mid);
    }
  }

  function rollback(registry, mid, k) {
    const stack = entries.get(mid);
    if (stack === undefined || stack.length === 0) {
      return 0;
    }
    const mosaic = registry.mosaic(mid);
    let reverted = 0;
    while (stack.length > 0 && reverted < k) {
      const entry = stack.pop();
      if (entry.next !== null) {
        registry.tile(entry.next).stock += 1;
      }
      if (entry.prev !== null) {
        registry.tile(entry.prev).stock -= 1;
      }
      mosaic.cells[entry.cell] = entry.prev;
      reverted += 1;
    }
    return reverted;
  }

  function history(mid) {
    const stack = entries.get(mid);
    return stack === undefined ? [] : stack.slice();
  }

  return { entries, record, depth, clear, rollback, history };
}

function undoPlacements(journal, registry, mid, k) {
  return journal.rollback(registry, mid, k);
}

module.exports = { createJournal, undoPlacements };
