// Deterministic multi-key ordering and top-K projection.
const { allQuests, progressBp } = require("./store");

function compareQuests(left, right) {
  const leftProgress = progressBp(left);
  const rightProgress = progressBp(right);
  if (leftProgress !== rightProgress) {
    return rightProgress - leftProgress;
  }
  if (left.reward !== right.reward) {
    return right.reward - left.reward;
  }
  return left.id - right.id;
}

function rankedQuests(state) {
  const items = allQuests(state);
  items.sort(compareQuests);
  return items;
}

function rankLines(state, limit) {
  const items = rankedQuests(state);
  const chosen = items.slice(0, limit);
  const lines = [`RANK ${chosen.length}`];
  for (let index = 0; index < chosen.length; index += 1) {
    const quest = chosen[index];
    lines.push(`R ${index + 1} ${quest.id} ${progressBp(quest)} ${quest.reward} ${quest.title}`);
  }
  return lines;
}

module.exports = { compareQuests, rankedQuests, rankLines };
