"use strict";

const domain = require("./domain");
const journalModule = require("./journal");
const metrics = require("./metrics");
const search = require("./search");

function createOperationEngine(registry) {
  const journal = journalModule.createJournal();

  function commit(snapshot, op, dsId, lines) {
    registry.markMutation();
    journal.record(snapshot, op, dsId);
    return lines;
  }

  function register(dsId, label) {
    if (registry.has(dsId)) {
      return [domain.ERR_DUP_ID];
    }
    if (registry.size() >= domain.MAX_DATASETS) {
      return [domain.ERR_LIMIT];
    }
    const snapshot = registry.snapshot();
    registry.create(dsId, label);
    return commit(snapshot, "REGISTER", dsId, [metrics.renderRegister(dsId, label)]);
  }

  function add(dsId, value) {
    const dataset = registry.get(dsId);
    if (dataset === undefined) {
      return [domain.ERR_NO_ID];
    }
    if (dataset.values.length >= domain.MAX_OBSERVATIONS) {
      return [domain.ERR_LIMIT];
    }
    const snapshot = registry.snapshot();
    if (!registry.addValue(dataset, value)) {
      return [domain.ERR_LIMIT];
    }
    const lines = [metrics.renderAdd(dsId, value, dataset.values.length)];
    return commit(snapshot, "ADD", dsId, lines);
  }

  function freq(dsId) {
    const dataset = registry.get(dsId);
    if (dataset === undefined) {
      return [domain.ERR_NO_ID];
    }
    return metrics.renderFreq(dataset, search.scanFrequency(dataset));
  }

  function leaderboard(dsId, limit) {
    const dataset = registry.get(dsId);
    if (dataset === undefined) {
      return [domain.ERR_NO_ID];
    }
    if (dataset.values.length === 0) {
      return [domain.ERR_EMPTY];
    }
    const rows = search.resolveLeaderboard(dataset, limit);
    return metrics.renderLeaderboard(dataset, rows, limit);
  }

  function stats(dsId) {
    const dataset = registry.get(dsId);
    if (dataset === undefined) {
      return [domain.ERR_NO_ID];
    }
    if (dataset.values.length === 0) {
      return [domain.ERR_EMPTY];
    }
    return [metrics.renderStats(dataset, metrics.evaluateMetrics(dataset))];
  }

  function filterRange(dsId, low, high) {
    if (low > high) {
      return [domain.ERR_RANGE];
    }
    const dataset = registry.get(dsId);
    if (dataset === undefined) {
      return [domain.ERR_NO_ID];
    }
    if (dataset.values.length === 0) {
      return [domain.ERR_EMPTY];
    }
    const scan = search.applyRangeScan(dataset, low, high);
    return [metrics.renderFilter(dataset, low, high, scan)];
  }

  function inspect(dsId) {
    const dataset = registry.get(dsId);
    if (dataset === undefined) {
      return [domain.ERR_NO_ID];
    }
    const lines = [
      metrics.renderInspect(
        dataset,
        registry.currentRevision(),
        journal.depth(),
        journal.lastOp()
      ),
    ];
    return lines;
  }

  function rollback(count) {
    const undone = journal.undo(count, registry);
    return [metrics.renderRollback(undone, registry.currentRevision())];
  }

  return { register, add, freq, leaderboard, stats, filterRange, inspect, rollback };
}

module.exports = { createOperationEngine };
