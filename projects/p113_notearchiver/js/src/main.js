"use strict";

// NoteArchiver stdin-to-stdout command dispatcher.

const fs = require("fs");
const { computeStats, formatStats } = require("./analytics");
const { undoLast } = require("./history");
const { addNote, addTag, archiveNote, restoreNote } = require("./mutations");
const { parseId, parseUint, scoreInRange, tokenize, validName } = require("./parser");
const { searchArchived } = require("./query");
const { rankMatches } = require("./ranking");
const { newState } = require("./store");

function reject(code) {
  console.log(`ERR ${code}`);
}

function handleAdd(tokens, state, history) {
  if (tokens.length !== 5) {
    reject("ARGS");
    return;
  }
  const noteId = parseId(tokens[1]);
  const score = parseUint(tokens[3]);
  if (noteId === null || score === null) {
    reject("INT");
    return;
  }
  if (!validName(tokens[2]) || !validName(tokens[4])) {
    reject("NAME");
    return;
  }
  if (!scoreInRange(score)) {
    reject("RANGE");
    return;
  }
  const error = addNote(state, history, noteId, tokens[2], score, tokens[4]);
  if (error !== null) {
    reject(error);
  } else {
    console.log(`OK ADD ${noteId}`);
  }
}

function handleStateChange(tokens, state, history, archived) {
  const command = archived ? "ARCH" : "REST";
  if (tokens.length !== 2) {
    reject("ARGS");
    return;
  }
  const noteId = parseId(tokens[1]);
  if (noteId === null) {
    reject("INT");
    return;
  }
  const error = archived
    ? archiveNote(state, history, noteId)
    : restoreNote(state, history, noteId);
  if (error !== null) {
    reject(error);
  } else {
    console.log(`OK ${command} ${noteId}`);
  }
}

function handleTag(tokens, state, history) {
  if (tokens.length !== 3) {
    reject("ARGS");
    return;
  }
  const noteId = parseId(tokens[1]);
  if (noteId === null) {
    reject("INT");
    return;
  }
  if (!validName(tokens[2])) {
    reject("NAME");
    return;
  }
  const error = addTag(state, history, noteId, tokens[2]);
  if (error !== null) {
    reject(error);
  } else {
    console.log(`OK TAG ${noteId} ${tokens[2]}`);
  }
}

function handleSearch(tokens, state) {
  if (tokens.length !== 3) {
    reject("ARGS");
    return;
  }
  if (!validName(tokens[1])) {
    reject("NAME");
    return;
  }
  const minimum = parseUint(tokens[2]);
  if (minimum === null) {
    reject("INT");
    return;
  }
  if (!scoreInRange(minimum)) {
    reject("RANGE");
    return;
  }
  const matches = rankMatches(searchArchived(state, tokens[1], minimum));
  console.log(`OK ${matches.length}`);
  for (const note of matches) {
    console.log(`N ${note.id} ${note.score} ${note.notebook}`);
  }
}

function handleStats(tokens, state) {
  if (tokens.length !== 2) {
    reject("ARGS");
    return;
  }
  if (!validName(tokens[1])) {
    reject("NAME");
    return;
  }
  console.log(formatStats(computeStats(state, tokens[1])));
}

function handleUndo(state, history) {
  const error = undoLast(history, state);
  if (error !== null) {
    reject(error);
  } else {
    console.log("OK UNDO");
  }
}

function dispatch(tokens, state, history) {
  const command = tokens[0];
  if (command === "ADD") {
    handleAdd(tokens, state, history);
  } else if (command === "ARCH" || command === "REST") {
    handleStateChange(tokens, state, history, command === "ARCH");
  } else if (command === "TAG") {
    handleTag(tokens, state, history);
  } else if (command === "SEARCH") {
    handleSearch(tokens, state);
  } else if (command === "STATS") {
    handleStats(tokens, state);
  } else if (command === "UNDO") {
    if (tokens.length !== 1) {
      reject("ARGS");
    } else {
      handleUndo(state, history);
    }
  } else {
    reject("CMD");
  }
}

function main() {
  const state = newState();
  const history = [];
  const input = fs.readFileSync(0, "utf8");
  for (const line of input.split(/\r?\n/)) {
    const tokens = tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      reject("ARGS");
      continue;
    }
    dispatch(tokens, state, history);
  }
  return 0;
}

main();
