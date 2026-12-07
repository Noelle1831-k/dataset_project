const MAX_QUESTS = 256;
const TARGET_MIN = 1;
const TARGET_MAX = 1000;
const REWARD_MIN = 0;
const REWARD_MAX = 10000;
const PRIORITY_MIN = 1;
const PRIORITY_MAX = 100;
const ACT_MAX = 1000;

class Quest {
  constructor(qid, target, reward, priority) {
    this.qid = qid;
    this.target = target;
    this.reward = reward;
    this.priority = priority;
    this.progress = 0;
  }

  percent() {
    return Math.floor((this.progress * 100) / this.target);
  }

  status() {
    return this.progress >= this.target ? "DONE" : "ACTIVE";
  }
}

function newState() {
  return { quests: [] };
}

function findIndex(state, qid) {
  for (let i = 0; i < state.quests.length; i += 1) {
    if (state.quests[i].qid === qid) {
      return i;
    }
  }
  return -1;
}

function getQuest(state, qid) {
  const index = findIndex(state, qid);
  return index < 0 ? null : state.quests[index];
}

function copyQuest(quest) {
  const clone = new Quest(quest.qid, quest.target, quest.reward, quest.priority);
  clone.progress = quest.progress;
  return clone;
}

function copyQuests(quests) {
  return quests.map((quest) => copyQuest(quest));
}

function clampProgress(quest) {
  if (quest.progress > quest.target) {
    quest.progress = quest.target;
  }
  if (quest.progress < 0) {
    quest.progress = 0;
  }
}

module.exports = {
  MAX_QUESTS, TARGET_MIN, TARGET_MAX, REWARD_MIN, REWARD_MAX,
  PRIORITY_MIN, PRIORITY_MAX, ACT_MAX, Quest, newState, findIndex,
  getQuest, copyQuest, copyQuests, clampProgress,
};
