"use strict";

function collect(store) {
  const ordered = [];
  for (const ident of store.ids()) {
    const session = store.get(ident);
    if (session !== undefined) {
      ordered.push(session);
    }
  }
  return ordered;
}

function lookup(store, ident) {
  if (ident <= 0) {
    return null;
  }
  const session = store.get(ident);
  return session === undefined ? null : session;
}

function noteCount(session) {
  if (session === null) {
    return 0;
  }
  return session.size();
}

function distinctCount(notes) {
  const seen = new Array(12).fill(false);
  let total = 0;
  if (notes.length === 0) {
    return 0;
  }
  for (const pitch of notes) {
    if (pitch < 0 || pitch > 11) {
      continue;
    }
    if (!seen[pitch]) {
      seen[pitch] = true;
      total += 1;
    }
  }
  return total;
}

function occurrences(notes, pitch) {
  let total = 0;
  for (const note of notes) {
    if (note === pitch) {
      total += 1;
    }
  }
  return total;
}

module.exports = { collect, lookup, noteCount, distinctCount, occurrences };
