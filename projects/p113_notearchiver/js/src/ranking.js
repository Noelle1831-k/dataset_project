"use strict";

// Deterministic multi-key ranking for archived search results.

function comesBefore(left, right) {
  if (left.score > right.score) {
    return true;
  }
  if (left.score < right.score) {
    return false;
  }
  return left.id < right.id;
}

function rankMatches(notes) {
  const ordered = notes.slice();
  let index = 1;
  while (index < ordered.length) {
    const key = ordered[index];
    let position = index - 1;
    while (position >= 0 && comesBefore(key, ordered[position])) {
      ordered[position + 1] = ordered[position];
      position -= 1;
    }
    ordered[position + 1] = key;
    index += 1;
  }
  return ordered;
}

module.exports = { comesBefore, rankMatches };
