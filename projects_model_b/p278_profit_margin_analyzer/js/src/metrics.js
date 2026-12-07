"use strict";

const { ensureKeys } = require("./lexer");
const { marginBps, formatPct, truncDiv, validId } = require("./domain");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  return left > right ? 1 : 0;
}

function createMetricsCalculator() {
  function meanBps(values) {
    if (values.length === 0) {
      return 0;
    }
    let total = 0;
    for (const value of values) {
      total += value;
    }
    return truncDiv(total, values.length);
  }

  function medianBps(values) {
    const data = values.slice().sort((left, right) => left - right);
    if (data.length === 0) {
      return 0;
    }
    const middle = Math.floor(data.length / 2);
    if (data.length % 2 === 1) {
      return data[middle];
    }
    return truncDiv(data[middle - 1] + data[middle], 2);
  }

  function percentileBps(values, percentile) {
    const data = values.slice().sort((left, right) => left - right);
    if (data.length === 0) {
      return 0;
    }
    const index = Math.floor(((data.length - 1) * percentile) / 100);
    return data[index];
  }

  function rollup(entities) {
    let revenue = 0;
    let cost = 0;
    const margins = [];
    let losses = 0;
    for (const entity of entities) {
      revenue += entity.revenue;
      cost += entity.cost;
      margins.push(entity.bps);
      if (entity.profit < 0) {
        losses += 1;
      }
    }
    const profit = revenue - cost;
    const best = entities.slice().sort((left, right) => {
      const delta = right.bps - left.bps;
      return delta === 0 ? compareText(left.id, right.id) : delta;
    })[0];
    const worst = entities.slice().sort((left, right) => {
      const delta = left.bps - right.bps;
      return delta === 0 ? compareText(left.id, right.id) : delta;
    })[0];
    const weighted = marginBps(revenue, cost);
    return `REPORT count=${entities.length} revenue=${revenue} cost=${cost} ` +
      `profit=${profit} margin_bps=${weighted} margin_pct=${formatPct(weighted)} ` +
      `avg_margin_bps=${meanBps(margins)} median_margin_bps=${medianBps(margins)} ` +
      `p90_margin_bps=${percentileBps(margins, 90)} loss_count=${losses} ` +
      `best_id=${best.id} worst_id=${worst.id}`;
  }

  function single(entity) {
    return `REPORT id=${entity.id} revenue=${entity.revenue} cost=${entity.cost} ` +
      `profit=${entity.profit} margin_bps=${entity.bps} ` +
      `margin_pct=${formatPct(entity.bps)} grade=${entity.grade} alert=${entity.alert}`;
  }

  return { meanBps, medianBps, percentileBps, rollup, single };
}

function runReport(registry, calculator, params) {
  const keyError = ensureKeys(params, ["id"]);
  if (keyError) {
    return [keyError];
  }
  if (registry.count() === 0) {
    return ["ERR EMPTY"];
  }
  if (!Object.prototype.hasOwnProperty.call(params, "id")) {
    return [calculator.rollup(registry.entities())];
  }
  if (!validId(params.id)) {
    return ["ERR ARG"];
  }
  const entity = registry.find(params.id);
  if (entity === undefined) {
    return ["ERR NOT_FOUND"];
  }
  return [calculator.single(entity)];
}

module.exports = { createMetricsCalculator, runReport };
