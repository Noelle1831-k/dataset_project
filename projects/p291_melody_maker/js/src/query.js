"use strict";

const parser = require("./parser");
const ranking = require("./ranking");

const NO_FILTER_LO = 10;
const NO_FILTER_HI = 60000;

function select(store, loTok, hiTok) {
  let lo = NO_FILTER_LO;
  let hi = NO_FILTER_HI;
  if (loTok !== null && loTok !== undefined) {
    lo = parser.parseInteger(loTok);
    hi = parser.parseInteger(hiTok);
    if (lo === null || hi === null) {
      return { code: "SYNTAX", rows: [] };
    }
    if (lo > hi || hi < NO_FILTER_LO || lo > NO_FILTER_HI) {
      return { code: "RANGE", rows: [] };
    }
  }
  const rows = [];
  for (let pos = 0; pos < store.events.length; pos += 1) {
    const ev = store.events[pos];
    if (ev.dur < lo || ev.dur > hi) {
      continue;
    }
    rows.push([pos, ev]);
  }
  return { code: null, rows };
}

function render(store, rows) {
  const lines = ["CNT " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const pos = rows[i][0];
    const ev = rows[i][1];
    lines.push(
      "ROW " + pos + " " + ev.id + " " + ev.pitch + " " + ev.dur + " " + ev.vel + " " + ranking.score(store, ev)
    );
  }
  return lines.join("\n");
}

module.exports = { select, render };
