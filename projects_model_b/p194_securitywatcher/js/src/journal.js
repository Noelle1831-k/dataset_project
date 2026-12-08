"use strict";

const { cloneEntity } = require("./domain");

function createJournal() {
  const records = [];

  function recordRegister(ident) {
    records.push({ ident, before: null });
  }

  function recordMutation(entity) {
    records.push({ ident: entity.ident, before: cloneEntity(entity) });
  }

  function size() {
    return records.length;
  }

  function replay(registry, count) {
    if (count > records.length) {
      return { restored: 0, code: "NO_HISTORY" };
    }
    let restored = 0;
    for (let index = 0; index < count; index += 1) {
      const record = records.pop();
      if (record.before === null) {
        registry.remove(record.ident);
      } else {
        registry.put(cloneEntity(record.before));
      }
      restored += 1;
    }
    return { restored, code: null };
  }

  return { recordRegister, recordMutation, size, replay };
}

module.exports = { createJournal };
