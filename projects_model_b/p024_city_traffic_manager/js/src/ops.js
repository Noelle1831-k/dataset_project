"use strict";

const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { ZONES, DomainError, buildAsset, reviseAsset, utilization,
  congestionLevel, cloneAsset } = require("./domain");
const { decodeUint, decodeId, requireField, rejectExtra } = require("./lexer");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function doInit(fields) {
    rejectExtra(fields, ["cap", "mode"]);
    const cap = fields.cap === undefined ? 100 : decodeUint(fields.cap, 1000);
    const mode = fields.mode === undefined ? "balanced" : fields.mode;
    if (cap < 1 || (mode !== "balanced" && mode !== "priority")) {
      throw new DomainError("ARG");
    }
    registry.configure(cap, mode);
    journal.clear();
    return [`OK INIT cap=${cap} mode=${mode}`];
  }

  function doAdd(fields) {
    rejectExtra(fields, ["id", "kind", "zone", "flow", "capacity"]);
    const ident = decodeId(requireField(fields, "id"));
    if (registry.find(ident) !== undefined) throw new DomainError("DUPLICATE");
    if (registry.count() >= registry.cap) throw new DomainError("CAPACITY");
    const kind = requireField(fields, "kind");
    const zone = requireField(fields, "zone");
    const flow = decodeUint(requireField(fields, "flow"));
    const capacity = decodeUint(requireField(fields, "capacity"));
    const asset = buildAsset(ident, kind, zone, flow, capacity);
    registry.insert(asset);
    registry.bump();
    journal.recordAdd(ident);
    const util = utilization(asset);
    return [`OK ADD id=${ident} util=${util} level=${congestionLevel(util)}`];
  }

  function doUpdate(fields) {
    rejectExtra(fields, ["id", "flow", "capacity", "zone"]);
    const ident = decodeId(requireField(fields, "id"));
    const asset = registry.find(ident);
    if (asset === undefined) throw new DomainError("NOT_FOUND");
    if (fields.flow === undefined && fields.capacity === undefined &&
        fields.zone === undefined) {
      throw new DomainError("ARG");
    }
    const flow = fields.flow === undefined ? undefined : decodeUint(fields.flow);
    const capacity = fields.capacity === undefined ? undefined :
      decodeUint(fields.capacity);
    const zone = fields.zone;
    if (zone !== undefined && !ZONES.includes(zone)) throw new DomainError("ARG");
    const old = cloneAsset(asset);
    const revised = reviseAsset(asset, flow, capacity, zone);
    journal.recordUpdate(old);
    registry.bump();
    const util = utilization(revised);
    return [`OK UPDATE id=${ident} util=${util} level=${congestionLevel(util)}`];
  }

  function doRemove(fields) {
    rejectExtra(fields, ["id"]);
    const ident = decodeId(requireField(fields, "id"));
    const asset = registry.remove(ident);
    if (asset === undefined) throw new DomainError("NOT_FOUND");
    registry.bump();
    journal.recordRemove(asset);
    return [`OK REMOVE id=${ident}`];
  }

  function replay(entry) {
    if (entry.op === "add") {
      registry.remove(entry.ident);
    } else if (entry.op === "update") {
      const current = registry.find(entry.ident);
      if (current !== undefined) {
        current.kind = entry.asset.kind;
        current.zone = entry.asset.zone;
        current.flow = entry.asset.flow;
        current.capacity = entry.asset.capacity;
      }
    } else if (entry.op === "remove") {
      registry.insert({ ...entry.asset });
    }
  }

  function doRollback(fields) {
    rejectExtra(fields, ["n"]);
    const count = fields.n === undefined ? 1 : decodeUint(fields.n, 100);
    if (count < 1) throw new DomainError("ARG");
    const taken = journal.popLast(count);
    if (taken === null) throw new DomainError("ROLLBACK");
    for (const entry of taken.slice().reverse()) replay(entry);
    registry.tick = Math.max(0, registry.tick - count);
    return [`OK ROLLBACK n=${count} tick=${registry.tick}`];
  }

  function apply(verb, fields) {
    if (verb === "INIT") return doInit(fields);
    if (verb === "ADD") return doAdd(fields);
    if (verb === "UPDATE") return doUpdate(fields);
    if (verb === "REMOVE") return doRemove(fields);
    if (verb === "ROLLBACK") return doRollback(fields);
    throw new DomainError("UNKNOWN");
  }

  return { registry, journal, apply };
}

module.exports = { createOperationEngine, MAX_ENTRIES: 256 };
