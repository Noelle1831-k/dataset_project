"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function fail(code) {
  return "ERR " + code;
}

function opAdd(state, tokens) {
  if (tokens.length !== 7) {
    return fail("SYNTAX");
  }
  const sid = parser.parseIntStrict(tokens[0]);
  const kind = tokens[1];
  const rest = parser.parseArgs(tokens.slice(2), 5);
  if (sid === null || rest === null) {
    return fail("SYNTAX");
  }
  if (!parser.validType(kind)) {
    return fail("TYPE");
  }
  const [x, y, w, h, color] = rest;
  const code = parser.checkShapeArgs([sid, x, y, w, h, color]);
  if (code !== null) {
    return fail(code);
  }
  if (store.findShape(state, sid) !== null) {
    return fail("DUP_ID");
  }
  const shape = store.newShape(sid, kind, x, y, w, h, color, state.sequence + 1);
  shape.area = store.shapeArea(shape);
  history.push(state);
  store.addShape(state, shape);
  return "OK ADD " + sid;
}

function opDel(state, tokens) {
  if (tokens.length !== 1) {
    return fail("SYNTAX");
  }
  const sid = parser.parseIntStrict(tokens[0]);
  if (sid === null) {
    return fail("SYNTAX");
  }
  if (!parser.validId(sid)) {
    return fail("RANGE");
  }
  if (store.findShape(state, sid) === null) {
    return fail("NO_ID");
  }
  history.push(state);
  state.shapes.delete(sid);
  return "OK DEL " + sid;
}

function opMove(state, tokens) {
  if (tokens.length !== 3) {
    return fail("SYNTAX");
  }
  const values = parser.parseArgs(tokens, 3);
  if (values === null) {
    return fail("SYNTAX");
  }
  const [sid, dx, dy] = values;
  if (!parser.validCoord(dx) || !parser.validCoord(dy)) {
    return fail("RANGE");
  }
  const shape = store.findShape(state, sid);
  if (shape === null) {
    return fail("NO_ID");
  }
  const nx = shape.x + dx;
  const ny = shape.y + dy;
  if (!parser.validCoord(nx) || !parser.validCoord(ny)) {
    return fail("RANGE");
  }
  history.push(state);
  shape.x = nx;
  shape.y = ny;
  return "OK MOVE " + sid + " " + nx + " " + ny;
}

function opStyle(state, tokens) {
  if (tokens.length !== 2) {
    return fail("SYNTAX");
  }
  const values = parser.parseArgs(tokens, 2);
  if (values === null) {
    return fail("SYNTAX");
  }
  const [sid, color] = values;
  if (!parser.validColor(color)) {
    return fail("RANGE");
  }
  const shape = store.findShape(state, sid);
  if (shape === null) {
    return fail("NO_ID");
  }
  history.push(state);
  shape.color = color;
  return "OK STYLE " + sid + " " + color;
}

function opGroup(state, tokens) {
  if (tokens.length < 2) {
    return fail("SYNTAX");
  }
  const gid = parser.parseIntStrict(tokens[0]);
  if (!parser.validGroup(gid)) {
    return fail("RANGE");
  }
  const ids = [];
  for (const tok of tokens.slice(1)) {
    const sid = parser.parseIntStrict(tok);
    if (!parser.validId(sid)) {
      return fail("RANGE");
    }
    if (store.findShape(state, sid) === null) {
      return fail("NO_ID");
    }
    ids.push(sid);
  }
  history.push(state);
  for (const sid of ids) {
    const shape = store.findShape(state, sid);
    if (shape !== null) {
      shape.group = gid;
    }
  }
  return "OK GROUP " + gid + " " + ids.length;
}

function opAlign(state, tokens) {
  if (tokens.length < 3) {
    return fail("SYNTAX");
  }
  const axis = parser.parseAxis(tokens[0]);
  if (axis === null) {
    return fail("ARG");
  }
  const value = parser.parseIntStrict(tokens[1]);
  if (!parser.validCoord(value)) {
    return fail("RANGE");
  }
  const ids = [];
  for (const tok of tokens.slice(2)) {
    const sid = parser.parseIntStrict(tok);
    if (!parser.validId(sid)) {
      return fail("RANGE");
    }
    if (store.findShape(state, sid) === null) {
      return fail("NO_ID");
    }
    ids.push(sid);
  }
  history.push(state);
  for (const sid of ids) {
    const shape = store.findShape(state, sid);
    if (shape !== null) {
      shape[axis] = value;
    }
  }
  return "OK ALIGN " + axis + " " + value + " " + ids.length;
}

module.exports = { fail, opAdd, opDel, opMove, opStyle, opGroup, opAlign };
