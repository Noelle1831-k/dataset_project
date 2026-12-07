"use strict";

function createJournal() {
  const entries = [];
  let serial = 0;

  function record(action, snapshot) {
    serial += 1;
    entries.push({ seq: serial, action, snap: snapshot });
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry) {
    if (entries.length === 0) return { ok: false, line: "ERR EMPTY" };
    const entry = entries.pop();
    registry.restore(entry.snap);
    return { ok: true, line: `OK ROLLBACK seq=${entry.seq} action=${entry.action}` };
  }

  function actions() {
    return entries.map((entry) => entry.action);
  }

  return { record, depth, rollback, actions, getSerial: () => serial };
}

module.exports = { createJournal };
