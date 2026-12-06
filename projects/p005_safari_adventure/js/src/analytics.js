const S = require("./store");
const { best_score } = require("./ranking");

function median_value(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((a, b) => a - b);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function common_habitat(engine) {
  const counts = new Map();
  for (const animal of engine.animals.values()) {
    const habitat = animal.habitat;
    counts.set(habitat, (counts.get(habitat) || 0) + 1);
  }
  if (counts.size === 0) {
    return "none";
  }
  const keys = Array.from(counts.keys()).sort();
  let winner = "";
  let best = -1;
  for (const habitat of keys) {
    const value = counts.get(habitat);
    if (value > best) {
      best = value;
      winner = habitat;
    }
  }
  return winner;
}

function compute_stats(engine) {
  const count = S.animal_count(engine);
  const score = S.total_score(engine);
  const scores = Array.from(engine.animals.values()).map((animal) => animal.score);
  let rare = 0;
  for (const animal of engine.animals.values()) {
    if (animal.rarity >= 4) {
      rare += 1;
    }
  }
  const mean = count > 0 ? Math.floor(score / count) : 0;
  return {
    animals: count,
    tracked: S.tracked_count(engine),
    score,
    mean,
    median: median_value(scores),
    top: best_score(engine),
    rare,
    common: common_habitat(engine),
  };
}

function cmd_stats(engine) {
  const stats = compute_stats(engine);
  const untracked = stats.animals - stats.tracked;
  return `STATS animals=${stats.animals} tracked=${stats.tracked} untracked=${untracked} ` +
    `total_score=${stats.score} mean=${stats.mean} median=${stats.median} ` +
    `top=${stats.top} rare=${stats.rare} common=${stats.common}`;
}

module.exports = { median_value, common_habitat, compute_stats, cmd_stats };
