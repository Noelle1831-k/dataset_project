"use strict";

const domain = require("./domain");
const { decodeInt, decodeWord, decodeUpper, rangeCode } = require("./lexer");

const ALLOWED = {
  REGISTER: ["id", "host", "crit"],
  FINDING: ["asset", "cve", "sev", "cvss"],
  PATCH: ["asset", "cve"],
};

function extraKeys(fields, allowed) {
  const keys = Object.keys(fields);
  for (let i = 0; i < keys.length; i += 1) {
    if (allowed.indexOf(keys[i]) < 0) {
      return true;
    }
  }
  return false;
}

function ok(lines) {
  return { ok: true, lines };
}

function fail(code) {
  return { ok: false, code };
}

function createEngine(registry, journal) {
  function register(fields) {
    if (extraKeys(fields, ALLOWED.REGISTER)) {
      return fail("SYNTAX");
    }
    const assetId = decodeWord(fields.id);
    const host = decodeWord(fields.host);
    let crit = 50;
    if (fields.crit !== undefined) {
      crit = decodeInt(fields.crit);
      if (crit === null) {
        return fail("ARG");
      }
    }
    if (assetId === null || host === null) {
      return fail("ARG");
    }
    if (rangeCode(crit, 0, 100) !== null) {
      return fail("RANGE");
    }
    if (registry.find(assetId) !== undefined) {
      return fail("DUPLICATE");
    }
    if (registry.countAssets() >= domain.MAX_ASSETS) {
      return fail("FULL");
    }
    registry.addAsset(domain.createAsset(assetId, host, crit));
    journal.recordRegister(assetId);
    return ok(["OK asset=" + assetId + " crit=" + crit]);
  }

  function finding(fields) {
    if (extraKeys(fields, ALLOWED.FINDING)) {
      return fail("SYNTAX");
    }
    const assetId = decodeWord(fields.asset);
    const cve = decodeWord(fields.cve, 32);
    const sev = decodeUpper(fields.sev, domain.SEV_ORDER);
    const cvss = decodeInt(fields.cvss);
    if (assetId === null || cve === null || sev === null || cvss === null) {
      return fail("ARG");
    }
    if (rangeCode(cvss, 0, 100) !== null) {
      return fail("RANGE");
    }
    const asset = registry.find(assetId);
    if (asset === undefined) {
      return fail("NOT_FOUND");
    }
    if (asset.findings[cve] !== undefined) {
      return fail("DUPLICATE");
    }
    if (registry.countFindings() >= domain.MAX_FINDINGS) {
      return fail("FULL");
    }
    const row = domain.createFinding(assetId, cve, sev, cvss);
    registry.attach(assetId, row);
    journal.recordFinding(assetId, cve);
    return ok(["OK finding=" + cve + " risk=" + row.risk]);
  }

  function patch(fields) {
    if (extraKeys(fields, ALLOWED.PATCH)) {
      return fail("SYNTAX");
    }
    const assetId = decodeWord(fields.asset);
    const cve = decodeWord(fields.cve, 32);
    if (assetId === null || cve === null) {
      return fail("ARG");
    }
    const asset = registry.find(assetId);
    if (asset === undefined) {
      return fail("NOT_FOUND");
    }
    const row = asset.findings[cve];
    if (row === undefined) {
      return fail("NOT_FOUND");
    }
    if (row.status === domain.CLOSED) {
      return fail("STATE");
    }
    row.status = domain.CLOSED;
    journal.recordPatch(assetId, cve);
    return ok(["OK closed=" + cve]);
  }

  function handle(command, fields) {
    if (command === "REGISTER") {
      return register(fields);
    }
    if (command === "FINDING") {
      return finding(fields);
    }
    if (command === "PATCH") {
      return patch(fields);
    }
    return null;
  }

  return { register, finding, patch, handle };
}

module.exports = { createEngine };
