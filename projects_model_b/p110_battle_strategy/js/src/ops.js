'use strict';

const { makeError, decodeInt, parsePairs } = require('./lexer');
const {
  MAX_UNITS, MAX_ZONES, MORALE_MAX, STR_MAX, MOVE_MORALE_FLOOR,
  ADVANCE_LOW_STR, COUNTER_DIVISOR, buildUnit, clamp, matchupMultiplier,
} = require('./domain');

const DEPLOY_KEYS = ['side', 'cls', 'str', 'morale', 'zone'];

function requireField(fields, key) {
  if (!Object.prototype.hasOwnProperty.call(fields, key)) {
    throw makeError('SYNTAX');
  }
  return fields[key];
}

function zoneGap(left, right) {
  const delta = left - right;
  return delta < 0 ? -delta : delta;
}

function createEngine(registry, journal) {
  function ready() {
    if (!registry.initialized()) {
      throw makeError('STATE');
    }
  }

  function initialize(args) {
    const fields = parsePairs(args, ['zones']);
    const zones = decodeInt(requireField(fields, 'zones'), 1, MAX_ZONES);
    registry.reset(zones);
    journal.clear();
    return ['OK INIT zones=' + zones + ' tick=0'];
  }

  function deploy(args) {
    ready();
    const fields = parsePairs(args, DEPLOY_KEYS);
    const unit = buildUnit(registry.state.nextSeq, fields);
    if (unit.zone > registry.state.zones) {
      throw makeError('RANGE');
    }
    if (registry.size() >= MAX_UNITS) {
      throw makeError('LIMIT');
    }
    journal.record(registry.snapshot());
    registry.append(unit);
    return ['OK DEPLOY id=' + unit.uid + ' side=' + unit.side + ' cls=' + unit.cls
      + ' str=' + unit.str + ' morale=' + unit.morale + ' zone=' + unit.zone
      + ' tick=' + registry.state.tick];
  }

  function move(args) {
    ready();
    const fields = parsePairs(args, ['id', 'zone']);
    const target = decodeInt(requireField(fields, 'zone'), 1, registry.state.zones);
    const unit = registry.requireUnit(requireField(fields, 'id'));
    const cost = zoneGap(unit.zone, target) * 2;
    if (unit.morale < cost) {
      throw makeError('MORALE');
    }
    journal.record(registry.snapshot());
    const origin = unit.zone;
    unit.zone = target;
    unit.morale = clamp(unit.morale - cost, 0, MORALE_MAX);
    return ['OK MOVE id=' + unit.uid + ' from=' + origin + ' zone=' + target
      + ' cost=' + cost + ' morale=' + unit.morale];
  }

  function strike(args) {
    ready();
    const fields = parsePairs(args, ['atk', 'def']);
    const attacker = registry.requireUnit(requireField(fields, 'atk'));
    const defender = registry.requireUnit(requireField(fields, 'def'));
    if (attacker.side === defender.side) {
      throw makeError('SIDE');
    }
    if (zoneGap(attacker.zone, defender.zone) > 1) {
      throw makeError('RANGE');
    }
    if (attacker.morale < MOVE_MORALE_FLOOR) {
      throw makeError('MORALE');
    }
    journal.record(registry.snapshot());
    const multiplier = matchupMultiplier(attacker.cls, defender.cls);
    const damage = Math.floor((attacker.str * multiplier) / 100) + Math.floor(attacker.morale / 10);
    const counter = Math.floor(damage / COUNTER_DIVISOR);
    defender.str = clamp(defender.str - damage, 0, STR_MAX);
    attacker.str = clamp(attacker.str - counter, 0, STR_MAX);
    defender.morale = clamp(defender.morale - 8, 0, MORALE_MAX);
    if (damage >= 25) {
      attacker.morale = clamp(attacker.morale + 3, 0, MORALE_MAX);
    } else {
      attacker.morale = clamp(attacker.morale - 3, 0, MORALE_MAX);
    }
    let killed = 0;
    if (defender.str === 0) {
      defender.active = false;
      killed += 1;
    }
    if (attacker.str === 0) {
      attacker.active = false;
      killed += 1;
    }
    return ['OK STRIKE atk=' + attacker.uid + ' def=' + defender.uid + ' dmg=' + damage
      + ' ctr=' + counter + ' dstr=' + defender.str + ' astr=' + attacker.str
      + ' killed=' + killed];
  }

  function advance(args) {
    ready();
    if (args.length > 0) {
      throw makeError('SYNTAX');
    }
    journal.record(registry.snapshot());
    registry.state.tick += 1;
    for (let i = 0; i < registry.state.units.length; i += 1) {
      const unit = registry.state.units[i];
      if (!unit.active) {
        continue;
      }
      if (unit.str < ADVANCE_LOW_STR) {
        unit.morale = clamp(unit.morale - 1, 0, MORALE_MAX);
      } else {
        unit.morale = clamp(unit.morale + 2, 0, MORALE_MAX);
      }
    }
    return ['OK ADVANCE tick=' + registry.state.tick + ' active=' + registry.activeCount()];
  }

  function undo(args) {
    ready();
    if (args.length > 0) {
      throw makeError('SYNTAX');
    }
    const snapshot = journal.pop();
    if (snapshot === undefined) {
      throw makeError('EMPTY');
    }
    registry.restore(snapshot);
    return ['OK UNDO revision=' + journal.depth() + ' tick=' + registry.state.tick];
  }

  return { initialize, deploy, move, strike, advance, undo };
}

module.exports = { createEngine };
