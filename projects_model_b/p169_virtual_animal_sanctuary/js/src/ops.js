"use strict";

const { ACTIVE, CAPACITY, CONSERVATION_SCALE, applyCare, buildAnimal, canRelease } =
  require("./domain");
const { LexError } = require("./lexer");

function createEngine(registry, journal) {
  function rescue(args) {
    if (registry.known(args.id)) {
      throw new LexError("DUP");
    }
    if (registry.occupancyOf(args.habitat) >= CAPACITY[args.habitat]) {
      throw new LexError("CAPACITY");
    }
    const animal = buildAnimal(args.id, args.species, args.habitat, args.health);
    journal.record(registry.snapshot());
    registry.add(animal);
    return "OK RESCUE id=" + animal.ident + " species=" + animal.species +
      " habitat=" + animal.habitat + " wellness=" + animal.wellness +
      " health=" + animal.health;
  }

  function care(args) {
    const animal = registry.get(args.id);
    if (animal === undefined) {
      throw new LexError("NOTFOUND");
    }
    if (animal.status !== ACTIVE) {
      throw new LexError("STATE");
    }
    journal.record(registry.snapshot());
    applyCare(animal, args.kind, args.units);
    return "OK CARE id=" + animal.ident + " wellness=" + animal.wellness +
      " health=" + animal.health + " units=" + args.units +
      " care=" + animal.careUnits;
  }

  function release(args) {
    const animal = registry.get(args.id);
    if (animal === undefined) {
      throw new LexError("NOTFOUND");
    }
    if (!canRelease(animal)) {
      throw new LexError("STATE");
    }
    journal.record(registry.snapshot());
    registry.markReleased(animal);
    const total = registry.size();
    const conservation = total === 0
      ? 0 : (registry.releasedCount() * CONSERVATION_SCALE) / total;
    return "OK RELEASE id=" + animal.ident + " status=" + animal.status +
      " conservation=" + Math.floor(conservation);
  }

  return { rescue, care, release };
}

module.exports = { createEngine };
