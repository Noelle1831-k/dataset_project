"use strict";

const { LANGS } = require("./parser");

function scoreMedian(notes) {
  if (notes.length === 0) {
    return 0;
  }
  const values = notes.map((note) => note.score).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function summarize(store) {
  const notes = store.ordered();
  const total = notes.length;
  let totalLines = 0;
  let totalScore = 0;
  let maximum = 0;
  let minimum = 0;
  if (total > 0) {
    maximum = notes[0].score;
    minimum = notes[0].score;
  }
  for (const note of notes) {
    totalLines += note.lines;
    totalScore += note.score;
    if (note.score > maximum) {
      maximum = note.score;
    }
    if (note.score < minimum) {
      minimum = note.score;
    }
  }
  const average = total > 0 ? Math.floor(totalScore / total) : 0;
  const median = scoreMedian(notes);
  const counts = store.languageCounts();
  const first = `OK STATS ${total} ${totalLines} ${average} ${median} ${maximum} ${minimum}`;
  const second = "LANGS " + LANGS.map((lang) => counts[lang]).join(" ");
  return first + "\n" + second;
}

module.exports = { scoreMedian, summarize };
