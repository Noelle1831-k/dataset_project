'use strict';

const { BODIES, MODES, UPGRADE_COSTS, createMission, routeCost, scanGain, deepDamage } = require('./domain');
const { ParseError, allowOnly, intArg, missionId, textArg } = require('./lexer');

class OpError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function createOperationEngine(registry, journal) {
  function findMission(mid) {
    const mission = registry.get(mid);
    if (mission === undefined) throw new OpError('NOT_FOUND');
    return mission;
  }

  function record() {
    journal.record(registry.snapshot());
  }

  function reserveAlerts(mission) {
    const lines = [];
    if (mission.fuel <= 20) {
      mission.alerts += 1;
      lines.push(`ALERT LOW_FUEL id=${mission.mid} fuel=${mission.fuel}`);
    }
    if (mission.hull <= 20) {
      mission.alerts += 1;
      lines.push(`ALERT LOW_HULL id=${mission.mid} hull=${mission.hull}`);
    }
    return lines;
  }

  function init(options) {
    allowOnly(options, ['id', 'fuel', 'hull', 'credits', 'at']);
    const mid = missionId(options);
    const fuel = intArg(options, 'fuel', 0, 400);
    const hull = intArg(options, 'hull', 1, 100);
    const credits = intArg(options, 'credits', 0, 5000);
    const at = textArg(options, 'at', Object.keys(BODIES), 10);
    if (registry.get(mid) !== undefined) throw new OpError('DUP');
    record();
    const mission = createMission(mid, at, fuel, hull, credits);
    registry.add(mission);
    return [`OK INIT id=${mid} at=${at} fuel=${mission.fuel}/${mission.fuelMax}`];
  }

  function move(options) {
    allowOnly(options, ['id', 'to']);
    const mid = missionId(options);
    const target = textArg(options, 'to', Object.keys(BODIES), 10);
    const mission = findMission(mid);
    const cost = routeCost(mission.at, target);
    if (cost > mission.fuel) throw new OpError('FUEL');
    const origin = mission.at;
    record();
    mission.at = target;
    mission.fuel -= cost;
    const lines = [`OK MOVE id=${mid} from=${origin} to=${target} cost=${cost} fuel=${mission.fuel}/${mission.fuelMax}`];
    return lines.concat(reserveAlerts(mission));
  }

  function scan(options) {
    allowOnly(options, ['id', 'mode']);
    const mid = missionId(options);
    const mode = textArg(options, 'mode', Object.keys(MODES), 6);
    const mission = findMission(mid);
    if (mode === 'DEEP' && mission.hull < 10) throw new OpError('HULL');
    record();
    const gain = scanGain(mission.at, mode, mission.lab);
    mission.science += gain;
    mission.scans += 1;
    const damage = mode === 'DEEP' ? deepDamage(mission.at) : 0;
    if (damage > 0) mission.hull = Math.max(1, mission.hull - damage);
    const lines = [`OK SCAN id=${mid} body=${mission.at} mode=${mode} gain=${gain} science=${mission.science}`];
    if (damage > 0) lines.push(`ALERT HULL_DAMAGE id=${mid} damage=${damage} hull=${mission.hull}/${mission.hullMax}`);
    return lines.concat(reserveAlerts(mission));
  }

  function upgrade(options) {
    allowOnly(options, ['id', 'module']);
    const mid = missionId(options);
    const module = textArg(options, 'module', Object.keys(UPGRADE_COSTS), 5);
    const mission = findMission(mid);
    const cost = UPGRADE_COSTS[module];
    if (mission.credits < cost) throw new OpError('CREDITS');
    record();
    mission.credits -= cost;
    let level = mission.lab;
    if (module === 'FUEL') {
      mission.fuelMax += 30;
      mission.fuel += 30;
      level = mission.fuelMax;
    } else if (module === 'HULL') {
      const gain = Math.min(25, 150 - mission.hullMax);
      mission.hullMax += gain;
      mission.hull += gain;
      level = mission.hullMax;
    } else {
      mission.lab += 1;
      level = mission.lab;
    }
    return [`OK UPGRADE id=${mid} module=${module} level=${level} credits=${mission.credits}`];
  }

  return { init, move, scan, upgrade };
}

module.exports = { OpError, createOperationEngine };
