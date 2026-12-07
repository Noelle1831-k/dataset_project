/* Integer statistics, ranking helpers, and canonical rows. */
"use strict";

const { FlowError, scoreNote } = require("./domain");

function lowerMedian(values) {
  return values[Math.floor((values.length - 1) / 2)];
}

function nearestP90(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  if (ordered.length === 0) return 0;
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function summarize(notes) {
  if (notes.length === 0) return [0, 0, 0, 0];
  const words = notes.map((note) => note.words).sort((left, right) => left - right);
  let total = 0;
  for (const value of words) total += value;
  return [notes.length, Math.floor(total / words.length), lowerMedian(words), nearestP90(words)];
}

function scoreFor(registry, note) {
  const [outgoing, incoming] = registry.degrees(note.ident);
  return [scoreNote(note, outgoing, incoming), outgoing, incoming];
}

function noteRow(registry, note) {
  const [score, outgoing, incoming] = scoreFor(registry, note);
  return "NOTE id=" + note.ident + " title=" + note.title + " color=" + note.color +
    " priority=" + note.priority + " words=" + note.words + " score=" + score +
    " out=" + outgoing + " in=" + incoming;
}

function inspectNote(registry, ident) {
  const note = registry.getActive(ident);
  if (note === null) throw new FlowError("NOT_FOUND");
  const active = registry.activeNotes();
  const ranked = active.slice().sort((left, right) => {
    const delta = scoreFor(registry, right)[0] - scoreFor(registry, left)[0];
    if (delta !== 0) return delta;
    return left.ident < right.ident ? -1 : left.ident > right.ident ? 1 : 0;
  });
  let rank = 1;
  for (let index = 0; index < ranked.length; index += 1) {
    if (ranked[index].ident === ident) {
      rank = index + 1;
      break;
    }
  }
  let lessOrEqual = 0;
  for (const item of active) {
    if (item.words <= note.words) lessOrEqual += 1;
  }
  const percent = Math.floor(lessOrEqual * 100 / active.length);
  const [score, outgoing, incoming] = scoreFor(registry, note);
  return "OK INSPECT id=" + ident + " title=" + note.title + " color=" + note.color +
    " priority=" + note.priority + " words=" + note.words + " score=" + score +
    " out=" + outgoing + " in=" + incoming + " rank=" + rank + " pct=" + percent;
}

module.exports = { lowerMedian, nearestP90, summarize, scoreFor, noteRow, inspectNote };
