"use strict";

const parser = require("./parser");
const history = require("./history");

function doInit(state, args) {
  if (args.length < 6 || (args.length - 6) % 2 !== 0) {
    return "ERR BAD_ARGS";
  }
  const values = [];
  for (let index = 0; index < 6; index += 1) {
    const number = parser.parseInteger(args[index]);
    if (number === null) {
      return "ERR BAD_NUM";
    }
    values.push(number);
  }
  const width = values[0];
  const height = values[1];
  const sx = values[2];
  const sy = values[3];
  const gx = values[4];
  const gy = values[5];
  if (!parser.inBounds(width, height, sx, sy) || !parser.inBounds(width, height, gx, gy)) {
    return "ERR RANGE";
  }
  if (width < parser.MIN_DIM || height < parser.MIN_DIM) {
    return "ERR RANGE";
  }
  if (width > parser.MAX_DIM || height > parser.MAX_DIM) {
    return "ERR RANGE";
  }
  if (sx === gx && sy === gy) {
    return "ERR SAME_POINT";
  }
  const wallPairs = [];
  const seen = new Set();
  let offset = 6;
  while (offset < args.length) {
    const wx = parser.parseInteger(args[offset]);
    const wy = parser.parseInteger(args[offset + 1]);
    if (wx === null || wy === null) {
      return "ERR BAD_NUM";
    }
    if (!parser.inBounds(width, height, wx, wy)) {
      return "ERR RANGE";
    }
    const key = wx + "," + wy;
    if (seen.has(key)) {
      return "ERR DUP_WALL";
    }
    if ((wx === sx && wy === sy) || (wx === gx && wy === gy)) {
      return "ERR OCCUPIED";
    }
    seen.add(key);
    wallPairs.push([wx - 1, wy - 1]);
    offset += 2;
  }
  state.reset(width, height, sx - 1, sy - 1, gx - 1, gy - 1, wallPairs);
  history.clear(state);
  state.levels += 1;
  return "OK INIT w=" + width + " h=" + height + " start=" + sx + "," + sy +
    " goal=" + gx + "," + gy + " walls=" + wallPairs.length;
}

function doPlace(state, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const x = parser.parseInteger(args[0]);
  const y = parser.parseInteger(args[1]);
  const direction = parser.parseDirection(args[2]);
  if (x === null || y === null || direction === null) {
    return "ERR BAD_ARGS";
  }
  if (!state.coordInside(x, y)) {
    return "ERR RANGE";
  }
  const px = x - 1;
  const py = y - 1;
  if (state.wallAt(px, py) || state.isGoal(px, py) || state.arrowAt(px, py) !== null) {
    return "ERR OCCUPIED";
  }
  state.setArrow(px, py, direction);
  history.push(state, ["P", px, py]);
  state.places += 1;
  return "OK PLACE " + x + " " + y + " " + direction + " arrows=" + state.arrowCount;
}

function doRotate(state, args) {
  if (args.length !== 2) {
    return "ERR BAD_ARGS";
  }
  const x = parser.parseInteger(args[0]);
  const y = parser.parseInteger(args[1]);
  if (x === null || y === null) {
    return "ERR BAD_ARGS";
  }
  if (!state.coordInside(x, y)) {
    return "ERR RANGE";
  }
  const px = x - 1;
  const py = y - 1;
  const before = state.arrowAt(px, py);
  if (before === null) {
    return "ERR NO_ARROW";
  }
  const after = parser.rotateDirection(before);
  state.setArrow(px, py, after);
  history.push(state, ["R", px, py, before]);
  state.rotates += 1;
  return "OK ROTATE " + x + " " + y + " " + before + "->" + after +
    " arrows=" + state.arrowCount;
}

function doStep(state, args) {
  if (args.length !== 0) {
    return "ERR BAD_ARGS";
  }
  if (state.won) {
    return "ERR ALREADY_WON";
  }
  const px = state.pos[0];
  const py = state.pos[1];
  const direction = state.arrowAt(px, py);
  if (direction === null) {
    return "ERR NO_ARROW";
  }
  let nx = px;
  let ny = py;
  if (direction === "U") {
    ny -= 1;
  } else if (direction === "D") {
    ny += 1;
  } else if (direction === "L") {
    nx -= 1;
  } else {
    nx += 1;
  }
  if (!state.inBounds(nx, ny) || state.wallAt(nx, ny)) {
    return "ERR BLOCKED";
  }
  history.push(state, ["S", px, py, state.moves, state.won ? 1 : 0]);
  state.pos = [nx, ny];
  state.moves += 1;
  state.steps += 1;
  if (state.isGoal(nx, ny)) {
    state.won = true;
    state.wins += 1;
    return "OK STEP pos=" + (nx + 1) + "," + (ny + 1) + " moves=" + state.moves + " WIN";
  }
  return "OK STEP pos=" + (nx + 1) + "," + (ny + 1) + " moves=" + state.moves;
}

module.exports = { doInit, doPlace, doRotate, doStep };
