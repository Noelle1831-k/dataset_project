"use strict";

const analytics = require("./analytics");
const history = require("./history");
const parser = require("./parser");
const ranking = require("./ranking");

function resolveTarget(args) {
  if (args.length === 4) {
    const coord = parser.parseCoordPair(args[1], args[2]);
    return {
      pidText: args[0],
      rtext: args[1],
      ctext: args[2],
      coord,
      tileText: args[3],
      ok: true,
    };
  }
  if (args.length === 3) {
    const coord = parser.parseCell(args[1]);
    return {
      pidText: args[0],
      rtext: null,
      ctext: null,
      coord,
      tileText: args[2],
      ok: true,
    };
  }
  return { ok: false };
}

function cmdPlace(st, args) {
  const target = resolveTarget(args);
  if (!target.ok) {
    return "ERR BAD_ARGS";
  }
  const pid = parser.parsePid(target.pidText);
  if (!st.validPid(pid)) {
    return "ERR BAD_PID";
  }
  let coord = target.coord;
  if (target.rtext !== null) {
    const r = parser.parseInteger(target.rtext);
    const c = parser.parseInteger(target.ctext);
    if (r === null || c === null) {
      return "ERR BAD_ARGS";
    }
    if (!st.inRange(r, c)) {
      return "ERR OUT_OF_RANGE";
    }
    coord = [r, c];
  }
  if (coord === null) {
    return "ERR BAD_ARGS";
  }
  const parsed = parser.parseTile(target.tileText);
  if (parsed === null) {
    return "ERR BAD_TILE";
  }
  const tile = parsed[0];
  const value = parsed[1];
  const r = coord[0];
  const c = coord[1];
  if (st.cell(r, c) !== ".") {
    return "ERR OCCUPIED";
  }
  const gain = analytics.placeGain(st, r, c, tile, value);
  st.setCell(r, c, tile, pid);
  st.counts[pid] += 1;
  st.bump(pid, gain);
  st.played += 1;
  history.recordPlace(st, pid, r, c, tile, gain);
  return "OK " + String(gain);
}

function cmdRemove(st, args) {
  if (args.length !== 3) {
    return "ERR BAD_ARGS";
  }
  const pid = parser.parsePid(args[0]);
  if (!st.validPid(pid)) {
    return "ERR BAD_PID";
  }
  const r = parser.parseInteger(args[1]);
  const c = parser.parseInteger(args[2]);
  if (r === null || c === null) {
    return "ERR BAD_ARGS";
  }
  if (!st.inRange(r, c)) {
    return "ERR OUT_OF_RANGE";
  }
  const tile = st.cell(r, c);
  if (tile === ".") {
    return "ERR EMPTY";
  }
  if (st.owner(r, c) !== pid) {
    return "ERR NOT_OWNER";
  }
  let penalty = -parser.TILE_VALUES[tile];
  if (ranking.componentSize(st, r, c) >= 3) {
    penalty -= 3;
  }
  st.clearCell(r, c);
  st.counts[pid] -= 1;
  st.bump(pid, penalty);
  history.recordRemove(st, pid, r, c, tile, penalty);
  return "OK " + String(penalty);
}

module.exports = { resolveTarget, cmdPlace, cmdRemove };
