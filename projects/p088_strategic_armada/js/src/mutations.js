"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function cmd_init(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const credits = parser.parse_bounded(args[0], 0, store.MAX_CREDITS);
  const fuel = parser.parse_bounded(args[1], 0, store.MAX_FUEL);
  if (credits === null || fuel === null) {
    return ["ERR RANGE"];
  }
  state.reset(credits, fuel);
  history.clear();
  return [`OK INIT ships=0 credits=${state.credits} fuel=${state.fuel}`];
}

function cmd_build(state, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  const cls = args[1];
  const sectorText = args[2];
  if (!parser.is_valid_id(sid)) {
    return ["ERR ARGS"];
  }
  const spec = store.class_spec(parser.parse_class(cls));
  if (spec === null) {
    return ["ERR CLASS"];
  }
  const sector = parser.parse_sector(sectorText);
  if (sector === null || sector < 0) {
    return ["ERR RANGE"];
  }
  if (state.find(sid) !== null) {
    return ["ERR DUPLICATE"];
  }
  const cost = spec.cost;
  if (cost > state.credits) {
    return ["ERR CREDITS"];
  }
  history.record(state, "BUILD");
  state.credits -= cost;
  const ship = new store.Ship(sid, parser.parse_class(cls), spec.power, spec.hull, sector);
  state.add(ship);
  return [`OK BUILD ${ship.sid} ${ship.cls} power=${ship.power} hull=${ship.hull} ` +
    `sector=${ship.sector} credits=${state.credits}`];
}

function cmd_upgrade(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  if (!parser.is_valid_id(sid)) {
    return ["ERR ARGS"];
  }
  const points = parser.parse_bounded(args[1], 1, 10);
  if (points === null) {
    return ["ERR RANGE"];
  }
  const ship = state.find(sid);
  if (ship === null) {
    return ["ERR MISSING"];
  }
  const nextPower = ship.power + points * 3;
  if (nextPower > store.POWER_CAP) {
    return ["ERR CAP"];
  }
  const cost = points * 40;
  if (cost > state.credits) {
    return ["ERR CREDITS"];
  }
  history.record(state, "UPGRADE");
  state.credits -= cost;
  ship.power = nextPower;
  ship.hull += points * 2;
  ship.upgrades += points;
  return [`OK UPGRADE ${ship.sid} power=${ship.power} hull=${ship.hull} credits=${state.credits}`];
}

function cmd_move(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const sid = args[0];
  if (!parser.is_valid_id(sid)) {
    return ["ERR ARGS"];
  }
  const sector = parser.parse_sector(args[1]);
  if (sector === null || sector < 0) {
    return ["ERR RANGE"];
  }
  const ship = state.find(sid);
  if (ship === null) {
    return ["ERR MISSING"];
  }
  let distance = ship.sector - sector;
  if (distance < 0) {
    distance = -distance;
  }
  if (distance === 0) {
    return ["ERR SAME"];
  }
  const spec = store.class_spec(ship.cls);
  const cost = distance * spec.fuel;
  if (cost > state.fuel) {
    return ["ERR FUEL"];
  }
  history.record(state, "MOVE");
  state.fuel -= cost;
  ship.sector = sector;
  return [`OK MOVE ${ship.sid} sector=${ship.sector} fuel=${state.fuel}`];
}

function cmd_engage(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const attackerId = args[0];
  const defenderId = args[1];
  if (!parser.is_valid_id(attackerId) || !parser.is_valid_id(defenderId)) {
    return ["ERR ARGS"];
  }
  if (attackerId === defenderId) {
    return ["ERR SELF"];
  }
  const attacker = state.find(attackerId);
  const defender = state.find(defenderId);
  if (attacker === null || defender === null) {
    return ["ERR MISSING"];
  }
  if (attacker.sector !== defender.sector) {
    return ["ERR SECTOR"];
  }
  history.record(state, "ENGAGE");
  const damage = Math.floor((attacker.power + attacker.upgrades * 3) / 2) + 1;
  const counter = Math.floor((defender.power + defender.upgrades * 2) / 2) + 1;
  attacker.hull -= counter;
  defender.hull -= damage;
  let bounty = 0;
  const defenderDown = defender.hull <= 0;
  const attackerDown = attacker.hull <= 0;
  if (defenderDown) {
    bounty = defender.power * 2;
    state.destroyed += 1;
    state.remove(defender.sid);
  }
  if (attackerDown) {
    state.destroyed += 1;
    state.remove(attacker.sid);
  }
  state.credits += bounty;
  let status = "HIT";
  if (defenderDown && attackerDown) {
    status = "MUTUAL";
  } else if (defenderDown) {
    status = "WIN";
  } else if (attackerDown) {
    status = "LOSS";
  }
  return [`OK ENGAGE dmg=${damage} counter=${counter} status=${status}`];
}

module.exports = { cmd_init, cmd_build, cmd_upgrade, cmd_move, cmd_engage };
