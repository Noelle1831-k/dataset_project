"use strict";

const { topLines } = require("./ranking");

function eventStats(store) {
  const values = store.events.map((event) => event.gain);
  const count = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  let best = 0;
  if (count > 0) {
    best = values[0];
  }
  for (let index = 1; index < count; index += 1) {
    if (values[index] > best) {
      best = values[index];
    }
  }
  const mean = count ? Math.floor(total / count) : 0;
  values.sort((left, right) => left - right);
  let median = 0;
  if (count === 1) {
    median = values[0];
  } else if (count > 1) {
    if (count % 2 === 1) {
      median = values[Math.floor(count / 2)];
    } else {
      median = Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
    }
  }
  return { count, total, best, mean, median };
}

function cmdStats(tokens, store) {
  if (!store.ready) {
    return ["ERR NO_INIT"];
  }
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const stats = eventStats(store);
  const active = store.active === null ? "-" : store.active;
  const head = `STATS events=${stats.count} total=${stats.total} best=${stats.best} mean=${stats.mean} median=${stats.median} pos=${store.pos} track=${store.track} tire=${store.tire} active=${active}`;
  return [head].concat(topLines(store));
}

module.exports = { eventStats, cmdStats };
