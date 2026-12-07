"use strict";

const { MAX_HISTORY } = require("./parser");
const { Scale } = require("./store");

class History {
  constructor(limit) {
    this.limit = limit === undefined ? MAX_HISTORY : limit;
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(entry) {
    if (this.entries.length >= this.limit) {
      this.entries.shift();
    }
    this.entries.push(entry);
  }

  recordCreate(scaleId) {
    this.push(["create", scaleId]);
  }

  recordUpdate(scaleId, root, pattern) {
    this.push(["update", scaleId, root, pattern.slice()]);
  }

  recordDelete(scaleId, root, pattern) {
    this.push(["delete", scaleId, root, pattern.slice()]);
  }

  undo(steps, store) {
    let done = 0;
    while (done < steps) {
      if (this.entries.length === 0) {
        break;
      }
      const entry = this.entries.pop();
      const kind = entry[0];
      if (kind === "create") {
        store.remove(entry[1]);
      } else if (kind === "update") {
        const target = store.get(entry[1]);
        if (target !== null) {
          target.root = entry[2];
          target.pattern = entry[3].slice();
        }
      } else {
        store.put(new Scale(entry[1], entry[2], entry[3].slice()));
      }
      done += 1;
    }
    return done;
  }
}

module.exports = { History };
