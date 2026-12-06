"use strict";

function collect(store) {
  const out = [];
  for (const eid of store.order) {
    const ev = store.events[eid];
    if (ev !== undefined) {
      out.push(ev);
    }
  }
  return out;
}

function bySeverity(events, minSev) {
  const out = [];
  for (const ev of events) {
    if (ev.sev >= minSev) {
      out.push(ev);
    }
  }
  return out;
}

function bySource(events, src) {
  const out = [];
  for (const ev of events) {
    if (ev.src === src) {
      out.push(ev);
    }
  }
  return out;
}

function sourceNames(events) {
  const names = [];
  for (const ev of events) {
    if (!names.includes(ev.src)) {
      names.push(ev.src);
    }
  }
  return names;
}

module.exports = { collect, bySeverity, bySource, sourceNames };
