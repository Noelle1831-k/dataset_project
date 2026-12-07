// Filtering, range scans and deterministic report formatting.
const {
  allQuests,
  findQuest,
  objectiveCounts,
  progressBp,
  questStatus,
} = require("./store");

function questLine(quest) {
  const [done, total] = objectiveCounts(quest);
  return `Q ${quest.id} ${quest.category} ${quest.difficulty} ${quest.reward} ${progressBp(quest)} ${questStatus(quest)} ${done}/${total} ${quest.title}`;
}

function selectQuests(state, mode, category) {
  const selected = [];
  for (const quest of allQuests(state)) {
    const status = questStatus(quest);
    if (mode === "OPEN" && status !== "OPEN") {
      continue;
    }
    if (mode === "DONE" && status !== "DONE") {
      continue;
    }
    if (mode === "CAT" && quest.category !== category) {
      continue;
    }
    selected.push(quest);
  }
  return selected;
}

function queryList(state, mode, category) {
  const items = selectQuests(state, mode, category);
  const lines = [`QUESTS ${items.length}`];
  for (const quest of items) {
    lines.push(questLine(quest));
  }
  return lines;
}

function detailLines(state, questId) {
  const quest = findQuest(state, questId);
  if (quest === undefined) {
    return undefined;
  }
  const [done, total] = objectiveCounts(quest);
  const lines = [`DETAIL ${quest.id} ${quest.title} ${quest.category} ${quest.difficulty} ${quest.reward} ${progressBp(quest)} ${questStatus(quest)} ${done}/${total}`];
  for (let index = 0; index < quest.objectives.length; index += 1) {
    const objective = quest.objectives[index];
    const mark = objective.done ? 1 : 0;
    lines.push(`O ${index + 1} ${objective.weight} ${mark} ${objective.desc}`);
  }
  return lines;
}

function categoryNames(state) {
  const names = [];
  for (const quest of allQuests(state)) {
    if (!names.includes(quest.category)) {
      names.push(quest.category);
    }
  }
  return names;
}

module.exports = {
  questLine,
  selectQuests,
  queryList,
  detailLines,
  categoryNames,
};
