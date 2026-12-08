"use strict";

const KIND_SET = new Set(["unit", "integration", "edge", "stress"]);

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createSuite(sid, kind, cases, coverage) {
  if (!KIND_SET.has(kind)) throw new DomainError("ARG");
  if (!Number.isInteger(cases) || cases < 1 || cases > 100000) throw new DomainError("ARG");
  if (!Number.isInteger(coverage) || coverage < 0 || coverage > 10000) throw new DomainError("ARG");
  return { sid, kind, cases, coverage };
}

function cloneSuite(suite) {
  return { sid: suite.sid, kind: suite.kind, cases: suite.cases, coverage: suite.coverage };
}

function cloneRows(rows) {
  return rows.map(cloneSuite);
}

function updateSuite(suite, cases, coverage) {
  if (cases !== undefined && (!Number.isInteger(cases) || cases < 1 || cases > 100000)) {
    throw new DomainError("ARG");
  }
  if (coverage !== undefined && (!Number.isInteger(coverage) || coverage < 0 || coverage > 10000)) {
    throw new DomainError("ARG");
  }
  if (cases !== undefined) suite.cases = cases;
  if (coverage !== undefined) suite.coverage = coverage;
  return suite;
}

module.exports = { KIND_SET, DomainError, createSuite, cloneSuite, cloneRows, updateSuite };
