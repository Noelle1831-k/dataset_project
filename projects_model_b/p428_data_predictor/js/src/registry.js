"use strict";

const domain = require("./domain");

function createRegistry() {
  const datasets = new Map();
  let totalAdds = 0;

  function has(ident) {
    return datasets.has(ident);
  }

  function get(ident) {
    return datasets.has(ident) ? datasets.get(ident) : null;
  }

  function add(dataset) {
    datasets.set(dataset.ident, dataset);
  }

  function size() {
    return datasets.size;
  }

  function ids() {
    return Array.from(datasets.keys()).sort();
  }

  function evaluated() {
    return ids()
      .map((key) => datasets.get(key))
      .filter((dataset) => dataset.hasEval);
  }

  function noteAdd(rows) {
    totalAdds += rows;
  }

  function summary() {
    const ranked = evaluated();
    let rows = 0;
    for (const dataset of datasets.values()) rows += dataset.rows.length;
    return { datasets: datasets.size, evaluated: ranked.length, rows, adds: totalAdds };
  }

  function capacityLeft() {
    return domain.MAX_DATASETS - datasets.size;
  }

  return { has, get, add, size, ids, evaluated, noteAdd, summary, capacityLeft };
}

module.exports = { createRegistry };
