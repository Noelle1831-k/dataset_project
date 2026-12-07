"use strict";

const { buildFile, buildIssue, changeSeverity, changeLine, weightOf } = require("./domain");
const { createJournal } = require("./journal");
const { onlyKeys, optional, parseInteger, required } = require("./lexer");
const { createRegistry, addFile, addIssue, getFile, getIssue, dropIssue } = require("./registry");

function createOperations() {
  let registry = createRegistry();
  const journal = createJournal();
  function register(args) {
    onlyKeys(args, ["file", "lang", "loc"]);
    const record = buildFile(required(args, "file"), required(args, "lang"), required(args, "loc"));
    addFile(registry, record);
    const rev = journal.commit(registry);
    return [`OK REGISTER file=${record.id} open=0 risk=0 rev=${rev}`];
  }
  function raiseIssue(args) {
    onlyKeys(args, ["issue", "file", "rule", "severity", "line"]);
    const fileId = required(args, "file");
    const source = getFile(registry, fileId);
    const record = buildIssue(required(args, "issue"), fileId, required(args, "rule"), required(args, "severity"), required(args, "line"), source.loc);
    addIssue(registry, record);
    const rev = journal.commit(registry);
    return [`OK RAISE issue=${record.id} file=${fileId} weight=${weightOf(record.severity)} rev=${rev}`];
  }
  function amend(args) {
    onlyKeys(args, ["issue", "severity", "line"]);
    const issueId = required(args, "issue");
    if (!optional(args, "severity") && !optional(args, "line")) throw new Error("ARG");
    const record = getIssue(registry, issueId);
    const source = getFile(registry, record.fileId);
    if (Object.prototype.hasOwnProperty.call(args, "severity")) record.severity = changeSeverity(args.severity);
    if (Object.prototype.hasOwnProperty.call(args, "line")) record.line = changeLine(args.line, source.loc);
    const rev = journal.commit(registry);
    return [`OK AMEND issue=${issueId} severity=${record.severity} line=${record.line} rev=${rev}`];
  }
  function remove(args) {
    onlyKeys(args, ["issue"]);
    const issueId = required(args, "issue");
    dropIssue(registry, issueId);
    const rev = journal.commit(registry);
    return [`OK REMOVE issue=${issueId} rev=${rev}`];
  }
  function rollback(args) {
    onlyKeys(args, ["rev"]);
    const target = parseInteger(required(args, "rev"), 0, 1000000);
    registry = journal.restore(target);
    const rev = journal.commit(registry);
    return [`OK ROLLBACK target=${target} rev=${rev}`];
  }
  return {
    register, raiseIssue, amend, remove, rollback, journal,
    get registry() { return registry; },
  };
}

module.exports = { createOperations };
