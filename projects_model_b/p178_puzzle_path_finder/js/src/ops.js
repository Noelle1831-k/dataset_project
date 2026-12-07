"use strict";

const domain = require("./domain");
const lexer = require("./lexer");

function failure(code) {
  return { code, line: null };
}

function ok(line) {
  return { code: null, line };
}

function readInt(pairs, key, required = true) {
  const raw = lexer.lookup(pairs, key);
  if (raw === undefined) {
    return { code: required ? "MISSING_ARG" : null, value: null };
  }
  const value = lexer.decodeInt(raw);
  if (value === null) {
    return { code: "BAD_TYPE", value: null };
  }
  return { code: null, value };
}

function opInit(reg, pairs) {
  if (lexer.rejectUnknown(pairs, ["size", "start", "goal"])) {
    return failure("BAD_ARG");
  }
  const sizeRead = readInt(pairs, "size");
  if (sizeRead.code !== null) {
    return failure(sizeRead.code);
  }
  const rawStart = lexer.lookup(pairs, "start");
  const rawGoal = lexer.lookup(pairs, "goal");
  if (rawStart === undefined || rawGoal === undefined) {
    return failure("MISSING_ARG");
  }
  const start = lexer.decodeCell(rawStart);
  const goal = lexer.decodeCell(rawGoal);
  if (start === null || goal === null) {
    return failure("BAD_TYPE");
  }
  if (sizeRead.value < domain.MIN_SIZE || sizeRead.value > domain.MAX_SIZE) {
    return failure("RANGE");
  }
  if (start[0] === goal[0] && start[1] === goal[1]) {
    return failure("BAD_CELL");
  }
  for (const cell of [start, goal]) {
    if (!domain.validCell(sizeRead.value, cell[0], cell[1])) {
      return failure("RANGE");
    }
  }
  reg.reset(sizeRead.value, start, goal);
  return ok(`INIT size=${sizeRead.value} start=${start[0]},${start[1]} goal=${goal[0]},${goal[1]}`);
}

function opWall(reg, pairs) {
  if (!reg.state.active) {
    return failure("NO_LEVEL");
  }
  if (lexer.rejectUnknown(pairs, ["x", "y"])) {
    return failure("BAD_ARG");
  }
  const xr = readInt(pairs, "x");
  if (xr.code !== null) {
    return failure(xr.code);
  }
  const yr = readInt(pairs, "y");
  if (yr.code !== null) {
    return failure(yr.code);
  }
  const x = xr.value;
  const y = yr.value;
  if (!reg.inBounds(x, y)) {
    return failure("RANGE");
  }
  if ((x === reg.state.start[0] && y === reg.state.start[1]) ||
      (x === reg.state.goal[0] && y === reg.state.goal[1])) {
    return failure("BAD_CELL");
  }
  if (reg.arrowAt(x, y) !== null) {
    return failure("OCCUPIED");
  }
  const key = reg.cellKey(x, y);
  let state = 0;
  if (reg.state.walls.has(key)) {
    reg.state.walls.delete(key);
  } else {
    reg.state.walls.set(key, true);
    state = 1;
  }
  return ok(`WALL x=${x} y=${y} on=${state} count=${reg.wallCount()}`);
}

function opPlace(reg, pairs) {
  if (!reg.state.active) {
    return failure("NO_LEVEL");
  }
  if (lexer.rejectUnknown(pairs, ["id", "x", "y", "dir"])) {
    return failure("BAD_ARG");
  }
  for (const key of ["id", "x", "y", "dir"]) {
    if (lexer.lookup(pairs, key) === undefined) {
      return failure("MISSING_ARG");
    }
  }
  const ident = lexer.decodeIdent(lexer.lookup(pairs, "id"));
  if (ident === null) {
    return failure("BAD_ID");
  }
  const xr = readInt(pairs, "x");
  if (xr.code !== null) {
    return failure(xr.code);
  }
  const yr = readInt(pairs, "y");
  if (yr.code !== null) {
    return failure(yr.code);
  }
  const dir = domain.dirIndex(lexer.lookup(pairs, "dir"));
  if (dir === null) {
    return failure("BAD_ARG");
  }
  if (reg.state.arrows.has(ident)) {
    return failure("DUP_ID");
  }
  if (!reg.inBounds(xr.value, yr.value)) {
    return failure("RANGE");
  }
  if (reg.state.walls.has(reg.cellKey(xr.value, yr.value)) || reg.arrowAt(xr.value, yr.value) !== null) {
    return failure("OCCUPIED");
  }
  if (!reg.addArrow(domain.createArrow(ident, xr.value, yr.value, dir))) {
    return failure("FULL");
  }
  return ok(`PLACE id=${ident} x=${xr.value} y=${yr.value} dir=${domain.dirName(dir)} count=${reg.arrowCount()}`);
}

