"use strict";

function winrateBp(strat) {
  if (strat.games <= 0) {
    return 0;
  }
  return Math.floor((strat.wins * 10000) / strat.games);
}

function scoreOf(strat) {
  let base = winrateBp(strat);
  base += Math.floor(strat.power / 100);
  base += Math.floor(strat.turns / 50);
  return base;
}

function orderRows(rows) {
  const copy = rows.slice();
  copy.sort((a, b) => {
    if (a.power !== b.power) {
      return b.power - a.power;
    }
    return a.sid - b.sid;
  });
  return copy;
}

function stableIdOrder(rows) {
  const copy = rows.slice();
  copy.sort((a, b) => a.sid - b.sid);
  return copy;
}

function medianPower(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function spread(values) {
  if (values.length === 0) {
    return { high: 0, low: 0 };
  }
  let high = values[0];
  let low = values[0];
  for (const value of values) {
    if (value > high) {
      high = value;
    }
    if (value < low) {
      low = value;
    }
  }
  return { high: high, low: low };
}

module.exports = { winrateBp, scoreOf, orderRows, stableIdOrder, medianPower, spread };
