"use strict";

const MIN_ID = 1;
const MAX_ID = 99999999;
const MIN_PRIORITY = 0;
const MAX_PRIORITY = 100;
const MIN_STEPS = 1;
const MAX_STEPS = 1000;
const MAX_NOTEBOOK = 16;
const MAX_TITLE = 24;
const MAX_BODY = 40;
const SORTS = ["id", "priority", "title"];

function noteFieldsOk(notebook, title, body, priority) {
  return notebook.length <= MAX_NOTEBOOK &&
    title.length <= MAX_TITLE &&
    body.length <= MAX_BODY &&
    priority >= MIN_PRIORITY && priority <= MAX_PRIORITY;
}

function makeNote(noteId, notebook, title, body, priority) {
  if (!Number.isInteger(noteId) || noteId < MIN_ID || noteId > MAX_ID) {
    return null;
  }
  if (notebook === "*" || !noteFieldsOk(notebook, title, body, priority)) {
    return null;
  }
  return { id: noteId, notebook, title, body, priority, rev: 1 };
}

function editedNote(previous, title, body, priority) {
  if (!noteFieldsOk(previous.notebook, title, body, priority)) {
    return null;
  }
  return {
    id: previous.id,
    notebook: previous.notebook,
    title,
    body,
    priority,
    rev: previous.rev + 1,
  };
}

function cipherBody(body) {
  let rendered = "";
  for (let index = 0; index < body.length; index += 1) {
    const ch = body[index];
    const code = body.charCodeAt(index);
    if (ch >= "a" && ch <= "z") {
      rendered += String.fromCharCode(((code - 97 + 13) % 26) + 97);
    } else if (ch >= "A" && ch <= "Z") {
      rendered += String.fromCharCode(((code - 65 + 13) % 26) + 65);
    } else if (ch >= "0" && ch <= "9") {
      rendered += String.fromCharCode(((code - 48 + 5) % 10) + 48);
    } else {
      rendered += ch;
    }
  }
  return rendered;
}

function cipherChecksum(body) {
  let total = 0;
  const rendered = cipherBody(body);
  for (let index = 0; index < rendered.length; index += 1) {
    total += rendered.charCodeAt(index);
  }
  return total;
}

module.exports = {
  MIN_ID, MAX_ID, MIN_PRIORITY, MAX_PRIORITY, MIN_STEPS, MAX_STEPS,
  MAX_NOTEBOOK, MAX_TITLE, MAX_BODY, SORTS,
  noteFieldsOk, makeNote, editedNote, cipherBody, cipherChecksum,
};
