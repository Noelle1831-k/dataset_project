"use strict";

function destination(x, y, direction) {
  let nx = x;
  let ny = y;
  if (direction === "U") {
    ny -= 1;
  } else if (direction === "D") {
    ny += 1;
  } else if (direction === "L") {
    nx -= 1;
  } else {
    nx += 1;
  }
  return [nx, ny];
}

function traceChain(state) {
  if (!state.active) {
    return [0, -1];
  }
  const visited = Array.from({ length: state.height }, () => Array(state.width).fill(false));
  let x = state.start[0];
  let y = state.start[1];
  let pathLength = 0;
  const limit = state.width * state.height;
  while (pathLength <= limit) {
    if (!state.inBounds(x, y) || state.wallAt(x, y)) {
      return [0, -1];
    }
    if (visited[y][x]) {
      return [0, -1];
    }
    visited[y][x] = true;
    const direction = state.arrowAt(x, y);
    if (direction === null) {
      return [0, -1];
    }
    const next = destination(x, y, direction);
    x = next[0];
    y = next[1];
    pathLength += 1;
    if (state.isGoal(x, y)) {
      return [1, pathLength];
    }
  }
  return [0, -1];
}

module.exports = { destination, traceChain };
