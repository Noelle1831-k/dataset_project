const { parseOwner, terrainName } = require("./parser");

function listRealms(store, args) {
  if (!store.active) {
    return ["ERR UNINIT"];
  }
  if (args.length > 1) {
    return ["ERR ARG"];
  }
  let owner = -1;
  if (args.length === 1) {
    owner = parseOwner(args[0]);
    if (owner < 0) {
      return ["ERR ARG"];
    }
  }
  const rows = [];
  for (let i = 0; i < store.realms.length; i += 1) {
    const realm = store.realms[i];
    if (owner >= 0 && realm.owner !== owner) {
      continue;
    }
    rows.push(realm);
  }
  rows.sort((left, right) => left.rid - right.rid);
  const out = ["LIST " + rows.length];
  for (const realm of rows) {
    let line = realm.rid + " " + realm.name + " " + terrainName(realm.terrain);
    line += " " + realm.owner + " " + realm.troops;
    line += " " + realm.gold + " " + realm.defense;
    out.push(line);
  }
  return out;
}

function findOwned(store) {
  const owned = [];
  for (const realm of store.realms) {
    if (realm.owner === 1) {
      owned.push(realm);
    }
  }
  return owned;
}

module.exports = { listRealms, findOwned };
