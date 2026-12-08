// Name-indexed dataset collection implemented as a module closure.
const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  return {
    get(ident) {
      return items.get(ident);
    },
    add(dataset) {
      if (items.size >= domain.MAX_DATASETS) return false;
      items.set(dataset.ident, dataset);
      return true;
    },
    remove(ident) {
      const found = items.get(ident);
      if (found === undefined) return undefined;
      items.delete(ident);
      return found;
    },
    count() {
      return items.size;
    },
  };
}

module.exports = { createRegistry };
