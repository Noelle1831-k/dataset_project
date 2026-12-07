"use strict";

const { buildDocument, withPolicy } = require("./domain");
const {
  decodeAmount, decodeRetention, decodeSecurity, decodeSteps, validCategory, validId,
} = require("./lexer");

function createOperationEngine(registry, journal) {
  function register(args) {
    if (args.length !== 5) {
      return ["ERR SYNTAX"];
    }
    const [docId, category, amountToken, retentionToken, securityToken] = args;
    const amount = decodeAmount(amountToken);
    const retention = decodeRetention(retentionToken);
    const security = decodeSecurity(securityToken);
    if (!validId(docId) || !validCategory(category)) {
      return ["ERR ARG"];
    }
    if (amount === null || retention === null || security === null) {
      return ["ERR RANGE"];
    }
    if (registry.contains(docId)) {
      return ["ERR EXISTS"];
    }
    const doc = buildDocument(docId, category, amount, retention, security);
    if (doc === null) {
      return ["ERR ARG"];
    }
    journal.record(registry);
    registry.insert(doc);
    return [`OK REGISTERED ${docId} amount=${amount} retention=${retention} security=${security}`];
  }

  function update(args) {
    if (args.length !== 4) {
      return ["ERR SYNTAX"];
    }
    const [docId, amountToken, retentionToken, securityToken] = args;
    const amount = decodeAmount(amountToken);
    const retention = decodeRetention(retentionToken);
    const security = decodeSecurity(securityToken);
    if (!validId(docId)) {
      return ["ERR ARG"];
    }
    if (amount === null || retention === null || security === null) {
      return ["ERR RANGE"];
    }
    const current = registry.get(docId);
    if (current === undefined) {
      return ["ERR NOT_FOUND"];
    }
    const revised = withPolicy(current, amount, retention, security);
    if (revised === null) {
      return ["ERR ARG"];
    }
    journal.record(registry);
    registry.replace(revised);
    return [`OK UPDATED ${docId} version=${revised.version}`];
  }

  function remove(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const docId = args[0];
    if (!validId(docId)) {
      return ["ERR ARG"];
    }
    if (!registry.contains(docId)) {
      return ["ERR NOT_FOUND"];
    }
    journal.record(registry);
    registry.remove(docId);
    return [`OK REMOVED ${docId}`];
  }

  function rollback(args) {
    if (args.length !== 1) {
      return ["ERR SYNTAX"];
    }
    const steps = decodeSteps(args[0]);
    if (steps === null) {
      return ["ERR RANGE"];
    }
    if (journal.depth() === 0) {
      return ["ERR EMPTY"];
    }
    const applied = journal.rollback(registry, steps);
    return [`OK ROLLBACK applied=${applied} documents=${registry.count()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
