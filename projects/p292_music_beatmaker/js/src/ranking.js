const { scoreEvent } = require("./analytics");
const { allHits } = require("./store");

function rankAll(state) {
  const entries = [];
  for (const hit of allHits(state)) {
    entries.push({ score: scoreEvent(state, hit), hit: { ...hit } });
  }
  entries.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.hit.vel !== right.hit.vel) {
      return right.hit.vel - left.hit.vel;
    }
    if (left.hit.step !== right.hit.step) {
      return left.hit.step - right.hit.step;
    }
    return left.hit.id < right.hit.id ? -1 : left.hit.id > right.hit.id ? 1 : 0;
  });
  return entries;
}

function topRanked(state, limit) {
  const entries = rankAll(state);
  const count = Math.min(limit, entries.length);
  const ranked = [];
  for (let index = 0; index < count; index += 1) {
    const entry = entries[index];
    ranked.push({ rank: index + 1, id: entry.hit.id, score: entry.score });
  }
  return ranked;
}

module.exports = { rankAll, topRanked };