function opRotate(reg, pairs) {
  if (!reg.state.active) {
    return failure("NO_LEVEL");
  }
  if (lexer.rejectUnknown(pairs, ["id", "steps"])) {
    return failure("BAD_ARG");
  }
  if (lexer.lookup(pairs, "id") === undefined) {
    return failure("MISSING_ARG");
  }
  const ident = lexer.decodeIdent(lexer.lookup(pairs, "id"));
  if (ident === null) {
    return failure("BAD_ID");
  }
  const sr = readInt(pairs, "steps", false);
  if (sr.code !== null) {
    return failure(sr.code);
  }
  const steps = sr.value === null ? 1 : sr.value;
  if (steps < 0 || steps > 999) {
    return failure("RANGE");
  }
  const arrow = reg.state.arrows.get(ident);
  if (arrow === undefined) {
    return failure("NOT_FOUND");
  }
  arrow.dir = domain.rotateIndex(arrow.dir, steps);
  return ok(`ROTATE id=${ident} dir=${domain.dirName(arrow.dir)} steps=${steps % 4}`);
}

function opStep(reg, pairs) {
  if (!reg.state.active) {
    return failure("NO_LEVEL");
  }
  if (lexer.rejectUnknown(pairs, ["n"])) {
    return failure("BAD_ARG");
  }
  const nr = readInt(pairs, "n", false);
  if (nr.code !== null) {
    return failure(nr.code);
  }
  const count = nr.value === null ? 1 : nr.value;
  if (count < 1 || count > 999) {
    return failure("RANGE");
  }
  if (reg.state.status !== domain.RUNNING) {
    return failure("STATE");
  }
  let moved = 0;
  while (moved < count && reg.state.status === domain.RUNNING) {
    const arrow = reg.arrowAt(reg.state.pos[0], reg.state.pos[1]);
    if (arrow === null) {
      reg.state.status = domain.STUCK;
      break;
    }
    const nx = reg.state.pos[0] + domain.DX[arrow.dir];
    const ny = reg.state.pos[1] + domain.DY[arrow.dir];
    if (!reg.inBounds(nx, ny) || reg.state.walls.has(reg.cellKey(nx, ny))) {
      reg.state.status = domain.STUCK;
      break;
    }
    reg.state.pos = [nx, ny];
    reg.state.ticks += 1;
    moved += 1;
    if (nx === reg.state.goal[0] && ny === reg.state.goal[1]) {
      reg.state.status = domain.COMPLETE;
      break;
    }
  }
  reg.state.steps += 1;
  return ok(`STEP ticks=${reg.state.ticks} pos=${reg.state.pos[0]},${reg.state.pos[1]} status=${reg.state.status}`);
}

function opRemove(reg, pairs) {
  if (!reg.state.active) {
    return failure("NO_LEVEL");
  }
  if (lexer.rejectUnknown(pairs, ["id"])) {
    return failure("BAD_ARG");
  }
  const raw = lexer.lookup(pairs, "id");
  if (raw === undefined) {
    return failure("MISSING_ARG");
  }
  const ident = lexer.decodeIdent(raw);
  if (ident === null) {
    return failure("BAD_ID");
  }
  if (!reg.state.arrows.has(ident)) {
    return failure("NOT_FOUND");
  }
  reg.removeArrow(ident);
  return ok(`REMOVE id=${ident} count=${reg.arrowCount()}`);
}

function opUndo(reg, journal, pairs) {
  if (lexer.rejectUnknown(pairs, ["n"])) {
    return failure("BAD_ARG");
  }
  const nr = readInt(pairs, "n", false);
  if (nr.code !== null) {
    return failure(nr.code);
  }
  const count = nr.value === null ? 1 : nr.value;
  if (count < 1 || count > 999) {
    return failure("RANGE");
  }
  if (journal.depth() === 0) {
    return failure("EMPTY");
  }
  const { taken, restored } = journal.replay(count);
  reg.restore(restored);
  return ok(`UNDO n=${taken} depth=${journal.depth()} status=${reg.state.status} pos=${reg.state.pos[0]},${reg.state.pos[1]} ticks=${reg.state.ticks}`);
}

module.exports = {
  failure, ok, readInt, opInit, opWall, opPlace, opRotate, opStep, opRemove, opUndo,
};
