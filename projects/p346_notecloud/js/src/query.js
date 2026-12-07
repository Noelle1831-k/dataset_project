"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

function cmdList(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const nbId = args[0];
  const minScore = parser.parseInteger(args[1], 0, 1000);
  if (!parser.isIdent(nbId) || minScore === null) {
    return ["ERR ARG"];
  }
  const notebook = state.getNotebook(nbId);
  if (notebook === null) {
    return ["ERR NOENT"];
  }
  const matches = [];
  for (const note of state.aliveNotes()) {
    if (note.nbId === nbId && note.score >= minScore) {
      matches.push(note);
    }
  }
  ranking.sortNotes(matches);
  const lines = ["LIST " + matches.length];
  for (const note of matches) {
    lines.push(note.noteId + " " + note.score + " " + note.bodyLen + " "
      + note.title + " " + note.tags.length);
  }
  return lines;
}

module.exports = { cmdList };
