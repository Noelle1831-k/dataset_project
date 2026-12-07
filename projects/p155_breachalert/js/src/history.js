"use strict";

const { Item } = require("./store");

const HISTORY_LIMIT = 512;

class Snapshot {
  constructor(existed, item, iid) {
    this.existed = existed;
    this.iid = iid;
    if (item === null) {
      this.sev = 0;
      this.risk = 0;
      this.asset = "";
      this.state = "";
    } else {
      this.sev = item.sev;
      this.risk = item.risk;
      this.asset = item.asset;
      this.state = item.state;
    }
  }

  toItem() {
    return new Item(this.iid, this.sev, this.risk, this.asset, this.state);
  }
}

class History {
  constructor(limit = HISTORY_LIMIT) {
    this.limit = limit;
    this.entries = [];
  }

  record(existed, item, iid) {
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push(new Snapshot(existed, item, iid));
  }

  undo(store) {
    if (this.entries.length === 0) {
      return "ERR HISTORY";
    }
    const snap = this.entries.pop();
    const idx = store.find(snap.iid);
    if (idx >= 0) {
      store.removeAt(idx);
    }
    if (snap.existed) {
      const code = store.insert(snap.toItem());
      if (code !== null) {
        return code;
      }
    }
    return "OK UNDO " + this.entries.length;
  }

  size() {
    return this.entries.length;
  }
}

module.exports = { HISTORY_LIMIT, Snapshot, History };
