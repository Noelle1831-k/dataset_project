"use strict";

const P = require("./parser");
const store = require("./store");

function matchingEffect(tokens) {
  if (tokens.length === 1) {
    return { ok: true, effect: -1 };
  }
  const token = tokens[1];
  if (token === "-") {
    return { ok: true, effect: -1 };
  }
  const value = P.toInt(token);
  if (value === null) {
    return { ok: false, effect: 0 };
  }
  if (!P.inRange(value, 0, store.MAX_EFFECT)) {
    return { ok: false, effect: 0 };
  }
  return { ok: true, effect: value };
}

function handle(state, tokens) {
  if (!P.argcIs(tokens, [1, 2])) {
    return ["ERR E_SYNTAX"];
  }
  if (!state.ready) {
    return ["ERR E_STATE"];
  }
  const filter = matchingEffect(tokens);
  if (!filter.ok) {
    return ["ERR E_ARG"];
  }
  const rows = state.items.filter((it) => filter.effect < 0 || it.effect === filter.effect);
  rows.sort((a, b) => (a.id < b.id ? -1 : a.id > b.id ? 1 : 0));
  const lines = ["LIST " + rows.length];
  for (const it of rows) {
    const area = it.w * it.h;
    lines.push([it.id, it.x, it.y, it.w, it.h, it.border, it.effect, area].join(" "));
  }
  return lines;
}

module.exports = { handle, matchingEffect };
