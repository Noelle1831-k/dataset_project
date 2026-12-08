"use strict";

const { ProtocolError, requireKeys, decodeInt, decodeRow } = require("./lexer");
const {
  ST_ARG, MAX_SNAPSHOTS, createDataset, addRow, replaceRows, buildColumns,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const {
  filterRows, dedupeRows, sortRows, reverseRows, rankTables,
} = require("./search");
const { renderReport } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function columnIndex(dataset, text) {
    const index = decodeInt(text);
    if (index < 0 || index >= dataset.columns.length) {
      throw new ProtocolError(ST_ARG);
    }
    return index;
  }

  function define(params) {
    requireKeys(params, ["id", "name", "cols"]);
    const dataset = createDataset({
      id: params.id, name: params.name, columns: buildColumns(params.cols),
    });
    registry.add(dataset);
    return [`OK DEFINE ${dataset.id} cols=${dataset.columns.length}`];
  }

  function append(params) {
    requireKeys(params, ["id", "vals"]);
    const dataset = registry.get(params.id);
    const values = decodeRow(params.vals, dataset.columns.length);
    journal.record(dataset, "APPEND");
    addRow(dataset, values);
    return [`OK APPEND ${dataset.id} rows=${dataset.rows.length}`];
  }

  function filter(params) {
    requireKeys(params, ["id", "col", "min", "max"]);
    const dataset = registry.get(params.id);
    const index = columnIndex(dataset, params.col);
    const low = decodeInt(params.min);
    const high = decodeInt(params.max);
    if (low > high) throw new ProtocolError(ST_ARG);
    const kept = filterRows(dataset.rows, index, low, high);
    journal.record(dataset, "FILTER");
    replaceRows(dataset, kept);
    return [`OK FILTER ${dataset.id} kept=${kept.length}`];
  }

  function format(params) {
    requireKeys(params, ["id", "action"], ["col"]);
    const dataset = registry.get(params.id);
    const action = params.action;
    let rows;
    if (action === "sort") {
      if (!Object.prototype.hasOwnProperty.call(params, "col")) {
        throw new ProtocolError(ST_ARG);
      }
      rows = sortRows(dataset.rows, columnIndex(dataset, params.col));
    } else if (action === "dedupe") {
      if (Object.prototype.hasOwnProperty.call(params, "col")) {
        throw new ProtocolError(ST_ARG);
      }
      rows = dedupeRows(dataset.rows);
    } else if (action === "reverse") {
      if (Object.prototype.hasOwnProperty.call(params, "col")) {
        throw new ProtocolError(ST_ARG);
      }
      rows = reverseRows(dataset.rows);
    } else {
      throw new ProtocolError(ST_ARG);
    }
    journal.record(dataset, "FORMAT");
    replaceRows(dataset, rows);
    return [`OK FORMAT ${dataset.id} ${action} rows=${rows.length}`];
  }

  function rollback(params) {
    requireKeys(params, ["id", "steps"]);
    const dataset = registry.get(params.id);
    const steps = decodeInt(params.steps);
    if (steps < 0 || steps > MAX_SNAPSHOTS) throw new ProtocolError(ST_ARG);
    const version = journal.rollback(dataset, steps);
    return [`OK ROLLBACK ${dataset.id} version=${version}`];
  }

  function report(params) {
    requireKeys(params, ["id"]);
    return renderReport(registry.get(params.id));
  }

  function leaderboard(params) {
    requireKeys(params, ["metric", "top"]);
    const metric = params.metric;
    if (!["sum", "rows", "unique"].includes(metric)) {
      throw new ProtocolError(ST_ARG);
    }
    const top = decodeInt(params.top);
    if (top < 1 || top > 20) throw new ProtocolError(ST_ARG);
    const rows = rankTables(registry.values(), metric, top);
    const lines = [`LEADERBOARD metric=${metric} count=${rows.length}`];
    rows.forEach(([ident, value], index) => {
      lines.push(`RANK pos=${index + 1} id=${ident} value=${value}`);
    });
    return lines;
  }

  return { define, append, filter, format, rollback, report, leaderboard };
}

module.exports = { createEngine };
