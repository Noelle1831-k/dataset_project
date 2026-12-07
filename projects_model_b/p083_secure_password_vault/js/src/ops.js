"use strict";

const {
  LexError,
  ensureKeys,
  isValidId,
  isValidVault,
  isValidService,
  isValidSecret,
  parseInteger,
} = require("./lexer");
const { analyzeSecret, makeEntry } = require("./domain");

function createOpsEngine(registry, journal) {
  return {
    registry,
    register(args) {
      ensureKeys(args, ["id", "vault", "service", "secret"]);
      const ident = args.id;
      const vault = args.vault;
      const service = args.service;
      const secret = args.secret;
      if (!isValidId(ident) || !isValidVault(vault)) {
        throw new LexError("ARG");
      }
      if (!isValidService(service) || !isValidSecret(secret)) {
        throw new LexError("ARG");
      }
      if (registry.contains(ident)) {
        throw new LexError("EXISTS");
      }
      const entry = makeEntry(ident, vault, service, secret, 1);
      registry.add(entry);
      journal.noteRegister(entry);
      registry.bump();
      return [`OK REGISTERED id=${ident} strength=${entry.strength} grade=${entry.grade} version=1`];
    },

    update(args) {
      ensureKeys(args, ["id", "secret"], ["service"]);
      const ident = args.id;
      const secret = args.secret;
      if (!isValidId(ident) || !isValidSecret(secret)) {
        throw new LexError("ARG");
      }
      const before = registry.get(ident);
      if (before === null) {
        throw new LexError("NOT_FOUND");
      }
      const service = args.service === undefined ? before.service : args.service;
      if (!isValidService(service)) {
        throw new LexError("ARG");
      }
      const fresh = makeEntry(ident, before.vault, service, secret, before.version + 1);
      journal.noteUpdate(before);
      registry.replace(fresh);
      registry.bump();
      return [`OK UPDATED id=${ident} strength=${fresh.strength} grade=${fresh.grade} version=${fresh.version}`];
    },

    remove(args) {
      ensureKeys(args, ["id"]);
      const ident = args.id;
      if (!isValidId(ident)) {
        throw new LexError("ARG");
      }
      const before = registry.get(ident);
      if (before === null) {
        throw new LexError("NOT_FOUND");
      }
      journal.noteRemove(before);
      registry.drop(ident);
      registry.bump();
      return [`OK REMOVED id=${ident}`];
    },

    analyze(args) {
      ensureKeys(args, ["id"]);
      const ident = args.id;
      if (!isValidId(ident)) {
        throw new LexError("ARG");
      }
      const entry = registry.get(ident);
      if (entry === null) {
        throw new LexError("NOT_FOUND");
      }
      const facts = analyzeSecret(entry.secret);
      return [
        `OK ANALYZE id=${ident} length=${facts.length} classes=${facts.classes} `
        + `unique=${facts.unique} repeats=${facts.repeats} common=${facts.common} `
        + `strength=${facts.strength} grade=${facts.grade} version=${entry.version}`,
      ];
    },

    rollback(args) {
      ensureKeys(args, ["steps"]);
      const steps = parseInteger(args.steps, 1, 1000);
      if (journal.size() === 0) {
        throw new LexError("EMPTY");
      }
      const applied = journal.rollback(registry, steps);
      registry.bump();
      return [`OK ROLLBACK reverted=${applied} revision=${registry.revision}`];
    },
  };
}

module.exports = { createOpsEngine };
