"use strict";

const { isToken, parseInteger, parseLang } = require("./parser");

function validateQuery(parts) {
  if (parts.length !== 5) {
    return [null, "ARGS"];
  }
  const langResult = parseLang(parts[1], true);
  const topic = parts[2];
  if (topic !== "*" && !isToken(topic)) {
    return [null, "VALUE"];
  }
  const lowResult = parseInteger(parts[3], 0, 100);
  const highResult = parseInteger(parts[4], 0, 100);
  if (langResult[1] || lowResult[1] || highResult[1]) {
    return [null, "VALUE"];
  }
  if (lowResult[0] > highResult[0]) {
    return [null, "VALUE"];
  }
  const spec = {
    lang: langResult[0],
    topic,
    low: lowResult[0],
    high: highResult[0],
  };
  return [spec, null];
}

function idOrder(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function selectNotes(store, lang, topic, low, high) {
  const result = [];
  for (const note of store.ordered()) {
    if (lang !== "*" && note.lang !== lang) {
      continue;
    }
    if (topic !== "*" && note.topic !== topic) {
      continue;
    }
    if (note.score < low || note.score > high) {
      continue;
    }
    result.push(note);
  }
  return result;
}

function renderQuery(store, parts) {
  const validation = validateQuery(parts);
  if (validation[1]) {
    return `ERR ${validation[1]}`;
  }
  const spec = validation[0];
  const notes = selectNotes(store, spec.lang, spec.topic, spec.low, spec.high);
  notes.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return idOrder(left, right);
  });
  const lines = [`OK QUERY ${notes.length}`];
  for (const note of notes) {
    lines.push(note.render());
  }
  lines.push(`END ${notes.length}`);
  return lines.join("\n");
}

module.exports = { validateQuery, selectNotes, renderQuery, idOrder };
