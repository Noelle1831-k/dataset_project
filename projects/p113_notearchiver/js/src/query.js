"use strict";

// Filtering predicates for archived note retrieval.

function noteMatches(note, tag, minScore) {
  if (!note.archived) {
    return false;
  }
  if (note.score < minScore) {
    return false;
  }
  return note.tags.includes(tag);
}

function searchArchived(state, tag, minScore) {
  const matches = [];
  for (const note of state.notes) {
    if (noteMatches(note, tag, minScore)) {
      matches.push(note);
    }
  }
  return matches;
}

function countArchived(state, notebook) {
  let total = 0;
  for (const note of state.notes) {
    if (note.notebook !== notebook) {
      continue;
    }
    if (note.archived) {
      total += 1;
    }
  }
  return total;
}

function countActive(state, notebook) {
  let total = 0;
  for (const note of state.notes) {
    if (note.notebook !== notebook) {
      continue;
    }
    if (!note.archived) {
      total += 1;
    }
  }
  return total;
}

module.exports = { noteMatches, searchArchived, countArchived, countActive };
