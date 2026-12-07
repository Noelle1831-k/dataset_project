// Stateful element operations and mutation policies.
const { CliError, decodeWord, requireFields } = require("./lexer");
const { buildElement, buildGrid, defaultGrid, updateElement } = require("./domain");
const { parseRollback } = require("./journal");
const ADD_FIELDS = ["id", "kind", "x", "y", "w", "h", "layer", "style", "label"];
const CORE_FIELDS = ["id", "kind", "x", "y", "w", "h", "layer", "style"];
const UPDATE_FIELDS = ADD_FIELDS.slice();

function createEngine(registry, journal, initialGrid) {
  let grid = initialGrid || defaultGrid();

  function add(fields) {
    requireFields(fields, ADD_FIELDS, CORE_FIELDS);
    const entry = buildElement(fields);
    if (registry.has(entry.id)) throw new CliError("DUP");
    journal.record(registry);
    registry.add(entry);
    return entry.id;
  }

  function update(fields) {
    requireFields(fields, UPDATE_FIELDS, ["id"]);
    const id = decodeWord(fields.id, "id");
    const entry = registry.get(id);
    const candidate = updateElement(entry, fields);
    journal.record(registry);
    registry.replace(candidate);
    return id;
  }

  function remove(fields) {
    requireFields(fields, ["id"], ["id"]);
    const id = decodeWord(fields.id, "id");
    registry.get(id);
    journal.record(registry);
    registry.remove(id);
    return id;
  }

  function rollback(fields) {
    return journal.rollback(registry, parseRollback(fields));
  }

  function setGrid(fields) {
    requireFields(fields, ["cols", "rows", "cell", "gap"], ["cols", "rows", "cell", "gap"]);
    grid = buildGrid(fields);
    return grid;
  }

  return { registry, add, update, remove, rollback, setGrid, getGrid: () => grid };
}

module.exports = { createEngine, ADD_FIELDS, UPDATE_FIELDS };
