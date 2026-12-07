"use strict";

const parser = require("./parser");

function compareNotes(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.title !== b.title) {
    return a.title < b.title ? -1 : 1;
  }
  if (a.noteId === b.noteId) {
    return 0;
  }
  return a.noteId < b.noteId ? -1 : 1;
}

function sortNotes(notes) {
  notes.sort(compareNotes);
}

function buildRanking(notes, limit) {
  sortNotes(notes);
  let keep = notes.length;
  if (limit < keep) {
    keep = limit;
  }
  const result = [];
  let index = 0;
  while (index < keep) {
    result.push(notes[index]);
    index += 1;
  }
  return result;
}

function cmdTop(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parser.parseInteger(args[0], 1, 100);
  if (limit === null) {
    return ["ERR ARG"];
  }
  const ranked = buildRanking(state.aliveNotes(), limit);
  const lines = ["TOP " + ranked.length];
  for (const note of ranked) {
    lines.push(note.noteId + " " + note.score + " " + note.title + " " + note.nbId);
  }
  return lines;
}

module.exports = { compareNotes, sortNotes, buildRanking, cmdTop };
