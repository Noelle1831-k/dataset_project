// Versioned journal of whole-catalog snapshots for rollback replay.

function createJournal() {
  const snapshots = [[]];
  const kinds = ["init"];
  return {
    version() {
      return snapshots.length - 1;
    },
    record(registry, kind) {
      snapshots.push(registry.snapshot());
      kinds.push(kind);
      return this.version();
    },
    historySize() {
      return snapshots.length;
    },
    read(version) {
      if (!Number.isInteger(version) || version < 0 || version >= snapshots.length) {
        return undefined;
      }
      return snapshots[version];
    },
    operation(version) {
      if (version < 0 || version >= kinds.length) return "unknown";
      return kinds[version];
    },
    rollback(registry, target) {
      const snapshot = this.read(target);
      if (snapshot === undefined) return undefined;
      registry.restore(snapshot);
      if (target === this.version()) return target;
      return this.record(registry, "rollback");
    },
  };
}

module.exports = { createJournal };
