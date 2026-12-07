"use strict";

const parser = require("./parser");

function dominantTag(notes) {
  const counts = new Map();
  for (const note of notes) {
    for (const tag of note.tags) {
      const previous = counts.get(tag);
      counts.set(tag, (previous === undefined ? 0 : previous) + 1);
    }
  }
  let best = "-";
  let bestCount = 0;
  for (const entry of counts) {
    const tag = entry[0];
    const count = entry[1];
    if (count > bestCount || (count === bestCount && tag < best)) {
      best = tag;
      bestCount = count;
    }
  }
  return { tag: best, count: bestCount };
}

function scoreMedian(scores, count) {
  if (count === 0) {
    return 0;
  }
  scores.sort((a, b) => a - b);
  const middle = Math.floor((count - 1) / 2);
  return scores[middle];
}

function cmdStats(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const notes = state.aliveNotes();
  const count = notes.length;
  let totalBytes = 0;
  let tagTotal = 0;
  const scores = [];
  for (const note of notes) {
    totalBytes += note.bodyLen;
    tagTotal += note.tags.length;
    scores.push(note.score);
  }
  const mean = count > 0 ? Math.floor(totalBytes / count) : 0;
  const median = scoreMedian(scores, count);
  const top = dominantTag(notes);
  const topText = top.tag === "-" ? "-" : parser.tagText([top.tag]);
  return ["STATS nb=" + state.notebooks.size + " notes=" + count + " bytes=" + totalBytes
    + " mean=" + mean + " median=" + median + " tags=" + tagTotal
    + " top=" + topText + " topn=" + top.count + " rev=" + state.rev];
}

module.exports = { dominantTag, scoreMedian, cmdStats };
