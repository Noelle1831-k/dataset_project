"use strict";

const {
  noteName,
  parseInteger,
  validId,
  MIN_OCTAVES,
  MAX_OCTAVES,
} = require("./parser");

function expandNotes(scale, octaves) {
  const base = 60 + scale.root;
  const notes = [];
  let octave = 0;
  while (octave < octaves) {
    const shift = 12 * octave;
    for (const offset of scale.pattern) {
      const midi = base + shift + offset;
      if (midi > 127) {
        continue;
      }
      if (midi < 0) {
        continue;
      }
      notes.push(midi);
    }
    octave += 1;
  }
  return notes;
}

function filterByRoot(scales, root) {
  if (root === null) {
    return scales.slice();
  }
  const kept = [];
  for (const scale of scales) {
    if (scale.root === root) {
      kept.push(scale);
    }
  }
  return kept;
}

function cmdNotes(store, tokens) {
  if (tokens.length !== 3) {
    return "ERR ARG";
  }
  const scaleId = tokens[1];
  if (!validId(scaleId)) {
    return "ERR ID";
  }
  const scale = store.get(scaleId);
  if (scale === null) {
    return "ERR NOENT";
  }
  const octaves = parseInteger(tokens[2]);
  if (octaves === null) {
    return "ERR ARG";
  }
  if (octaves < MIN_OCTAVES || octaves > MAX_OCTAVES) {
    return "ERR ARG";
  }
  const notes = expandNotes(scale, octaves);
  const pieces = ["NOTES", scaleId, String(notes.length)];
  for (const midi of notes) {
    pieces.push(String(midi) + ":" + noteName(midi));
  }
  return pieces.join(" ");
}

module.exports = { expandNotes, filterByRoot, cmdNotes };
