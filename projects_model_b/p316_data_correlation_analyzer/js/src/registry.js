// Indexed observation repository with deterministic traversal order.
const lexer = require("./lexer");
const domain = require("./domain");

function compareText(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const store = new Map();

  function count() {
    return store.size;
  }

  function has(oid) {
    return store.has(oid);
  }

  function mustGet(oid) {
    const row = store.get(oid);
    if (row === undefined) {
      throw lexer.makeError("NO_ID", oid);
    }
    return row;
  }

  function add(observation) {
    if (store.has(observation.id)) {
      throw lexer.makeError("DUP_ID", observation.id);
    }
    if (store.size >= domain.MAX_OBS) {
      throw lexer.makeError("CAP", "observations");
    }
    store.set(observation.id, observation);
    return observation;
  }

  function remove(oid) {
    mustGet(oid);
    store.delete(oid);
    return oid;
  }

  function patch(oid, changes) {
    const row = mustGet(oid);
    let changed = 0;
    for (const varName of Object.keys(changes)) {
      if (!Object.prototype.hasOwnProperty.call(row.values, varName)) {
        changed += 1;
      } else if (row.values[varName] !== changes[varName]) {
        changed += 1;
      }
      row.values[varName] = changes[varName];
    }
    return changed;
  }

  function sortedIds() {
    return Array.from(store.keys()).sort(compareText);
  }

  function rows() {
    return sortedIds().map((oid) => store.get(oid));
  }

  function variables() {
    const seen = new Set();
    for (const row of store.values()) {
      for (const name of Object.keys(row.values)) {
        seen.add(name);
      }
    }
    return Array.from(seen).sort(compareText);
  }

  function snapshot() {
    const copy = {};
    for (const oid of store.keys()) {
      copy[oid] = Object.assign({}, store.get(oid).values);
    }
    return copy;
  }

  function restore(snapshotMap) {
    store.clear();
    for (const oid of Object.keys(snapshotMap)) {
      store.set(oid, { id: oid, values: Object.assign({}, snapshotMap[oid]) });
    }
  }

  return {
    count,
    has,
    mustGet,
    add,
    remove,
    patch,
    sortedIds,
    rows,
    variables,
    snapshot,
    restore,
  };
}

module.exports = { createRegistry, compareText };
