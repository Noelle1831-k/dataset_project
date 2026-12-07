"use strict";

function filterNotes(notes, notebook, minPriority) {
  return notes.filter((note) => {
    if (notebook !== "*" && note.notebook !== notebook) {
      return false;
    }
    return note.priority >= minPriority;
  });
}

function compareTitle(left, right) {
  if (left.title < right.title) {
    return -1;
  }
  if (left.title > right.title) {
    return 1;
  }
  return left.id - right.id;
}

function comparePriority(left, right) {
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  return left.id - right.id;
}

function sortNotes(notes, order) {
  const copy = notes.slice();
  if (order === "id") {
    return copy.sort((left, right) => left.id - right.id);
  }
  if (order === "priority") {
    return copy.sort(comparePriority);
  }
  return copy.sort(compareTitle);
}

function rankNotes(notes, limit) {
  const ranked = notes.slice().sort((left, right) => {
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    const titleOrder = compareTitle(left, right);
    if (titleOrder !== 0) {
      return titleOrder;
    }
    return left.id - right.id;
  });
  return ranked.slice(0, limit);
}

function bestByNotebook(notes, notebook) {
  const candidates = filterNotes(notes, notebook, 0);
  if (!candidates.length) {
    return undefined;
  }
  return sortNotes(candidates, "priority")[0];
}

function rangeScan(notes, lowPriority, highPriority) {
  if (lowPriority > highPriority) {
    return [];
  }
  return notes.filter((note) =>
    note.priority >= lowPriority && note.priority <= highPriority);
}

module.exports = { filterNotes, sortNotes, rankNotes, bestByNotebook, rangeScan };
