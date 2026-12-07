"use strict";

// Filtering predicates, ordered scans and tag tallies shared by rank/stats.

function matchTag(note, tag) {
  if (tag === "*") {
    return true;
  }
  return note.tag === tag;
}

function filterNotes(st, tag) {
  const picked = [];
  for (const nid of Object.keys(st.notes)) {
    const note = st.notes[nid];
    if (matchTag(note, tag)) {
      picked.push(note);
    }
  }
  picked.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return picked;
}

function liveNotes(st) {
  return filterNotes(st, "*");
}

function tagCounts(st) {
  const counts = {};
  for (const nid of Object.keys(st.notes)) {
    const tag = st.notes[nid].tag;
    counts[tag] = (counts[tag] || 0) + 1;
  }
  return counts;
}

function revisionValues(st) {
  const values = Object.keys(st.notes).map((nid) => st.notes[nid].rev);
  values.sort((left, right) => left - right);
  return values;
}

function pendingForDevice(st, cursor) {
  const ready = [];
  for (const nid of Object.keys(st.notes)) {
    const note = st.notes[nid];
    if (note.modSeq > cursor) {
      ready.push(note);
    }
  }
  ready.sort((left, right) => {
    if (left.modSeq !== right.modSeq) {
      return left.modSeq - right.modSeq;
    }
    return left.id < right.id ? -1 : left.id > right.id ? 1 : 0;
  });
  return ready;
}

module.exports = {
  matchTag,
  filterNotes,
  liveNotes,
  tagCounts,
  revisionValues,
  pendingForDevice,
};
