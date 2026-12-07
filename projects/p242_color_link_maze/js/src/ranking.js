"use strict";

const { MAX_COLOR } = require("./parser");

function rank_colors(store, top_k) {
  const board = [];
  for (let color = 1; color <= MAX_COLOR; color += 1) {
    const count = store.color_cells(color).length;
    if (count > 0) {
      board.push([count, color]);
    }
  }
  for (let i = 1; i < board.length; i += 1) {
    const key = board[i];
    let j = i - 1;
    while (j >= 0) {
      const other = board[j];
      const better = other[0] < key[0];
      const tie = other[0] === key[0] && other[1] > key[1];
      if (better || tie) {
        board[j + 1] = other;
        j -= 1;
      } else {
        break;
      }
    }
    board[j + 1] = key;
  }
  let limit = top_k;
  if (limit > board.length) {
    limit = board.length;
  }
  const out = [];
  for (let i = 0; i < limit; i += 1) {
    out.push(board[i][1]);
  }
  return out;
}

function format_top(store, top_k) {
  const picked = rank_colors(store, top_k);
  if (picked.length === 0) {
    return "-";
  }
  return picked.join(",");
}

module.exports = { rank_colors, format_top };
