"use strict";

function createJournal(initialSnapshot) {
  const records = [{ label: "INIT", snapshot: initialSnapshot }];

  function history() {
    return records.length - 1;
  }

  function record(label, snapshot) {
    records.push({ label, snapshot });
  }

  function rollback(registry, steps) {
    const available = history();
    if (available <= 0) {
      return { ok: false, code: "EMPTY", remaining: 0 };
    }
    if (steps < 1 || steps > available) {
      return { ok: false, code: "ARG", remaining: 0 };
    }
    for (let i = 0; i < steps; i += 1) {
      records.pop();
    }
    const last = records[records.length - 1];
    registry.restore(last.snapshot);
    return { ok: true, code: "", remaining: history() };
  }

  function lastLabel() {
    return records[records.length - 1].label;
  }

  return { history, record, rollback, lastLabel };
}

module.exports = { createJournal };
