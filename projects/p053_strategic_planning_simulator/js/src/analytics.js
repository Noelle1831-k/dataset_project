"use strict";

const { bestPower } = require("./ranking");

function collect(store) {
  let nActive = 0;
  let nReserve = 0;
  let nRetired = 0;
  let sumPower = 0;
  let sumCost = 0;
  let activePower = 0;
  for (const uid of store.ids()) {
    const unit = store.units.get(uid);
    if (unit.status === "ACTIVE") {
      nActive += 1;
      activePower += unit.power;
      sumPower += unit.power;
      sumCost += unit.cost;
    } else if (unit.status === "RESERVE") {
      nReserve += 1;
      sumPower += unit.power;
      sumCost += unit.cost;
    } else {
      nRetired += 1;
    }
  }
  return { nActive, nReserve, nRetired, sumPower, sumCost, activePower };
}

function readiness(store) {
  const agg = collect(store);
  const score = agg.activePower + 3 * agg.nActive - 2 * agg.nRetired;
  const denom = agg.nActive < 1 ? 1 : agg.nActive;
  const avg = Math.floor(agg.activePower / denom);
  const units = [];
  for (const uid of store.ids()) {
    units.push(store.units.get(uid));
  }
  const best = bestPower(units);
  return { score, avg, best };
}

function opEval(store, args) {
  if (args.length > 0) {
    return ["ERR ARG"];
  }
  const res = readiness(store);
  return ["EVAL " + res.score + " " + res.avg + " " + res.best];
}

function opStats(store, args) {
  if (args.length > 0) {
    return ["ERR ARG"];
  }
  const agg = collect(store);
  return [
    "STATS " + store.tick + " " + store.budget + " " + agg.nActive + " " +
    agg.nReserve + " " + agg.nRetired + " " + agg.sumPower + " " + agg.sumCost,
  ];
}

module.exports = { collect, readiness, opEval, opStats };
