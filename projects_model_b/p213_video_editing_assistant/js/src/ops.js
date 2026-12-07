"use strict";

const { createClip, updateClip } = require("./domain");

function errorLine(error) {
  const code = error && error.code ? error.code : "ARG";
  return "ERR " + code;
}

function createOperationEngine(registry, journal) {
  function mark() {
    journal.record(registry.snapshot());
  }

  return {
    register(cid, duration, quality, motion, tilt) {
      if (registry.has(cid)) return ["ERR DUP_ID"];
      try {
        const clip = createClip(cid, duration, quality, motion, tilt);
        mark();
        registry.add(clip);
        return [`OK REGISTERED id=${cid} score=${clip.score} action=${clip.action}`];
      } catch (error) {
        return [errorLine(error)];
      }
    },
    update(cid, quality, motion, tilt) {
      if (!registry.has(cid)) return ["ERR NOT_FOUND"];
      try {
        const clip = updateClip(registry.get(cid), quality, motion, tilt);
        mark();
        registry.replace(clip);
        return [`OK UPDATED id=${cid} score=${clip.score} action=${clip.action}`];
      } catch (error) {
        return [errorLine(error)];
      }
    },
    remove(cid) {
      if (!registry.has(cid)) return ["ERR NOT_FOUND"];
      mark();
      registry.drop(cid);
      return [`OK REMOVED id=${cid}`];
    },
    rollback(steps) {
      try {
        const snapshot = journal.undo(steps);
        registry.restore(snapshot);
        return [`OK ROLLBACK steps=${steps} restored=${registry.size()}`];
      } catch (error) {
        return [errorLine(error)];
      }
    },
  };
}

module.exports = { createOperationEngine };
