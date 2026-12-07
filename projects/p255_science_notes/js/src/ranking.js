function compareRank(left, right) {
  if (left.score > right.score) {
    return -1;
  }
  if (left.score < right.score) {
    return 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function insertRanked(ranked, note) {
  let position = 0;
  while (position < ranked.length) {
    if (compareRank(note, ranked[position]) < 0) {
      break;
    }
    position += 1;
  }
  ranked.splice(position, 0, note);
}

function rankNotes(store) {
  const ranked = [];
  for (const note of Object.values(store.notes)) {
    insertRanked(ranked, note);
  }
  return ranked;
}

function topNotes(store, count) {
  const ranked = rankNotes(store);
  if (count >= ranked.length) {
    return ranked;
  }
  return ranked.slice(0, count);
}

module.exports = { compareRank, insertRanked, rankNotes, topNotes };
