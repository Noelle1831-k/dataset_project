// Predicate scanning, multi-key ordering and top-K leaderboards.
const { evaluateParty } = require("./ops");

function resolveMembers(registry, party) {
  const members = [];
  party.members.forEach((cid) => {
    const ch = registry.findChar(cid);
    if (ch !== undefined) {
      members.push(ch);
    }
  });
  return members;
}

function partyEntries(registry) {
  const entries = [];
  registry.activeParties().forEach((party) => {
    const members = resolveMembers(registry, party);
    if (members.length === 0) {
      return;
    }
    entries.push(evaluateParty(party, members));
  });
  return entries;
}

function sortKey(entry) {
  return [-entry.score, -entry.harmony, -entry.roles, entry.pid];
}

function compareEntries(left, right) {
  const a = sortKey(left);
  const b = sortKey(right);
  for (let i = 0; i < a.length; i += 1) {
    if (a[i] < b[i]) {
      return -1;
    }
    if (a[i] > b[i]) {
      return 1;
    }
  }
  return 0;
}

function ranked(entries) {
  return entries.slice().sort(compareEntries);
}

function leaderboard(registry, limit) {
  return ranked(partyEntries(registry)).slice(0, limit);
}

function topEntry(registry) {
  const entries = ranked(partyEntries(registry));
  return entries.length === 0 ? undefined : entries[0];
}

module.exports = { resolveMembers, partyEntries, sortKey, compareEntries, ranked, leaderboard, topEntry };
