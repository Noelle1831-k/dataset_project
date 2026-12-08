"use strict";
/** State-changing use cases guarded by repository and journal policy. */
const { createLoop, createChord } = require("./domain");
const { InputError } = require("./lexer");

function createOperations(registry, journal) {
  return {
    create(loopId, tempo, key) {
      if (registry.exists(loopId)) {
        throw new InputError("ERR EXISTS");
      }
      registry.insert(createLoop(loopId, tempo, key));
      return `OK CREATED ${loopId} tempo=${tempo} key=${key}`;
    },
    setChord(loopId, slot, degree, quality, beats) {
      const loop = registry.get(loopId);
      if (loop === undefined) {
        throw new InputError("ERR NOT_FOUND");
      }
      journal.record(loop);
      loop.chords[slot] = createChord(degree, quality, beats);
      return `OK SET ${loopId} slot=${slot} chords=${Object.keys(loop.chords).length}`;
    },
    removeChord(loopId, slot) {
      const loop = registry.get(loopId);
      if (loop === undefined) {
        throw new InputError("ERR NOT_FOUND");
      }
      if (!Object.prototype.hasOwnProperty.call(loop.chords, slot)) {
        throw new InputError("ERR NOT_FOUND");
      }
      journal.record(loop);
      delete loop.chords[slot];
      return `OK REMOVED ${loopId} slot=${slot} chords=${Object.keys(loop.chords).length}`;
    },
    rollback(loopId, steps) {
      if (registry.get(loopId) === undefined) {
        throw new InputError("ERR NOT_FOUND");
      }
      const snapshot = journal.rollback(loopId, steps);
      registry.replace(snapshot);
      return `OK ROLLBACK ${loopId} steps=${steps} chords=${Object.keys(snapshot.chords).length}`;
    },
    remainingHistory(loopId) {
      return journal.depth(loopId);
    },
  };
}

module.exports = { createOperations };
