"use strict";

const base = require("./store");
const { SIZE, CELLS, countConflicts, filledCount } = base;

function buildPeers() {
  const peers = [];
  for (let idx = 0; idx < CELLS; idx += 1) {
    const row = Math.floor(idx / SIZE);
    const col = idx % SIZE;
    const found = new Set();
    for (let other = 0; other < SIZE; other += 1) {
      found.add(row * SIZE + other);
      found.add(other * SIZE + col);
    }
    const boxRow = Math.floor(row / 3) * 3;
    const boxCol = Math.floor(col / 3) * 3;
    for (let dr = 0; dr < 3; dr += 1) {
      for (let dc = 0; dc < 3; dc += 1) {
        found.add((boxRow + dr) * SIZE + boxCol + dc);
      }
    }
    found.delete(idx);
    peers.push(Array.from(found).sort((left, right) => left - right));
  }
  return peers;
}

const PEERS = buildPeers();

function peerValues(cells, idx) {
  const used = [];
  for (const other of PEERS[idx]) {
    const value = cells[other];
    if (value !== 0) {
      used.push(value);
    }
  }
  return used;
}

function candidateValues(cells, idx) {
  const used = peerValues(cells, idx);
  const values = [];
  for (let symbol = 1; symbol <= 9; symbol += 1) {
    let legal = true;
    for (const other of used) {
      if (other === symbol) {
        legal = false;
        break;
      }
    }
    if (legal) {
      values.push(symbol);
    }
  }
  return values;
}

function hasConflict(cells, idx, symbol) {
  for (const other of PEERS[idx]) {
    if (cells[other] === symbol) {
      return true;
    }
  }
  return false;
}

function candidateTotal(board) {
  let total = 0;
  for (let idx = 0; idx < CELLS; idx += 1) {
    if (board.cells[idx] === 0) {
      total += candidateValues(board.cells, idx).length;
    }
  }
  return total;
}

function checkStatus(board) {
  const conflicts = countConflicts(board.cells);
  const empties = CELLS - filledCount(board);
  if (conflicts > 0) {
    return `CHECK invalid empties=${empties} conflicts=${conflicts}`;
  }
  if (empties === 0) {
    return "CHECK ok complete";
  }
  return `CHECK incomplete empties=${empties} conflicts=0`;
}

function isComplete(board) {
  return filledCount(board) === CELLS && countConflicts(board.cells) === 0;
}

module.exports = {
  PEERS,
  peerValues,
  candidateValues,
  hasConflict,
  candidateTotal,
  checkStatus,
  isComplete,
};
