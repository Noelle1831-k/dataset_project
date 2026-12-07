'use strict';

const { TIER_NAMES } = require('./domain');

function compareQuestIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function byDifficulty(quests) {
  return quests.slice().sort((left, right) => {
    const scoreDelta = right.score() - left.score();
    return scoreDelta !== 0 ? scoreDelta : compareQuestIds(left.qid, right.qid);
  });
}

function leaderboard(registry, limit) {
  return byDifficulty(registry.quests()).slice(0, limit);
}

function filterQuests(registry, predicate) {
  const selected = [];
  for (const quest of registry.quests()) {
    if (predicate(quest)) selected.push(quest);
  }
  return selected;
}

function tierRoster(registry, tier) {
  if (!TIER_NAMES.includes(tier)) return [];
  return byDifficulty(filterQuests(registry, (quest) => quest.tier() === tier));
}

module.exports = { byDifficulty, leaderboard, filterQuests, tierRoster };
