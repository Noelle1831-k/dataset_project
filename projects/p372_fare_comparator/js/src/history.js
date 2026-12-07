const parser = require("./parser");

class History {
  constructor() {
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  record(kind, id, plan) {
    this.entries.push({ kind, id, plan: plan ? { ...plan } : null });
    if (this.entries.length > parser.MAX_HISTORY) {
      this.entries.shift();
    }
  }

  popOne(store) {
    const entry = this.entries.pop();
    if (entry.kind === "ADD") {
      store.removePlan(entry.id);
    } else if (entry.kind === "TRIP") {
      store.removeTrip(entry.id);
    } else if (entry.kind === "UPDATE" || entry.kind === "DEL") {
      store.putPlan(entry.plan);
    }
    return entry.kind;
  }

  undo(store, steps) {
    if (steps < 1 || steps > parser.MAX_HISTORY) {
      return "RANGE";
    }
    if (this.entries.length < steps) {
      return "UNDO_RANGE";
    }
    let restored = 0;
    while (restored < steps) {
      this.popOne(store);
      restored += 1;
    }
    return null;
  }
}

function parseUndo(tokens) {
  if (tokens.length === 1) {
    return { steps: 1, error: null };
  }
  if (tokens.length !== 2) {
    return { error: "ARGS" };
  }
  const steps = parser.parseInteger(tokens[1], 1, parser.MAX_HISTORY);
  if (steps === null) {
    return { error: "RANGE" };
  }
  return { steps, error: null };
}

module.exports = { History, parseUndo };
