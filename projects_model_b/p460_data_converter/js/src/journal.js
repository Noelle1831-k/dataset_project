// Append-only mutation journal whose entries carry inverse operations.
const CREATE_KIND = "create";
const APPEND_KIND = "append";

function createJournal() {
  const entries = [];
  return {
    record(kind, ident) {
      entries.push({ kind, ident });
    },
    empty() {
      return entries.length === 0;
    },
    rollback(registry, steps) {
      let restored = 0;
      while (restored < steps && entries.length > 0) {
        const entry = entries.pop();
        if (entry.kind === APPEND_KIND) {
          const dataset = registry.get(entry.ident);
          if (dataset !== undefined && dataset.rows.length > 0) dataset.rows.pop();
        } else {
          registry.remove(entry.ident);
        }
        restored += 1;
      }
      return restored;
    },
  };
}

module.exports = { CREATE_KIND, APPEND_KIND, createJournal };
