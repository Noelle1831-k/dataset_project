"use strict";

const parser = require("./parser");
const store = require("./store");

function matches(shape, group) {
  if (group === 0) {
    return true;
  }
  return shape.group === group;
}

function select(state, group) {
  const items = [];
  for (const shape of store.allShapes(state)) {
    if (matches(shape, group)) {
      items.push(shape);
    }
  }
  return items;
}

function formatRow(shape) {
  return [
    shape.id,
    shape.type,
    shape.x,
    shape.y,
    shape.w,
    shape.h,
    shape.color,
    shape.group,
    store.shapeArea(shape),
  ].join(" ");
}

function parseGroup(tokens) {
  if (tokens.length === 0) {
    return [0, null];
  }
  if (tokens.length > 1) {
    return [0, "SYNTAX"];
  }
  const gid = parser.parseIntStrict(tokens[0]);
  if (gid === null) {
    return [0, "SYNTAX"];
  }
  if (gid < 0 || gid > parser.MAX_ID) {
    return [0, "RANGE"];
  }
  return [gid, null];
}

function cmdList(state, tokens) {
  const [group, error] = parseGroup(tokens);
  if (error !== null) {
    return "ERR " + error;
  }
  const items = select(state, group);
  const lines = ["LIST " + items.length];
  for (const shape of items) {
    lines.push(formatRow(shape));
  }
  return lines.join("\n");
}

module.exports = { matches, select, formatRow, parseGroup, cmdList };
