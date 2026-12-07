"use strict";

// Stateful mutation engine enforcing catalog policy before each write.

const domain = require("./domain");

function createOperationEngine(registry, journal) {
  return {
    registry,
    journal,

    applyAdd(summary) {
      if (registry.contains(summary.sid)) {
        return domain.ERR_DUP;
      }
      if (!journal.push("ADD", domain.snapshot(summary))) {
        return domain.ERR_FULL;
      }
      registry.insert(summary);
      return domain.OK;
    },

    applyUpdate(sid, updates) {
      const current = registry.get(sid);
      if (current === undefined) {
        return domain.ERR_NOTFOUND;
      }
      if (!journal.push("UPDATE", domain.snapshot(current))) {
        return domain.ERR_FULL;
      }
      registry.insert(domain.changed(current, updates));
      registry.updates += 1;
      return domain.OK;
    },

    applyRemove(sid) {
      const current = registry.get(sid);
      if (current === undefined) {
        return domain.ERR_NOTFOUND;
      }
      if (!journal.push("REMOVE", domain.snapshot(current))) {
        return domain.ERR_FULL;
      }
      registry.remove(sid);
      return domain.OK;
    },

    applyRollback() {
      const entry = journal.pop();
      if (entry === null) {
        return { code: domain.ERR_EMPTY, sid: "", op: "" };
      }
      const sid = entry.payload[0];
      if (entry.op === "ADD") {
        if (!registry.remove(sid)) {
          return { code: domain.ERR_NOTFOUND, sid, op: entry.op };
        }
      } else if (entry.op === "UPDATE") {
        if (registry.get(sid) === undefined) {
          return { code: domain.ERR_NOTFOUND, sid, op: entry.op };
        }
        registry.insert(domain.restore(entry.payload));
      } else {
        if (registry.contains(sid)) {
          return { code: domain.ERR_DUP, sid, op: entry.op };
        }
        registry.insert(domain.restore(entry.payload));
      }
      return { code: domain.OK, sid, op: entry.op };
    },
  };
}

module.exports = { createOperationEngine };
