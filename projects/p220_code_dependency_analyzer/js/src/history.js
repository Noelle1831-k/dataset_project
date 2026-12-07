"use strict";

const { Node } = require("./store");

const HIST_ADD = 1;
const HIST_DEL = 2;
const HIST_DEP = 3;
const HIST_UNDEP = 4;
const MAX_HISTORY = 20000;

class History {
  constructor(limit) {
    this.entries = [];
    this.limit = limit === undefined ? MAX_HISTORY : limit;
  }

  record(kind, payload) {
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push([kind, payload]);
  }

  depth() {
    return this.entries.length;
  }

  applyInverse(store, kind, payload) {
    if (kind === HIST_ADD) {
      const nid = payload[0];
      store.dropIncident(nid);
      store.dropNode(nid);
      return true;
    }
    if (kind === HIST_DEL) {
      const fields = payload[0];
      const edges = payload[1];
      if (store.get(fields[0]) !== null) {
        return false;
      }
      store.restoreNode(new Node(fields[0], fields[1], fields[2], fields[3]));
      for (const edge of edges) {
        if (store.hasNode(edge[0]) && store.hasNode(edge[1])) {
          store.addEdge(edge[0], edge[1]);
        }
      }
      return true;
    }
    if (kind === HIST_DEP) {
      store.dropEdge(payload[0], payload[1]);
      return true;
    }
    if (kind === HIST_UNDEP) {
      if (store.hasNode(payload[0]) && store.hasNode(payload[1])) {
        store.addEdge(payload[0], payload[1]);
      }
      return true;
    }
    return false;
  }

  undo(store, count) {
    let applied = 0;
    while (applied < count && this.entries.length > 0) {
      const entry = this.entries.pop();
      const kind = entry[0];
      const payload = entry[1];
      if (this.applyInverse(store, kind, payload)) {
        applied += 1;
      }
    }
    return applied;
  }
}

module.exports = {
  History,
  HIST_ADD,
  HIST_DEL,
  HIST_DEP,
  HIST_UNDEP,
  MAX_HISTORY,
};
