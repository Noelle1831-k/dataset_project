const { parseIntStrict } = require("./parser");
const { findOwned } = require("./query");

function scoreOf(realm) {
  return realm.troops * 3 + realm.gold * 2 + realm.defense * 5;
}

function rank(store, args) {
  if (!store.active) {
    return ["ERR UNINIT"];
  }
  if (args.length !== 1) {
    return ["ERR ARG"];
  }
  const limit = parseIntStrict(args[0]);
  if (limit === null || limit < 1 || limit > 1000) {
    return ["ERR ARG"];
  }
  const rows = findOwned(store);
  rows.sort((left, right) => {
    const delta = scoreOf(right) - scoreOf(left);
    if (delta !== 0) {
      return delta;
    }
    return left.rid - right.rid;
  });
  if (rows.length > limit) {
    rows.length = limit;
  }
  const out = ["RANK " + rows.length];
  for (const realm of rows) {
    out.push(realm.rid + " " + scoreOf(realm));
  }
  return out;
}

function leader(store) {
  if (store.realms.length === 0) {
    return null;
  }
  let best = store.realms[0];
  let bestScore = scoreOf(best);
  for (let i = 1; i < store.realms.length; i += 1) {
    const realm = store.realms[i];
    const current = scoreOf(realm);
    if (current > bestScore || (current === bestScore && realm.rid < best.rid)) {
      best = realm;
      bestScore = current;
    }
  }
  return best;
}

module.exports = { rank, scoreOf, leader };
