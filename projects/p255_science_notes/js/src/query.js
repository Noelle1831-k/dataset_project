const { formatNote } = require("./store");

function findNotes(store, tag) {
  const matches = [];
  for (const note of Object.values(store.notes)) {
    if (note.tag === tag) {
      matches.push(note);
    }
  }
  matches.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return matches;
}

function notesInBook(store, bookId) {
  const result = [];
  for (const note of Object.values(store.notes)) {
    if (note.book === bookId) {
      result.push(note);
    }
  }
  result.sort((left, right) => right.score - left.score || (left.id < right.id ? -1 : 1));
  return result;
}

function renderNotes(notes, limit = null) {
  const lines = [];
  let count = 0;
  for (const note of notes) {
    if (limit !== null && count >= limit) {
      break;
    }
    lines.push(formatNote(note));
    count += 1;
  }
  lines.push("END " + count);
  return lines.join("\n");
}

module.exports = { findNotes, notesInBook, renderNotes };
