"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const metrics = require("./metrics");

const MUTATION_KEYS = ["kind", "criticality", "exposure", "threat"];

function fail(error) {
  return { ok: false, lines: [], error };
}

function succeed(lines) {
  return { ok: true, lines, error: null };
}

function applyRegister(registry, journal, pairs) {
  const fields = lexer.rejectUnknown(pairs, ["id", "kind", "criticality", "exposure", "threat"]);
  if (fields !== null) {
    return fail(fields);
  }
  const required = lexer.requireKeys(pairs, ["id", "kind", "criticality", "exposure"]);
  if (required !== null) {
    return fail(required);
  }
  const id = lexer.parseId(pairs.id);
  if (id.error !== null) {
    return fail(id.error);
  }
  const kind = domain.normalizeKind(pairs.kind);
  if (kind === undefined) {
    return fail("VALUE");
  }
  const criticality = lexer.parseBounded(pairs, "criticality", 1, 5);
  if (criticality.error !== null) {
    return fail(criticality.error);
  }
  const exposure = lexer.parseBounded(pairs, "exposure", 0, 10000);
  if (exposure.error !== null) {
    return fail(exposure.error);
  }
  const threat = lexer.parseBounded(pairs, "threat", 0, 100, 0);
  if (threat.error !== null) {
    return fail(threat.error);
  }
  if (registry.contains(id.value)) {
    return fail("DUP");
  }
  const asset = domain.createAsset(id.value, kind, criticality.value, exposure.value, threat.value);
  if (asset === null) {
    return fail("VALUE");
  }
  journal.record("REGISTER", id.value, null);
  registry.put(asset);
  return succeed(["REGISTERED id=" + id.value + " risk=" + domain.riskOf(asset) +
    " status=" + domain.statusOf(asset) + " alerts=" + metrics.alertCount(registry)]);
}

function applyUpdate(registry, journal, pairs) {
  const allowed = ["id"].concat(MUTATION_KEYS);
  const fields = lexer.rejectUnknown(pairs, allowed);
  if (fields !== null) {
    return fail(fields);
  }
  const required = lexer.requireKeys(pairs, ["id"]);
  if (required !== null) {
    return fail(required);
  }
  let hasMutation = false;
  for (const key of MUTATION_KEYS) {
    if (Object.prototype.hasOwnProperty.call(pairs, key)) {
      hasMutation = true;
    }
  }
  if (!hasMutation) {
    return fail("ARG");
  }
  const id = lexer.parseId(pairs.id);
  if (id.error !== null) {
    return fail(id.error);
  }
  const current = registry.get(id.value);
  if (current === undefined) {
    return fail("NOTFOUND");
  }
  let kind = current.kind;
  let criticality = current.criticality;
  let exposure = current.exposure;
  let threat = current.threat;
  if (Object.prototype.hasOwnProperty.call(pairs, "kind")) {
    kind = domain.normalizeKind(pairs.kind);
    if (kind === undefined) {
      return fail("VALUE");
    }
  }
  const numeric = [["criticality", 1, 5], ["exposure", 0, 10000], ["threat", 0, 100]];
  for (const item of numeric) {
    if (!Object.prototype.hasOwnProperty.call(pairs, item[0])) {
      continue;
    }
    const decoded = lexer.parseBounded(pairs, item[0], item[1], item[2]);
    if (decoded.error !== null) {
      return fail(decoded.error);
    }
    if (item[0] === "criticality") {
      criticality = decoded.value;
    } else if (item[0] === "exposure") {
      exposure = decoded.value;
    } else {
      threat = decoded.value;
    }
  }
  const asset = domain.createAsset(id.value, kind, criticality, exposure, threat);
  if (asset === null) {
    return fail("VALUE");
  }
  journal.record("UPDATE", id.value, domain.cloneAsset(current));
  registry.put(asset);
  return succeed(["UPDATED id=" + id.value + " risk=" + domain.riskOf(asset) +
    " status=" + domain.statusOf(asset) + " alerts=" + metrics.alertCount(registry)]);
}

function applyRemove(registry, journal, pairs) {
  const fields = lexer.rejectUnknown(pairs, ["id"]);
  if (fields !== null) {
    return fail(fields);
  }
  const required = lexer.requireKeys(pairs, ["id"]);
  if (required !== null) {
    return fail(required);
  }
  const id = lexer.parseId(pairs.id);
  if (id.error !== null) {
    return fail(id.error);
  }
  const current = registry.get(id.value);
  if (current === undefined) {
    return fail("NOTFOUND");
  }
  journal.record("REMOVE", id.value, domain.cloneAsset(current));
  registry.remove(id.value);
  return succeed(["REMOVED id=" + id.value + " alerts=" + metrics.alertCount(registry)]);
}

function applyRollback(registry, journal, pairs) {
  const fields = lexer.rejectUnknown(pairs, ["n"]);
  if (fields !== null) {
    return fail(fields);
  }
  const steps = lexer.parseBounded(pairs, "n", 1, 1000000, 1);
  if (steps.error !== null) {
    return fail(steps.error);
  }
  if (journal.size() === 0) {
    return fail("EMPTY");
  }
  let replayed = 0;
  while (replayed < steps.value && journal.size() > 0) {
    const entry = journal.pop();
    if (entry.before === null) {
      registry.remove(entry.assetId);
    } else {
      registry.put(entry.before);
    }
    replayed += 1;
  }
  return succeed(["ROLLED_BACK n=" + replayed + " remaining=" + journal.size()]);
}

function createOperationEngine(registry, journal) {
  return {
    register: (pairs) => applyRegister(registry, journal, pairs),
    update: (pairs) => applyUpdate(registry, journal, pairs),
    remove: (pairs) => applyRemove(registry, journal, pairs),
    rollback: (pairs) => applyRollback(registry, journal, pairs),
  };
}

module.exports = { createOperationEngine };
