// Indexed racer repository exposed through a closure-based factory.
const { toRecord, fromRecord } = require("./domain");

function createRegistry() {
  const items = new Map();
  const all = () => Array.from(items.values()).sort((left, right) => {
    if (left.racerId < right.racerId) return -1;
    return left.racerId > right.racerId ? 1 : 0;
  });
  return {
    has(racerId) {
      return items.has(racerId);
    },
    add(racer) {
      if (items.has(racer.racerId)) return false;
      items.set(racer.racerId, racer);
      return true;
    },
    get(racerId) {
      return items.get(racerId);
    },
    all,
    count() {
      return items.size;
    },
    snapshot() {
      return all().map((racer) => toRecord(racer));
    },
    restore(records) {
      const rebuilt = new Map();
      for (const record of records) {
        const racer = fromRecord(record);
        if (!racer) throw new Error("corrupt snapshot");
        rebuilt.set(racer.racerId, racer);
      }
      items.clear();
      for (const [key, value] of rebuilt) items.set(key, value);
    },
  };
}

module.exports = { createRegistry };
