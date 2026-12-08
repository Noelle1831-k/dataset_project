// Bounded snapshot journal and deterministic rollback engine.
const MAX_FRAMES = 64;

function createJournal(limit = MAX_FRAMES) {
  const frames = [];
  return {
    record(label, registry, before) {
      const snapshot = before === undefined ? registry.snapshot() : before;
      frames.push({ label, before: snapshot });
      if (frames.length > limit) frames.shift();
    },
    size() {
      return frames.length;
    },
    rollback(registry, steps) {
      if (!Number.isInteger(steps) || steps < 1 || steps > frames.length) return null;
      const target = frames[frames.length - steps].before;
      for (let count = 0; count < steps; count += 1) frames.pop();
      registry.restore(target);
      return registry.count();
    },
    lastLabel() {
      return frames.length === 0 ? "" : frames[frames.length - 1].label;
    },
  };
}

module.exports = { createJournal, MAX_FRAMES };
