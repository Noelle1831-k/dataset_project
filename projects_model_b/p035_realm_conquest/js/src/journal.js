"use strict";

function createJournal() {
  let entries = [];

  function cloneRegistry(registry) {
    return registry.snapshot();
  }

  return {
    currentStep() {
      return entries.length === 0 ? 0 : entries[entries.length - 1].step;
    },
    record(step, registry) {
      entries.push({ step, state: cloneRegistry(registry) });
    },
    restore(step) {
      if (step === 0) {
        entries = [];
        return { realms: [], armies: [] };
      }
      const index = entries.findIndex((entry) => entry.step === step);
      if (index < 0) {
        return null;
      }
      entries = entries.slice(0, index + 1);
      return entries[index].state;
    },
    replay(step, createRegistry) {
      const state = this.restore(step);
      if (state === null) {
        return null;
      }
      const restored = createRegistry();
      restored.restore(state);
      return restored;
    },
    entries() {
      return entries;
    },
  };
}

module.exports = { createJournal };
