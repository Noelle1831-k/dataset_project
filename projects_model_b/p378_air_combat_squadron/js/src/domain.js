// Domain entities, role tables and invariant-preserving effects.
const ROLE_BASE = { FIGHTER: 100, INTERCEPTOR: 90, BOMBER: 70 };
const ROLE_DEFENSE = { FIGHTER: 2, INTERCEPTOR: 3, BOMBER: 1 };

function createUnit(ident, role, hp, fuel, ammo) {
  if (hp < 1 || hp > 120 || fuel < 0 || fuel > 100 || ammo < 0 || ammo > 40) {
    throw new Error("domain");
  }
  return {
    ident, role, hp, fuel, ammo, score: 0, sorties: 0,
    status: hp <= 30 ? "DAMAGED" : "ACTIVE",
  };
}

function refreshStatus(unit) {
  if (unit.hp <= 0) {
    unit.hp = 0;
    unit.status = "DOWN";
  } else if (unit.hp <= 30) {
    unit.status = "DAMAGED";
  } else {
    unit.status = "ACTIVE";
  }
  return unit;
}

function applyEngage(unit, threat) {
  unit.fuel -= threat;
  unit.ammo -= 2;
  unit.hp -= Math.max(1, 4 * threat - ROLE_DEFENSE[unit.role]);
  refreshStatus(unit);
  const gain = ROLE_BASE[unit.role] + 25 * threat + 2 * Math.floor(unit.hp / 10);
  unit.score += gain;
  unit.sorties += 1;
  return gain;
}

function applySupply(unit, fuel, ammo) {
  unit.fuel = Math.min(100, unit.fuel + fuel);
  unit.ammo = Math.min(40, unit.ammo + ammo);
  return unit;
}

function cloneUnit(unit) {
  return { ...unit };
}

function isValidUnit(unit) {
  return unit.hp >= 0 && unit.hp <= 120 && unit.fuel >= 0 && unit.fuel <= 100
    && unit.ammo >= 0 && unit.ammo <= 40 && unit.score >= 0 && unit.sorties >= 0
    && ["ACTIVE", "DAMAGED", "DOWN"].includes(unit.status);
}

module.exports = { createUnit, refreshStatus, applyEngage, applySupply, cloneUnit, isValidUnit, ROLE_BASE };
