"use strict";

const domain = require("./domain");
const search = require("./search");

function mean(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function median(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((pct * ordered.length + 99) / 100);
  let index = rank - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function outlierCount(values) {
  if (values.length === 0) {
    return 0;
  }
  const center = mean(values);
  const low = Math.floor(center / 2);
  const high = center * 2;
  let count = 0;
  for (const value of values) {
    if (value < low || value > high) {
      count += 1;
    }
  }
  return count;
}

function holderCount(registry, team) {
  let total = 0;
  for (const name of domain.ZONE_NAMES) {
    if (registry.zones[name].holder === team) {
      total += 1;
    }
  }
  return total;
}

function teamScore(registry, team) {
  const roster = registry.teamUnits(team);
  let active = 0;
  let totalDamage = 0;
  let kills = 0;
  for (const unit of roster) {
    totalDamage += unit.damage;
    kills += unit.kills;
    if (unit.status === domain.STATUS_ACTIVE) {
      active += 1;
    }
  }
  return active * 100 + kills * 50 + holderCount(registry, team) * 300 + Math.floor(totalDamage / 10);
}

function formatUnit(unit) {
  return `UNIT id=${unit.callsign} team=${unit.team} weapon=${unit.weapon} hp=${unit.hp}/${unit.maxHp} armor=${unit.armor} damage=${unit.damage} kills=${unit.kills} status=${unit.status} zone=${unit.lastZone}`;
}

function formatTeam(registry, team) {
  const roster = registry.teamUnits(team);
  let hp = 0;
  let maxHp = 0;
  let damage = 0;
  let kills = 0;
  let active = 0;
  for (const unit of roster) {
    hp += unit.hp;
    maxHp += unit.maxHp;
    damage += unit.damage;
    kills += unit.kills;
    if (unit.status === domain.STATUS_ACTIVE) {
      active += 1;
    }
  }
  const zones = holderCount(registry, team);
  return `TEAM name=${team} units=${roster.length} active=${active} hp=${hp}/${maxHp} damage=${damage} kills=${kills} zones=${zones} score=${teamScore(registry, team)}`;
}

function summaryLine(registry) {
  const roster = registry.allUnits();
  if (roster.length === 0) {
    return "SUMMARY count=0 damage=0 kills=0 hp_mean=0 hp_median=0 hp_p90=0 outliers=0 history=0";
  }
  const hpValues = roster.map((unit) => unit.hp);
  let damage = 0;
  let kills = 0;
  for (const unit of roster) {
    damage += unit.damage;
    kills += unit.kills;
  }
  return `SUMMARY count=${roster.length} damage=${damage} kills=${kills} hp_mean=${mean(hpValues)} hp_median=${median(hpValues)} hp_p90=${percentile(hpValues, 90)} outliers=${outlierCount(hpValues)} history=${roster.length}`;
}

function reportLines(registry, metric, limit) {
  const ranked = search.rankUnits(registry.allUnits(), metric, limit);
  const lines = [];
  let position = 1;
  for (const unit of ranked) {
    lines.push(`RANK n=${position} id=${unit.callsign} team=${unit.team} metric=${metric} value=${search.metricValue(unit, metric)}`);
    position += 1;
  }
  lines.push(summaryLine(registry));
  return lines;
}

module.exports = { mean, median, percentile, outlierCount, holderCount, teamScore, formatUnit, formatTeam, summaryLine, reportLines };
