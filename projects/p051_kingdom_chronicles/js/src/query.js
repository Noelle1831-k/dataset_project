"use strict";

const { formatStats } = require("./analytics");
const { err, intInRange, keyword } = require("./parser");
const { rankLines, scoreOf } = require("./ranking");

function formatKingdom(realm) {
  return ("KINGDOM " + realm.kid
    + " score=" + scoreOf(realm)
    + " gold=" + realm.gold
    + " food=" + realm.food
    + " wood=" + realm.wood
    + " stone=" + realm.stone
    + " turn=" + realm.turn
    + " terr=" + realm.territory
    + " farm=" + realm.farms
    + " mine=" + realm.mines
    + " lumber=" + realm.lumberyards
    + " barracks=" + realm.barracks
    + " wall=" + realm.walls
    + " inf=" + realm.infantry
    + " arc=" + realm.archer
    + " cav=" + realm.cavalry
    + " agri=" + realm.agriculture
    + " metal=" + realm.metallurgy
    + " logi=" + realm.logistics
    + " army=" + realm.army());
}

function queryDetail(store, kid) {
  const realm = store.get(kid);
  if (realm === null) {
    return [err("NO_KINGDOM")];
  }
  return [formatKingdom(realm)];
}

function queryList(store) {
  const lines = ["LIST " + store.count()];
  const realms = store.all();
  for (let i = 0; i < realms.length; i += 1) {
    const realm = realms[i];
    lines.push("KING " + realm.kid + " " + scoreOf(realm) + " " + realm.territory);
  }
  lines.push("END " + store.count());
  return lines;
}

function queryRank(store, tokens) {
  if (tokens.length !== 3) {
    return [err("BAD_SYNTAX")];
  }
  const parsed = intInRange(tokens[2], 1, 1000);
  if (parsed.status !== "OK") {
    return [err(parsed.status)];
  }
  if (store.count() === 0) {
    return ["TOTAL 0"];
  }
  return rankLines(store, parsed.value);
}

function dispatchQuery(store, tokens) {
  if (tokens.length === 2) {
    const sub = keyword(tokens[1]);
    if (sub === "stats") {
      return [formatStats(store)];
    }
    if (sub === "list") {
      return queryList(store);
    }
    return queryDetail(store, tokens[1]);
  }
  if (tokens.length === 3 && keyword(tokens[1]) === "rank") {
    return queryRank(store, tokens);
  }
  return [err("BAD_SYNTAX")];
}

module.exports = {
  formatKingdom, queryDetail, queryList, queryRank, dispatchQuery,
};
