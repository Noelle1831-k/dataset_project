const { allowKeys, decodeId, decodeInt, decodeName, requireKeys } = require("./lexer");
const { Registry, createSeries } = require("./registry");
const { createJournal } = require("./journal");
const metrics = require("./metrics");
const search = require("./search");
const INT_MIN = -1000000;
const INT_MAX = 1000000;

function createEngine() {
  let registry = new Registry();
  const journal = createJournal();
  const snapshot = (operation) => journal.record(operation, registry.clone());

  function register(pairs) {
    requireKeys(pairs, ["id", "name", "baseline", "threshold"]);
    const ident = decodeId(pairs.id);
    const name = decodeName(pairs.name);
    const baseline = decodeInt(pairs.baseline, INT_MIN, INT_MAX);
    const threshold = decodeInt(pairs.threshold, 1, INT_MAX);
    if (registry.has(ident)) return ["ERR DUPLICATE"];
    if (registry.size() >= 100) return ["ERR LIMIT"];
    snapshot("REGISTER");
    createSeries(registry, ident, name, baseline, threshold);
    return ["OK REGISTERED " + ident];
  }

  function add(pairs) {
    requireKeys(pairs, ["id", "value"]);
    const ident = decodeId(pairs.id);
    const value = decodeInt(pairs.value, INT_MIN, INT_MAX);
    const entity = registry.get(ident);
    if (entity === null) return ["ERR NOT_FOUND"];
    if (entity.points.length >= 64) return ["ERR LIMIT"];
    snapshot("ADD");
    entity.addPoint(value);
    registry.markMutation();
    return ["OK APPENDED " + ident + " points=" + entity.points.length];
  }

  function update(pairs) {
    allowKeys(pairs, ["id"], ["name", "baseline", "threshold"]);
    const ident = decodeId(pairs.id);
    const entity = registry.get(ident);
    if (entity === null) return ["ERR NOT_FOUND"];
    if (Object.keys(pairs).length === 1) return ["ERR BAD_ARG"];
    const name = pairs.name === undefined ? null : decodeName(pairs.name);
    const baseline = pairs.baseline === undefined ? null : decodeInt(pairs.baseline, INT_MIN, INT_MAX);
    const threshold = pairs.threshold === undefined ? null : decodeInt(pairs.threshold, 1, INT_MAX);
    snapshot("UPDATE");
    if (name !== null) entity.name = name;
    if (baseline !== null) entity.baseline = baseline;
    if (threshold !== null) entity.threshold = threshold;
    entity.revision += 1;
    registry.markMutation();
    return ["OK UPDATED " + ident];
  }

  function remove(pairs) {
    requireKeys(pairs, ["id"]);
    const ident = decodeId(pairs.id);
    if (!registry.has(ident)) return ["ERR NOT_FOUND"];
    snapshot("REMOVE");
    registry.remove(ident);
    return ["OK REMOVED " + ident];
  }

  function rollback(pairs) {
    requireKeys(pairs, []);
    const restored = journal.rollback();
    if (restored === null) return ["ERR EMPTY"];
    registry = restored.snapshot;
    return ["OK ROLLBACK " + restored.operation + " depth=" + journal.depth()];
  }

  function analyze(pairs) {
    requireKeys(pairs, ["id"]);
    const ident = decodeId(pairs.id);
    const entity = registry.get(ident);
    if (entity === null) return ["ERR NOT_FOUND"];
    return [metrics.renderAnalysis(entity)];
  }

  function execute(command, pairs) {
    if (command === "REGISTER") return register(pairs);
    if (command === "ADD") return add(pairs);
    if (command === "UPDATE") return update(pairs);
    if (command === "REMOVE") return remove(pairs);
    if (command === "ROLLBACK") return rollback(pairs);
    if (command === "ANALYZE") return analyze(pairs);
    if (command === "LIST") return search.listEntities(registry, pairs);
    return ["ERR SYNTAX"];
  }
  return { execute };
}

module.exports = { createEngine };
