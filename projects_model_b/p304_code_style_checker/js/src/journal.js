"use strict";

function createJournal() {
  const frames = [];
  let next = 1;

  function capture(state) {
    const label = `S${next}`;
    next += 1;
    frames.push({ label, state });
    return label;
  }

  function restore(label) {
    const frame = frames.find((item) => item.label === label);
    return frame === undefined ? undefined : frame.state;
  }

  function size() {
    return frames.length;
  }

  function labels() {
    return frames.map((frame) => frame.label);
  }

  return { capture, restore, size, labels };
}

module.exports = { createJournal };
