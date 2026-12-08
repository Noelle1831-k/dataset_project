// Indexed in-memory series repository with canonical ascending-id scans.

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();
  return {
    create(series) {
      items.set(series.ident, series);
      return series;
    },
    get(ident) {
      return items.get(ident);
    },
    remove(ident) {
      return items.delete(ident);
    },
    clear() {
      items.clear();
    },
    ids() {
      return Array.from(items.keys()).sort(compareIds);
    },
    series() {
      return Array.from(items.values()).sort((a, b) => compareIds(a.ident, b.ident));
    },
    count() {
      return items.size;
    },
    pointTotal() {
      let total = 0;
      for (const item of items.values()) total += item.points.length;
      return total;
    },
  };
}

function createRegistrySnapshot(registry) {
  return {
    allSeries() {
      return registry.series();
    },
    size() {
      return registry.count();
    },
  };
}

module.exports = { createRegistry, createRegistrySnapshot, compareIds };
