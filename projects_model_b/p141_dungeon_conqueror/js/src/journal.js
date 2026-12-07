"use strict";

const domain = require("./domain");

function createJournal() {
  // Seq-indexed snapshot history with bounded retention.
  const frames = new Map();
  let seq = 0;

  function reset(snapshot) {
    // Anchor a fresh timeline at sequence zero.
    frames.clear();
    frames.set(0, snapshot);
    seq = 0;
  }

  function trim() {
    // Drop the oldest frames, never the anchor frame 0.
    if (frames.size <= domain.MAX_SNAPSHOTS) {
      return;
    }
    const keys = Array.from(frames.keys()).sort((a, b) => a - b);
    for (let i = 0; i < keys.length; i += 1) {
      if (frames.size <= domain.MAX_SNAPSHOTS) {
        break;
      }
      if (keys[i] !== 0) {
        frames.delete(keys[i]);
      }
    }
  }

  function bump(snapshot) {
    // Append the post-mutation frame and advance the cursor.
    seq += 1;
    frames.set(seq, snapshot);
    trim();
    return seq;
  }

  function has(target) {
    return frames.has(target);
  }

  function restore(target) {
    // Return the retained frame and move the cursor, or null.
    if (!frames.has(target)) {
      return null;
    }
    seq = target;
    return frames.get(target);
  }

  function size() {
    return frames.size;
  }

  function lastFrames(limit) {
    // Diagnostics helper: newest sequence numbers.
    const keys = Array.from(frames.keys()).sort((a, b) => a - b);
    const cap = limit === undefined ? 5 : limit;
    return keys.slice(Math.max(0, keys.length - cap));
  }

  return { seqOf: () => seq, reset, bump, has, restore, size, lastFrames };
}

module.exports = { createJournal };
