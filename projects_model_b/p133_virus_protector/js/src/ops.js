"use strict";

const domain = require("./domain");
const { parseIntTok, validId, validZone } = require("./lexer");

const ERR_ARG = "ERR ARG";
const ERR_EXISTS = "ERR EXISTS";
const ERR_NOT_FOUND = "ERR NOT_FOUND";
const ERR_STATE = "ERR STATE";
const ERR_POLICY = "ERR POLICY";
const ERR_EMPTY = "ERR EMPTY";

function createOperations(repo, journal) {
  function register(args) {
    if (args.length !== 3) return ERR_ARG;
    const [ident, zone, rawRisk] = args;
    if (!validId(ident) || !validZone(zone)) return ERR_ARG;
    const risk = parseIntTok(rawRisk, 0, domain.MAX_RISK);
    if (risk === null) return ERR_ARG;
    if (repo.get(ident) !== undefined) return ERR_EXISTS;
    repo.add(domain.createThreat(ident, zone, risk));
    journal.push("REGISTER", ident, null);
    return `OK REGISTER ${ident} zone=${zone} risk=${risk}`;
  }

  function scan(args) {
    if (args.length !== 2 || !validId(args[0])) return ERR_ARG;
    const ident = args[0];
    const item = repo.get(ident);
    if (item === undefined) return ERR_NOT_FOUND;
    const delta = parseIntTok(args[1], 1, 5000);
    if (delta === null) return ERR_ARG;
    const before = domain.cloneThreat(item);
    item.risk = Math.min(domain.MAX_RISK, item.risk + delta);
    item.threats += Math.floor(delta / 500);
    item.scans += 1;
    if (domain.shouldQuarantine(item.risk)) item.quarantined = true;
    journal.push("SCAN", ident, before);
    const alert = domain.isAlert(item.risk) ? 1 : 0;
    return `OK SCAN ${ident} risk=${item.risk} threats=${item.threats} ` +
      `scans=${item.scans} status=${domain.statusOf(item)} alert=${alert}`;
  }

  function quarantine(args) {
    if (args.length !== 2 || !validId(args[0])) return ERR_ARG;
    const ident = args[0];
    const mode = args[1].toUpperCase();
    if (mode !== "ON" && mode !== "OFF") return ERR_ARG;
    const item = repo.get(ident);
    if (item === undefined) return ERR_NOT_FOUND;
    if ((mode === "ON" && item.quarantined) ||
        (mode === "OFF" && !item.quarantined)) return ERR_STATE;
    if (mode === "OFF" && item.risk > domain.RELEASE_LIMIT) return ERR_POLICY;
    const before = domain.cloneThreat(item);
    item.quarantined = mode === "ON";
    journal.push("QUARANTINE", ident, before);
    return `OK QUARANTINE ${ident} state=${mode} risk=${item.risk}`;
  }

  function rollback(args) {
    if (args.length !== 1) return ERR_ARG;
    const count = parseIntTok(args[0], 1, 50);
    if (count === null) return ERR_ARG;
    if (journal.depth() === 0) return ERR_EMPTY;
    const applied = journal.rollback(repo, count);
    return `OK ROLLBACK applied=${applied} remaining=${journal.depth()}`;
  }

  return { register, scan, quarantine, rollback };
}

module.exports = {
  ERR_ARG, ERR_EXISTS, ERR_NOT_FOUND, ERR_STATE, ERR_POLICY, ERR_EMPTY,
  createOperations,
};
