function chebyshev(x1, y1, x2, y2) {
  let dx = x1 - x2;
  let dy = y1 - y2;
  if (dx < 0) {
    dx = -dx;
  }
  if (dy < 0) {
    dy = -dy;
  }
  return dx > dy ? dx : dy;
}

function topEnemies(state, limit) {
  const candidates = state.entities.filter((entity) => entity.kind === "E");
  candidates.sort((a, b) => {
    if (b.threat !== a.threat) {
      return b.threat - a.threat;
    }
    if (b.hp !== a.hp) {
      return b.hp - a.hp;
    }
    if (a.id < b.id) {
      return -1;
    }
    if (a.id > b.id) {
      return 1;
    }
    return 0;
  });
  return candidates.slice(0, limit);
}

function nearestEnemy(state) {
  let best = 999;
  let found = false;
  for (const entity of state.entities) {
    if (entity.kind !== "E") {
      continue;
    }
    const distance = chebyshev(entity.x, entity.y, state.ship.x, state.ship.y);
    if (!found || distance < best) {
      best = distance;
      found = true;
    }
  }
  return best;
}

function threatSummary(state) {
  const threats = state.entities.filter((entity) => entity.kind === "E")
    .map((entity) => entity.threat);
  threats.sort((a, b) => a - b);
  if (threats.length === 0) {
    return [0, 0, 0, 0, 0];
  }
  let total = 0;
  for (const value of threats) {
    total += value;
  }
  const count = threats.length;
  const average = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  let median = 0;
  if (count % 2 === 1) {
    median = threats[middle];
  } else {
    median = Math.floor((threats[middle - 1] + threats[middle]) / 2);
  }
  let high = 0;
  for (const value of threats) {
    if (value > average) {
      high += 1;
    }
  }
  return [total, average, median, high, threats[count - 1]];
}

module.exports = { chebyshev, topEnemies, nearestEnemy, threatSummary };
