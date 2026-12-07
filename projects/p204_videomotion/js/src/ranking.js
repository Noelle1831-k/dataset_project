"use strict";

function compareRank(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.start !== right.start) {
    return left.start - right.start;
  }
  if (left.end !== right.end) {
    return left.end - right.end;
  }
  return left.ident - right.ident;
}

function topEvents(store, limit) {
  const ordered = store.allEvents().sort(compareRank);
  const selected = [];
  let index = 0;
  while (index < ordered.length && index < limit) {
    selected.push(ordered[index]);
    index += 1;
  }
  return selected;
}

function rankPosition(store, ident) {
  const ordered = topEvents(store, store.count());
  for (let index = 0; index < ordered.length; index += 1) {
    if (ordered[index].ident === ident) {
      return index + 1;
    }
  }
  return 0;
}

module.exports = { compareRank, topEvents, rankPosition };
