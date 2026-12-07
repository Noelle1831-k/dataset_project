const history = require("./history");
const store = require("./store");

function validFields(target, reward, priority) {
  return target >= store.TARGET_MIN && target <= store.TARGET_MAX
    && reward >= store.REWARD_MIN && reward <= store.REWARD_MAX
    && priority >= store.PRIORITY_MIN && priority <= store.PRIORITY_MAX;
}

function addQuest(state, qid, target, reward, priority) {
  if (qid <= 0) {
    return "ERR RANGE";
  }
  if (state.quests.length >= store.MAX_QUESTS) {
    return "ERR CAPACITY";
  }
  if (store.findIndex(state, qid) >= 0) {
    return "ERR EXISTS";
  }
  if (!validFields(target, reward, priority)) {
    return "ERR RANGE";
  }
  history.record(state);
  state.quests.push(new store.Quest(qid, target, reward, priority));
  return `OK ADD ${qid}`;
}

function updateQuest(state, qid, target, reward, priority) {
  if (!validFields(target, reward, priority)) {
    return "ERR RANGE";
  }
  const quest = store.getQuest(state, qid);
  if (quest === null) {
    return "ERR NOT_FOUND";
  }
  history.record(state);
  quest.target = target;
  quest.reward = reward;
  quest.priority = priority;
  store.clampProgress(quest);
  return `OK UPDATE ${qid}`;
}

function applyAct(state, qid, amount) {
  if (amount < 1 || amount > store.ACT_MAX) {
    return "ERR RANGE";
  }
  const quest = store.getQuest(state, qid);
  if (quest === null) {
    return "ERR NOT_FOUND";
  }
  if (quest.progress >= quest.target) {
    return "ERR DONE";
  }
  history.record(state);
  quest.progress += amount;
  store.clampProgress(quest);
  return `OK ACT ${qid} ${quest.progress} ${quest.status()}`;
}

function removeQuest(state, qid) {
  const index = store.findIndex(state, qid);
  if (index < 0) {
    return "ERR NOT_FOUND";
  }
  history.record(state);
  state.quests.splice(index, 1);
  return `OK REMOVE ${qid}`;
}

module.exports = { validFields, addQuest, updateQuest, applyAct, removeQuest };
