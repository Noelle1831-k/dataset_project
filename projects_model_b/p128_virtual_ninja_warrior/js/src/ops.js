'use strict';

const {
  createNinja,
  statusForHp,
  tierForScore,
  tierRankForScore,
} = require('./domain');
const { createJournal } = require('./journal');
const { createRegistry } = require('./registry');
const {
  LexError,
  parseId,
  parseName,
  parseInteger,
} = require('./lexer');

function requireArity(args, expected) {
  if (args.length !== expected) {
    throw new LexError('ARGS');
  }
}

function success(lines) {
  return { ok: true, lines };
}

/**
 * Stateful facade for all commands that mutate the roster or its journal.
 */
function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(args) {
    requireArity(args, 5);
    const ident = parseId(args[0]);
    const name = parseName(args[1]);
    const hp = parseInteger(args[2], 1, 100);
    const stamina = parseInteger(args[3], 0, 100);
    const stealth = parseInteger(args[4], 0, 100);
    const ninja = createNinja(ident, name, hp, stamina, stealth);
    if (!registry.add(ninja)) {
      throw new LexError('EXISTS');
    }
    journal.record('add', ident, null);
    const line = `OK REGISTER id=${ident} name=${name} hp=${hp} stamina=${stamina} stealth=${stealth}`;
    return success([line]);
  }

  function update(args) {
    requireArity(args, 4);
    const ident = parseId(args[0]);
    const hp = parseInteger(args[1], 0, 100);
    const stamina = parseInteger(args[2], 0, 100);
    const stealth = parseInteger(args[3], 0, 100);
    const ninja = registry.get(ident);
    if (ninja === null) {
      throw new LexError('NOT_FOUND');
    }
    journal.record('set', ident, ninja);
    ninja.hp = hp;
    ninja.stamina = stamina;
    ninja.stealth = stealth;
    ninja.status = statusForHp(hp);
    const line = `OK UPDATE id=${ident} hp=${hp} stamina=${stamina} stealth=${stealth} status=${ninja.status}`;
    return success([line]);
  }

  function remove(args) {
    requireArity(args, 1);
    const ident = parseId(args[0]);
    const ninja = registry.get(ident);
    if (ninja === null) {
      throw new LexError('NOT_FOUND');
    }
    registry.remove(ident);
    journal.record('del', ident, ninja);
    return success([`OK REMOVE id=${ident}`]);
  }

  function move(args) {
    requireArity(args, 2);
    const ident = parseId(args[0]);
    const distance = parseInteger(args[1], 1, 1000);
    const ninja = registry.get(ident);
    if (ninja === null) {
      throw new LexError('NOT_FOUND');
    }
    if (ninja.hp <= 0) {
      throw new LexError('DOWN');
    }
    const staminaCost = Math.floor((distance + 4) / 5);
    if (ninja.stamina < staminaCost) {
      throw new LexError('NO_STAMINA');
    }

    const previousTierRank = tierRankForScore(ninja.score);
    journal.record('set', ident, ninja);
    ninja.stamina -= staminaCost;
    ninja.hp = Math.max(0, ninja.hp - Math.floor(distance / 50));
    ninja.score += distance * 2 + Math.floor(ninja.stealth / 10);
    ninja.missions += 1;
    ninja.status = statusForHp(ninja.hp);

    const lines = [
      `OK MOVE id=${ident} score=${ninja.score} hp=${ninja.hp} stamina=${ninja.stamina} missions=${ninja.missions}`,
    ];
    if (tierRankForScore(ninja.score) > previousTierRank) {
      lines.push(`ALERT PROMOTED id=${ident} tier=${tierForScore(ninja.score)}`);
    }
    if (ninja.stamina <= 10) {
      lines.push(`ALERT STAMINA_LOW id=${ident}`);
    }
    if (ninja.hp > 0 && ninja.hp <= 20) {
      lines.push(`ALERT HP_LOW id=${ident}`);
    }
    if (ninja.hp === 0) {
      lines.push(`ALERT DOWN id=${ident}`);
    }
    return success(lines);
  }

  function rollback(args) {
    requireArity(args, 1);
    const steps = parseInteger(args[0], 1, 1000);
    const undone = journal.rollback(steps, registry);
    return success([`OK ROLLBACK steps=${undone} remaining=${journal.depth()}`]);
  }

  return { registry, journal, register, update, remove, move, rollback };
}

module.exports = {
  createOperationEngine,
  requireArity,
  success,
};
