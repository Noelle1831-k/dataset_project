"use strict";

const { parseIntStrict } = require("./parser");

function cmdQuery(tokens, store) {
  if (!store.ready) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const low = parseIntStrict(tokens[1]);
  const high = parseIntStrict(tokens[2]);
  if (low === null || high === null || low < 0 || high < 0) {
    return ["ERR ARG"];
  }
  if (low > high) {
    return ["ERR RANGE"];
  }
  const lines = [];
  let total = 0;
  let peak = 0;
  for (const event of store.events) {
    if (event.seq < low || event.seq > high) {
      continue;
    }
    lines.push(`EVT seq=${event.seq} car=${event.car} speed=${event.speed} angle=${event.angle} ticks=${event.ticks} gain=${event.gain} end=${event.end}`);
    total += event.gain;
    if (event.gain > peak) {
      peak = event.gain;
    }
  }
  lines.push(`QUERY count=${lines.length} sum=${total} max=${peak}`);
  return lines;
}

module.exports = { cmdQuery };
