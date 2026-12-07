"use strict";

const { MAX_COLS, MIN_COLS, sameValues, getRow, putRow, deleteRow } = require("./domain");
const { DecodeError, decodeColumns, isValidId, parseUnsigned } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function error(code) {
  return [`ERR ${code}`];
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function ids(tokens, positions) {
    for (const position of positions) {
      if (!isValidId(tokens[position])) return false;
    }
    return true;
  }

  function register(tokens) {
    if (tokens.length !== 3) return error("ARGS");
    if (!ids(tokens, [1])) return error("ID");
    let ncols;
    try {
      ncols = parseUnsigned(tokens[2], MIN_COLS, MAX_COLS);
    } catch (exc) {
      if (exc instanceof DecodeError) return error(exc.code);
      throw exc;
    }
    if (registry.contains(tokens[1])) return error("EXISTS");
    const dataset = registry.add(tokens[1], ncols);
    return [`OK REGISTER ${dataset.ident} cols=${dataset.ncols}`];
  }

  function upsert(tokens) {
    if (tokens.length !== 4) return error("ARGS");
    if (!ids(tokens, [1, 2])) return error("ID");
    const dataset = registry.get(tokens[1]);
    if (!dataset) return error("NO_DATASET");
    let values;
    try {
      values = decodeColumns(tokens[3], dataset.ncols);
    } catch (exc) {
      if (exc instanceof DecodeError) return error(exc.code);
      throw exc;
    }
    const rowId = tokens[2];
    const old = getRow(dataset, rowId);
    let outcome;
    if (old !== undefined && sameValues(old, values)) {
      outcome = "SAME";
    } else if (old === undefined) {
      journal.record(dataset.ident, rowId, false, []);
      putRow(dataset, rowId, values);
      outcome = "NEW";
    } else {
      journal.record(dataset.ident, rowId, true, old);
      putRow(dataset, rowId, values);
      outcome = "UPDATE";
    }
    return [`OK UPSERT ${dataset.ident} ${rowId} ${outcome}`];
  }

  function remove(tokens) {
    if (tokens.length !== 3) return error("ARGS");
    if (!ids(tokens, [1, 2])) return error("ID");
    const dataset = registry.get(tokens[1]);
    if (!dataset) return error("NO_DATASET");
    const rowId = tokens[2];
    const old = getRow(dataset, rowId);
    if (old === undefined) return error("NO_ROW");
    journal.record(dataset.ident, rowId, true, old);
    deleteRow(dataset, rowId);
    return [`OK REMOVE ${dataset.ident} ${rowId}`];
  }

  function rollback(tokens) {
    if (tokens.length !== 3) return error("ARGS");
    if (!ids(tokens, [1])) return error("ID");
    const dataset = registry.get(tokens[1]);
    if (!dataset) return error("NO_DATASET");
    let steps;
    try {
      steps = parseUnsigned(tokens[2], 0, 10000);
    } catch (exc) {
      if (exc instanceof DecodeError) return error(exc.code);
      throw exc;
    }
    if (steps > 0 && journal.count(dataset.ident) === 0) return error("EMPTY");
    const applied = journal.undo(dataset, steps);
    return [`OK ROLLBACK ${dataset.ident} ${applied}`];
  }

  return { registry, journal, register, upsert, remove, rollback };
}

module.exports = { createOperationEngine };
