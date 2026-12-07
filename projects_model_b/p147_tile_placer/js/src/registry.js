"use strict";

const { LexError } = require("./lexer");
const { createPlayer, inBounds } = require("./domain");

function clonePlayer(state) {
  return {
    pid: state.pid,
    score: state.score,
    placements: state.placements,
    best: state.best,
    tiles: Object.assign({}, state.tiles),
  };
}

function createRegistry() {
  const registry = {
    initialized: false,
    rows: 0,
    cols: 0,
    playerCount: 0,
    target: 0,
    turn: 1,
    cells: new Map(),
    players: {},
    placements: 0,
    removals: 0,
    rollbacks: 0,
    tileCounts: {},

    initialize(rows, cols, players, target) {
      this.initialized = true;
      this.rows = rows;
      this.cols = cols;
      this.playerCount = players;
      this.target = target;
      this.turn = 1;
      this.cells = new Map();
      this.players = {};
      for (let pid = 1; pid <= players; pid += 1) {
        this.players[pid] = createPlayer(pid);
      }
      this.placements = 0;
      this.removals = 0;
      this.rollbacks = 0;
      this.tileCounts = {};
    },

    ensureReady() {
      if (!this.initialized) {
        throw new LexError("NOINIT");
      }
    },

    player(pid) {
      return this.players[pid];
    },

    cell(row, col) {
      return this.cells.get(`${row},${col}`) || null;
    },

    filled() {
      return this.cells.size;
    },

    adjacent(row, col) {
      const found = [];
      const steps = [[-1, 0], [0, 1], [1, 0], [0, -1]];
      for (const step of steps) {
        const item = this.cell(row + step[0], col + step[1]);
        if (item !== null) {
          found.push(item);
        }
      }
      return found;
    },

    runLength(row, col, dr, dc, tile) {
      let total = 0;
      let curRow = row + dr;
      let curCol = col + dc;
      while (inBounds(curRow, curCol, this.rows, this.cols)) {
        const item = this.cell(curRow, curCol);
        if (item === null || item.tile !== tile) {
          break;
        }
        total += 1;
        curRow += dr;
        curCol += dc;
      }
      return total;
    },

    addPlacement(placement) {
      this.cells.set(`${placement.row},${placement.col}`, placement);
      const state = this.players[placement.player];
      state.score += placement.points;
      state.placements += 1;
      state.best = Math.max(state.best, placement.points);
      state.tiles[placement.tile] = (state.tiles[placement.tile] || 0) + 1;
      this.placements += 1;
      this.tileCounts[placement.tile] = (this.tileCounts[placement.tile] || 0) + 1;
    },

    dropPlacement(row, col) {
      const placement = this.cells.get(`${row},${col}`);
      this.cells.delete(`${row},${col}`);
      const state = this.players[placement.player];
      state.score -= placement.points;
      state.placements -= 1;
      state.tiles[placement.tile] -= 1;
      if (state.tiles[placement.tile] === 0) {
        delete state.tiles[placement.tile];
      }
      this.removals += 1;
      this.tileCounts[placement.tile] -= 1;
      if (this.tileCounts[placement.tile] === 0) {
        delete this.tileCounts[placement.tile];
      }
      return placement;
    },

    snapshot() {
      const players = {};
      for (const pid of Object.keys(this.players)) {
        players[pid] = clonePlayer(this.players[pid]);
      }
      return {
        cells: new Map(this.cells),
        players,
        placements: this.placements,
        removals: this.removals,
        rollbacks: this.rollbacks,
        turn: this.turn,
        tileCounts: Object.assign({}, this.tileCounts),
      };
    },

    restore(image) {
      this.cells = new Map(image.cells);
      this.players = image.players;
      this.placements = image.placements;
      this.removals = image.removals;
      this.rollbacks = image.rollbacks;
      this.turn = image.turn;
      this.tileCounts = Object.assign({}, image.tileCounts);
    },
  };
  return registry;
}

module.exports = { createRegistry, clonePlayer };
