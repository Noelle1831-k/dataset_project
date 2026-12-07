"use strict";

const CAPACITY = 4000;

class Item {
  constructor(iid, sev, risk, asset, state) {
    this.iid = iid;
    this.sev = sev;
    this.risk = risk;
    this.asset = asset;
    this.state = state;
  }

  clone() {
    return new Item(this.iid, this.sev, this.risk, this.asset, this.state);
  }
}

class Store {
  constructor(capacity = CAPACITY) {
    this.capacity = capacity;
    this.items = [];
  }

  find(iid) {
    let lo = 0;
    let hi = this.items.length - 1;
    while (lo <= hi) {
      const mid = Math.floor((lo + hi) / 2);
      const cur = this.items[mid].iid;
      if (cur === iid) {
        return mid;
      }
      if (cur < iid) {
        lo = mid + 1;
      } else {
        hi = mid - 1;
      }
    }
    return -1;
  }

  insert(item) {
    if (this.items.length >= this.capacity) {
      return "ERR FULL";
    }
    let pos = this.items.length;
    for (let i = 0; i < this.items.length; i += 1) {
      if (this.items[i].iid > item.iid) {
        pos = i;
        break;
      }
    }
    this.items.splice(pos, 0, item);
    return null;
  }

  removeAt(idx) {
    if (idx < 0 || idx >= this.items.length) {
      return null;
    }
    const removed = this.items[idx];
    this.items.splice(idx, 1);
    return removed;
  }

  count() {
    return this.items.length;
  }
}

module.exports = { CAPACITY, Item, Store };
