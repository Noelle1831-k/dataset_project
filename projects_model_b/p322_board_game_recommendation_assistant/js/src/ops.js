"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");
const { evaluateStats } = require("./metrics");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();
  let pref = null;

  function capture() {
    journal.capture(registry.all(), pref);
  }

  function register(args) {
    const game = domain.buildGame(args);
    if (registry.contains(game.id)) throw new domain.DomainError("EXISTS", game.id);
    capture();
    registry.add(game);
    return game;
  }

  function update(args) {
    lexer.ensureAllowed(args, domain.PATCH_KEYS.concat(["id"]));
    lexer.ensureRequired(args, ["id"]);
    if (!domain.PATCH_KEYS.some((key) => Object.prototype.hasOwnProperty.call(args, key))) {
      throw new lexer.LexError("MISSING", "field");
    }
    const old = registry.get(args.id);
    const fresh = domain.applyPatch(old, args);
    const changed = domain.PATCH_KEYS.filter((key) => Object.prototype.hasOwnProperty.call(args, key)).length;
    capture();
    registry.replace(fresh);
    return { game: fresh, changed };
  }

  function remove(args) {
    lexer.ensureAllowed(args, ["id"]);
    lexer.ensureRequired(args, ["id"]);
    const old = registry.get(args.id);
    capture();
    registry.remove(old.id);
    return old;
  }

  function setPreferences(args) {
    const fresh = domain.buildPreferences(args);
    capture();
    pref = fresh;
    return fresh;
  }

  function recommendTop(args) {
    lexer.ensureAllowed(args, ["top"]);
    if (pref === null) throw new domain.DomainError("NO_PROFILE");
    const top = lexer.decodeInt(args, "top", false, pref.top);
    if (top < domain.LIMITS.topMin || top > domain.LIMITS.topMax) throw new domain.DomainError("BAD_ARG", "top");
    return top;
  }

  function rollback(args) {
    lexer.ensureAllowed(args, ["steps"]);
    lexer.ensureRequired(args, ["steps"]);
    const steps = lexer.decodeInt(args, "steps");
    const outcome = journal.rollback(steps, registry);
    pref = outcome.target.pref;
    return { steps, remaining: outcome.remaining, target: outcome.target };
  }

  function statistics() {
    return evaluateStats(registry.all());
  }

  return { registry, journal, register, update, remove, setPreferences, recommendTop,
    rollback, statistics, getPref: () => pref };
}

module.exports = { createEngine };
