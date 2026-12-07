"use strict";

const { STATES, pieceScore, pieceState } = require("./domain");

function stateMatches(piece, wanted) {
  if (wanted === "any") return true;
  if (wanted === "placed") return piece.slot > 0;
  return pieceState(piece) === wanted;
}

function filterPieces(registry, cat, state) {
  const selected = [];
  for (const piece of registry.pieces.values()) {
    if (cat !== null && piece.cat !== cat) continue;
    if (state !== null && !stateMatches(piece, state)) continue;
    selected.push(piece);
  }
  selected.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
  return selected;
}

function leaderboardRows(registry, limit) {
  const groups = new Map();
  for (const piece of registry.pieces.values()) {
    let row = groups.get(piece.cat);
    if (row === undefined) {
      row = { cat: piece.cat, pieces: 0, solved: 0, score: 0 };
      groups.set(piece.cat, row);
    }
    row.pieces += 1;
    if (pieceState(piece) === "solved") row.solved += 1;
    row.score += pieceScore(piece);
  }
  const rows = Array.from(groups.values());
  rows.sort((a, b) => {
    if (b.score !== a.score) return b.score - a.score;
    if (b.solved !== a.solved) return b.solved - a.solved;
    return a.cat < b.cat ? -1 : a.cat > b.cat ? 1 : 0;
  });
  return rows.slice(0, limit);
}

function stateNameAllowed(value) {
  return STATES.includes(value) || value === "placed" || value === "any";
}

module.exports = { stateMatches, filterPieces, leaderboardRows, stateNameAllowed };
