"use strict";

const parser = require("./parser");

class Store {
  constructor() {
    this.reset(0);
  }

  reset(nPlayers) {
    const size = parser.BOARD_SIZE;
    this.nPlayers = nPlayers;
    this.grid = [];
    this.owners = [];
    for (let r = 0; r < size; r += 1) {
      const row = [];
      const ownerRow = [];
      for (let c = 0; c < size; c += 1) {
        row.push(".");
        ownerRow.push(0);
      }
      this.grid.push(row);
      this.owners.push(ownerRow);
    }
    this.scores = new Array(nPlayers + 1).fill(0);
    this.counts = new Array(nPlayers + 1).fill(0);
    this.played = 0;
    this.undone = 0;
    this.history = [];
  }

  inRange(r, c) {
    const size = parser.BOARD_SIZE;
    return r >= 0 && r < size && c >= 0 && c < size;
  }

  cell(r, c) {
    return this.grid[r][c];
  }

  owner(r, c) {
    return this.owners[r][c];
  }

  validPid(pid) {
    return pid !== null && pid >= 1 && pid <= this.nPlayers;
  }

  setCell(r, c, tile, pid) {
    this.grid[r][c] = tile;
    this.owners[r][c] = pid;
  }

  clearCell(r, c) {
    this.grid[r][c] = ".";
    this.owners[r][c] = 0;
  }

  bump(pid, delta) {
    this.scores[pid] += delta;
  }

  totalTiles() {
    let total = 0;
    for (let pid = 1; pid <= this.nPlayers; pid += 1) {
      total += this.counts[pid];
    }
    return total;
  }

  bestScore() {
    let best = 0;
    for (let pid = 1; pid <= this.nPlayers; pid += 1) {
      if (this.scores[pid] > best) {
        best = this.scores[pid];
      }
    }
    return best;
  }

  scoreSum() {
    let total = 0;
    for (let pid = 1; pid <= this.nPlayers; pid += 1) {
      total += this.scores[pid];
    }
    return total;
  }

  cmdInit(args) {
    if (args.length !== 1) {
      return "ERR BAD_ARGS";
    }
    const count = parser.parseInteger(args[0]);
    if (count === null) {
      return "ERR BAD_ARGS";
    }
    if (count < 1 || count > 6) {
      return "ERR BAD_NUM";
    }
    this.reset(count);
    return "OK";
  }

  cellsOf(pid) {
    const cells = [];
    for (let r = 0; r < parser.BOARD_SIZE; r += 1) {
      for (let c = 0; c < parser.BOARD_SIZE; c += 1) {
        if (this.owners[r][c] === pid) {
          cells.push([r, c, this.grid[r][c]]);
        }
      }
    }
    return cells;
  }
}

module.exports = { Store };
