const store = require("./store");

function carSummary(session, carId) {
  let count = 0;
  let best = 0;
  for (const run of session.runs) {
    if (run.carId !== carId) {
      continue;
    }
    count += 1;
    if (count === 1 || run.score > best) {
      best = run.score;
    }
  }
  return [best, count];
}

function collect(session, minScore) {
  const rows = [];
  for (const carId of Object.keys(session.cars)) {
    const summary = carSummary(session, carId);
    const best = summary[0];
    const count = summary[1];
    if (count === 0) {
      continue;
    }
    if (best < minScore) {
      continue;
    }
    rows.push({ id: carId, best, count });
  }
  return rows;
}

function leader(session) {
  let chosen = null;
  let bestScore = 0;
  for (const carId of Object.keys(session.cars)) {
    const summary = carSummary(session, carId);
    const best = summary[0];
    const count = summary[1];
    if (count === 0) {
      continue;
    }
    if (chosen === null || best > bestScore || (best === bestScore && carId < chosen)) {
      chosen = carId;
      bestScore = best;
    }
  }
  return [chosen, bestScore];
}

module.exports = { carSummary, collect, leader };
