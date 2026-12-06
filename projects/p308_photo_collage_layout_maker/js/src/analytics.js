"use strict";

const P = require("./parser");
const ranking = require("./ranking");

function stats(state, tokens) {
  if (!P.argcIs(tokens, [1])) {
    return ["ERR E_SYNTAX"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const count = state.items.length;
  let total = 0;
  let borders = 0;
  const fx = [0, 0, 0, 0];
  for (const it of state.items) {
    total += it.w * it.h;
    borders += it.border;
    fx[it.effect] += 1;
  }
  const coverage = Math.floor((total * 10000) / (state.cw * state.ch));
  const mean = count ? Math.floor(total / count) : 0;
  const median = ranking.medianArea(ranking.sortedAreas(state));
  const largest = ranking.maxArea(state);
  const line = "STATS count=" + count + " area=" + total + " coverage=" + coverage +
    " mean=" + mean + " median=" + median + " max=" + largest + " borders=" + borders +
    " fx0=" + fx[0] + " fx1=" + fx[1] + " fx2=" + fx[2] + " fx3=" + fx[3];
  return [line];
}

function fillChar(state, px, py) {
  for (const it of state.items) {
    if (it.x <= px && px < it.x + it.w && it.y <= py && py < it.y + it.h) {
      return it.id[0].toUpperCase();
    }
  }
  return ".";
}

function render(state) {
  const cw = state.cw;
  const ch = state.ch;
  const lines = ["EXPORT " + cw + " " + ch];
  let yy = 0;
  while (yy < ch) {
    const row = [];
    let xx = 0;
    while (xx < cw) {
      row.push(fillChar(state, xx, yy));
      xx += 1;
    }
    lines.push(row.join(""));
    yy += 1;
  }
  lines.push("END");
  return lines;
}

function handle(state, tokens) {
  if (!P.argcIs(tokens, [1])) {
    return ["ERR E_SYNTAX"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  return render(state);
}

module.exports = { stats, render, fillChar, handle };
