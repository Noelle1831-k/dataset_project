"use strict";
const { CLASS_FACTORS, STATUSES } = require("./domain");
const { CommandError, parseIdentifier, parseIntStrict, parseKeyValues } = require("./lexer");
const { compareText } = require("./registry");

const FILTER_KEYS = new Set(["class", "id", "status", "minattack", "maxattack", "minshield",
  "maxshield", "minhull", "maxhull", "sort", "desc", "limit"]);
const SORT_FIELDS = new Set(["attack", "shield", "speed", "hull", "id", "class", "status"]);

function applyFilter(registry, tokens) {
  const opts = parseKeyValues(tokens, FILTER_KEYS);
  const cls = (opts.class || "any").toLowerCase();
  if (cls !== "any" && !Object.prototype.hasOwnProperty.call(CLASS_FACTORS, cls)) throw new CommandError("ARG");
  const status = (opts.status || "any").toLowerCase();
  if (status !== "any" && !STATUSES.includes(status)) throw new CommandError("ARG");
  const ident = Object.prototype.hasOwnProperty.call(opts, "id") ? parseIdentifier(opts.id) : null;
  const minAttack = parseIntStrict(opts.minattack ?? "0", 0, 300);
  const maxAttack = parseIntStrict(opts.maxattack ?? "300", 0, 300);
  const minShield = parseIntStrict(opts.minshield ?? "0", 0, 300);
  const maxShield = parseIntStrict(opts.maxshield ?? "300", 0, 300);
  const minHull = parseIntStrict(opts.minhull ?? "0", 0, 9999);
  const maxHull = parseIntStrict(opts.maxhull ?? "9999", 0, 9999);
  if (minAttack > maxAttack || minShield > maxShield || minHull > maxHull) throw new CommandError("RANGE");
  const sortField = (opts.sort || "id").toLowerCase();
  if (!SORT_FIELDS.has(sortField)) throw new CommandError("ARG");
  const desc = parseIntStrict(opts.desc ?? "0", 0, 1);
  const limit = parseIntStrict(opts.limit ?? "64", 1, 64);
  const picked = registry.allShips().filter((ship) => {
    if (cls !== "any" && ship.cls !== cls) return false;
    if (status !== "any" && ship.status !== status) return false;
    if (ident !== null && ship.ident !== ident) return false;
    if (ship.attack < minAttack || ship.attack > maxAttack) return false;
    if (ship.shield < minShield || ship.shield > maxShield) return false;
    return ship.hull >= minHull && ship.hull <= maxHull;
  });
  picked.sort((a, b) => compareText(a.ident, b.ident));
  const attr = sortField === "class" ? "cls" : (sortField === "id" ? "ident" : sortField);
  picked.sort((a, b) => {
    const comparison = typeof a[attr] === "number" ? a[attr] - b[attr] : compareText(a[attr], b[attr]);
    return desc ? -comparison : comparison;
  });
  const visible = picked.slice(0, limit);
  const lines = visible.map((s) => `SHIP ${s.ident} ${s.cls} attack=${s.attack} shield=${s.shield} ` +
    `speed=${s.speed} hull=${s.hull} status=${s.status} sector=${s.sector}`);
  lines.push(`COUNT ${visible.length}`);
  return { ok: true, lines };
}

module.exports = { applyFilter, FILTER_KEYS, SORT_FIELDS };
