"use strict";

const { hueOf, lumOf, paletteStats } = require("./analytics");
const { arity, parseUint } = require("./parser");

const PID_MIN = 1;
const PID_MAX = 999999;

function showOne(pal) {
  const stats = paletteStats(pal.colors);
  const lines = ["P " + pal.id + " " + pal.name + " " + pal.cat + " " + stats.n];
  let index = 0;
  for (; index < pal.colors.length; index += 1) {
    const col = pal.colors[index];
    const note = col.note ? col.note : "-";
    lines.push("C " + index + " " + col.hex + " " + note + " " + lumOf(col) + " " + hueOf(col));
  }
  return lines;
}

function showAll(store) {
  const ids = store.ids();
  if (ids.length === 0) {
    return ["NONE"];
  }
  const lines = [];
  for (let i = 0; i < ids.length; i += 1) {
    const pal = store.palettes[ids[i]];
    const stats = paletteStats(pal.colors);
    lines.push("L " + ids[i] + " " + pal.cat + " " + stats.n + " " + stats.avg);
  }
  return lines;
}

function handle(store, toks) {
  if (!arity(toks, 1, 1)) {
    return ["ERR ARGS"];
  }
  const target = toks[1].toUpperCase();
  if (target === "ALL") {
    return showAll(store);
  }
  const pid = parseUint(toks[1], PID_MIN, PID_MAX);
  if (pid === null) {
    return ["ERR ARGS"];
  }
  const pal = store.get(pid);
  if (pal === undefined) {
    return ["ERR NOENT"];
  }
  return showOne(pal);
}

module.exports = { showOne, showAll, handle };
