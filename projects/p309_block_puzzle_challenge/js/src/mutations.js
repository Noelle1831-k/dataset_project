"use strict";

const { parseIntStrict } = require("./parser");
const { pieceSpan } = require("./query");
const {
  beginGame,
  offerIndex,
  pieceCells,
  pieceName,
} = require("./store");

function finishGame(state) {
  if (state.active && state.steps > 0) {
    state.leaderboard.push({
      game: state.gameId,
      score: state.score,
      steps: state.steps,
    });
  }
  state.active = false;
}

function cmdInit(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const size = parseIntStrict(args[0]);
  if (size === null) {
    return ["ERR ARGS"];
  }
  if (size < 6 || size > 10) {
    return ["ERR RANGE"];
  }
  if (state.hasGame) {
    finishGame(state);
  }
  beginGame(state, size);
  return ["INIT size=" + state.size + " game=" + state.gameId];
}

function cmdOffer(state, args) {
  if (args.length !== 0) {
    return ["ERR ARGS"];
  }
  if (!state.hasGame || !state.active) {
    return ["ERR NO_GAME"];
  }
  const lines = [];
  for (let slot = 0; slot < 3; slot += 1) {
    const index = offerIndex(state, slot);
    const cells = pieceCells(index);
    const parts = [];
    for (let i = 0; i < cells.length; i += 1) {
      parts.push(cells[i][0] + "," + cells[i][1]);
    }
    lines.push("PIECE " + slot + " " + pieceName(index) + " " + parts.join(";"));
  }
  lines.push("END OFFERS");
  return lines;
}

function clearLines(state) {
  const size = state.size;
  const rowsFull = [];
  for (let r = 0; r < size; r += 1) {
    let filled = true;
    for (let c = 0; c < size; c += 1) {
      if (state.grid[r][c] === 0) {
        filled = false;
        break;
      }
    }
    if (filled) {
      rowsFull.push(r);
    }
  }
  const colsFull = [];
  for (let c = 0; c < size; c += 1) {
    let filled = true;
    for (let r = 0; r < size; r += 1) {
      if (state.grid[r][c] === 0) {
        filled = false;
        break;
      }
    }
    if (filled) {
      colsFull.push(c);
    }
  }
  let removed = 0;
  for (const r of rowsFull) {
    for (let c = 0; c < size; c += 1) {
      if (state.grid[r][c] !== 0) {
        state.grid[r][c] = 0;
        removed += 1;
      }
    }
  }
  for (const c of colsFull) {
    for (let r = 0; r < size; r += 1) {
      if (state.grid[r][c] !== 0) {
        state.grid[r][c] = 0;
        removed += 1;
      }
    }
  }
  return { rowsFull, colsFull, removed };
}

function cmdPlace(state, args, snapshot) {
  if (!state.hasGame || !state.active) {
    return ["ERR NO_GAME"];
  }
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const slot = parseIntStrict(args[0]);
  const row = parseIntStrict(args[1]);
  const col = parseIntStrict(args[2]);
  if (slot === null || row === null || col === null) {
    return ["ERR ARGS"];
  }
  if (slot < 0 || slot >= 3) {
    return ["ERR NO_OFFER"];
  }
  const index = offerIndex(state, slot);
  const cells = pieceCells(index);
  const span = pieceSpan(index);
  if (row < 0 || col < 0 || row + span.height > state.size || col + span.width > state.size) {
    return ["ERR RANGE"];
  }
  for (const cell of cells) {
    if (state.grid[row + cell[0]][col + cell[1]] !== 0) {
      return ["ERR OVERLAP"];
    }
  }
  snapshot(state);
  for (const cell of cells) {
    state.grid[row + cell[0]][col + cell[1]] = 1;
  }
  const cleared = clearLines(state);
  const lines = cleared.rowsFull.length + cleared.colsFull.length;
  const gain = cells.length + lines * (10 * state.size) + lines * lines * 3;
  state.score += gain;
  state.steps += 1;
  state.seqPos += 1;
  const out = [
    "PLACED rows=" + cleared.rowsFull.length + " cols=" + cleared.colsFull.length +
      " gain=" + gain + " score=" + state.score + " steps=" + state.steps,
  ];
  let filled = 0;
  for (let r = 0; r < state.size; r += 1) {
    for (let c = 0; c < state.size; c += 1) {
      if (state.grid[r][c] !== 0) {
        filled += 1;
      }
    }
  }
  if (filled >= state.size * state.size) {
    finishGame(state);
    out.push("GAMEOVER game=" + state.gameId + " score=" + state.score);
  }
  return out;
}

module.exports = { finishGame, cmdInit, cmdOffer, clearLines, cmdPlace };
