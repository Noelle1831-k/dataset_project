// Stateful domain operations, policy transitions, and alert accounting.
const {
  KINDS, DomainError, alertWeight, applyUpdate, buildAsset, canonical, snapshot,
} = require("./domain");
const { decodeInt, validateId } = require("./lexer");

const REGISTER_KEYS = ["id", "kind", "palette", "complexity", "score", "status"];
const UPDATE_KEYS = ["id", "palette", "complexity", "score", "status"];

function onlyKeys(fields, allowed) {
  for (const key of Object.keys(fields)) {
    if (!allowed.includes(key)) throw new DomainError("BAD_ARG");
  }
}

function requireId(fields) {
  const id = validateId(fields.id);
  if (id === null) throw new DomainError("BAD_ARG");
  return id;
}

function asInt(fields, key, low, high) {
  const value = decodeInt(fields[key]);
  if (value === null || value < low || value > high) throw new DomainError("BAD_ARG");
  return value;
}

function createOps(registry, journal) {
  function register(fields) {
    onlyKeys(fields, REGISTER_KEYS);
    const id = requireId(fields);
    for (const key of ["kind", "palette", "complexity", "score"]) {
      if (fields[key] === undefined) throw new DomainError("BAD_ARG");
    }
    const cooked = {
      kind: canonical(fields.kind.toUpperCase(), KINDS),
      palette: asInt(fields, "palette", 0, 255),
      complexity: asInt(fields, "complexity", 1, 100),
      score: asInt(fields, "score", 0, 1000),
    };
    if (fields.status !== undefined) cooked.status = fields.status.toUpperCase();
    if (registry.get(id) !== null) throw new DomainError("CONFLICT");
    const asset = buildAsset(id, cooked);
    journal.record(id, false, null);
    registry.add(asset);
    registry.addAlerts(alertWeight(asset));
    return [`OK REGISTER id=${id} rev=${asset.rev}`];
  }

  function update(fields) {
    onlyKeys(fields, UPDATE_KEYS);
    const id = requireId(fields);
    if (Object.keys(fields).length === 1) throw new DomainError("BAD_ARG");
    const asset = registry.require(id);
    const cooked = {};
    if (fields.palette !== undefined) cooked.palette = asInt(fields, "palette", 0, 255);
    if (fields.complexity !== undefined) cooked.complexity = asInt(fields, "complexity", 1, 100);
    if (fields.score !== undefined) cooked.score = asInt(fields, "score", 0, 1000);
    if (fields.status !== undefined) cooked.status = fields.status.toUpperCase();
    const updated = applyUpdate(asset, cooked);
    journal.record(id, true, snapshot(asset));
    registry.put(updated);
    registry.addAlerts(alertWeight(updated));
    return [`OK UPDATE id=${id} rev=${updated.rev}`];
  }

  function remove(fields) {
    onlyKeys(fields, ["id"]);
    const id = requireId(fields);
    const asset = registry.require(id);
    journal.record(id, true, snapshot(asset));
    registry.remove(id);
    return [`OK REMOVE id=${id}`];
  }

  function rollback(fields) {
    onlyKeys(fields, ["id", "steps"]);
    const id = requireId(fields);
    const steps = fields.steps === undefined ? 1 : asInt(fields, "steps", 1, 8);
    if (!journal.rollback(id, steps, registry)) throw new DomainError("EMPTY");
    return [`OK ROLLBACK id=${id} steps=${steps}`];
  }

  function inspect(fields) {
    onlyKeys(fields, ["id"]);
    return registry.require(requireId(fields));
  }

  return { register, update, remove, rollback, inspect };
}

module.exports = { createOps };
