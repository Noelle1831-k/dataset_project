"use strict";

const SIZES = [11, 15, 19, 23, 27];
const DELTAS = { N: [-1, 0], S: [1, 0], E: [0, 1], W: [0, -1] };

class Run {
  constructor(runId, level, ticks, moves) {
    this.runId = runId;
    this.level = level;
    this.ticks = ticks;
    this.moves = moves;
  }
}

class Maze {
  constructor(level) {
    this.level = level;
    this.rows = SIZES[level - 1];
    this.cols = this.rows;
    this.grid = [];
    for (let row = 0; row < this.rows; row += 1) {
      this.grid.push(new Array(this.cols).fill("#"));
    }
    this.start = [1, 1];
    this.exit = [this.rows - 2, this.cols - 2];
    this.carve();
  }

  carve() {
    const row = this.start[0];
    const col = this.start[1];
    this.grid[row][col] = ".";
    const stack = [[row, col]];
    const order = [[0, -1], [-1, 0], [0, 1], [1, 0]];
    const rotation = (this.level - 1) % order.length;
    while (stack.length > 0) {
      const current = stack[stack.length - 1];
      let found = null;
      for (let step = 0; step < order.length; step += 1) {
        const delta = order[(step + rotation) % order.length];
        const nr = current[0] + delta[0] * 2;
        const nc = current[1] + delta[1] * 2;
        if (nr <= 0 || nr >= this.rows - 1 || nc <= 0 || nc >= this.cols - 1) {
          continue;
        }
        if (this.grid[nr][nc] !== "#") {
          continue;
        }
        found = [nr, nc, delta[0], delta[1]];
        break;
      }
      if (found === null) {
        stack.pop();
        continue;
      }
      this.grid[current[0] + found[2]][current[1] + found[3]] = ".";
      this.grid[found[0]][found[1]] = ".";
      stack.push([found[0], found[1]]);
    }
    this.grid[this.exit[0]][this.exit[1]] = ".";
  }
}

class Game {
  constructor() {
    this.levels = [];
    for (let level = 1; level <= 5; level += 1) {
      this.levels.push(new Maze(level));
    }
    this.level = 0;
    this.row = 0;
    this.col = 0;
    this.ticks = 0;
    this.moves = 0;
    this.completed = false;
    this.active = false;
    this.runs = [];
    this.history = [];
  }

  maze() {
    if (!this.active) {
      return null;
    }
    return this.levels[this.level - 1];
  }

  cellChar(row, col) {
    const maze = this.maze();
    if (maze === null) {
      return "#";
    }
    if (row === this.row && col === this.col) {
      return "P";
    }
    if (row === maze.exit[0] && col === maze.exit[1]) {
      return "X";
    }
    if (row === maze.start[0] && col === maze.start[1]) {
      return "S";
    }
    return maze.grid[row][col];
  }
}

function snapshot(game) {
  return {
    level: game.level,
    row: game.row,
    col: game.col,
    ticks: game.ticks,
    moves: game.moves,
    completed: game.completed,
    active: game.active,
    runs: game.runs.length,
  };
}

function restore(game, saved) {
  game.level = saved.level;
  game.row = saved.row;
  game.col = saved.col;
  game.ticks = saved.ticks;
  game.moves = saved.moves;
  game.completed = saved.completed;
  game.active = saved.active;
  game.runs.length = saved.runs;
}

module.exports = { SIZES, DELTAS, Run, Maze, Game, snapshot, restore };
