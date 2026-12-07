// Snapshot history and bounded rollback replay.
function createJournal(limit) {
  const frames = [];
  const capacity = limit === undefined ? 1200 : limit;

  function record(registry) {
    frames.push(registry.snapshot());
    if (frames.length > capacity) frames.shift();
  }

  function depth() {
    return frames.length;
  }

  function rollback(registry, requested) {
    if (requested <= 0 || frames.length === 0) return { applied: 0, depth: frames.length };
    const applied = Math.min(requested, frames.length);
    const keep = frames.length - applied;
    registry.restore(frames[keep]);
    frames.splice(keep, frames.length - keep);
    return { applied, depth: frames.length };
  }

  function clear() {
    frames.splice(0, frames.length);
  }

  return { record, depth, rollback, clear };
}

module.exports = { createJournal };
