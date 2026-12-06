"use strict";

const parser = require("./parser");

class State {
  constructor() {
    this.active = false;
    this.width = 0;
    this.height = 0;
    this.start = [0, 0];
    this.goal = [0, 0];
    this.pos = [0, 0];
    this.walls = [];
    this.arrows = [];
    this.arrowCount = 0;
    this.wallCount = 0;
    this.moves = 0;
    this.won = false;
    this.history = [];
    this.commands = 0;
    this.valid = 0;
    this.errors = 0;
    this.levels = 0;
    this.places = 0;
    this.rotates = 0;
    this.steps = 0;
    this.undos = 0;
    this.wins = 0;
  }

  reset(width, height, sx, sy, gx, gy, wallPairs) {
    this.active = true;
    this.width = width;
    this.height = height;
    this.start = [sx, sy];
    this.goal = [gx, gy];
    this.pos = [sx, sy];
    this.walls = Array.from({ length: height }, () => Array(width).fill(false));
    this.arrows = Array.from({ length: height }, () => Array(width).fill(null));
    this.arrowCount = 0;
    this.wallCount = wallPairs.length;
    this.moves = 0;
    this.won = false;
    this.history = [];
    for (const pair of wallPairs) {
      this.walls[pair[1]][pair[0]] = true;
    }
  }

  inBounds(x, y) {
    return x >= 0 && x < this.width && y >= 0 && y < this.height;
  }

  wallAt(x, y) {
    if (!this.inBounds(x, y)) {
      return true;
    }
    return this.walls[y][x];
  }

  arrowAt(x, y) {
    if (!this.inBounds(x, y)) {
      return null;
    }
    return this.arrows[y][x];
  }

  setArrow(x, y, direction) {
    if (!this.inBounds(x, y)) {
      return;
    }
    const old = this.arrows[y][x];
    if (old !== null && direction === null) {
      this.arrowCount -= 1;
    } else if (old === null && direction !== null) {
      this.arrowCount += 1;
    }
    this.arrows[y][x] = direction;
  }

  isGoal(x, y) {
    return x === this.goal[0] && y === this.goal[1];
  }

  coordInside(x, y) {
    return parser.inBounds(this.width, this.height, x, y);
  }
}

module.exports = { State };
