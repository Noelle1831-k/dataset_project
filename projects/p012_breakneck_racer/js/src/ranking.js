"use strict";

function orderKey(rc) {
  return [-rc.progress, rc.damage, rc.cid];
}

function compareCars(a, b) {
  if (a.progress !== b.progress) {
    return b.progress - a.progress;
  }
  if (a.damage !== b.damage) {
    return a.damage - b.damage;
  }
  if (a.cid < b.cid) {
    return -1;
  }
  return a.cid > b.cid ? 1 : 0;
}

function ranked(race) {
  const board = race.cars.slice();
  board.sort(compareCars);
  return board;
}

function topK(race, k) {
  const board = ranked(race);
  let limit = k;
  if (limit > board.length) {
    limit = board.length;
  }
  if (limit < 1) {
    limit = 1;
  }
  return board.slice(0, limit);
}

function leaderPair(race) {
  const board = ranked(race);
  if (board.length === 0) {
    return [null, 0];
  }
  const first = board[0];
  return [first.cid, first.progress];
}

function formatBoard(board) {
  const parts = [];
  for (const rc of board) {
    parts.push(`${rc.cid}:${rc.progress}:${rc.damage}`);
  }
  return parts.join(" ");
}

module.exports = { orderKey, compareCars, ranked, topK, leaderPair, formatBoard };
