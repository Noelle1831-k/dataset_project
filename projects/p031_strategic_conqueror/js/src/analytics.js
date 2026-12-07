const { topTerritories, strongestOwner } = require("./ranking");

function totals(world) {
  let troops = 0;
  let gold = 0;
  let power = 0;
  const ids = world.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = world.items[ids[i]];
    troops += rec.troops;
    gold += rec.gold;
    power += rec.power;
  }
  return [world.count(), world.owners().length, troops, gold, power];
}

function doStats(world) {
  const sums = totals(world);
  const lines = [];
  lines.push("STATS " + sums[0] + " " + sums[1] + " " + sums[2] + " " + sums[3] + " " + sums[4]);
  const tops = topTerritories(world, 3);
  let rank = 0;
  for (let i = 0; i < tops.length; i += 1) {
    rank += 1;
    lines.push("TOP " + rank + " " + tops[i][0] + " " + tops[i][1].power);
  }
  return lines;
}

function averagePower(world) {
  const count = world.count();
  if (count === 0) {
    return 0;
  }
  let total = 0;
  const ids = world.ids();
  for (let i = 0; i < ids.length; i += 1) {
    total += world.items[ids[i]].power;
  }
  return Math.floor(total / count);
}

function reportOwner(world, owner) {
  let owned = 0;
  let power = 0;
  const ids = world.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = world.items[ids[i]];
    if (rec.owner === owner) {
      owned += 1;
      power += rec.power;
    }
  }
  const bestInfo = strongestOwner(world);
  const bestTotal = bestInfo[1];
  let share = 0;
  if (bestTotal > 0) {
    share = Math.floor((power * 100) / bestTotal);
  }
  return [owned, power, share];
}

module.exports = { totals, doStats, averagePower, reportOwner };
