"use strict";

const { copyTile } = require("./store");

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

  recordPlaceNew(tileId) {
    this.records.push({ kind: "place_new", id: tileId });
  }

  recordPlaceUpdate(tileId, previous) {
    this.records.push({
      kind: "place_update",
      id: tileId,
      tile: copyTile(previous),
    });
  }

  recordRemove(tileId, previous) {
    this.records.push({
      kind: "remove",
      id: tileId,
      tile: copyTile(previous),
    });
  }

  undo(store) {
    if (this.records.length === 0) {
      return "ERR NO_HISTORY";
    }
    const record = this.records.pop();
    if (record.kind === "place_new") {
      store.erase(record.id);
      return `OK UNDO PLACE ${record.id}`;
    }
    if (record.kind === "place_update") {
      store.replace(record.tile);
      return `OK UNDO PLACE ${record.id}`;
    }
    if (record.kind === "remove") {
      store.insert(record.tile);
      return `OK UNDO REMOVE ${record.id}`;
    }
    return "ERR NO_HISTORY";
  }
}

module.exports = { History };
