"use strict";

const { makeFlow, riskScore } = require("./store");

const HISTORY_LIMIT = 128;

class Journal {
  constructor() {
    this.stack = [];
  }

  depth() {
    return this.stack.length;
  }

  push(entry) {
    this.stack.push(entry);
    if (this.stack.length > HISTORY_LIMIT) {
      this.stack = this.stack.slice(1);
    }
  }

  recordAdd(flow) {
    const snapshot = Object.assign({}, flow);
    this.push({ op: "ADD", id: snapshot.id, flow: snapshot });
  }

  recordUpdate(flowId, nbytes, flags) {
    this.push({ op: "UPD", id: flowId, bytes: nbytes, flags: flags });
  }

  recordDelete(flow) {
    const snapshot = Object.assign({}, flow);
    this.push({ op: "DEL", id: snapshot.id, flow: snapshot });
  }

  undo(store) {
    if (this.stack.length === 0) {
      return { code: "ERR UNDO", op: null, id: 0, score: 0 };
    }
    const entry = this.stack.pop();
    const op = entry.op;
    const flowId = entry.id;
    if (op === "ADD") {
      store.remove(flowId);
      return { code: null, op: op, id: flowId, score: 0 };
    }
    if (op === "UPD") {
      const flow = store.get(flowId);
      if (flow === undefined) {
        return { code: "ERR NOENT", op: null, id: 0, score: 0 };
      }
      flow.bytes = entry.bytes;
      flow.flags = entry.flags;
      return { code: null, op: op, id: flowId, score: riskScore(flow) };
    }
    let flow = store.get(flowId);
    if (flow === undefined) {
      flow = makeFlow(
        entry.flow.id,
        entry.flow.src,
        entry.flow.dst,
        entry.flow.port,
        entry.flow.bytes,
        entry.flow.flags
      );
      store.insert(flow);
    }
    return { code: null, op: op, id: flowId, score: riskScore(flow) };
  }
}

module.exports = { Journal, HISTORY_LIMIT };
