"use strict";
// Inverse-operation stack providing deterministic rollback.

class History {
  constructor(limit) {
    this.frames = [];
    this.limit = limit === undefined ? 4096 : limit;
  }

  depth() {
    return this.frames.length;
  }

  push(frame) {
    if (this.frames.length >= this.limit) {
      this.frames.shift();
    }
    this.frames.push(frame);
  }

  recordAdd(receipt) {
    this.push({ op: "ADD", rid: receipt.rid, snap: receipt.clone() });
  }

  recordUpd(receipt, field) {
    this.push({ op: "UPD", rid: receipt.rid, field: field, old: receipt[field] });
  }

  recordDel(receipt) {
    this.push({ op: "DEL", rid: receipt.rid, snap: receipt.clone() });
  }

  undo(store) {
    if (this.frames.length === 0) {
      return "ERR UNDO";
    }
    const frame = this.frames.pop();
    const op = frame.op;
    const rid = frame.rid;
    if (op === "ADD") {
      store.remove(rid);
    } else if (op === "DEL") {
      store.restore(frame.snap);
    } else if (op === "UPD") {
      const receipt = store.get(rid);
      if (receipt !== null) {
        receipt[frame.field] = frame.old;
      }
    }
    return "OK UNDO " + op + " " + rid;
  }
}

module.exports = { History };
