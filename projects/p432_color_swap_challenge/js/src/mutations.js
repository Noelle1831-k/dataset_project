"use strict";

const history = require("./history");
const query = require("./query");
const store = require("./store");

function updateStatus(game) {
  if (game.cleared >= game.target) {
    game.status = store.STATUS_WON;
  } else if (game.movesLeft <= 0) {
    game.status = store.STATUS_OVER;
  } else {
    game.status = store.STATUS_READY;
  }
}

function collapseAndRefill(game, marks) {
  for (let i = 0; i < marks.length; i += 1) {
    game.board[marks[i]] = -1;
  }
  for (let c = 0; c < game.w; c += 1) {
    let write = game.h - 1;
    for (let r = game.h - 1; r >= 0; r -= 1) {
      const value = game.board[r * game.w + c];
      if (value >= 0) {
        game.board[write * game.w + c] = value;
        write -= 1;
      }
    }
    for (let r = write; r >= 0; r -= 1) {
      game.board[r * game.w + c] = game.nextColor();
    }
  }
}

function resolveCascades(game) {
  let removed = 0;
  let gained = 0;
  let chain = 0;
  while (chain < 100) {
    const marks = query.markMatches(game.board, game.w, game.h);
    if (marks.length === 0) {
      break;
    }
    chain += 1;
    const count = marks.length;
    removed += count;
    gained += count * 100 * chain;
    collapseAndRefill(game, marks);
  }
  if (chain > 0) {
    game.cleared += removed;
    game.score += gained;
    game.combo = chain;
    if (chain > game.maxCombo) {
      game.maxCombo = chain;
    }
  }
  return { removed, gained, chain };
}

function attemptSwap(game, r1, c1, r2, c2) {
  if (!game.active) {
    return { code: "NOT_INITIALIZED", info: null };
  }
  if (game.status === store.STATUS_WON) {
    return { code: "WON", info: null };
  }
  if (game.status === store.STATUS_OVER) {
    return { code: "GAME_OVER", info: null };
  }
  if (!game.inBounds(r1, c1) || !game.inBounds(r2, c2)) {
    return { code: "OUT_OF_BOUNDS", info: null };
  }
  if (game.get(r1, c1) === game.get(r2, c2)) {
    return { code: "SAME_COLOR", info: null };
  }
  if (Math.abs(r1 - r2) + Math.abs(c1 - c2) !== 1) {
    return { code: "NOT_ADJACENT", info: null };
  }
  const before = game.snapshot();
  const i1 = game.index(r1, c1);
  const i2 = game.index(r2, c2);
  const temp = game.board[i1];
  game.board[i1] = game.board[i2];
  game.board[i2] = temp;
  if (query.markMatches(game.board, game.w, game.h).length === 0) {
    const back = game.board[i1];
    game.board[i1] = game.board[i2];
    game.board[i2] = back;
    return { code: "NO_MATCH", info: null };
  }
  history.pushSnapshot(game, before);
  game.movesLeft -= 1;
  const result = resolveCascades(game);
  updateStatus(game);
  const info = {
    removed: result.removed,
    gained: result.gained,
    chain: result.chain,
    score: game.score,
    moves: game.movesLeft,
    status: game.status,
  };
  return { code: null, info };
}

function paintCell(game, r, c, color) {
  if (!game.active) {
    return "NOT_INITIALIZED";
  }
  if (game.status === store.STATUS_WON) {
    return "WON";
  }
  if (game.status === store.STATUS_OVER) {
    return "GAME_OVER";
  }
  if (!game.inBounds(r, c)) {
    return "OUT_OF_BOUNDS";
  }
  if (color < 0 || color >= game.colors) {
    return "BAD_COLOR";
  }
  history.record(game);
  game.put(r, c, color);
  return null;
}

module.exports = {
  updateStatus, resolveCascades, attemptSwap, paintCell, collapseAndRefill,
};
