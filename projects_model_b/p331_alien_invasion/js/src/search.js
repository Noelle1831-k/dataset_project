"use strict";
// Predicate scanning, stable ordering and leaderboard selection.

function scanContacts(registry, sector, kind, status, minPower, maxPower) {
  return registry.items.filter((alien) => {
    if (sector !== null && alien.sector !== sector) return false;
    if (kind !== null && alien.kind !== kind) return false;
    if (status !== null && alien.status !== status) return false;
    return alien.power >= minPower && alien.power <= maxPower;
  });
}

function threatOrder(contacts) {
  return contacts.slice().sort((left, right) => {
    if (left.power !== right.power) return right.power - left.power;
    return left.ident - right.ident;
  });
}

function topThreats(registry, options) {
  const matched = scanContacts(registry, options.sector, options.kind,
    options.status, options.minPower, options.maxPower);
  const ordered = threatOrder(matched);
  return { matched: matched.length, chosen: ordered.slice(0, options.top) };
}

module.exports = { scanContacts, threatOrder, topThreats };
