"use strict";

const { DomainError, makeHero, makeParty } = require("./domain");
const { decodeInt, decodeList, requireId } = require("./lexer");
const { createJournal, cloneParties } = require("./journal");
const { scoreComponents } = require("./metrics");
const { createRegistry } = require("./registry");

const COMMAND_KEYS = {
  REGISTER: ["id", "role", "power", "synergy"],
  FORM: ["party", "members"],
  UPDATE: ["id", "power", "synergy"],
  REMOVE: ["id"],
  EVAL: ["party"],
  RANK: ["top"],
  ROLLBACK: ["step"],
};

function checkKeys(args, allowed, required) {
  const keys = Object.keys(args);
  if (keys.some((key) => !allowed.includes(key))) {
    throw new DomainError("ERR ARG");
  }
  for (const key of required) {
    if (!Object.hasOwn(args, key)) {
      throw new DomainError("ERR ARG");
    }
  }
}

function createEngine() {
  let registry = createRegistry();
  let parties = {};
  const journal = createJournal();
  journal.record(registry, parties, "init");

  function step() {
    return journal.currentStep();
  }

  function record(label) {
    journal.record(registry, parties, label);
  }

  function register(args) {
    checkKeys(args, COMMAND_KEYS.REGISTER, COMMAND_KEYS.REGISTER);
    const heroId = requireId(args.id);
    const power = decodeInt(args.power);
    const synergy = decodeInt(args.synergy);
    const hero = makeHero(heroId, args.role, power, synergy, step() + 1);
    registry.add(hero);
    record("register");
    return [`OK REGISTER id=${hero.heroId} role=${hero.role} power=${hero.power} synergy=${hero.synergy}`];
  }

  function form(args) {
    checkKeys(args, COMMAND_KEYS.FORM, COMMAND_KEYS.FORM);
    const partyId = requireId(args.party);
    if (Object.hasOwn(parties, partyId)) {
      throw new DomainError("ERR DUPLICATE");
    }
    const members = decodeList(args.members, 3, 5);
    const heroes = members.map((member) => registry.require(member));
    parties[partyId] = makeParty(partyId, members, step() + 1);
    record("form");
    const result = scoreComponents(heroes);
    return [`OK FORM party=${partyId} score=${result.score} members=${members.length}`];
  }

  function update(args) {
    checkKeys(args, COMMAND_KEYS.UPDATE, ["id"]);
    if (!Object.hasOwn(args, "power") && !Object.hasOwn(args, "synergy")) {
      throw new DomainError("ERR ARG");
    }
    const heroId = requireId(args.id);
    const power = Object.hasOwn(args, "power") ? decodeInt(args.power) : undefined;
    const synergy = Object.hasOwn(args, "synergy") ? decodeInt(args.synergy) : undefined;
    const hero = registry.update(heroId, power, synergy);
    record("update");
    return [`OK UPDATE id=${hero.heroId} power=${hero.power} synergy=${hero.synergy}`];
  }

  function removeHero(args) {
    checkKeys(args, COMMAND_KEYS.REMOVE, COMMAND_KEYS.REMOVE);
    const heroId = requireId(args.id);
    registry.remove(heroId);
    const dropped = Object.keys(parties).filter((partyId) =>
      parties[partyId].members.includes(heroId));
    for (const partyId of dropped) {
      delete parties[partyId];
    }
    record("remove");
    return [`OK REMOVE id=${heroId} parties_dropped=${dropped.length}`];
  }

  function evaluate(args) {
    checkKeys(args, COMMAND_KEYS.EVAL, COMMAND_KEYS.EVAL);
    const partyId = requireId(args.party);
    if (!Object.hasOwn(parties, partyId)) {
      throw new DomainError("ERR NOT_FOUND");
    }
    const party = parties[partyId];
    const heroes = party.members.map((member) => registry.require(member));
    const result = scoreComponents(heroes);
    return [`EVAL party=${partyId} score=${result.score} size=${heroes.length} roles=${result.coverage} power=${result.avgPower} synergy=${result.avgSynergy} median=${result.median}`];
  }

  function rollback(args) {
    checkKeys(args, COMMAND_KEYS.ROLLBACK, COMMAND_KEYS.ROLLBACK);
    const target = decodeInt(args.step, 0, step());
    const restored = journal.restore(target);
    if (restored === null) {
      throw new DomainError("ERR BOUNDS");
    }
    registry = createRegistry(restored.registry);
    parties = cloneParties(restored.parties);
    return [`OK ROLLBACK step=${target} heroes=${registry.size()} parties=${Object.keys(parties).length}`];
  }

  return {
    get registry() { return registry; },
    get parties() { return parties; },
    get step() { return step(); },
    register,
    form,
    update,
    remove: removeHero,
    evaluate,
    rollback,
  };
}

module.exports = { COMMAND_KEYS, checkKeys, createEngine };
