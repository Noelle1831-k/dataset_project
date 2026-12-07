// Indexed element repository and aggregate counters.
const { CliError } = require("./lexer");

function compareId(left, right) {
  if (left === right) return 0;
  return left < right ? -1 : 1;
}

function createRegistry() {
  let items = new Map();

  function has(id) {
    return items.has(id);
  }

  function add(entry) {
    if (items.has(entry.id)) throw new CliError("DUP");
    items.set(entry.id, entry);
  }

  function get(id) {
    if (!items.has(id)) throw new CliError("NOT_FOUND");
    return items.get(id);
  }

  function replace(entry) {
    if (!items.has(entry.id)) throw new CliError("NOT_FOUND");
    items.set(entry.id, entry);
  }

  function remove(id) {
    const entry = get(id);
    items.delete(id);
    return entry;
  }

  function all() {
    return Array.from(items.values()).sort((a, b) => compareId(a.id, b.id));
  }

  function snapshot() {
    return all().map((entry) => Object.assign({}, entry));
  }

  function restore(records) {
    items = new Map(records.map((record) => [record.id, Object.assign({}, record)]));
  }

  function kindCounts() {
    const counts = { shape: 0, icon: 0, image: 0, label: 0 };
    for (const entry of items.values()) counts[entry.kind] += 1;
    return counts;
  }

  function layerCounts() {
    const counts = {};
    for (const entry of items.values()) counts[entry.layer] = (counts[entry.layer] || 0) + 1;
    return counts;
  }

  return { has, add, get, replace, remove, all, snapshot, restore, kindCounts, layerCounts,
    count: () => items.size };
}

module.exports = { createRegistry, compareId };
