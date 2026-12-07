function comparePairs(a, b) {
  const left = a[1];
  const right = b[1];
  if (left.power !== right.power) {
    if (left.power < right.power) {
      return 1;
    }
    return -1;
  }
  if (a[0] < b[0]) {
    return -1;
  }
  if (a[0] > b[0]) {
    return 1;
  }
  return 0;
}

function rankTerritories(world) {
  const pairs = [];
  const ids = world.ids();
  for (let i = 0; i < ids.length; i += 1) {
    pairs.push([ids[i], world.items[ids[i]]]);
  }
  pairs.sort(comparePairs);
  return pairs;
}

function topTerritories(world, limit) {
  const ranked = rankTerritories(world);
  const out = [];
  let i = 0;
  while (i < ranked.length && i < limit) {
    out.push(ranked[i]);
    i += 1;
  }
  return out;
}

function comparePower(left, right) {
  if (left.power !== right.power) {
    return left.power > right.power;
  }
  return left.turn > right.turn;
}

function strongestOwner(world) {
  let best = null;
  let bestTotal = 0;
  const owners = world.owners();
  for (let i = 0; i < owners.length; i += 1) {
    let total = 0;
    const ids = world.ids();
    for (let k = 0; k < ids.length; k += 1) {
      if (world.items[ids[k]].owner === owners[i]) {
        total += world.items[ids[k]].power;
      }
    }
    if (best === null || total > bestTotal) {
      best = owners[i];
      bestTotal = total;
    }
  }
  return [best, bestTotal];
}

module.exports = { comparePairs, rankTerritories, topTerritories, comparePower, strongestOwner };
