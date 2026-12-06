"use strict";

const history = require("./history");
const { parseDirection, parseLevel } = require("./parser");
const { DELTAS, Run } = require("./store");

function startLevel(game, token) {
  const level = parseLevel(token);
  if (level === null) {
    return "ERR ARG";
  }
  history.clear(game);
  history.push(game);
  game.level = level;
  game.active = true;
  game.completed = false;
  game.row = game.levels[level - 1].start[0];
  game.col = game.levels[level - 1].start[1];
  game.ticks = 0;
  game.moves = 0;
  const maze = game.levels[level - 1];
  return `OK INIT level=${level} rows=${maze.rows} cols=${maze.cols} start=1,1 exit=${maze.exit[0]},${maze.exit[1]}`;
}

function movePlayer(game, token) {
  const direction = parseDirection(token);
  if (direction === null) {
    return "ERR ARG";
  }
  if (!game.active) {
    return "ERR STATE";
  }
  if (game.completed) {
    return "ERR DONE";
  }
  history.push(game);
  game.ticks += 1;
  const delta = DELTAS[direction];
  const nr = game.row + delta[0];
  const nc = game.col + delta[1];
  const maze = game.levels[game.level - 1];
  if (nr < 0 || nr >= maze.rows || nc < 0 || nc >= maze.cols) {
    return "ERR BLOCKED";
  }
  if (maze.grid[nr][nc] === "#") {
    return "ERR BLOCKED";
  }
  game.row = nr;
  game.col = nc;
  game.moves += 1;
  let status = "ACTIVE";
  if (nr === maze.exit[0] && nc === maze.exit[1]) {
    game.completed = true;
    status = "COMPLETE";
    game.runs.push(new Run(game.runs.length + 1, game.level, game.ticks, game.moves));
  }
  return `OK MOVE dir=${direction} row=${game.row} col=${game.col} ticks=${game.ticks} moves=${game.moves} status=${status}`;
}

module.exports = { startLevel, movePlayer };
