'use strict';

const { LexError, decodeId, decodeInt, decodeName, requireParam } = require('./lexer');
const { createVehicle, validClass, validWeather, simulate } = require('./domain');

const REG_KEYS = ['id', 'name', 'class', 'grip', 'power', 'mass', 'durability'];
const TUNE_KEYS = ['id', 'grip', 'power', 'mass', 'durability'];
const RUN_KEYS = ['id', 'stage', 'weather', 'surface'];
const ATTRS = ['grip', 'power', 'mass', 'durability'];

function rejectExtra(params, allowed) {
  for (const key of Object.keys(params)) {
    if (!allowed.includes(key)) throw new LexError('BAD_KEY');
  }
}

function need(params, key) {
  if (!(key in params)) throw new LexError('SYNTAX');
  return params[key];
}

function createOperationEngine(registry, journal) {
  return {
    register(params) {
      rejectExtra(params, REG_KEYS);
      const id = decodeId(requireParam(params, 'id'));
      if (registry.get(id) !== null) throw new LexError('DUP_ID');
      const name = decodeName(params.name !== undefined ? params.name : id);
      let klass;
      try {
        klass = validClass(params.class !== undefined ? params.class : 'rally');
      } catch (error) {
        throw new LexError('BAD_CLASS');
      }
      const grip = decodeInt(params.grip !== undefined ? params.grip : '60', 0, 100);
      const power = decodeInt(params.power !== undefined ? params.power : '65', 0, 100);
      const mass = decodeInt(params.mass !== undefined ? params.mass : '45', 10, 100);
      const durability = decodeInt(
        params.durability !== undefined ? params.durability : '70', 1, 100,
      );
      const car = createVehicle(id, name, klass, grip, power, mass, durability);
      journal.capture('REGISTER');
      registry.add(car);
      return [`OK REGISTER id=${id} class=${klass}`];
    },

    tune(params) {
      rejectExtra(params, TUNE_KEYS);
      const id = decodeId(requireParam(params, 'id'));
      const car = registry.get(id);
      if (car === null) throw new LexError('UNKNOWN_ID');
      const changes = {};
      for (const key of ATTRS) {
        if (key in params) changes[key] = decodeInt(params[key], -100, 100);
      }
      if (Object.keys(changes).length === 0) throw new LexError('SYNTAX');
      const bounds = { grip: [0, 100], power: [0, 100], mass: [10, 100], durability: [1, 100] };
      const proposed = {};
      for (const key of ATTRS) proposed[key] = car[key] + (changes[key] || 0);
      for (const key of ATTRS) {
        if (proposed[key] < bounds[key][0] || proposed[key] > bounds[key][1]) {
          throw new LexError('BAD_VALUE');
        }
      }
      journal.capture('TUNE');
      for (const key of ATTRS) car[key] = proposed[key];
      car.tunes += 1;
      return [`OK TUNE id=${car.id} grip=${car.grip} power=${car.power} ` +
        `mass=${car.mass} durability=${car.durability} tunes=${car.tunes}`];
    },

    run(params) {
      rejectExtra(params, RUN_KEYS);
      const id = decodeId(requireParam(params, 'id'));
      const car = registry.get(id);
      if (car === null) throw new LexError('UNKNOWN_ID');
      const stage = decodeInt(need(params, 'stage'), 1, 12);
      const surface = decodeInt(need(params, 'surface'), 1, 5);
      let weather;
      try {
        weather = validWeather(need(params, 'weather'));
      } catch (error) {
        throw new LexError('BAD_WEATHER');
      }
      const attempt = simulate(car, stage, weather, surface);
      journal.capture('RUN');
      registry.appendResult(attempt);
      return [`OK RUN id=${attempt.id} stage=${stage} weather=${weather} ` +
        `status=${attempt.status} time_ms=${attempt.time_ms} wear=${attempt.wear}`];
    },

    rollback(params) {
      if (Object.keys(params).length !== 1 || !('n' in params)) {
        throw new LexError('BAD_KEY');
      }
      const steps = decodeInt(need(params, 'n'), 1, 256);
      const outcome = journal.rollback(steps);
      if (!outcome.ok) throw new LexError('EMPTY');
      return [`OK ROLLBACK depth=${outcome.depth}`];
    },
  };
}

module.exports = { createOperationEngine };
