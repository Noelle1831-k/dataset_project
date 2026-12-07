"use strict";

const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");

const QUERY_MAX_RADIUS = 64;

function cellIds(arena, x, y) {
  const ids = [];
  for (const f of arena.fighters) {
    if (f.alive && f.x === x && f.y === y) {
      ids.push(f.id);
    }
  }
  ids.sort();
  return ids;
}

function rangeRows(arena, x, y, radius) {
  const rows = [];
  for (const f of arena.fighters) {
    if (!f.alive) {
      continue;
    }
    const dist = store.manhattan(f.x, f.y, x, y);
    if (dist <= radius) {
      rows.push([dist, f.id]);
    }
  }
  rows.sort((a, b) => {
    if (a[0] !== b[0]) {
      return a[0] - b[0];
    }
    if (a[1] < b[1]) {
      return -1;
    }
    return a[1] > b[1] ? 1 : 0;
  });
  return rows;
}

function byWeapon(arena, name) {
  const ids = [];
  for (const f of arena.fighters) {
    if (f.alive && f.weapon === name) {
      ids.push(f.id);
    }
  }
  ids.sort();
  return ids;
}

function doQuery(arena, args) {
  if (args.length === 0) {
    throw new parser.CmdError("SYNTAX");
  }
  const kind = args[0];
  if (kind === "FIGHTER") {
    parser.requireArity(args, 2);
    const fid = parser.parseId(args[1]);
    const f = arena.find(fid);
    if (f === undefined) {
      throw new parser.CmdError("ID");
    }
    const alive = f.alive ? 1 : 0;
    return ["OK FIGHTER " + fid + " " + f.x + " " + f.y + " " + f.hp + " " + f.armor + " " + f.weapon + " " + alive + " " + f.kills];
  }
  if (kind === "CELL") {
    parser.requireArity(args, 3);
    const x = parser.parseIntStrict(args[1]);
    const y = parser.parseIntStrict(args[2]);
    if (x < 0 || y < 0 || x >= arena.width || y >= arena.height) {
      throw new parser.CmdError("RANGE");
    }
    const ids = cellIds(arena, x, y);
    const parts = ["OK CELL", String(x), String(y), String(ids.length)];
    for (const id of ids) {
      parts.push(id);
    }
    return [parts.join(" ")];
  }
  if (kind === "ALIVE") {
    parser.requireArity(args, 1);
    return ["OK ALIVE " + arena.aliveCount()];
  }
  if (kind === "RANGE") {
    parser.requireArity(args, 4);
    const x = parser.parseIntStrict(args[1]);
    const y = parser.parseIntStrict(args[2]);
    const radius = parser.parseUint(args[3]);
    if (x < 0 || y < 0 || x >= arena.width || y >= arena.height) {
      throw new parser.CmdError("RANGE");
    }
    if (radius > QUERY_MAX_RADIUS) {
      throw new parser.CmdError("ARG");
    }
    const rows = rangeRows(arena, x, y, radius);
    const parts = ["OK RANGE", String(rows.length)];
    for (const row of rows) {
      parts.push(row[1]);
      parts.push(String(row[0]));
    }
    return [parts.join(" ")];
  }
  if (kind === "WEAPON") {
    parser.requireArity(args, 2);
    const name = args[1];
    if (store.WEAPONS[name] === undefined) {
      throw new parser.CmdError("ARG");
    }
    const ids = byWeapon(arena, name);
    const parts = ["OK WEAPON", name, String(ids.length)];
    for (const id of ids) {
      parts.push(id);
    }
    return [parts.join(" ")];
  }
  if (kind === "TOP") {
    parser.requireArity(args, 2);
    const limit = parser.parseBounded(args[1], 1, 128);
    const rows = ranking.topK(arena.fighters, limit);
    const parts = ["OK TOP", String(rows.length)];
    for (const f of rows) {
      parts.push(f.id);
      parts.push(String(f.kills));
      parts.push(String(f.hp));
    }
    return [parts.join(" ")];
  }
  throw new parser.CmdError("CMD");
}

module.exports = { doQuery, QUERY_MAX_RADIUS };
