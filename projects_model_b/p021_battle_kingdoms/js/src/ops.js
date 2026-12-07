"use strict";

const {
  BUILD_CAP, BUILD_FIELD, KINDS, RESOURCE_CAP, STATUS_FALLEN, TERRAIN_BP, TERRAINS,
  UNIT_CAP, UNIT_FIELD, UNITS, applyLosses, attackPower, buildPrice, defensePower,
  makeKingdom, recruitPrice, scaledStrength, totalTroops,
} = require("./domain");
const { BUILD_LIMIT, RECRUIT_LIMIT, ArgError, decodeInt, parseChoice, parseName, requireArgs } = require("./lexer");

function requireActive(registry, name) {
  const kingdom = registry.lookup(name);
  if (kingdom === undefined) {
    throw new ArgError("NOT_FOUND");
  }
  if (kingdom.status === STATUS_FALLEN) {
    throw new ArgError("FALLEN");
  }
  return kingdom;
}

function charge(kingdom, bill) {
  if (kingdom.gold < bill[0]) throw new ArgError("GOLD");
  if (kingdom.wood < bill[1]) throw new ArgError("WOOD");
  if (kingdom.stone < bill[2]) throw new ArgError("STONE");
}

function settleStatus(kingdom) {
  if (totalTroops(kingdom) === 0 && kingdom.walls === 0) {
    kingdom.status = STATUS_FALLEN;
  }
}

function loot(winner, loser) {
  const shares = [];
  for (const field of ["gold", "wood", "stone"]) {
    const raw = Math.floor(loser[field] * 3000 / 10000);
    const room = RESOURCE_CAP - winner[field];
    const gain = Math.max(0, Math.min(raw, room));
    loser[field] -= gain;
    winner[field] += gain;
    shares.push(gain);
  }
  return shares;
}

function initKingdom(registry, journal, tokens) {
  requireArgs(tokens, 4);
  const name = parseName(tokens[0]);
  const gold = decodeInt(tokens[1], 0, RESOURCE_CAP);
  const wood = decodeInt(tokens[2], 0, RESOURCE_CAP);
  const stone = decodeInt(tokens[3], 0, RESOURCE_CAP);
  if (registry.lookup(name) !== undefined) throw new ArgError("EXISTS");
  journal.capture(`INIT:${name}`, registry);
  registry.insert(makeKingdom(name, gold, wood, stone));
  registry.tick += 1;
  return [`OK INIT ${name} tick=${registry.tick}`];
}

function build(registry, journal, tokens) {
  requireArgs(tokens, 3);
  const name = parseName(tokens[0]);
  const kind = parseChoice(tokens[1], KINDS, "KIND");
  const count = decodeInt(tokens[2], 1, BUILD_LIMIT);
  const kingdom = requireActive(registry, name);
  const field = BUILD_FIELD[kind];
  if (kingdom[field] + count > BUILD_CAP) throw new ArgError("LIMIT");
  const bill = buildPrice(kind, count);
  charge(kingdom, bill);
  journal.capture(`BUILD:${name}`, registry);
  kingdom[field] += count;
  kingdom.gold -= bill[0];
  kingdom.wood -= bill[1];
  kingdom.stone -= bill[2];
  registry.tick += 1;
  return [`OK BUILD ${name} ${kind} ${count} tick=${registry.tick}`];
}

function recruit(registry, journal, tokens) {
  requireArgs(tokens, 3);
  const name = parseName(tokens[0]);
  const unit = parseChoice(tokens[1], UNITS, "UNIT");
  const count = decodeInt(tokens[2], 1, RECRUIT_LIMIT);
  const kingdom = requireActive(registry, name);
  const field = UNIT_FIELD[unit];
  if (kingdom[field] + count > UNIT_CAP) throw new ArgError("LIMIT");
  const bill = recruitPrice(unit, count);
  charge(kingdom, bill);
  journal.capture(`RECRUIT:${name}`, registry);
  kingdom[field] += count;
  kingdom.gold -= bill[0];
  kingdom.wood -= bill[1];
  kingdom.stone -= bill[2];
  registry.tick += 1;
  return [`OK RECRUIT ${name} ${unit} ${count} tick=${registry.tick}`];
}

function raid(registry, journal, tokens) {
  requireArgs(tokens, 3);
  const attackerName = parseName(tokens[0]);
  const defenderName = parseName(tokens[1]);
  const terrain = parseChoice(tokens[2], TERRAINS, "TERRAIN");
  const attacker = requireActive(registry, attackerName);
  const defender = registry.lookup(defenderName);
  if (defender === undefined) throw new ArgError("NOT_FOUND");
  if (defender.status === STATUS_FALLEN) throw new ArgError("FALLEN");
  if (attackerName === defenderName) throw new ArgError("SELF_RAID");
  if (attackPower(attacker) === 0) throw new ArgError("NO_TROOPS");
  const [atkBp, defBp] = TERRAIN_BP[terrain];
  const atkStr = scaledStrength(attackPower(attacker), atkBp);
  const defStr = scaledStrength(defensePower(defender), defBp);
  const high = Math.max(atkStr, defStr);
  const low = Math.min(atkStr, defStr);
  const closeness = high === 0 ? 0 : Math.floor(low * 10000 / high);
  const win = atkStr > defStr;
  const winnerLoss = 1000 + Math.floor(closeness * 2000 / 10000);
  const loserLoss = 2500 + Math.floor(closeness * 3000 / 10000);
  const atkBefore = totalTroops(attacker);
  const defBefore = totalTroops(defender);
  journal.capture(`RAID:${attackerName}>${defenderName}`, registry);
  let shares = [0, 0, 0];
  if (win) {
    applyLosses(attacker, winnerLoss);
    applyLosses(defender, loserLoss);
    attacker.raidsWon += 1;
    defender.raidsLost += 1;
    shares = loot(attacker, defender);
  } else {
    applyLosses(attacker, loserLoss);
    applyLosses(defender, winnerLoss);
    defender.raidsWon += 1;
    attacker.raidsLost += 1;
  }
  settleStatus(attacker);
  settleStatus(defender);
  registry.tick += 1;
  const atkLoss = atkBefore - totalTroops(attacker);
  const defLoss = defBefore - totalTroops(defender);
  return [`OK RAID ${attackerName} ${defenderName} outcome=${win ? "WIN" : "LOSS"} terrain=${terrain} ` +
    `atk_str=${atkStr} def_str=${defStr} loot=${shares[0]}/${shares[1]}/${shares[2]} ` +
    `atk_loss=${atkLoss} def_loss=${defLoss} tick=${registry.tick}`];
}

function rollback(registry, journal, tokens) {
  requireArgs(tokens, 1);
  const steps = decodeInt(tokens[0], 1, 9999);
  const reverted = journal.rollback(steps, registry);
  return [`OK ROLLBACK reverted=${reverted} tick=${registry.tick}`];
}

module.exports = { initKingdom, build, recruit, raid, rollback };
