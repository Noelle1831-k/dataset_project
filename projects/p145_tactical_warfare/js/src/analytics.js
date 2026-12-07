"use strict";

const { INF, CAV, ART } = require("./store");
const query = require("./query");

function aggregate(bf) {
  let alive = 0;
  let hpTotal = 0;
  let atkTotal = 0;
  for (const unit of bf.live()) {
    alive += 1;
    hpTotal += unit.hp;
    atkTotal += unit.atk;
  }
  const allies = query.countSide(bf, 0);
  const enemies = query.countSide(bf, 1);
  let hpAvg = 0;
  if (alive > 0) {
    hpAvg = Math.floor(hpTotal / alive);
  }
  let atkAvg = 0;
  if (alive > 0) {
    atkAvg = Math.floor(atkTotal / alive);
  }
  return {
    alive,
    allies,
    enemies,
    hpTotal,
    hpAvg,
    atkTotal,
    atkAvg,
    kills: bf.kills,
    tick: bf.tick,
  };
}

function kindHistogram(bf) {
  const hist = [0, 0, 0];
  for (const unit of bf.live()) {
    if (unit.kind === INF) {
      hist[0] += 1;
    } else if (unit.kind === CAV) {
      hist[1] += 1;
    } else if (unit.kind === ART) {
      hist[2] += 1;
    }
  }
  return hist;
}

function stats(bf) {
  const agg = aggregate(bf);
  const hist = kindHistogram(bf);
  const lines = [];
  lines.push("STATS alive=" + agg.alive + " allies=" + agg.allies +
    " enemies=" + agg.enemies + " hp_total=" + agg.hpTotal +
    " hp_avg=" + agg.hpAvg);
  lines.push("KINDS inf=" + hist[0] + " cav=" + hist[1] + " art=" + hist[2] +
    " kills=" + agg.kills + " tick=" + agg.tick);
  lines.push("END 2");
  return lines;
}

module.exports = { aggregate, kindHistogram, stats };
