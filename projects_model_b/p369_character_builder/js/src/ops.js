"use strict";

const domain = require("./domain");
const lex = require("./lexer");

class EngineError extends Error {
  constructor(code, detail) {
    super(detail);
    this.code = code;
    this.detail = detail;
  }
}

function createOperationEngine(registry, journal) {
  function checked(args, required, optional = []) {
    try {
      return lex.requireKeys(args, required, optional);
    } catch (error) {
      throw new EngineError("BAD_ARG", "");
    }
  }

  function ident(args) {
    try {
      return lex.decodeIdentifier(args.id);
    } catch (error) {
      throw new EngineError("BAD_ARG", "");
    }
  }

  function found(id) {
    const character = registry.get(id);
    if (character === null) throw new EngineError("NOT_FOUND", `id=${id}`);
    return character;
  }

  function create(args) {
    const clean = checked(args, ["id", "name", "race", "class"]);
    let id;
    let name;
    let race;
    let klass;
    try {
      id = lex.decodeIdentifier(clean.id);
      name = lex.decodeIdentifier(clean.name);
      race = lex.decodeEnum(clean.race, domain.RACES);
      klass = lex.decodeEnum(clean.class, domain.CLASSES);
    } catch (error) {
      throw new EngineError("BAD_ARG", "");
    }
    const character = domain.createCharacter(id, name, race, klass);
    if (!registry.add(character)) throw new EngineError("EXISTS", `id=${id}`);
    journal.record("CREATE");
    return [`OK CREATE id=${id} level=1 xp=0 points=3 score=${domain.score(character)}`];
  }

  function train(args) {
    const clean = checked(args, ["id"], ["xp", "stat", "points"]);
    const id = ident(clean);
    const character = found(id);
    if ("xp" in clean && !("stat" in clean) && !("points" in clean)) {
      let gain;
      try {
        gain = lex.decodeInt(clean.xp, 1, 5000);
      } catch (error) {
        throw new EngineError("BAD_ARG", "");
      }
      domain.applyExperience(character, gain);
      journal.record("TRAIN_XP");
      return [`OK TRAIN id=${id} xp_gain=${gain} level=${character.level} ` +
              `xp=${character.xp} points=${character.points}`];
    }
    if ("stat" in clean && "points" in clean && !("xp" in clean)) {
      let stat;
      let amount;
      try {
        stat = lex.decodeEnum(clean.stat, domain.STATS);
        amount = lex.decodeInt(clean.points, 1, 999);
      } catch (error) {
        throw new EngineError("BAD_ARG", "");
      }
      if (amount > character.points) throw new EngineError("POLICY", `points=${character.points}`);
      character.points -= amount;
      character.stats[stat] += amount;
      journal.record("TRAIN_STAT");
      return [`OK TRAIN id=${id} stat=${stat} gain=${amount} level=${character.level} ` +
              `xp=${character.xp} points=${character.points}`];
    }
    throw new EngineError("BAD_ARG", "");
  }

  function equip(args) {
    const clean = checked(args, ["id", "slot", "item"]);
    const id = ident(clean);
    const character = found(id);
    let slot;
    let item;
    try {
      slot = lex.decodeEnum(clean.slot, domain.SLOTS);
      item = clean.item.toUpperCase();
    } catch (error) {
      throw new EngineError("BAD_ARG", "");
    }
    if (!(item in domain.ITEMS) && item !== "NONE") throw new EngineError("BAD_ARG", "");
    if (!domain.validateItemForSlot(item, slot)) throw new EngineError("BAD_ARG", "");
    const old = character.equipment[slot];
    if (old !== "NONE") {
      const [, stat, amount] = domain.ITEMS[old];
      character.stats[stat] -= amount;
    }
    if (item !== "NONE") {
      const [, stat, amount] = domain.ITEMS[item];
      character.stats[stat] += amount;
    }
    character.equipment[slot] = item;
    journal.record("EQUIP");
    const bonus = item === "NONE" ? 0 : domain.ITEMS[item][2];
    return [`OK EQUIP id=${id} slot=${slot} item=${item} bonus=${bonus}`];
  }

  function remove(args) {
    const clean = checked(args, ["id"]);
    const id = ident(clean);
    if (!registry.remove(id)) throw new EngineError("NOT_FOUND", `id=${id}`);
    journal.record("REMOVE");
    return [`OK REMOVE id=${id}`];
  }

  function rollback(args) {
    const clean = checked(args, ["n"]);
    let steps;
    try {
      steps = lex.decodeInt(clean.n, 1, 10000);
    } catch (error) {
      throw new EngineError("BAD_ARG", "");
    }
    if (journal.available() === 0) throw new EngineError("EMPTY", "history=0");
    const remaining = journal.rollback(steps);
    if (remaining === null) {
      throw new EngineError("BAD_ARG", `history=${journal.available()}`);
    }
    return [`OK ROLLBACK n=${steps} remaining=${remaining}`];
  }

  function inspect(args) {
    const clean = checked(args, ["id"]);
    const id = ident(clean);
    const character = found(id);
    const fields = [`CHAR id=${id}`, `name=${character.name}`, `race=${character.race}`,
      `class=${character.klass}`, `level=${character.level}`, `xp=${character.xp}`,
      `points=${character.points}`];
    for (const stat of domain.STATS) fields.push(`${stat}=${character.stats[stat]}`);
    for (const slot of domain.SLOTS) fields.push(`${slot}=${character.equipment[slot]}`);
    fields.push(`score=${domain.score(character)}`);
    return [fields.join(" ")];
  }

  return { create, train, equip, remove, rollback, inspect };
}

module.exports = { createOperationEngine, EngineError };
