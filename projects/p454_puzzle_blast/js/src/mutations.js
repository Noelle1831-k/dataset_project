"use strict";

const { inBounds } = require("./store");

const EMPTY = -1;

function collectMatches(game) {
  const board = game.board;
  const n = game.n;
  const found = new Set();
  for (let row = 0; row < n; row += 1) {
    let start = 0;
    while (start < n) {
      const value = board[row][start];
      let end = start + 1;
      while (end < n && board[row][end] === value) {
        end += 1;
      }
      if (value !== EMPTY && end - start >= 3) {
        for (let col = start; col < end; col += 1) {
          found.add(row + "," + col);
        }
      }
      start = end;
    }
  }
  for (let col = 0; col < n; col += 1) {
    let start = 0;
    while (start < n) {
      const value = board[start][col];
      let end = start + 1;
      while (end < n && board[end][col] === value) {
        end += 1;
      }
      if (value !== EMPTY && end - start >= 3) {
        for (let row = start; row < end; row += 1) {
          found.add(row + "," + col);
        }
      }
      start = end;
    }
  }
  return found;
}

function nextColor(game) {
  const raw = Math.imul(game.refillState, 1103515245) + 12345;
  game.refillState = raw & 0x7fffffff;
  return (game.refillState >>> 16) % game.colors;
}

function collapseAndRefill(game) {
  const board = game.board;
  const n = game.n;
  for (let col = 0; col < n; col += 1) {
    let write = n - 1;
    for (let row = n - 1; row >= 0; row -= 1) {
      const value = board[row][col];
      if (value !== EMPTY) {
        board[write][col] = value;
        write -= 1;
      }
    }
    for (let row = write; row >= 0; row -= 1) {
      board[row][col] = nextColor(game);
    }
  }
}

function resolveCascades(game) {
  let total = 0;
  let points = 0;
  let combo = 0;
  while (combo < 50) {
    const matches = collectMatches(game);
    if (matches.size === 0) {
      break;
    }
    combo += 1;
    const gain = 10 * matches.size * combo;
    points += gain;
    game.score += gain;
    total += matches.size;
    game.cleared += matches.size;
    for (const key of matches) {
      const parts = key.split(",");
      game.board[Number(parts[0])][Number(parts[1])] = EMPTY;
    }
    collapseAndRefill(game);
  }
  return { combo, blocks: total, points };
}

function applyMove(game, r1, c1, r2, c2) {
  if (game.gameOver) {
    return { code: "ERR GAME_OVER", info: null };
  }
  if (!(inBounds(game, r1, c1) && inBounds(game, r2, c2))) {
    return { code: "ERR BAD_CELL", info: null };
  }
  if (Math.abs(r1 - r2) + Math.abs(c1 - c2) !== 1) {
    return { code: "ERR NOT_ADJ", info: null };
  }
  const board = game.board;
  const first = board[r1][c1];
  board[r1][c1] = board[r2][c2];
  board[r2][c2] = first;
  if (collectMatches(game).size === 0) {
    const second = board[r1][c1];
    board[r1][c1] = board[r2][c2];
    board[r2][c2] = second;
    return { code: "ERR NO_MATCH", info: null };
  }
  const result = resolveCascades(game);
  game.moves -= 1;
  game.movesUsed += 1;
  game.lastCombo = result.combo;
  let levelUp = false;
  if (game.score >= game.target) {
    game.level += 1;
    game.target *= 2;
    game.moves += 20;
    levelUp = true;
  }
  if (game.moves <= 0) {
    game.moves = 0;
    game.gameOver = true;
  }
  result.levelUp = levelUp;
  return { code: "OK", info: result };
}

module.exports = { EMPTY, collectMatches, nextColor, applyMove };
