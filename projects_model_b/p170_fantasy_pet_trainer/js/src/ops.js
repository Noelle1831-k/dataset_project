"use strict";

/** Mutation operations, validation policy, and milestone alerts. */

const { MAX_STAT, MAX_TRAIN, MILESTONE, createPet, clampStat, skillName } = require("./domain");
const { REGISTRY_CAP } = require("./registry");
const { parseInteger, validId, speciesCode, skillCode } = require("./lexer");

function decode(raw, low, high) {
  const parsed = parseInteger(raw);
  if (!parsed.ok) return { value: null, error: "ERR NUMBER" };
  if (parsed.value < low || parsed.value > high) {
    return { value: null, error: "ERR RANGE" };
  }
  return { value: parsed.value, error: null };
}

function createOperations(registry, journal) {
  function register(args) {
    if (args.length !== 5) return "ERR SYNTAX";
    const [petId, speciesRaw, powerRaw, speedRaw, bondRaw] = args;
    if (!validId(petId)) return "ERR ID";
    const species = speciesCode(speciesRaw.toLowerCase());
    if (species < 0) return "ERR SPECIES";
    const power = decode(powerRaw, 0, MAX_STAT);
    if (power.error) return power.error;
    const speed = decode(speedRaw, 0, MAX_STAT);
    if (speed.error) return speed.error;
    const bond = decode(bondRaw, 0, MAX_STAT);
    if (bond.error) return bond.error;
    if (registry.contains(petId)) return "ERR DUPLICATE";
    if (registry.count() >= REGISTRY_CAP) return "ERR RANGE";
    const pet = createPet(petId, species, power.value, speed.value, bond.value);
    journal.record(registry);
    registry.add(pet);
    return `OK REGISTER ${petId} total=${pet.total}`;
  }

  function train(args) {
    if (args.length !== 3) return "ERR SYNTAX";
    const [petId, skillRaw, amountRaw] = args;
    if (!validId(petId)) return "ERR ID";
    const skill = skillCode(skillRaw.toLowerCase());
    if (skill < 0) return "ERR SKILL";
    const amount = decode(amountRaw, 1, MAX_TRAIN);
    if (amount.error) return amount.error;
    const pet = registry.get(petId);
    if (pet === undefined) return "ERR NOT_FOUND";
    const old = [pet.power, pet.speed, pet.bond][skill];
    const next = clampStat(old + amount.value);
    journal.record(registry);
    registry.replace(createPet(pet.id, pet.species, ...[
      skill === 0 ? next : pet.power,
      skill === 1 ? next : pet.speed,
      skill === 2 ? next : pet.bond,
    ]));
    const alert = old < MILESTONE && next >= MILESTONE ? " MILESTONE" : "";
    return `OK TRAIN ${petId} ${skillName(skill)}=${next}${alert}`;
  }

  function remove(args) {
    if (args.length !== 1) return "ERR SYNTAX";
    const petId = args[0];
    if (!validId(petId)) return "ERR ID";
    if (!registry.contains(petId)) return "ERR NOT_FOUND";
    journal.record(registry);
    registry.remove(petId);
    return `OK REMOVE ${petId}`;
  }

  function rollback(args) {
    if (args.length !== 1) return "ERR SYNTAX";
    const steps = decode(args[0], 1, 512);
    if (steps.error) return steps.error;
    if (!journal.canRollback(steps.value)) return "ERR NO_HISTORY";
    journal.rollback(registry, steps.value);
    return `OK ROLLBACK ${steps.value} count=${registry.count()}`;
  }

  return { register, train, remove, rollback };
}

module.exports = { decode, createOperations };
