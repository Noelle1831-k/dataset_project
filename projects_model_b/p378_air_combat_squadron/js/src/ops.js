// Stateful operations with policy checks and structured results.
const { createUnit, applyEngage, applySupply } = require("./domain");
const { parseIdent, parseInteger, parseRole } = require("./lexer");
const { addUnit, findUnit, bumpOperations } = require("./registry");
const { record } = require("./journal");

function fail(code) {
  return { ok: false, code };
}

function deploy(repo, journal, args) {
  if (args.length !== 5) return fail("SYNTAX");
  try {
    const ident = parseIdent(args[0]);
    const role = parseRole(args[1]);
    const hp = parseInteger(args[2], 1, 120);
    const fuel = parseInteger(args[3], 0, 100);
    const ammo = parseInteger(args[4], 0, 40);
    if (findUnit(repo, ident) !== undefined) return fail("DUP");
    const unit = createUnit(ident, role, hp, fuel, ammo);
    record(journal, repo, "DEPLOY");
    addUnit(repo, unit);
    bumpOperations(repo);
    return { ok: true, lines: [`OK DEPLOY id=${ident} role=${role} hp=${hp} fuel=${fuel} ammo=${ammo} score=0 status=${unit.status}`] };
  } catch (error) {
    return fail("ARG");
  }
}

function engage(repo, journal, args) {
  if (args.length !== 2) return fail("SYNTAX");
  let ident;
  let threat;
  try {
    ident = parseIdent(args[0]);
    threat = parseInteger(args[1], 1, 5);
  } catch (error) {
    return fail("ARG");
  }
  const unit = findUnit(repo, ident);
  if (unit === undefined) return fail("NOT_FOUND");
  if (unit.status === "DOWN") return fail("DOWN");
  if (unit.fuel < threat) return fail("FUEL");
  if (unit.ammo < 2) return fail("AMMO");
  record(journal, repo, "ENGAGE");
  const gain = applyEngage(unit, threat);
  repo.sorties += 1;
  bumpOperations(repo);
  return { ok: true, lines: [`OK ENGAGE id=${ident} threat=${threat} gain=${gain} score=${unit.score} hp=${unit.hp} fuel=${unit.fuel} ammo=${unit.ammo} status=${unit.status}`] };
}

function supply(repo, journal, args) {
  if (args.length !== 3) return fail("SYNTAX");
  let ident;
  let fuel;
  let ammo;
  try {
    ident = parseIdent(args[0]);
    fuel = parseInteger(args[1], 0, 100);
    ammo = parseInteger(args[2], 0, 40);
  } catch (error) {
    return fail("ARG");
  }
  if (fuel === 0 && ammo === 0) return fail("ARG");
  const unit = findUnit(repo, ident);
  if (unit === undefined) return fail("NOT_FOUND");
  if (unit.status === "DOWN") return fail("DOWN");
  record(journal, repo, "SUPPLY");
  applySupply(unit, fuel, ammo);
  bumpOperations(repo);
  return { ok: true, lines: [`OK SUPPLY id=${ident} fuel=${unit.fuel} ammo=${unit.ammo} status=${unit.status}`] };
}

module.exports = { deploy, engage, supply };
