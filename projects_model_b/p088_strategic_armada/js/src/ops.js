"use strict";
const { classFactor, createShip, registrationCost, upgradeValue, upgradeCost } = require("./domain");
const { CommandError, parseIdentifier, parseIntStrict, requireArity } = require("./lexer");

const START_FUNDS = 6000;
const START_FUEL = 4000;

function createOperations(registry, journal) {
  const state = { funds: START_FUNDS, fuel: START_FUEL, turn: 0 };
  function snapshot() {
    return { ships: registry.export(), funds: state.funds, fuel: state.fuel, turn: state.turn };
  }
  function restore(data) {
    registry.importSnapshot(data.ships);
    state.funds = data.funds; state.fuel = data.fuel; state.turn = data.turn;
  }
  function save(label) {
    journal.record(snapshot(), label);
  }
  const api = {
    get funds() { return state.funds; },
    get fuel() { return state.fuel; },
    get turn() { return state.turn; },
    snapshot, restore,
    register(args) {
      requireArity(args, 5);
      const ship = createShip(args[0], args[1], args[2], args[3], args[4]);
      const cost = registrationCost(ship.cls, ship.attack, ship.shield, ship.speed);
      if (cost > state.funds) throw new CommandError("FUNDS");
      save("REGISTER"); registry.add(ship); state.funds -= cost; state.turn += 1;
      return { ok: true, lines: [`OK REGISTER ${ship.ident} ${state.funds}`] };
    },
    upgrade(args) {
      requireArity(args, 3);
      const ident = parseIdentifier(args[0]);
      const ship = registry.lookup(ident);
      if (ship.status === "destroyed") throw new CommandError("STATE");
      const stat = args[1].toLowerCase();
      const delta = parseIntStrict(args[2], 1, 99);
      const value = upgradeValue(ship, stat, delta);
      const cost = upgradeCost(ship, stat, delta);
      if (cost > state.funds) throw new CommandError("FUNDS");
      save("UPGRADE"); ship[stat] = value; state.funds -= cost; state.turn += 1;
      return { ok: true, lines: [`OK UPGRADE ${ident} ${stat} ${value} ${state.funds}`] };
    },
    deploy(args) {
      requireArity(args, 3);
      const ship = registry.lookup(parseIdentifier(args[0]));
      const sector = parseIntStrict(args[1], 1, 12);
      const threat = parseIntStrict(args[2], 0, 5);
      if (ship.status !== "ready") throw new CommandError("STATE");
      const cost = ship.speed * 3 + threat * 10;
      if (cost > state.fuel) throw new CommandError("FUEL");
      save("DEPLOY"); ship.status = "deployed"; ship.sector = sector; ship.threat = threat;
      state.fuel -= cost; state.turn += 1;
      return { ok: true, lines: [`OK DEPLOY ${ship.ident} ${sector} ${state.fuel}`] };
    },
    engage(args) {
      requireArity(args, 2);
      const attacker = registry.lookup(parseIdentifier(args[0]));
      const target = registry.lookup(parseIdentifier(args[1]));
      if (attacker.ident === target.ident || attacker.status !== "deployed" || target.status !== "deployed") {
        throw new CommandError("STATE");
      }
      if (attacker.sector !== target.sector) throw new CommandError("STATE");
      save("ENGAGE");
      const attackScore = attacker.attack * 100 + attacker.speed * 10 + attacker.threat * 50;
      const defense = target.shield * 70 + target.speed * 10 + classFactor(target.cls) * 20;
      const raw = attackScore - defense;
      const damage = raw <= 0 ? 1 : Math.floor((raw + 99) / 100);
      const counterRaw = target.attack * 60 + target.speed * 10 - attacker.shield * 40;
      const counter = counterRaw <= 0 ? 0 : Math.floor((counterRaw + 199) / 200);
      target.hull -= damage; attacker.hull -= counter;
      if (target.hull <= 0) {
        target.hull = 0; target.status = "destroyed"; target.sector = 0; target.threat = 0;
        state.funds += classFactor(target.cls) * 100;
      }
      if (attacker.hull <= 0) {
        attacker.hull = 0; attacker.status = "destroyed"; attacker.sector = 0; attacker.threat = 0;
      }
      attacker.kills += target.status === "destroyed" ? 1 : 0; state.turn += 1;
      return { ok: true, lines: [`OK ENGAGE ${attacker.ident} ${target.ident} dmg=${damage} counter=${counter} ` +
        `targetHull=${target.hull} attackerHull=${attacker.hull} funds=${state.funds}`] };
    },
    rollback(args) {
      requireArity(args, 1);
      const steps = parseIntStrict(args[0], 1, 20);
      if (journal.size() === 0) throw new CommandError("EMPTY");
      const actual = journal.rewind(steps, restore);
      return { ok: true, lines: [`OK ROLLBACK ${actual} turn=${state.turn} ships=${registry.count()}`] };
    },
  };
  return api;
}

module.exports = { createOperations, START_FUNDS, START_FUEL };
