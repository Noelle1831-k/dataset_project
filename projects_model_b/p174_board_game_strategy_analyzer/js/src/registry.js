"use strict";
function createRegistry() {
  const items = {};
  function get(sid) {
    return Object.prototype.hasOwnProperty.call(items, sid) ? items[sid] : undefined;
  }
  function put(item) {
    items[item.id] = item;
  }
  function remove(sid) {
    delete items[sid];
  }
  function all() {
    return Object.keys(items).sort().map((key) => items[key]);
  }
  function count() {
    return Object.keys(items).length;
  }
  function snapshot() {
    return all().map((item) => Object.assign({}, item));
  }
  function restore(rows) {
    for (const key of Object.keys(items)) delete items[key];
    for (const row of rows) items[row.id] = Object.assign({}, row);
  }
  function totals() {
    let games = 0;
    let wins = 0;
    for (const item of Object.values(items)) {
      games += item.games;
      wins += item.wins;
    }
    return [games, wins];
  }
  return { get, put, remove, all, count, snapshot, restore, totals };
}
module.exports = { createRegistry };
