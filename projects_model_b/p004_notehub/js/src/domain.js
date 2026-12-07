"use strict";
// Notebook entity builders, vocabulary and lifecycle policy.
const LANGS = ["c", "cpp", "js", "py", "go", "rs", "sh"];
const STATUSES = ["active", "archived", "draft"];
const TRANSITIONS = {
  draft: ["active", "archived"],
  active: ["archived"],
  archived: ["draft"],
};

function isText(value, limit = 32) {
  if (!value || value.length > limit) return false;
  return /^[A-Za-z0-9_.:-]+$/.test(value);
}

function isLang(value) {
  return LANGS.includes(value);
}

function isStatus(value) {
  return STATUSES.includes(value);
}

function canTransition(oldStatus, newStatus) {
  return oldStatus === newStatus || TRANSITIONS[oldStatus].includes(newStatus);
}

function createNote(noteId, fields) {
  return {
    id: noteId,
    title: fields.title,
    lang: fields.lang,
    topic: fields.topic,
    score: parseInt(fields.score, 10),
    status: fields.status === undefined ? "draft" : fields.status,
    tag: fields.tag === undefined ? "general" : fields.tag,
    rev: 1,
  };
}

function cloneNote(note) {
  return {
    id: note.id,
    title: note.title,
    lang: note.lang,
    topic: note.topic,
    score: note.score,
    status: note.status,
    tag: note.tag,
    rev: note.rev,
  };
}

function noteLine(note) {
  return `NOTE id=${note.id} title=${note.title} lang=${note.lang} ` +
    `topic=${note.topic} score=${note.score} status=${note.status} ` +
    `tag=${note.tag} rev=${note.rev}`;
}

module.exports = {
  LANGS, STATUSES, TRANSITIONS, isText, isLang, isStatus,
  canTransition, createNote, cloneNote, noteLine,
};
