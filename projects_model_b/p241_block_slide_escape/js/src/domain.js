"use strict";

const EMPTY = "EMPTY";
const BLOCK = "BLOCK";
const PLAYER = "PLAYER";
const EXIT = "EXIT";
const WALL = "WALL";
const ONGOING = "ONGOING";
const ESCAPED = "ESCAPED";
const MIN_SIZE = 3;
const MAX_SIZE = 25;
const MAX_BLOCKS = 120;
const MAX_UNDO = 10;
const MAX_RADIUS = 50;
const MAX_TOP = 20;

const DIRECTIONS = {
  U: [-1, 0], UP: [-1, 0],
  D: [1, 0], DOWN: [1, 0],
  L: [0, -1], LEFT: [0, -1],
  R: [0, 1], RIGHT: [0, 1]
};

class Board {
  constructor(width, height, start, exitPosition) {
    this.width = width;
    this.height = height;
    this.start = [start[0], start[1]];
    this.exit = [exitPosition[0], exitPosition[1]];
    this.player = [start[0], start[1]];
    this.status = ONGOING;
    this.moves = 0;
    this.pushes = 0;
    this.undos = 0;
    this.shifts = 0;
  }

  clone() {
    const copy = new Board(this.width, this.height, this.start, this.exit);
    copy.player = [this.player[0], this.player[1]];
    copy.status = this.status;
    copy.moves = this.moves;
    copy.pushes = this.pushes;
    copy.undos = this.undos;
    copy.shifts = this.shifts;
    return copy;
  }
}

function inBounds(board, row, col) {
  return row >= 0 && row < board.height && col >= 0 && col < board.width;
}

function directionDelta(text) {
  return DIRECTIONS[text.toUpperCase()] || null;
}

function snapToExit(board) {
  board.status = board.player[0] === board.exit[0] && board.player[1] === board.exit[1]
    ? ESCAPED : ONGOING;
}

function metricDistance(board) {
  return Math.abs(board.player[0] - board.exit[0]) +
    Math.abs(board.player[1] - board.exit[1]);
}

function validateCoord(board, row, col) {
  if (!inBounds(board, row, col)) return "BOUNDS";
  if (row === board.start[0] && col === board.start[1]) return "START_OCCUPIED";
  if (row === board.exit[0] && col === board.exit[1]) return "EXIT_OCCUPIED";
  return null;
}

module.exports = {
  EMPTY, BLOCK, PLAYER, EXIT, WALL, ONGOING, ESCAPED,
  MIN_SIZE, MAX_SIZE, MAX_BLOCKS, MAX_UNDO, MAX_RADIUS, MAX_TOP,
  DIRECTIONS, Board, inBounds, directionDelta, snapToExit,
  metricDistance, validateCoord
};
