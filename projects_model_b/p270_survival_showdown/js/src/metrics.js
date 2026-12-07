"use strict";
const { currentWave, isAlive, enemyState } = require("./domain");

function integerMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function upperMedian(sortedValues) {
  if (sortedValues.length === 0) {
    return 0;
  }
  return sortedValues[Math.floor(sortedValues.length / 2)];
}

function percentile(sortedValues, percent) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const index = Math.floor(((sortedValues.length - 1) * percent) / 100);
  return sortedValues[index];
}

function renderState(player, score, kills, wave, tick, registry) {
  const status = isAlive(player) ? "alive" : "dead";
  return `STATE state=${status} hp=${player.hp} ammo=${player.ammo} armor=${player.armor} sector=${player.sector} wave=${wave} score=${score} kills=${kills} tick=${tick} alive=${registry.activeCount()} total=${registry.total()}`;
}

function renderSummary(player, registry, score, kills, tick) {
  const enemies = registry.all();
  const threats = enemies.map((enemy) => enemy.threat).sort((a, b) => a - b);
  const active = enemies.filter((enemy) => enemy.active);
  let topId = "none";
  if (active.length > 0) {
    const ranked = active.slice().sort((left, right) => {
      if (left.threat !== right.threat) {
        return right.threat - left.threat;
      }
      return left.ident < right.ident ? -1 : 1;
    });
    topId = ranked[0].ident;
  }
  const status = isAlive(player) ? "alive" : "dead";
  return `SUMMARY state=${status} hp=${player.hp} ammo=${player.ammo} armor=${player.armor} sector=${player.sector} wave=${currentWave(player, kills)} score=${score} kills=${kills} tick=${tick} alive=${registry.activeCount()} down=${registry.downCount()} total=${registry.total()} avg_threat=${integerMean(threats)} median_threat=${upperMedian(threats)} p90_threat=${percentile(threats, 90)} top_id=${topId}`;
}

function renderFilterHeader(matches, returned, total) {
  return `FILTER matches=${matches} returned=${returned} total=${total}`;
}

function renderEnemy(enemy) {
  return `ENEMY id=${enemy.ident} kind=${enemy.kind} hp=${enemy.hp} max_hp=${enemy.maxHp} threat=${enemy.threat} sector=${enemy.sector} state=${enemyState(enemy)}`;
}

module.exports = {
  integerMean, upperMedian, percentile, renderState, renderSummary,
  renderFilterHeader, renderEnemy,
};
