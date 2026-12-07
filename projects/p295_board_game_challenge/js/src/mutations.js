"use strict";

const { inBoard, validValue } = require("./parser");

function validatePlace(board, r, c, value) {
  if (!inBoard(board.rows, board.cols, r, c)) {
    return "ERR RANGE";
  }
  if (!validValue(value)) {
    return "ERR RANGE";
  }
  if (board.tok[r][c] !== 0) {
    return "ERR OCCUPIED";
  }
  return null;
}

function doPlace(board, hist, r, c, value) {
  const err = validatePlace(board, r, c, value);
  if (err !== null) {
    return err;
  }
  hist.push(board);
  board.tok[r][c] = value;
  board.placed += 1;
  return "OK PLACE " + r + " " + c + " " + value;
}

function validateMove(board, dr, dc) {
  if (dr < -1 || dr > 1 || dc < -1 || dc > 1) {
    return "ERR STEP";
  }
  if (Math.abs(dr) + Math.abs(dc) !== 1) {
    return "ERR STEP";
  }
  const nr = board.pr + dr;
  const nc = board.pc + dc;
  if (!inBoard(board.rows, board.cols, nr, nc)) {
    return "ERR RANGE";
  }
  return null;
}

function collectToken(board, r, c) {
  if (board.tok[r][c] === 0) {
    return 0;
  }
  const gained = board.tok[r][c];
  board.tok[r][c] = 0;
  board.score += gained;
  board.collected += 1;
  return gained;
}

function doMove(board, hist, dr, dc) {
  const err = validateMove(board, dr, dc);
  if (err !== null) {
    return err;
  }
  const nr = board.pr + dr;
  const nc = board.pc + dc;
  const cost = board.cost[nr][nc];
  if (board.energy < cost) {
    return "ERR ENERGY";
  }
  hist.push(board);
  board.energy -= cost;
  board.turn += 1;
  board.pr = nr;
  board.pc = nc;
  board.vis[nr][nc] = 1;
  collectToken(board, nr, nc);
  return "OK MOVE " + nr + " " + nc + " " + board.energy + " " + board.score;
}

function missionComplete(board) {
  if (board.placed <= 0) {
    return false;
  }
  return board.collected >= board.placed;
}

module.exports = {
  validatePlace,
  doPlace,
  validateMove,
  collectToken,
  doMove,
  missionComplete,
};
