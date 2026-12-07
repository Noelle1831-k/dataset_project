"use strict";

const { tileText } = require("./domain");

function scoreValues(registry) {
  const values = [];
  for (let pid = 1; pid <= registry.playerCount; pid += 1) {
    values.push(registry.player(pid).score);
  }
  return values;
}

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  if (size === 0) {
    return 0;
  }
  const middle = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function calculateSummary(registry) {
  const values = scoreValues(registry);
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const players = values.length;
  const mean = players > 0 ? Math.floor(total / players) : 0;
  let best = 0;
  for (const cell of registry.cells.values()) {
    best = Math.max(best, cell.points);
  }
  return {
    total,
    mean,
    median: median(values),
    best,
    tiles: tileText(registry.tileCounts),
  };
}

function playerTiles(registry, pid) {
  const state = registry.player(pid);
  return state === undefined ? "NONE" : tileText(state.tiles);
}

function evaluateMetrics(registry) {
  return {
    scores() {
      return scoreValues(registry);
    },
    summary() {
      return calculateSummary(registry);
    },
    playerTiles(pid) {
      return playerTiles(registry, pid);
    },
    renderMetrics() {
      const summary = calculateSummary(registry);
      return `METRICS total=${summary.total} mean=${summary.mean} ` +
        `median=${summary.median} best=${summary.best} tiles=${summary.tiles}`;
    },
  };
}

function formatBoardHeader(registry) {
  return `BOARD rows=${registry.rows} cols=${registry.cols} filled=${registry.filled()} ` +
    `placements=${registry.placements} removals=${registry.removals} ` +
    `rollbacks=${registry.rollbacks} turn=${registry.turn} target=${registry.target}`;
}

function formatPlayer(registry, metrics, pid) {
  const state = registry.player(pid);
  return `PLAYER id=${state.pid} score=${state.score} placements=${state.placements} ` +
    `best=${state.best} tiles=${metrics.playerTiles(pid)}`;
}

module.exports = {
  scoreValues,
  median,
  calculateSummary,
  playerTiles,
  evaluateMetrics,
  formatBoardHeader,
  formatPlayer,
};
