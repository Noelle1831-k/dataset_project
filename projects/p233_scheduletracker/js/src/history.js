"use strict";

const { CommandError } = require("./parser");
const { cloneTask } = require("./store");

const MAX_DEPTH = 256;

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  clear() {
    this.entries = [];
  }

  record(kind, task) {
    if (this.entries.length >= MAX_DEPTH) {
      this.entries.shift();
    }
    this.entries.push({ kind: kind, task: cloneTask(task) });
  }

  undo(store, count) {
    let applied = 0;
    let remaining = count;
    while (remaining > 0 && this.entries.length > 0) {
      const entry = this.entries.pop();
      const task = entry.task;
      if (entry.kind === "del") {
        store.remove(task.id);
      } else {
        if (store.has(task.id)) {
          store.remove(task.id);
        }
        store.add(cloneTask(task));
      }
      applied += 1;
      remaining -= 1;
    }
    return applied;
  }

  undoArg(args) {
    if (args.length === 0) {
      return 1;
    }
    if (args.length !== 1) {
      throw new CommandError("E_ARG");
    }
    const text = args[0];
    let body = text;
    if (text.length > 0 && (text[0] === "+" || text[0] === "-")) {
      body = text.slice(1);
    }
    let valid = text.length > 0 && body.length > 0;
    for (let i = 0; i < body.length; i += 1) {
      const ch = body[i];
      if (ch < "0" || ch > "9") {
        valid = false;
      }
    }
    if (!valid) {
      throw new CommandError("E_ARG");
    }
    const value = Number(text);
    if (value < 1) {
      throw new CommandError("E_ARG");
    }
    return value;
  }
}

module.exports = { MAX_DEPTH, History };
