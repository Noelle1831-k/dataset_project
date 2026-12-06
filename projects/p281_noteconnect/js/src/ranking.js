"use strict";

function noteKey(note) {
  return [-note.score, -note.nbrs.length, note.id];
}

function compareNotes(left, right) {
  const one = noteKey(left);
  const two = noteKey(right);
  for (let index = 0; index < 3; index += 1) {
    if (one[index] < two[index]) {
      return -1;
    }
    if (one[index] > two[index]) {
      return 1;
    }
  }
  return 0;
}

function sortNotes(notes) {
  const ordered = notes.slice();
  for (let index = 1; index < ordered.length; index += 1) {
    const current = ordered[index];
    let cursor = index;
    while (cursor > 0 && compareNotes(current, ordered[cursor - 1]) < 0) {
      ordered[cursor] = ordered[cursor - 1];
      cursor -= 1;
    }
    ordered[cursor] = current;
  }
  return ordered;
}

function topK(notes, limit) {
  const ordered = sortNotes(notes);
  if (limit <= 0 || ordered.length === 0) {
    return [];
  }
  return ordered.slice(0, limit);
}

module.exports = { noteKey, compareNotes, sortNotes, topK };
