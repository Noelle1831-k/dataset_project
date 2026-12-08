// Compact inverse journal and LIFO replay for state rollback.

function createJournal() {
  const entries = [];

  function recordRegister(seriesId) {
    entries.push({ kind: "register", seriesId, index: -1, oldValue: 0 });
  }

  function recordIngest(seriesId) {
    entries.push({ kind: "ingest", seriesId, index: -1, oldValue: 0 });
  }

  function recordRevise(seriesId, index, oldValue) {
    entries.push({ kind: "revise", seriesId, index, oldValue });
  }

  function size() {
    return entries.length;
  }

  function undo(registry, steps) {
    let undone = 0;
    while (undone < steps && entries.length > 0) {
      const entry = entries.pop();
      const series = registry.find(entry.seriesId);
      if (entry.kind === "register") {
        registry.remove(entry.seriesId);
      } else if (entry.kind === "ingest" && series !== undefined) {
        series.values.pop();
      } else if (entry.kind === "revise" && series !== undefined) {
        if (entry.index >= 0 && entry.index < series.values.length) {
          series.values[entry.index] = entry.oldValue;
        }
      }
      undone += 1;
    }
    return undone;
  }

  return { recordRegister, recordIngest, recordRevise, size, undo };
}

module.exports = { createJournal };
