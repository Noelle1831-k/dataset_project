"use strict";

const domain = require("./domain");
const metrics = require("./metrics");
const search = require("./search");

function createOperations(registry, journal) {
  function create(ident, target, k) {
    const code = domain.checkNewDataset(ident, target, k, registry.has(ident), registry.size());
    if (code !== null) return ["ERR " + code];
    const dataset = domain.createDataset(ident, target, k);
    registry.add(dataset);
    return [`OK DATASET id=${ident} rows=0 k=${k} target=${target}`];
  }

  function add(ident, feats, label) {
    const dataset = registry.get(ident);
    if (dataset === null) return ["ERR NOT_FOUND"];
    const code = domain.checkNewRow(dataset, feats, label);
    if (code !== null) return ["ERR " + code];
    journal.push(ident, "ADD", dataset);
    dataset.rows.push({ feats: feats.slice(), label, index: dataset.rows.length });
    domain.invalidate(dataset);
    registry.noteAdd(1);
    return [`OK ADD id=${ident} rows=${dataset.rows.length} nf=${domain.widthOf(dataset)}`];
  }

  function train(ident) {
    const dataset = registry.get(ident);
    if (dataset === null) return ["ERR NOT_FOUND"];
    if (dataset.rows.length === 0) return ["ERR EMPTY"];
    if (dataset.rows.length < dataset.k) return ["ERR EMPTY"];
    journal.push(ident, "TRAIN", dataset);
    dataset.trained = true;
    dataset.maeBp = 0;
    dataset.exact = 0;
    dataset.hasEval = false;
    return [`OK TRAIN id=${ident} rows=${dataset.rows.length} k=${dataset.k} target=${dataset.target}`];
  }

  function predict(ident, feats) {
    const dataset = registry.get(ident);
    if (dataset === null) return ["ERR NOT_FOUND"];
    if (feats === null) return ["ERR BAD_ARG"];
    if (!dataset.trained) return ["ERR STATE"];
    if (feats.length !== domain.widthOf(dataset)) return ["ERR BAD_ARG"];
    const used = Math.min(dataset.k, dataset.rows.length);
    const neighbors = search.rankNeighbors(feats, dataset.rows, used, -1);
    const value = metrics.predictValue(neighbors);
    const dist = metrics.totalDistance(neighbors);
    return [`OK PREDICT id=${ident} value=${value} used=${used} dist=${dist}`];
  }

  function evaluate(ident) {
    const dataset = registry.get(ident);
    if (dataset === null) return ["ERR NOT_FOUND"];
    if (!dataset.trained) return ["ERR STATE"];
    if (dataset.rows.length < 2) return ["ERR EMPTY"];
    let totalError = 0;
    let exact = 0;
    const count = dataset.rows.length;
    for (const row of dataset.rows) {
      const used = Math.min(dataset.k, count - 1);
      const neighbors = search.rankNeighbors(row.feats, dataset.rows, used, row.index);
      const predicted = metrics.predictValue(neighbors);
      const error = Math.abs(predicted - row.label);
      totalError += error;
      if (error === 0) exact += 1;
    }
    dataset.maeBp = metrics.maeBasisPoints(totalError, count);
    dataset.exact = exact;
    dataset.hasEval = true;
    return [`OK EVAL id=${ident} mae_bp=${dataset.maeBp} exact=${exact} samples=${count}`];
  }

  function undo(ident) {
    if (!registry.has(ident)) return ["ERR NOT_FOUND"];
    const entry = journal.pop(ident);
    if (entry === null) return ["ERR EMPTY"];
    const dataset = registry.get(ident);
    domain.adoptDataset(dataset, entry.snapshot);
    return [`OK UNDO id=${ident} action=${entry.action} rows=${dataset.rows.length}`];
  }

  function report() {
    const evaluated = search.byErrorThenId(registry.evaluated());
    const lines = [];
    evaluated.forEach((dataset, position) => {
      lines.push(metrics.formatRank(position + 1, dataset));
    });
    const summary = registry.summary();
    lines.push(metrics.formatSummary(summary.datasets, summary.evaluated));
    return lines;
  }

  return { create, add, train, predict, evaluate, undo, report };
}

module.exports = { createOperations };
