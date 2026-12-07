"use strict";

const { OPEN, STAR, EXIT, WALL, parseIntToken, parseDir, parseCellType } = require("./parser");
const { MAX_DIM } = require("./store");

const STAR_POINTS = 10;
const BONUS_BASE = 100;
const BONUS_STEP = 2;

function cmdInit(game, history, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const rows = parseIntToken(args[0]);
  const cols = parseIntToken(args[1]);
  if (rows === null || cols === null) {
    return "ERR ARGS";
  }
  if (rows < 1 || cols < 1 || rows > MAX_DIM || cols > MAX_DIM) {
    return "ERR RANGE";
  }
  game.inited = true;
  game.level = 1;
  game.score = 0;
  game.totTicks = 0;
  game.totMoves = 0;
  game.totBlocked = 0;
  game.totStars = 0;
  game.resetLevel(rows, cols);
  history.clear();
  return "INIT " + rows + " " + cols + " " + (rows - 1) + " " + (cols - 1);
}

function cmdSet(game, args) {
  if (args.length !== 3) {
    return "ERR ARGS";
  }
  const r = parseIntToken(args[0]);
  const c = parseIntToken(args[1]);
  if (r === null || c === null) {
    return "ERR ARGS";
  }
  const kind = parseCellType(args[2]);
  if (kind === null) {
    return "ERR TYPE";
  }
  if (r < 0 || c < 0 || r >= game.rows || c >= game.cols) {
    return "ERR RANGE";
  }
  game.put(r, c, kind);
  return "OK " + r + " " + c + " " + kind;
}

function moveBlocked(game, nr, nc) {
  if (nr < 0 || nc < 0 || nr >= game.rows || nc >= game.cols) {
    return true;
  }
  return game.cell(nr, nc) === WALL;
}

function cmdMove(game, history, args) {
  if (game.completed) {
    return "ERR STATE";
  }
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const step = parseDir(args[0]);
  if (step === null) {
    return "ERR DIR";
  }
  const nr = game.pr + step[0];
  const nc = game.pc + step[1];
  game.ticks += 1;
  game.totTicks += 1;
  if (moveBlocked(game, nr, nc)) {
    game.blocked += 1;
    game.totBlocked += 1;
    history.record(game);
    return "BLOCKED " + game.blocked;
  }
  const prior = game.cell(nr, nc);
  history.record(game, nr, nc, prior);
  game.pr = nr;
  game.pc = nc;
  game.moves += 1;
  game.totMoves += 1;
  if (prior === STAR) {
    game.score += STAR_POINTS;
    game.stars += 1;
    game.totStars += 1;
    game.put(nr, nc, OPEN);
  }
  if (prior === EXIT) {
    game.completed = true;
    let bonus = BONUS_BASE - BONUS_STEP * game.ticks;
    if (bonus < 0) {
      bonus = 0;
    }
    game.score += bonus;
    return "WIN " + nr + " " + nc + " " + game.score + " " + game.ticks;
  }
  return "MOVE " + nr + " " + nc + " " + game.score;
}

function cmdNext(game, history, args) {
  if (args.length !== 0) {
    return "ERR ARGS";
  }
  if (!game.completed) {
    return "ERR STATE";
  }
  game.level += 1;
  let rows = game.rows + 1;
  let cols = game.cols + 1;
  if (rows > MAX_DIM) {
    rows = MAX_DIM;
  }
  if (cols > MAX_DIM) {
    cols = MAX_DIM;
  }
  game.resetLevel(rows, cols);
  history.clear();
  return "NEXT " + game.level + " " + rows + " " + cols;
}

module.exports = { cmdInit, cmdSet, cmdMove, cmdNext, moveBlocked };
