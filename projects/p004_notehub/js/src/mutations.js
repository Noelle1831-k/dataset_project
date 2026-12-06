"use strict";

const { isToken, parseInteger, parseLang } = require("./parser");
const { Note } = require("./store");

function failure(code, record = null) {
  return { message: `ERR ${code}`, record };
}

function noteFields(ident, title, lang, topic, score, lines) {
  if (ident.length > 32 || !isToken(ident)) {
    return [null, "VALUE"];
  }
  if (!isToken(title) || !isToken(topic)) {
    return [null, "VALUE"];
  }
  if (!["py", "js", "cpp", "c", "java", "go", "rust", "ts"].includes(lang)) {
    return [null, "VALUE"];
  }
  return [new Note(ident, title, lang, topic, score, lines), null];
}

function addNote(store, parts) {
  if (parts.length !== 7) {
    return failure("ARGS");
  }
  const ident = parts[1];
  const title = parts[2];
  const lang = parts[3];
  const topic = parts[4];
  const scoreResult = parseInteger(parts[5], 0, 100);
  const linesResult = parseInteger(parts[6], 1, 1000000);
  if (scoreResult[1] || linesResult[1]) {
    return failure("VALUE");
  }
  const fields = noteFields(ident, title, lang, topic, scoreResult[0], linesResult[0]);
  if (fields[1]) {
    return failure(fields[1]);
  }
  const bad = store.add(fields[0]);
  if (bad) {
    return failure(bad);
  }
  const record = { kind: "ADD", id: ident };
  return { message: `OK ADD ${ident} ${store.count()}`, record };
}

function updateNote(store, parts) {
  if (parts.length !== 4) {
    return failure("ARGS");
  }
  const ident = parts[1];
  const scoreResult = parseInteger(parts[2], 0, 100);
  const linesResult = parseInteger(parts[3], 1, 1000000);
  if (scoreResult[1] || linesResult[1] || !isToken(ident)) {
    return failure("VALUE");
  }
  const note = store.get(ident);
  if (!note) {
    return failure("NOT_FOUND");
  }
  const oldScore = note.score;
  const oldLines = note.lines;
  note.score = scoreResult[0];
  note.lines = linesResult[0];
  const record = { kind: "UPDATE", id: ident, oldScore, oldLines };
  return {
    message: `OK UPDATE ${ident} ${oldScore} ${note.score}`,
    record,
  };
}

function deleteNote(store, parts) {
  if (parts.length !== 2) {
    return failure("ARGS");
  }
  const ident = parts[1];
  if (!isToken(ident)) {
    return failure("VALUE");
  }
  const note = store.remove(ident);
  if (!note) {
    return failure("NOT_FOUND");
  }
  return {
    message: `OK DEL ${ident} ${store.count()}`,
    record: { kind: "DEL", id: ident, note },
  };
}

function batchUpdate(store, parts) {
  if (parts.length !== 3) {
    return failure("ARGS");
  }
  const langResult = parseLang(parts[1], false);
  const deltaResult = parseInteger(parts[2], -100, 100);
  if (langResult[1] || deltaResult[1]) {
    return failure("VALUE");
  }
  const lang = langResult[0];
  const delta = deltaResult[0];
  const changes = [];
  for (const note of store.ordered()) {
    if (note.lang !== lang) {
      continue;
    }
    let candidate = note.score + delta;
    if (candidate < 0) {
      candidate = 0;
    }
    if (candidate > 100) {
      candidate = 100;
    }
    if (candidate !== note.score) {
      changes.push([note.id, note.score]);
      note.score = candidate;
    }
  }
  const record = { kind: "BATCH", id: "*", changes };
  return {
    message: `OK BATCH ${changes.length} ${store.count()}`,
    record,
  };
}

module.exports = { addNote, updateNote, deleteNote, batchUpdate };
