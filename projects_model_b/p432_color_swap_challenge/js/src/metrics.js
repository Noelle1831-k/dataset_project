"use strict";

function progressBps(cleared, target) {
  if (target <= 0) {
    return 0;
  }
  return Math.min(10000, Math.floor((cleared * 10000) / target));
}

function renderInit(info) {
  return `INIT OK W=${info.w} H=${info.h} MOVES=${info.moves} TARGET=${info.target}`;
}

function renderSwap(info) {
  return `SWAP OK CHAIN=${info.chain} CLEARED=${info.cleared} SCORE=${info.score} MOVES=${info.moves}`;
}

function renderUndo(info) {
  return `UNDO OK MOVES=${info.moves} SCORE=${info.score} CLEARED=${info.cleared}`;
}

function renderFilter(color, positions) {
  const lines = [`FILTER COLOR=${color} COUNT=${positions.length}`];
  for (const position of positions) {
    lines.push(`CELL x=${position.x} y=${position.y} c=${position.c}`);
  }
  return lines;
}

function renderBoard(registry) {
  const board = registry.board;
  const lines = [`BOARD W=${board.width} H=${board.height}`];
  for (let y = 0; y < board.height; y += 1) {
    const row = [];
    for (let x = 0; x < board.width; x += 1) {
      row.push(String(board.get(x, y)));
    }
    lines.push(`ROW y=${y} ${row.join(" ")}`);
  }
  lines.push(
    `STATUS ACTIVE=${registry.active ? 1 : 0} MOVES=${registry.movesLeft} ` +
      `SCORE=${registry.score} CLEARED=${registry.cleared} TARGET=${registry.target}`
  );
  return lines;
}

function renderStats(registry, top) {
  const topText = top.length > 0
    ? top.map((entry) => `${entry.color}:${entry.count}`).join(",")
    : "-";
  return [
    "STATS",
    `W=${registry.board.width}`,
    `H=${registry.board.height}`,
    `GAMES=${registry.games}`,
    `ATTEMPTS=${registry.attempts}`,
    `VALID=${registry.valid}`,
    `INVALID=${registry.invalid}`,
    `UNDOS=${registry.undos}`,
    `SCORE=${registry.score}`,
    `CLEARED=${registry.cleared}`,
    `MOVES=${registry.movesLeft}`,
    `TARGET=${registry.target}`,
    `MAX_CHAIN=${registry.maxChain}`,
    `PROGRESS_BPS=${progressBps(registry.cleared, registry.target)}`,
    `TOP=${topText}`,
  ].join(" ");
}

module.exports = { progressBps, renderBoard, renderFilter, renderInit, renderStats, renderSwap, renderUndo };
