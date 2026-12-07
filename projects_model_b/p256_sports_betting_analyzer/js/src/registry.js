"use strict";
const { TokenError } = require("./lexer");
const { STATUS_OPEN, STATUS_VOID, STATUS_SETTLED, cloneMatch } = require("./domain");
const MAX_MATCHES = 64;
const compareId = (left, right) => (left < right ? -1 : left > right ? 1 : 0);

function createRegistry() {
  const items = new Map();
  const leagueIndex = new Map();
  const statusCounts = { OPEN: 0, VOID: 0, SETTLED: 0 };

  function size() { return items.size; }
  function contains(matchId) { return items.has(matchId); }
  function get(matchId) {
    if (!items.has(matchId)) throw new TokenError("NOT_FOUND");
    return items.get(matchId);
  }
  function add(match) {
    if (items.has(match.matchId)) throw new TokenError("DUPLICATE");
    if (items.size >= MAX_MATCHES) throw new TokenError("LIMIT");
    items.set(match.matchId, match);
    if (!leagueIndex.has(match.league)) leagueIndex.set(match.league, new Set());
    leagueIndex.get(match.league).add(match.matchId);
    statusCounts[match.status] += 1;
  }
  function replace(match) {
    const old = get(match.matchId);
    leagueIndex.get(old.league).delete(match.matchId);
    if (leagueIndex.get(old.league).size === 0) leagueIndex.delete(old.league);
    statusCounts[old.status] -= 1;
    items.set(match.matchId, match);
    if (!leagueIndex.has(match.league)) leagueIndex.set(match.league, new Set());
    leagueIndex.get(match.league).add(match.matchId);
    statusCounts[match.status] += 1;
    return match;
  }
  function remove(matchId) {
    const match = get(matchId);
    items.delete(matchId);
    leagueIndex.get(match.league).delete(matchId);
    if (leagueIndex.get(match.league).size === 0) leagueIndex.delete(match.league);
    statusCounts[match.status] -= 1;
    return match;
  }
  function all() {
    return Array.from(items.values()).sort((a, b) => compareId(a.matchId, b.matchId));
  }
  function byLeague(league) {
    return Array.from(leagueIndex.get(league) || []).sort(compareId)
      .map((matchId) => items.get(matchId));
  }
  function counts() { return Object.assign({}, statusCounts); }
  function snapshot() { return all().map(cloneMatch); }
  function restore(snapshot) {
    items.clear(); leagueIndex.clear();
    statusCounts[STATUS_OPEN] = 0; statusCounts[STATUS_VOID] = 0; statusCounts[STATUS_SETTLED] = 0;
    for (const match of snapshot) add(cloneMatch(match));
  }
  return { size, contains, get, add, replace, remove, all, byLeague, counts, snapshot, restore };
}

module.exports = { createRegistry, MAX_MATCHES };
