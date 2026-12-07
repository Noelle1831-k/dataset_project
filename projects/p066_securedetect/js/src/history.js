"use strict";

const { STATUS_ACTIVE } = require("./parser");

class History {
  constructor() {
    this.actions = [];
    this.events = [];
  }

  record(action, aid, payload) {
    this.actions.push({ action, aid, payload });
    this.events.push({ action, aid });
  }

  depth() {
    return this.actions.length;
  }

  undo(store) {
    if (this.actions.length === 0) {
      return null;
    }
    const entry = this.actions.pop();
    const { action, aid, payload } = entry;
    if (action === "ADD") {
      store.remove(aid);
    } else if (action === "UPDATE") {
      const alert = store.get(aid);
      if (alert !== undefined) {
        alert.severity = payload[0];
        alert.score = payload[1];
      }
    } else if (action === "MITIGATE") {
      const alert = store.get(aid);
      if (alert !== undefined) {
        alert.status = STATUS_ACTIVE;
      }
    } else if (action === "DEL") {
      store.put(payload);
    }
    return entry;
  }

  eventCount() {
    return this.events.length;
  }

  logLines() {
    const lines = ["LOG " + this.events.length];
    let seq = 0;
    for (const event of this.events) {
      seq += 1;
      lines.push("EVT " + seq + " " + event.action + " " + event.aid);
    }
    return lines;
  }
}

module.exports = { History };
