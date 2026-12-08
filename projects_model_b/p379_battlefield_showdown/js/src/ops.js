"use strict";

const domain = require("./domain");

function createEngine(registry, journal) {
  function initialize(callsign, team, weapon, hp, armor) {
    if (registry.get(callsign) !== undefined) {
      return { ok: false, code: "ERR DUPLICATE" };
    }
    const unit = domain.createUnit(callsign, team, weapon, hp, armor);
    if (unit === null) {
      return { ok: false, code: "ERR ARG" };
    }
    journal.capture(registry, "INIT");
    registry.add(unit);
    const line = `OK INIT unit=${unit.callsign} team=${unit.team} weapon=${unit.weapon} hp=${unit.hp} armor=${unit.armor} tick=${registry.getTick()}`;
    return { ok: true, lines: [line] };
  }

  function engage(attackerId, targetId, tactic) {
    if (registry.size() === 0) {
      return { ok: false, code: "ERR EMPTY" };
    }
    const attacker = registry.get(attackerId);
    const target = registry.get(targetId);
    if (attacker === undefined || target === undefined) {
      return { ok: false, code: "ERR NOT_FOUND" };
    }
    if (attacker.callsign === target.callsign) {
      return { ok: false, code: "ERR SELF_TARGET" };
    }
    if (attacker.status !== domain.STATUS_ACTIVE || target.status !== domain.STATUS_ACTIVE) {
      return { ok: false, code: "ERR INACTIVE" };
    }
    if (attacker.team === target.team) {
      return { ok: false, code: "ERR SAME_TEAM" };
    }
    const base = domain.WEAPON_BASE[attacker.weapon];
    const tacticBps = domain.TACTIC_BPS[tactic];
    const armorBps = 10000 - target.armor * 100;
    let raw = Math.floor(base * tacticBps / 10000);
    raw = Math.floor(raw * armorBps / 10000);
    let damage = raw > 1 ? raw : 1;
    if (damage > target.hp) {
      damage = target.hp;
    }
    journal.capture(registry, "ENGAGE");
    target.hp -= damage;
    attacker.damage += damage;
    if (target.hp === 0) {
      target.status = domain.STATUS_DOWN;
      attacker.kills += 1;
    }
    registry.bumpTick();
    const line = `HIT attacker=${attacker.callsign} target=${target.callsign} tactic=${tactic} damage=${damage} hp_left=${target.hp} status=${target.status} tick=${registry.getTick()}`;
    return { ok: true, lines: [line] };
  }

  function secure(callsign, zoneName) {
    if (registry.size() === 0) {
      return { ok: false, code: "ERR EMPTY" };
    }
    const unit = registry.get(callsign);
    if (unit === undefined) {
      return { ok: false, code: "ERR NOT_FOUND" };
    }
    if (unit.status !== domain.STATUS_ACTIVE) {
      return { ok: false, code: "ERR INACTIVE" };
    }
    const zone = registry.zones[zoneName];
    const rate = domain.WEAPON_RATE[unit.weapon];
    journal.capture(registry, "SECURE");
    const direction = unit.team === "ALPHA" ? rate : -rate;
    let pressure = zone.pressure + direction;
    pressure = Math.max(-100, Math.min(100, pressure));
    zone.pressure = pressure;
    zone.holder = domain.zoneHolder(pressure);
    unit.lastZone = zoneName;
    registry.bumpTick();
    const line = `SECURE unit=${unit.callsign} zone=${zoneName} team=${unit.team} pressure=${pressure} holder=${zone.holder} tick=${registry.getTick()}`;
    return { ok: true, lines: [line] };
  }

  function rollback(steps) {
    const snapshot = journal.replay(steps);
    if (snapshot === null) {
      return { ok: false, code: "ERR ROLLBACK" };
    }
    registry.restore(snapshot);
    const line = `OK ROLLBACK steps=${steps} tick=${registry.getTick()} units=${registry.size()}`;
    return { ok: true, lines: [line] };
  }

  function statusLine() {
    let zonesAlpha = 0;
    let zonesBeta = 0;
    for (const name of domain.ZONE_NAMES) {
      const holder = registry.zones[name].holder;
      if (holder === "ALPHA") {
        zonesAlpha += 1;
      } else if (holder === "BETA") {
        zonesBeta += 1;
      }
    }
    return `STATE tick=${registry.getTick()} units=${registry.size()} active=${registry.activeCount()} zones_alpha=${zonesAlpha} zones_beta=${zonesBeta} history=${journal.count()}`;
  }

  return { initialize, engage, secure, rollback, statusLine };
}

module.exports = { createEngine };
