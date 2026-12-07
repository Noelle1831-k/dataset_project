/* Predicate scans, stable sorting and owner leaderboards. */
const { isActive } = require("./domain");

function keyOf(note, sortKey) {
  if (sortKey === "id") return note.noteId;
  if (sortKey === "version") return note.version;
  return note.words;
}

function compareNotes(left, right, sortKey, order) {
  const direction = order === "asc" ? 1 : -1;
  const a = keyOf(left, sortKey);
  const b = keyOf(right, sortKey);
  if (a !== b) return (a < b ? -1 : 1) * direction;
  if (sortKey === "id") return 0;
  if (left.noteId < right.noteId) return -1;
  return left.noteId > right.noteId ? 1 : 0;
}

function filterNotes(notes, owner = null, tag = null, minWords = null,
                     sortKey = "words", order = "desc", top = null) {
  const selected = notes.filter((note) => {
    if (!isActive(note)) return false;
    if (owner !== null && note.owner !== owner) return false;
    if (tag !== null && note.tag !== tag) return false;
    if (minWords !== null && note.words < minWords) return false;
    return true;
  });
  selected.sort((left, right) => compareNotes(left, right, sortKey, order));
  return top === null ? selected : selected.slice(0, top);
}

function ownerLeaderboard(notes, top = null) {
  const totals = new Map();
  for (const note of notes) {
    if (!isActive(note)) continue;
    if (!totals.has(note.owner)) {
      totals.set(note.owner, { owner: note.owner, notes: 0, words: 0 });
    }
    const row = totals.get(note.owner);
    row.notes += 1;
    row.words += note.words;
  }
  const rows = Array.from(totals.values());
  rows.sort((left, right) => {
    if (left.words !== right.words) return right.words - left.words;
    if (left.notes !== right.notes) return right.notes - left.notes;
    if (left.owner < right.owner) return -1;
    return left.owner > right.owner ? 1 : 0;
  });
  return top === null ? rows : rows.slice(0, top);
}

module.exports = { keyOf, compareNotes, filterNotes, ownerLeaderboard };
