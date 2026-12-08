// Append-only mutation history with deterministic registry replay.

const domain = require("./domain");

function createJournal() {
  const entries = [];
  return {
    entries,
    record(kind, ident, period, value, label) {
      entries.push({ kind, id: ident, period, value, label });
    },
    trim(steps) {
      let actual = steps;
      if (actual > entries.length) actual = entries.length;
      if (actual > 0) entries.splice(entries.length - actual, actual);
      return actual;
    },
    depth() {
      return entries.length;
    },
    replay(registry) {
      for (const entry of entries) applyEntry(registry, entry);
    },
  };
}

function applyEntry(registry, entry) {
  const kind = entry.kind;
  const ident = entry.id;
  if (kind === "REGISTER") {
    registry.create(domain.createSeries(ident, entry.label));
    return;
  }
  const series = registry.get(ident);
  if (series === undefined) return;
  if (kind === "APPEND") {
    domain.appendPoint(series, entry.period, entry.value);
  } else if (kind === "REMOVE_POINT") {
    domain.removePoint(series, entry.period);
  } else if (kind === "REMOVE_SERIES") {
    registry.remove(ident);
  }
}

module.exports = { createJournal, applyEntry };
