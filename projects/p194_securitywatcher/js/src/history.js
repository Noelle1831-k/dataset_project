"use strict";

class History {
  constructor() {
    this.records = [];
  }

  depth() {
    return this.records.length;
  }

  push(action, payload) {
    this.records.push({ action: action, payload: payload });
  }

  undo(store) {
    if (this.records.length === 0) {
      return null;
    }
    const rec = this.records.pop();
    if (rec.action === "ADD") {
      store.erase(rec.payload);
    } else if (rec.action === "OBSERVE") {
      const item = store.get(rec.payload.id);
      if (item !== undefined) {
        item.risk = rec.payload.risk;
        item.obs = rec.payload.obs;
        item.status = rec.payload.status;
      }
    } else if (rec.action === "QUARANTINE") {
      const item = store.get(rec.payload.id);
      if (item !== undefined) {
        item.status = rec.payload.status;
      }
    } else if (rec.action === "PURGE") {
      for (let i = 0; i < rec.payload.length; i += 1) {
        const item = store.get(rec.payload[i].id);
        if (item !== undefined) {
          item.status = rec.payload[i].status;
        }
      }
    }
    return rec.action;
  }
}

module.exports = { History };
