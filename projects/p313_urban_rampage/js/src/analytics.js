function totalHeat(nodes) {
  let total = 0;
  for (let i = 0; i < nodes.length; i += 1) {
    total += nodes[i].heat;
  }
  return total;
}

function totalCrimes(nodes) {
  let total = 0;
  for (let i = 0; i < nodes.length; i += 1) {
    total += nodes[i].crimes;
  }
  return total;
}

function totalCrew(nodes) {
  let count = 0;
  for (let i = 0; i < nodes.length; i += 1) {
    count += nodes[i].crew;
  }
  return count;
}

function meanOf(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianHeat(nodes) {
  if (nodes.length === 0) {
    return 0;
  }
  const values = nodes.map((node) => node.heat).sort((a, b) => a - b);
  const mid = Math.floor(values.length / 2);
  if (values.length % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function maxLevel(nodes) {
  let best = 0;
  for (let i = 0; i < nodes.length; i += 1) {
    if (nodes[i].level > best) {
      best = nodes[i].level;
    }
  }
  return best;
}

function stats(world) {
  const nodes = world.ordered();
  const heat = totalHeat(nodes);
  const crimes = totalCrimes(nodes);
  const crew = totalCrew(nodes);
  return "STATS " + nodes.length + " " + heat + " " + crimes + " " + crew + " " +
    meanOf(heat, nodes.length) + " " + medianHeat(nodes) + " " + maxLevel(nodes);
}

function state(world, history) {
  return "STATE " + world.size() + " " + world.capacity + " " + world.heatLimit + " " +
    history.depth() + " " + world.tick;
}

module.exports = { totalHeat, totalCrimes, totalCrew, meanOf, medianHeat, maxLevel, stats, state };
