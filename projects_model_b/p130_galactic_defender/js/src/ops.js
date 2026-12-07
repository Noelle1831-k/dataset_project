"use strict";

const { LexError, requireKeys, parseId, parseInteger } = require("./lexer");
const {
  CLEARED, applyCounter, attackPower, counterDamage, createPilot, createSector,
  isDown, sectorDamage,
} = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function ready() {
    if (!registry.initialized) throw new LexError("NOT_READY");
  }

  function initialize(fields) {
    requireKeys(fields, ["name"]);
    if (registry.initialized) throw new LexError("BAD_ARG");
    const galaxy = parseId(fields.name);
    registry.reset(galaxy);
    journal.clear();
    return [`OK INIT galaxy=${galaxy} pilots=0 sectors=0`];
  }

  function register(fields) {
    ready();
    requireKeys(fields, ["pilot", "ship"]);
    const ident = parseId(fields.pilot);
    const ship = parseInteger(fields.ship, 1, 5);
    if (registry.pilot(ident) !== null) throw new LexError("DUPLICATE");
    journal.record(registry);
    const pilot = createPilot(ident, ship);
    registry.addPilot(pilot);
    return [`OK REGISTER pilot=${ident} ship=${ship} hull=${pilot.hull}`];
  }

  function scan(fields) {
    ready();
    requireKeys(fields, ["sector", "threat"]);
    const ident = parseId(fields.sector);
    const threat = parseInteger(fields.threat, 0, 300);
    if (registry.sector(ident) !== null) throw new LexError("DUPLICATE");
    journal.record(registry);
    const sector = createSector(ident, threat);
    registry.addSector(sector);
    return [
      `OK SCAN sector=${ident} threat=${threat} ` +
      `integrity=${sector.integrity} reward=${sector.reward}`,
    ];
  }

  function engage(fields) {
    ready();
    requireKeys(fields, ["pilot", "sector", "weapon"]);
    const pilotId = parseId(fields.pilot);
    const sectorId = parseId(fields.sector);
    const weapon = parseInteger(fields.weapon, 1, 3);
    const pilot = registry.pilot(pilotId);
    const sector = registry.sector(sectorId);
    if (pilot === null || sector === null) throw new LexError("NOT_FOUND");
    if (isDown(pilot)) throw new LexError("PILOT_DOWN");
    if (sector.status === CLEARED) throw new LexError("SECTOR_CLEARED");
    journal.record(registry);
    const damage = sectorDamage(attackPower(pilot.ship, weapon), sector.threat);
    const retaliation = counterDamage(sector.threat, pilot.ship);
    sector.integrity = Math.max(0, sector.integrity - damage);
    sector.visits += 1;
    sector.damage += damage;
    pilot.shots += 1;
    pilot.score += damage;
    if (sector.integrity === 0) {
      sector.status = CLEARED;
      pilot.kills += 1;
      pilot.score += sector.reward;
    }
    applyCounter(pilot, retaliation);
    return [
      `OK ENGAGE pilot=${pilotId} sector=${sectorId} damage=${damage} ` +
      `retaliation=${retaliation} hull=${pilot.hull} ` +
      `pilot_status=${pilot.status} sector_integrity=${sector.integrity} ` +
      `sector_status=${sector.status} score=${pilot.score} kills=${pilot.kills}`,
    ];
  }

  return { registry, journal, initialize, register, scan, engage };
}

module.exports = { createEngine };
