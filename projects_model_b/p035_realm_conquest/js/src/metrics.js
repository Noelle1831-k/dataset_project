"use strict";
const domain = require("./domain");
const lexer = require("./lexer");

function evaluateMetrics(registry) {
  function scores() {
    return registry.realms.map((realm) => ({
      realm,
      score: domain.realmScore(realm, registry.livingTroops(realm.name)),
    }));
  }

  function summarise(values) {
    if (values.length === 0) {
      return { mean: 0, median: 0, p90: 0, outliers: 0 };
    }
    const ordered = values.slice().sort((left, right) => left - right);
    let total = 0;
    for (const value of ordered) {
      total += value;
    }
    const mean = Math.floor(total / ordered.length);
    const median = ordered[Math.floor((ordered.length - 1) / 2)];
    const rawIndex = Math.floor((9 * ordered.length) / 10);
    const p90 = ordered[Math.min(rawIndex, ordered.length - 1)];
    const outliers = ordered.filter((value) => value > mean * 2).length;
    return { mean, median, p90, outliers };
  }

  function report(args) {
    if (!lexer.accepts(args, ["top"], [])) {
      return "ERR BAD_ARGS";
    }
    const hasTop = Object.prototype.hasOwnProperty.call(args, "top");
    const top = hasTop ? lexer.parseIntToken(args.top) : 3;
    if (top === null || top < 1 || top > 8) {
      return "ERR BAD_ARGS";
    }
    if (registry.realms.length === 0) {
      return "ERR EMPTY";
    }
    const scored = scores();
    const stats = summarise(scored.map((entry) => entry.score));
    scored.sort((left, right) =>
      (right.score - left.score) || (right.realm.gold - left.realm.gold) ||
      (left.realm.name < right.realm.name ? -1 : left.realm.name > right.realm.name ? 1 : 0));
    const rows = scored.slice(0, top).map((entry) =>
      `${entry.realm.name}:${entry.score}:${entry.realm.gold}:${entry.realm.food}:${entry.realm.status}`);
    return `OK REPORT realms=${registry.realms.length} armies=${registry.armies.length} mean=${stats.mean} median=${stats.median} p90=${stats.p90} outliers=${stats.outliers} rows=${rows.join(";")}`;
  }

  return { scores, summarise, report };
}

module.exports = { evaluateMetrics };
