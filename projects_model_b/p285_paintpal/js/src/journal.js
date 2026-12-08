"use strict";

// Pre-mutation snapshot journal with capped multi-step replay.

function createJournal() {
  const frames = [];

  function depth() {
    return frames.length;
  }

  function capture(registry) {
    frames.push(registry.snapshot());
  }

  function rollback(registry, steps) {
    const available = frames.length;
    const effective = Math.min(steps, available);
    if (effective <= 0) {
      return 0;
    }
    const targetIndex = available - effective;
    registry.restore(frames[targetIndex]);
    frames.splice(targetIndex, frames.length - targetIndex);
    return effective;
  }

  function clear() {
    frames.splice(0, frames.length);
  }

  function replaySummary() {
    return {
      depth: frames.length,
      oldest: frames.length > 0 ? frames[0] : null,
    };
  }

  return { depth, capture, rollback, clear, replaySummary };
}

function buildWorkspace(createRegistry) {
  const registry = createRegistry();
  const journal = createJournal();
  return { registry, journal };
}

module.exports = { createJournal, buildWorkspace };
