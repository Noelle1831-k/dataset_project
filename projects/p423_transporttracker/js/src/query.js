"use strict";

function squaredDistance(vehicle, xpos, ypos) {
  const dx = vehicle.x - xpos;
  const dy = vehicle.y - ypos;
  return dx * dx + dy * dy;
}

function manhattanDistance(x1, y1, x2, y2) {
  let dx = x1 - x2;
  let dy = y1 - y2;
  if (dx < 0) {
    dx = -dx;
  }
  if (dy < 0) {
    dy = -dy;
  }
  return dx + dy;
}

function integerSqrt(value) {
  if (value <= 0) {
    return 0;
  }
  let low = 0;
  let high = value;
  let answer = 0;
  while (low <= high) {
    const middle = low + Math.floor((high - low) / 2);
    if (middle * middle <= value) {
      answer = middle;
      low = middle + 1;
    } else {
      high = middle - 1;
    }
  }
  return answer;
}

function matchesMode(vehicle, mode) {
  if (mode === "*") {
    return true;
  }
  return vehicle.mode === mode;
}

function filterMode(store, mode) {
  const result = [];
  for (const vehicle of store.sortedItems()) {
    if (matchesMode(vehicle, mode)) {
      result.push(vehicle);
    }
  }
  return result;
}

function countLines(store) {
  const lines = new Set();
  for (const vehicle of store.allItems()) {
    lines.add(vehicle.line);
  }
  return lines.size;
}

module.exports = {
  squaredDistance,
  manhattanDistance,
  integerSqrt,
  matchesMode,
  filterMode,
  countLines,
};
