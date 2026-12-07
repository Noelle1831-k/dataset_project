'use strict';

function copySeries(series) {
  return Object.assign({}, series, { values: series.values.slice() });
}

function createRegistry() {
  const items = {};
  const metrics = {};

  function add(series) {
    if (Object.prototype.hasOwnProperty.call(items, series.ident)) throw new Error('DUPLICATE');
    items[series.ident] = series;
    metrics[series.metric] = (metrics[series.metric] || 0) + 1;
  }

  function get(ident) {
    if (!Object.prototype.hasOwnProperty.call(items, ident)) throw new Error('NOT_FOUND');
    return items[ident];
  }

  function remove(ident) {
    const series = get(ident);
    delete items[ident];
    metrics[series.metric] -= 1;
    if (metrics[series.metric] <= 0) delete metrics[series.metric];
    return series;
  }

  function all() {
    return Object.keys(items).sort().map((key) => items[key]);
  }

  function metricCount(metric) {
    return metrics[metric] || 0;
  }

  function retag(series, metric) {
    const oldMetric = series.metric;
    metrics[oldMetric] -= 1;
    if (metrics[oldMetric] <= 0) delete metrics[oldMetric];
    series.metric = metric;
    metrics[metric] = (metrics[metric] || 0) + 1;
  }

  function size() {
    return Object.keys(items).length;
  }

  function snapshot() {
    const cloned = {};
    for (const key of Object.keys(items)) cloned[key] = copySeries(items[key]);
    return cloned;
  }

  function restore(state) {
    for (const key of Object.keys(items)) delete items[key];
    for (const key of Object.keys(metrics)) delete metrics[key];
    for (const key of Object.keys(state)) {
      items[key] = copySeries(state[key]);
      const metric = items[key].metric;
      metrics[metric] = (metrics[metric] || 0) + 1;
    }
  }

  return { add, get, remove, all, metricCount, retag, size, snapshot, restore };
}

module.exports = { createRegistry };
