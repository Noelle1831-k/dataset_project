function recordEventAdd(engine, index) {
  if (!engine.historyCapacity()) {
    return false;
  }
  engine.history.push({ kind: "event", index, created: true });
  return true;
}

function recordEventUpdate(engine, index, oldEvent) {
  if (!engine.historyCapacity()) {
    return false;
  }
  engine.history.push({
    kind: "event",
    index,
    created: false,
    old: { ...oldEvent },
  });
  return true;
}

function recordRuleAdd(engine, index) {
  if (!engine.historyCapacity()) {
    return false;
  }
  engine.history.push({ kind: "rule", index });
  return true;
}

function recordScan(engine, firstAlert) {
  if (!engine.historyCapacity()) {
    return false;
  }
  engine.history.push({ kind: "scan", index: firstAlert });
  return true;
}

function recordAck(engine, index) {
  if (!engine.historyCapacity()) {
    return false;
  }
  engine.history.push({ kind: "ack", index });
  return true;
}

function undoLast(engine) {
  if (engine.history.length === 0) {
    return null;
  }
  const entry = engine.history.pop();
  if (entry.kind === "event") {
    if (entry.created) {
      engine.removeEvent(entry.index);
    } else {
      engine.events[entry.index] = { ...entry.old };
    }
    return "event";
  }
  if (entry.kind === "rule") {
    engine.removeRule(entry.index);
    return "rule";
  }
  if (entry.kind === "scan") {
    engine.alerts.splice(entry.index);
    return "scan";
  }
  if (entry.kind === "ack") {
    engine.alerts[entry.index].acked = false;
    return "ack";
  }
  return null;
}

module.exports = {
  recordEventAdd,
  recordEventUpdate,
  recordRuleAdd,
  recordScan,
  recordAck,
  undoLast,
};
