// Indexed scale repository factory.
"use strict";

function createRegistry() {
  const scales = new Map();
  let insertions = 0;

  function add(scale) {
    if (scale === null || scale === undefined || scales.has(scale.sid)) {
      return false;
    }
    scales.set(scale.sid, scale);
    insertions += 1;
    return true;
  }

  function get(sid) {
    return scales.get(sid);
  }

  function has(sid) {
    return scales.has(sid);
  }

  function values() {
    return Array.from(scales.values());
  }

  function count() {
    return scales.size;
  }

  function pitchTotal() {
    let total = 0;
    for (const scale of scales.values()) {
      total += scale.pitches.size;
    }
    return total;
  }

  function busiestId() {
    let bestId = null;
    let bestCount = -1;
    for (const [sid, scale] of scales.entries()) {
      if (scale.pitches.size > bestCount) {
        bestId = sid;
        bestCount = scale.pitches.size;
      }
    }
    return bestId;
  }

  return { add, get, has, values, count, pitchTotal, busiestId };
}

module.exports = { createRegistry };
