"use strict";

function rankedMoves(state, x, y) {
  const options = [];
  const deltas = { U: [0, -1], R: [1, 0], D: [0, 1], L: [-1, 0] };
  for (const direction of ["U", "R", "D", "L"]) {
    const delta = deltas[direction];
    const nx = x + delta[0];
    const ny = y + delta[1];
    if (!state.inBounds(nx, ny) || state.wallAt(nx, ny)) {
      continue;
    }
    const distance = Math.abs(nx - state.goal[0]) + Math.abs(ny - state.goal[1]);
    options.push([distance, ny, nx, direction]);
  }
  options.sort((a, b) => (a[0] - b[0]) || (a[1] - b[1]) || (a[2] - b[2]));
  return options.map((item) => [item[3], item[2], item[1]]);
}

function optimalDistance(state) {
  if (!state.active) {
    return -1;
  }
  const distance = Array.from({ length: state.height }, () => Array(state.width).fill(-1));
  const sx = state.start[0];
  const sy = state.start[1];
  const frontier = [[0, sy, sx]];
  while (frontier.length > 0) {
    frontier.sort((a, b) => (a[0] - b[0]) || (a[1] - b[1]) || (a[2] - b[2]));
    const current = frontier.shift();
    const steps = current[0];
    const y = current[1];
    const x = current[2];
    if (distance[y][x] !== -1) {
      continue;
    }
    distance[y][x] = steps;
    if (state.isGoal(x, y)) {
      return steps;
    }
    for (const move of rankedMoves(state, x, y)) {
      const nx = move[1];
      const ny = move[2];
      if (distance[ny][nx] === -1) {
        frontier.push([steps + 1, ny, nx]);
      }
    }
  }
  return -1;
}

module.exports = { rankedMoves, optimalDistance };
