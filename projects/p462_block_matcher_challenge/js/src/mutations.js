"use strict";

const history = require("./history");
const store = require("./store");

const MAX_CASCADES = 64;

function adjacent(r1, c1, r2, c2) {
  return Math.abs(r1 - r2) + Math.abs(c1 - c2) === 1;
}

function detectMatches(game) {
  const marks = [];
  for (let r = 0; r < game.rows; r += 1) {
    const row = [];
    for (let c = 0; c < game.cols; c += 1) {
      row.push(false);
    }
    marks.push(row);
  }
  for (let r = 0; r < game.rows; r += 1) {
    let c = 0;
    while (c < game.cols) {
      const start = c;
      const color = store.getCell(game, r, c);
      while (c + 1 < game.cols && store.getCell(game, r, c + 1) === color) {
        c += 1;
      }
      if (c - start + 1 >= 3) {
        for (let k = start; k <= c; k += 1) {
          marks[r][k] = true;
        }
      }
      c += 1;
    }
  }
  for (let c = 0; c < game.cols; c += 1) {
    let r = 0;
    while (r < game.rows) {
      const start = r;
      const color = store.getCell(game, r, c);
      while (r + 1 < game.rows && store.getCell(game, r + 1, c) === color) {
        r += 1;
      }
      if (r - start + 1 >= 3) {
        for (let k = start; k <= r; k += 1) {
          marks[k][c] = true;
        }
      }
      r += 1;
    }
  }
  let count = 0;
  for (let r = 0; r < game.rows; r += 1) {
    for (let c = 0; c < game.cols; c += 1) {
      if (marks[r][c]) {
        count += 1;
      }
    }
  }
  return { marks, count };
}

function removeMarked(game, marks, count) {
  for (let r = 0; r < game.rows; r += 1) {
    for (let c = 0; c < game.cols; c += 1) {
      if (marks[r][c]) {
        const color = store.getCell(game, r, c);
        game.colorCounts[color] += 1;
        game.totalCleared += 1;
        store.setCell(game, r, c, -1);
      }
    }
  }
  return count;
}

function collapseAndFill(game) {
  for (let c = 0; c < game.cols; c += 1) {
    let writeRow = game.rows - 1;
    for (let readRow = game.rows - 1; readRow >= 0; readRow -= 1) {
      const color = store.getCell(game, readRow, c);
      if (color >= 0) {
        if (writeRow !== readRow) {
          store.setCell(game, writeRow, c, color);
          store.setCell(game, readRow, c, -1);
        }
        writeRow -= 1;
      }
    }
    for (let r = writeRow; r >= 0; r -= 1) {
      game.fillId += 1;
      const color = (game.seed + 7 * game.fillId + 3 * r +
        5 * c + 2 * game.level) % store.COLOR_COUNT;
      store.setCell(game, r, c, color);
    }
  }
}

function resolve(game, moveNo) {
  let combo = 0;
  let totalGain = 0;
  let totalRemoved = 0;
  while (combo < MAX_CASCADES) {
    const detected = detectMatches(game);
    if (detected.count === 0) {
      break;
    }
    combo += 1;
    const removed = removeMarked(game, detected.marks, detected.count);
    const gain = removed * 10 * combo;
    game.score += gain;
    game.maxCombo = Math.max(game.maxCombo, combo);
    totalGain += gain;
    totalRemoved += removed;
    history.recordCascade(game, moveNo, combo, removed, gain);
    collapseAndFill(game);
  }
  return { gain: totalGain, removed: totalRemoved, combo };
}

function applySwap(game, r1, c1, r2, c2) {
  if (!store.isActive(game)) {
    return { code: "ERR GAME_OVER", data: null };
  }
  if (!store.inBounds(game, r1, c1) || !store.inBounds(game, r2, c2)) {
    return { code: "ERR BOUNDS", data: null };
  }
  if (!adjacent(r1, c1, r2, c2)) {
    return { code: "ERR NOT_ADJACENT", data: null };
  }
  history.pushSnapshot(game);
  const first = store.getCell(game, r1, c1);
  const second = store.getCell(game, r2, c2);
  store.setCell(game, r1, c1, second);
  store.setCell(game, r2, c2, first);
  const detected = detectMatches(game);
  if (detected.count === 0) {
    store.setCell(game, r1, c1, first);
    store.setCell(game, r2, c2, second);
    history.discardLast(game);
    game.invalidSwaps += 1;
    return { code: "ERR NO_MATCH", data: null };
  }
  game.moves -= 1;
  game.validSwaps += 1;
  const result = resolve(game, game.validSwaps);
  if (game.score >= game.target) {
    game.status = "WON";
  } else if (game.moves <= 0) {
    game.status = "LOST";
  }
  const data = {
    gain: result.gain,
    score: game.score,
    moves: game.moves,
    combo: result.combo,
    cleared: result.removed
  };
  return { code: "OK", data };
}

module.exports = {
  adjacent,
  detectMatches,
  collapseAndFill,
  resolve,
  applySwap
};
