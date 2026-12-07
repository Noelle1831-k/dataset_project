"use strict";

// Stateful mutations return {ok, code, line}; main translates codes to output.
const { parseUint, parseEnum, normalizeRegion, STATUS_VALUES } = require("./lexer");
const { createRepresentative, createTerritory, copyTerritory } = require("./domain");

function good(line) {
  return { ok: true, code: null, line };
}

function fail(code) {
  return { ok: false, code, line: null };
}

function createOperationEngine(registry, journal) {
  function save(kind, territoryId, before) {
    if (!journal.record(kind, territoryId, before)) {
      return false;
    }
    return true;
  }

  function register(repId, name, region, quotaText) {
    const quota = parseUint(quotaText);
    if (quota === null) {
      return fail("ARG");
    }
    const rep = createRepresentative(repId, name, region, quota);
    if (rep === null) {
      return fail("ARG");
    }
    if (!registry.addRepresentative(rep)) {
      return fail("DUPLICATE");
    }
    return good(`OK REGISTERED ${rep.repId} ${rep.region} ${rep.quota}`);
  }

  function assign(territoryId, repId, region, potentialText, targetText) {
    const potential = parseUint(potentialText);
    const target = parseUint(targetText);
    if (potential === null || target === null || target < 1) {
      return fail("ARG");
    }
    if (registry.getRepresentative(repId) === undefined) {
      return fail("NOT_FOUND");
    }
    const current = registry.getTerritory(territoryId);
    const actual = current === undefined ? 0 : current.actual;
    const territory = createTerritory(territoryId, repId, region, potential, target, actual);
    if (territory === null) {
      return fail("ARG");
    }
    const kind = current === undefined ? "create" : "update";
    const before = current === undefined ? null : copyTerritory(current);
    if (!save(kind, territoryId, before)) {
      return fail("CAPACITY");
    }
    if (!registry.putTerritory(territory)) {
      return fail("CAPACITY");
    }
    const verb = current === undefined ? "ASSIGNED" : "REASSIGNED";
    return good(`OK ${verb} ${territoryId} ${territory.repId} ${territory.region} ` +
      `${potential} ${target} ${actual}`);
  }

  function update(territoryId, changes) {
    const current = registry.getTerritory(territoryId);
    if (current === undefined) {
      return fail("NOT_FOUND");
    }
    const candidate = copyTerritory(current);
    for (const change of changes) {
      const key = change.key;
      const value = change.value;
      if (key === "region") {
        const region = normalizeRegion(value);
        if (region === null) {
          return fail("ARG");
        }
        candidate.region = region;
      } else if (key === "rep") {
        if (registry.getRepresentative(value) === undefined) {
          return fail("NOT_FOUND");
        }
        candidate.repId = value;
      } else if (key === "potential" || key === "target" || key === "actual") {
        const number = parseUint(value);
        if (number === null || (key === "target" && number < 1)) {
          return fail("ARG");
        }
        candidate[key] = number;
      } else if (key === "status") {
        const status = parseEnum(value, STATUS_VALUES);
        if (status === null) {
          return fail("ARG");
        }
        candidate.status = status;
      } else {
        return fail("ARG");
      }
    }
    if (!save("update", territoryId, copyTerritory(current))) {
      return fail("CAPACITY");
    }
    if (!registry.putTerritory(candidate)) {
      return fail("CAPACITY");
    }
    return good(`OK UPDATED ${candidate.territoryId} ${candidate.repId} ${candidate.region} ` +
      `${candidate.potential} ${candidate.target} ${candidate.actual} ${candidate.status}`);
  }

  function remove(territoryId) {
    const current = registry.getTerritory(territoryId);
    if (current === undefined) {
      return fail("NOT_FOUND");
    }
    if (!save("delete", territoryId, copyTerritory(current))) {
      return fail("CAPACITY");
    }
    registry.discardTerritory(territoryId);
    return good(`OK REMOVED ${territoryId}`);
  }

  function rollback(steps) {
    if (steps < 0 || steps > journal.available()) {
      return fail("EMPTY");
    }
    for (const entry of journal.popSteps(steps)) {
      if (entry.kind === "create") {
        registry.discardTerritory(entry.territoryId);
      } else if (entry.before !== null) {
        registry.putTerritory(entry.before);
      }
    }
    return good(`OK ROLLBACK ${steps} ${journal.available()}`);
  }

  return { register, assign, update, remove, rollback };
}

module.exports = { createOperationEngine };
