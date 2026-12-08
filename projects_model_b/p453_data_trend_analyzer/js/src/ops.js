// Journaled mutation policy and trend arithmetic for the engine service.

const domain = require("./domain");
const lexer = require("./lexer");
const { createRegistrySnapshot } = require("./registry");

function createOperationEngine(registry, journal) {
  return {
    registry,
    journal,
    register(ident, label) {
      if (!lexer.validName(ident)) return "ERR ID";
      if (!lexer.validLabel(label)) return "ERR LABEL";
      if (registry.get(ident) !== undefined) return "ERR DUP";
      registry.create(domain.createSeries(ident, label));
      journal.record("REGISTER", ident, 0, 0, label);
      return `OK REGISTER id=${ident}`;
    },
    append(ident, period, value) {
      const series = registry.get(ident);
      if (series === undefined) return "ERR NOTFOUND";
      if (!domain.canAppend(series, period)) return "ERR ORDER";
      const status = domain.appendPoint(series, period, value);
      if (status !== "OK") return status;
      journal.record("APPEND", ident, period, value, "");
      return `OK APPEND id=${ident} period=${period} value=${value} count=${series.points.length}`;
    },
    remove(ident, period) {
      const series = registry.get(ident);
      if (series === undefined) return "ERR NOTFOUND";
      if (period === null) {
        registry.remove(ident);
        journal.record("REMOVE_SERIES", ident, 0, 0, "");
        return `OK REMOVE id=${ident} scope=series`;
      }
      if (domain.findIndex(series, period) < 0) return "ERR NOTFOUND";
      domain.removePoint(series, period);
      journal.record("REMOVE_POINT", ident, period, 0, "");
      return `OK REMOVE id=${ident} period=${period} remaining=${series.points.length}`;
    },
    trend(ident, window) {
      const series = registry.get(ident);
      if (series === undefined) return "ERR NOTFOUND";
      const selected = domain.windowPoints(series, window);
      if (selected.length < 2) return "ERR EMPTY";
      const first = selected[0];
      const last = selected[selected.length - 1];
      const delta = last[1] - first[1];
      const span = last[0] - first[0];
      if (span <= 0) return "ERR RANGE";
      const magnitude = Math.floor((Math.abs(delta) * 10000) / span);
      const slope = delta >= 0 ? magnitude : -magnitude;
      const direction = delta > 0 ? "up" : (delta < 0 ? "down" : "flat");
      return `OK TREND id=${ident} n=${selected.length} first=${first[0]}:${first[1]} last=${last[0]}:${last[1]} delta=${delta} span=${span} slope_bp=${slope} direction=${direction}`;
    },
    rollback(steps) {
      const actual = journal.trim(steps);
      registry.clear();
      journal.replay(registry);
      return `OK ROLLBACK steps=${actual} remaining=${journal.depth()} series=${registry.count()}`;
    },
    snapshot() {
      return createRegistrySnapshot(registry);
    },
  };
}

module.exports = { createOperationEngine };
