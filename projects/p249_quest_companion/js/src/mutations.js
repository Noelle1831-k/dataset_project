// State transitions with capacity and domain invariant checks.
const {
  MAX_QUESTS,
  MAX_OBJECTIVES,
  addObjective,
  addQuest,
  findObjective,
  findQuest,
  progressBp,
  questStatus,
} = require("./store");
const { record } = require("./history");

function createQuest(state, questId, title, category, difficulty, reward) {
  if (findQuest(state, questId) !== undefined) {
    return "DUP_ID";
  }
  if (state.count >= MAX_QUESTS) {
    return "CAP";
  }
  const quest = {
    id: questId,
    title,
    category,
    difficulty,
    reward,
    objectives: [],
  };
  addQuest(state, quest);
  record(state, "QUEST", questId);
  return null;
}

function attachObjective(state, questId, weight, desc) {
  const quest = findQuest(state, questId);
  if (quest === undefined) {
    return "NO_QUEST";
  }
  if (quest.objectives.length >= MAX_OBJECTIVES) {
    return "CAP";
  }
  addObjective(quest, weight, desc);
  record(state, "OBJ", questId);
  return null;
}

function completeObjective(state, questId, index) {
  const quest = findQuest(state, questId);
  if (quest === undefined) {
    return "NO_QUEST";
  }
  if (index < 1 || index > quest.objectives.length) {
    return "INDEX";
  }
  const objective = findObjective(quest, index);
  if (objective.done) {
    return "DONE";
  }
  objective.done = true;
  record(state, "DO", questId, index);
  return null;
}

function mutationResult(state, questId) {
  const quest = findQuest(state, questId);
  return [progressBp(quest), questStatus(quest)];
}

module.exports = {
  createQuest,
  attachObjective,
  completeObjective,
  mutationResult,
};
