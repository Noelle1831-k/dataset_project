"use strict";

const { ensureKeys, readChoice, readInt } = require("./lexer");

const FILTER_MIN = -1000000000;
const FILTER_MAX = 1000000000;
const DEFAULT_LIMIT = 100;
const MAX_LIMIT = 1000;

function metricValue(entity, metric) {
  if (metric === "revenue") {
    return entity.revenue;
  }
  if (metric === "profit") {
    return entity.profit;
  }
  if (metric === "margin") {
    return entity.bps;
  }
  return entity.profit;
}

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function ordered(entities, sortKey, order) {
  const copy = entities.slice();
  copy.sort((left, right) => {
    if (sortKey === "id") {
      const byId = compareText(left.id, right.id);
      return order === "desc" ? -byId : byId;
    }
    const delta = metricValue(left, sortKey) - metricValue(right, sortKey);
    if (delta !== 0) {
      return order === "desc" ? -delta : delta;
    }
    return compareText(left.id, right.id);
  });
  return copy;
}

function renderRow(entity) {
  return `ROW id=${entity.id} revenue=${entity.revenue} cost=${entity.cost} ` +
    `profit=${entity.profit} margin_bps=${entity.bps} grade=${entity.grade}`;
}

function createSearchService(registry) {
  function filter(params) {
    const keyError = ensureKeys(params, ["min_bps", "max_bps", "sort", "order", "limit"]);
    if (keyError) {
      return [keyError];
    }
    const minimum = readInt(params, "min_bps", {
      defaultValue: FILTER_MIN, minimum: FILTER_MIN, maximum: FILTER_MAX,
    });
    if (minimum.error) {
      return [minimum.error];
    }
    const maximum = readInt(params, "max_bps", {
      defaultValue: FILTER_MAX, minimum: FILTER_MIN, maximum: FILTER_MAX,
    });
    if (maximum.error) {
      return [maximum.error];
    }
    if (minimum.value > maximum.value) {
      return ["ERR BOUNDS"];
    }
    const sortKey = readChoice(params, "sort", ["margin", "revenue", "profit", "id"], "id");
    if (sortKey.error) {
      return [sortKey.error];
    }
    const order = readChoice(params, "order", ["asc", "desc"], "asc");
    if (order.error) {
      return [order.error];
    }
    const limit = readInt(params, "limit", { defaultValue: DEFAULT_LIMIT, minimum: 1, maximum: MAX_LIMIT });
    if (limit.error) {
      return [limit.error];
    }
    if (registry.count() === 0) {
      return ["ERR EMPTY"];
    }
    const selected = registry.entities().filter((entity) =>
      minimum.value <= entity.bps && entity.bps <= maximum.value);
    if (selected.length === 0) {
      return ["ERR EMPTY"];
    }
    const ranked = ordered(selected, sortKey.value, order.value);
    const lines = [`FILTER count=${selected.length}`];
    for (const entity of ranked.slice(0, limit.value)) {
      lines.push(renderRow(entity));
    }
    return lines;
  }

  function leaderboard(params) {
    const keyError = ensureKeys(params, ["top", "metric", "order"]);
    if (keyError) {
      return [keyError];
    }
    const top = readInt(params, "top", { defaultValue: 3, minimum: 1, maximum: 100 });
    if (top.error) {
      return [top.error];
    }
    const metric = readChoice(params, "metric", ["margin", "profit", "revenue"], "margin");
    if (metric.error) {
      return [metric.error];
    }
    const order = readChoice(params, "order", ["asc", "desc"], "desc");
    if (order.error) {
      return [order.error];
    }
    if (registry.count() === 0) {
      return ["ERR EMPTY"];
    }
    const ranked = ordered(registry.entities(), metric.value, order.value);
    const shown = Math.min(top.value, ranked.length);
    const lines = [`LEADERBOARD metric=${metric.value} order=${order.value} count=${shown}`];
    for (let index = 0; index < shown; index += 1) {
      const entity = ranked[index];
      lines.push(`RANK rank=${index + 1} id=${entity.id} value=${metricValue(entity, metric.value)}`);
    }
    return lines;
  }

  return { filter, leaderboard };
}

module.exports = { metricValue, ordered, createSearchService };
