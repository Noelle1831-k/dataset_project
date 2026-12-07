"use strict";
function createRegistry() {
  const records = new Map();
  return {
    count() { return records.size; },
    has(rid) { return records.has(rid); },
    get(rid) { return records.get(rid); },
    add(record) { if (records.has(record.rid)) return false; records.set(record.rid, record); return true; },
    remove(rid) { return records.delete(rid); },
    replace(record) { records.set(record.rid, record); },
    records() { return Array.from(records.values()); },
    bySymptom(symptom) {
      const selected = [];
      for (const record of records.values()) {
        if (record.symptom === symptom) selected.push(record);
      }
      return selected;
    }
  };
}
module.exports = { createRegistry };
