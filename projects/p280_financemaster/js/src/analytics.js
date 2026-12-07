"use strict";

const mut = require("./mutations");
const store = require("./store");

function netTotal(state) {
  return state.totalRev - state.totalOpex;
}

function medianNet(state) {
  const nets = state.nets;
  if (nets.length === 0) {
    return 0;
  }
  const ordered = nets.slice().sort(function (left, right) {
    if (left < right) {
      return -1;
    }
    if (left > right) {
      return 1;
    }
    return 0;
  });
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function runwayTicks(state) {
  const burn = mut.tickOpex(state) - mut.tickRevenue(state);
  if (burn <= 0) {
    return 9999;
  }
  if (state.cash <= 0) {
    return 0;
  }
  return Math.floor(state.cash / burn);
}

function statsLines(state) {
  const net = netTotal(state);
  const average = state.ticks > 0 ? mut.truncDiv(net, state.ticks) : 0;
  return [
    "STATS " + state.ticks,
    "REVENUE " + state.totalRev,
    "OPEX " + state.totalOpex,
    "INVESTED " + state.invested,
    "NET " + net,
    "AVG " + average,
    "MEDIAN " + medianNet(state),
    "BEST " + state.best,
    "WORST " + state.worst,
    "CASH " + state.cash,
    "RUNWAY " + runwayTicks(state),
  ];
}

function valuationOf(state) {
  let levelSum = 0;
  for (const name of store.DEPTS) {
    levelSum += state.levels[name];
  }
  return state.cash + netTotal(state) * 4 + levelSum * 250000;
}

function gradeFor(valuation) {
  if (valuation >= 10000000) {
    return "AAA";
  }
  if (valuation >= 4000000) {
    return "AA";
  }
  if (valuation >= 1000000) {
    return "A";
  }
  if (valuation >= 0) {
    return "BBB";
  }
  if (valuation >= -5000000) {
    return "B";
  }
  return "C";
}

function evalLines(state) {
  const valuation = valuationOf(state);
  return ["EVAL " + valuation + " " + gradeFor(valuation)];
}

module.exports = { netTotal, medianNet, runwayTicks, statsLines, valuationOf, gradeFor, evalLines };
