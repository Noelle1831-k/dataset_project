// Entity containers, lookups and derived progress calculations.
const MAX_QUESTS = 100;
const MAX_OBJECTIVES = 12;

function newState() {
  return { quests: new Map(), count: 0, history: [] };
}

function resetState(state) {
  state.quests.clear();
  state.count = 0;
  state.history.length = 0;
}

function findQuest(state, questId) {
  return state.quests.get(questId);
}

function makeQuest(questId, title, category, difficulty, reward) {
  return {
    id: questId,
    title,
    category,
    difficulty,
    reward,
    objectives: [],
  };
}

function addQuest(state, quest) {
  state.quests.set(quest.id, quest);
  state.count += 1;
}

function removeQuest(state, questId) {
  const quest = state.quests.get(questId);
  if (quest !== undefined) {
    state.quests.delete(questId);
    state.count -= 1;
  }
  return quest;
}

function addObjective(quest, weight, desc) {
  const objective = { weight, desc, done: false };
  quest.objectives.push(objective);
  return quest.objectives.length;
}

function removeObjective(quest) {
  if (quest.objectives.length === 0) {
    return undefined;
  }
  return quest.objectives.pop();
}

function findObjective(quest, index) {
  if (quest === undefined || index < 1 || index > quest.objectives.length) {
    return undefined;
  }
  return quest.objectives[index - 1];
}

function progressBp(quest) {
  let total = 0;
  let done = 0;
  for (const objective of quest.objectives) {
    total += objective.weight;
    if (objective.done) {
      done += objective.weight;
    }
  }
  return total === 0 ? 0 : Math.floor((done * 10000) / total);
}

function questStatus(quest) {
  if (quest.objectives.length === 0) {
    return "OPEN";
  }
  for (const objective of quest.objectives) {
    if (!objective.done) {
      return "OPEN";
    }
  }
  return "DONE";
}

function objectiveCounts(quest) {
  let done = 0;
  for (const objective of quest.objectives) {
    if (objective.done) {
      done += 1;
    }
  }
  return [done, quest.objectives.length];
}

function allQuests(state) {
  const items = Array.from(state.quests.values());
  items.sort((left, right) => left.id - right.id);
  return items;
}

module.exports = {
  MAX_QUESTS,
  MAX_OBJECTIVES,
  newState,
  resetState,
  findQuest,
  makeQuest,
  addQuest,
  removeQuest,
  addObjective,
  removeObjective,
  findObjective,
  progressBp,
  questStatus,
  objectiveCounts,
  allQuests,
};
