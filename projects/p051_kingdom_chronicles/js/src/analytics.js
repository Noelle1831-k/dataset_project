"use strict";

const { ranked, scoreOf } = require("./ranking");

function summarize(store) {
  const totals = {
    gold: 0, food: 0, wood: 0, stone: 0, army: 0, territory: 0, score: 0,
  };
  const realms = store.all();
  for (let i = 0; i < realms.length; i += 1) {
    const realm = realms[i];
    totals.gold += realm.gold;
    totals.food += realm.food;
    totals.wood += realm.wood;
    totals.stone += realm.stone;
    totals.army += realm.army();
    totals.territory += realm.territory;
    totals.score += scoreOf(realm);
  }
  return totals;
}

function medianScore(store) {
  if (store.count() === 0) {
    return 0;
  }
  const scores = [];
  const realms = store.all();
  for (let i = 0; i < realms.length; i += 1) {
    scores.push(scoreOf(realms[i]));
  }
  scores.sort((left, right) => left - right);
  const index = Math.floor((scores.length - 1) / 2);
  return scores[index];
}

function formatStats(store) {
  const realms = store.count();
  if (realms === 0) {
    return ("STATS kingdoms=0 gold=0 food=0 wood=0 stone=0 army=0 "
      + "territory=0 avg=0 median=0 top=-");
  }
  const totals = summarize(store);
  const average = Math.floor(totals.score / realms);
  const ordered = ranked(store);
  const leader = ordered[0].kid;
  return ("STATS kingdoms=" + realms
    + " gold=" + totals.gold
    + " food=" + totals.food
    + " wood=" + totals.wood
    + " stone=" + totals.stone
    + " army=" + totals.army
    + " territory=" + totals.territory
    + " avg=" + average
    + " median=" + medianScore(store)
    + " top=" + leader);
}

module.exports = { summarize, medianScore, formatStats };
