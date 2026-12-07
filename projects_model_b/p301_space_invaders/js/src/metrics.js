"use strict";

function meanBp(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor((total * 10000) / count);
}

function medianInt(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function describeStats(rows, registry) {
  const total = rows.length;
  const alive = registry.aliveCount();
  const dead = total - alive;
  const hpNow = registry.hpTotal();
  const hpCap = rows.reduce((sum, alien) => sum + alien.maxHp, 0);
  const xTotal = rows.reduce((sum, alien) => sum + alien.x, 0);
  const xMedian = medianInt(rows.map((alien) => alien.x));
  return `STATS total=${total} alive=${alive} dead=${dead} hp=${hpNow} hp_max=${hpCap} x_mean_bp=${meanBp(xTotal, total)} x_median=${xMedian}`;
}

module.exports = { meanBp, medianInt, describeStats };
