'use strict';

const { sortUnits } = require('./search');

const READY_MORALE = 20;
const READY_STRENGTH = 25;

function mean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  values.forEach((value) => {
    total += value;
  });
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function readyCount(units) {
  let total = 0;
  units.forEach((unit) => {
    if (unit.morale >= READY_MORALE && unit.str >= READY_STRENGTH) {
      total += 1;
    }
  });
  return total;
}

function boardDigest(registry) {
  const lines = [];
  const active = registry.activeUnits();
  lines.push('REPORT tick=' + registry.state.tick + ' zones=' + registry.state.zones
    + ' active=' + active.length);
  ['BLUE', 'RED'].forEach((side) => {
    const rows = active.filter((unit) => unit.side === side);
    let strength = 0;
    let morale = 0;
    rows.forEach((unit) => {
      strength += unit.str;
      morale += unit.morale;
    });
    lines.push('FORCE side=' + side + ' units=' + rows.length + ' str=' + strength
      + ' morale=' + morale);
  });
  const strengths = active.map((unit) => unit.str);
  const morales = active.map((unit) => unit.morale);
  lines.push('STATS n=' + active.length + ' str_mean=' + mean(strengths)
    + ' str_median=' + lowerMedian(strengths) + ' morale_mean=' + mean(morales)
    + ' ready=' + readyCount(active));
  const blue = registry.totalStr('BLUE');
  const red = registry.totalStr('RED');
  if (blue === 0 && red === 0) {
    lines.push('LEADER side=NONE str=0');
  } else if (blue >= red) {
    lines.push('LEADER side=BLUE str=' + blue);
  } else {
    lines.push('LEADER side=RED str=' + red);
  }
  return lines;
}

function renderUnits(units) {
  const lines = [];
  sortUnits(units).forEach((unit) => {
    lines.push('UNIT id=' + unit.uid + ' side=' + unit.side + ' cls=' + unit.cls
      + ' str=' + unit.str + ' morale=' + unit.morale + ' zone=' + unit.zone);
  });
  lines.push('COUNT n=' + units.length);
  return lines;
}

module.exports = { mean, lowerMedian, readyCount, boardDigest, renderUnits, READY_MORALE, READY_STRENGTH };
