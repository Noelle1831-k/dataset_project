"use strict";

const { fail, parseDeps, parseIdent, parseOptions, parseUnsigned } = require("./lexer");
const { MIN_COMPLEXITY, MAX_COMPLEXITY, buildNode, parseKind } = require("./domain");

const REGISTER_USAGE = "REGISTER id kind complexity [deps=...]";
const UPDATE_USAGE = "UPDATE id [kind=...] [complexity=...] [deps=...]";
const REMOVE_USAGE = "REMOVE id";
const ROLLBACK_USAGE = "ROLLBACK n";

function createOperationEngine(registry, journal) {
  function stateLine(verb, node) {
    return `OK ${verb} id=${node.ident} kind=${node.kind} complexity=${node.complexity} deps=${node.deps.length} nodes=${registry.count()} edges=${registry.edges()}`;
  }

  function checkDeps(ident, deps) {
    for (const dep of deps) {
      if (!registry.exists(dep)) {
        fail("DEP_NOT_FOUND", dep);
      }
    }
    buildNode(ident, "module", 0, deps);
  }

  function register(tokens) {
    if (tokens.length !== 3 && tokens.length !== 4) {
      fail("ARGS", REGISTER_USAGE);
    }
    const ident = parseIdent(tokens[0]);
    const kind = parseKind(tokens[1]);
    const complexity = parseUnsigned(tokens[2], MIN_COMPLEXITY, MAX_COMPLEXITY, "complexity");
    let deps = [];
    if (tokens.length === 4) {
      const options = parseOptions([tokens[3]], ["deps"]);
      deps = parseDeps(options.deps);
    }
    if (registry.exists(ident)) {
      fail("DUPLICATE", ident);
    }
    checkDeps(ident, deps);
    const node = buildNode(ident, kind, complexity, deps);
    journal.record(registry);
    registry.add(node);
    return [stateLine("REGISTER", node)];
  }

  function update(tokens) {
    if (tokens.length < 2 || tokens.length > 4) {
      fail("ARGS", UPDATE_USAGE);
    }
    const ident = parseIdent(tokens[0]);
    const options = parseOptions(tokens.slice(1), ["kind", "complexity", "deps"]);
    if (Object.keys(options).length === 0) {
      fail("ARGS", UPDATE_USAGE);
    }
    const old = registry.get(ident);
    const kind = Object.prototype.hasOwnProperty.call(options, "kind")
      ? parseKind(options.kind) : old.kind;
    const complexity = Object.prototype.hasOwnProperty.call(options, "complexity")
      ? parseUnsigned(options.complexity, MIN_COMPLEXITY, MAX_COMPLEXITY, "complexity")
      : old.complexity;
    const deps = Object.prototype.hasOwnProperty.call(options, "deps")
      ? parseDeps(options.deps) : old.deps;
    checkDeps(ident, deps);
    const node = buildNode(ident, kind, complexity, deps);
    journal.record(registry);
    registry.replace(node);
    return [stateLine("UPDATE", node)];
  }

  function remove(tokens) {
    if (tokens.length !== 1) {
      fail("ARGS", REMOVE_USAGE);
    }
    const ident = parseIdent(tokens[0]);
    registry.get(ident);
    const dependents = registry.directDependents(ident);
    if (dependents.length > 0) {
      fail("IN_USE", `${ident} dependents=${dependents.length}`);
    }
    journal.record(registry);
    registry.remove(ident);
    return [`OK REMOVE id=${ident} nodes=${registry.count()} edges=${registry.edges()}`];
  }

  function rollback(tokens) {
    if (tokens.length !== 1) {
      fail("ARGS", ROLLBACK_USAGE);
    }
    const steps = parseUnsigned(tokens[0], 1, 100, "steps");
    const restored = journal.rollback(registry, steps);
    return [`OK ROLLBACK restored=${restored} nodes=${registry.count()} edges=${registry.edges()} history=${journal.size()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperationEngine };
