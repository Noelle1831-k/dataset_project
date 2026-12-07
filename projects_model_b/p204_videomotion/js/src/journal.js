"use strict";

const { applyMark, clearMark } = require("./domain");

const MAX_DEPTH = 128;

function createJournal() {
  const entries = [];

  function push(entry) {
    if (entries.length >= MAX_DEPTH) {
      entries.shift();
    }
    entries.push(entry);
  }

  return {
    recordAdd(clipId) {
      push({ kind: "ADD", clip: clipId, frame: -1, prev: null });
    },
    recordMark(clipId, frame, prev) {
      push({ kind: "MARK", clip: clipId, frame, prev: prev === undefined ? null : prev });
    },
    depth() {
      return entries.length;
    },
    empty() {
      return entries.length === 0;
    },
    peek() {
      return entries.length > 0 ? entries[entries.length - 1] : null;
    },
    replayLast(registry) {
      if (entries.length === 0) {
        return null;
      }
      const entry = entries.pop();
      const clip = registry.get(entry.clip);
      if (entry.kind === "ADD") {
        registry.remove(entry.clip);
      } else if (clip !== null) {
        if (entry.prev === null) {
          clearMark(clip, entry.frame);
        } else {
          applyMark(clip, entry.frame, entry.prev);
        }
      }
      registry.note("rollbacks");
      return entry;
    },
  };
}

module.exports = { createJournal };
