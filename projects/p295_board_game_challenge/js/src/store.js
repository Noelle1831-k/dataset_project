"use strict";

function createBoard() {
  return {
    rows: 0,
    cols: 0,
    scenario: 0,
    cost: [],
    tok: [],
    vis: [],
    pr: 0,
    pc: 0,
    energy: 0,
    turn: 0,
    score: 0,
    placed: 0,
    collected: 0,
    undos: 0,
  };
}

function isActive(board) {
  return board.rows > 0 && board.cols > 0;
}

function cellCount(board) {
  return board.rows * board.cols;
}

function cellCost(r, c, scenario) {
  const seed = r * 7 + c * 11 + scenario * 13;
  return (seed % 9) + 1;
}

function startEnergy(scenario) {
  return 100 + scenario * 10;
}

function initBoard(board, scenario, rows, cols) {
  board.rows = rows;
  board.cols = cols;
  board.scenario = scenario;
  board.cost = [];
  board.tok = [];
  board.vis = [];
  for (let r = 0; r < rows; r += 1) {
    const costRow = [];
    const tokRow = [];
    const visRow = [];
    for (let c = 0; c < cols; c += 1) {
      costRow.push(cellCost(r, c, scenario));
      tokRow.push(0);
      visRow.push(0);
    }
    board.cost.push(costRow);
    board.tok.push(tokRow);
    board.vis.push(visRow);
  }
  board.pr = 0;
  board.pc = 0;
  board.energy = startEnergy(scenario);
  board.turn = 0;
  board.score = 0;
  board.placed = 0;
  board.collected = 0;
  board.undos = 0;
  board.vis[0][0] = 1;
  return board;
}

function cloneState(board) {
  return {
    rows: board.rows,
    cols: board.cols,
    scenario: board.scenario,
    cost: board.cost.map((row) => row.slice()),
    tok: board.tok.map((row) => row.slice()),
    vis: board.vis.map((row) => row.slice()),
    pr: board.pr,
    pc: board.pc,
    energy: board.energy,
    turn: board.turn,
    score: board.score,
    placed: board.placed,
    collected: board.collected,
    undos: board.undos,
  };
}

function restoreState(board, snap) {
  board.rows = snap.rows;
  board.cols = snap.cols;
  board.scenario = snap.scenario;
  board.cost = snap.cost.map((row) => row.slice());
  board.tok = snap.tok.map((row) => row.slice());
  board.vis = snap.vis.map((row) => row.slice());
  board.pr = snap.pr;
  board.pc = snap.pc;
  board.energy = snap.energy;
  board.turn = snap.turn;
  board.score = snap.score;
  board.placed = snap.placed;
  board.collected = snap.collected;
  board.undos = snap.undos;
  return board;
}

function visitedCount(board) {
  let total = 0;
  for (let r = 0; r < board.rows; r += 1) {
    for (let c = 0; c < board.cols; c += 1) {
      if (board.vis[r][c] !== 0) {
        total += 1;
      }
    }
  }
  return total;
}

function totalCost(board) {
  let total = 0;
  for (let r = 0; r < board.rows; r += 1) {
    for (let c = 0; c < board.cols; c += 1) {
      total += board.cost[r][c];
    }
  }
  return total;
}

function maxCost(board) {
  let best = 0;
  for (let r = 0; r < board.rows; r += 1) {
    for (let c = 0; c < board.cols; c += 1) {
      if (board.cost[r][c] > best) {
        best = board.cost[r][c];
      }
    }
  }
  return best;
}

module.exports = {
  createBoard,
  isActive,
  cellCount,
  cellCost,
  startEnergy,
  initBoard,
  cloneState,
  restoreState,
  visitedCount,
  totalCost,
  maxCost,
};
