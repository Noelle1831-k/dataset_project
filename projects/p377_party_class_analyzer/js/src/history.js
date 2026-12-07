"use strict";

const HISTORY_LIMIT = 64;

class History {
  constructor() {
    this.records = [];
  }

  clear() {
    this.records = [];
  }

  size() {
    return this.records.length;
  }

  push(record) {
    if (this.records.length >= HISTORY_LIMIT) {
      this.records.shift();
    }
    this.records.push(record);
  }

  pushPick(cid) {
    this.push({ kind: "PICK", cid });
  }

  pushDrop(cid, index) {
    this.push({ kind: "DROP", cid, index });
  }

  pushUpdate(cid, item) {
    this.push({
      kind: "UPDATE",
      cid,
      atk: item.atk,
      dfn: item.dfn,
      util: item.util,
      cost: item.cost,
    });
  }

  undo(store) {
    if (this.records.length === 0) {
      return "ERR UNDO";
    }
    const record = this.records.pop();
    const kind = record.kind;
    const cid = record.cid;
    if (kind === "PICK") {
      const index = store.partyIndex(cid);
      if (index >= 0) {
        store.party.splice(index, 1);
      }
    } else if (kind === "DROP") {
      store.insertParty(cid, record.index);
    } else if (kind === "UPDATE") {
      const item = store.find(cid);
      if (item === null) {
        return "ERR UNDO";
      }
      item.atk = record.atk;
      item.dfn = record.dfn;
      item.util = record.util;
      item.cost = record.cost;
    }
    return `OK UNDO ${kind} id=${cid}`;
  }
}

module.exports = { HISTORY_LIMIT, History };
