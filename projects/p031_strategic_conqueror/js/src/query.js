const { terrainMul } = require("./parser");

function doState(world, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const rec = world.get(args[0]);
  if (rec === null) {
    return "ERR NO_ID";
  }
  const parts = ["STATE", args[0], rec.owner, rec.terrain];
  parts.push(String(rec.troops));
  parts.push(String(rec.gold));
  parts.push(String(rec.power));
  return parts.join(" ");
}

function doQuery(world, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const owner = args[0];
  const ids = world.ids();
  let count = 0;
  let troops = 0;
  let gold = 0;
  for (let i = 0; i < ids.length; i += 1) {
    const rec = world.items[ids[i]];
    if (rec.owner === owner) {
      count += 1;
      troops += rec.troops;
      gold += rec.gold;
    }
  }
  if (count === 0) {
    return "ERR NO_ID";
  }
  return "QUERY " + owner + " " + count + " " + troops + " " + gold;
}

function territoryTotalPower(rec) {
  return Math.floor((rec.troops * terrainMul(rec.terrain)) / 100);
}

function ownedBy(rec, owner) {
  return rec.owner === owner;
}

module.exports = { doState, doQuery, territoryTotalPower, ownedBy };
