"use strict";

function ranking(registry) {
  const states = Object.values(registry.players);
  states.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.placements !== right.placements) {
      return right.placements - left.placements;
    }
    return left.pid - right.pid;
  });
  return states;
}

function findPlayer(registry, pid) {
  return registry.player(pid);
}

function occupiedCells(registry) {
  const seen = [];
  for (let row = 0; row < registry.rows; row += 1) {
    for (let col = 0; col < registry.cols; col += 1) {
      const placement = registry.cell(row, col);
      if (placement !== null) {
        seen.push(placement);
      }
    }
  }
  return seen;
}

function cellsForPlayer(registry, pid) {
  return occupiedCells(registry).filter((item) => item.player === pid);
}

function renderCell(placement) {
  if (placement === null || placement === undefined) {
    return null;
  }
  return `CELL row=${placement.row} col=${placement.col} tile=${placement.tile} ` +
    `player=${placement.player} points=${placement.points}`;
}

function topPlayer(registry) {
  const entries = ranking(registry);
  return entries.length > 0 ? entries[0] : null;
}

function leaderboardLines(registry) {
  const lines = [`LEADERBOARD players=${Object.keys(registry.players).length}`];
  const entries = ranking(registry);
  for (let index = 0; index < entries.length; index += 1) {
    const state = entries[index];
    lines.push(
      `RANK ${index + 1} player=${state.pid} score=${state.score} ` +
      `placements=${state.placements} best=${state.best}`,
    );
  }
  return lines;
}

module.exports = {
  ranking,
  findPlayer,
  occupiedCells,
  cellsForPlayer,
  renderCell,
  topPlayer,
  leaderboardLines,
};
