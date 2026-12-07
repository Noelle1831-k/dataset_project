const { validId, parseRange, parseField, fieldRange } = require("./parser");
const { calculateScore, gradeFor } = require("./ranking");
const { Quest } = require("./store");

function createMessage(action, quest) {
  const score = calculateScore(quest.tier, quest.enemy, quest.skill, quest.time);
  return `OK ${action} ${quest.qid} ${score} ${gradeFor(score)}`;
}

function addQuest(store, history, args) {
  const qid = args[0];
  if (!validId(qid)) {
    return [null, "ARG"];
  }
  const [tier, tierError] = parseRange(args[1], 1, 5);
  if (tierError !== null) {
    return [null, tierError];
  }
  const [enemy, enemyError] = parseRange(args[2], 1, 1000);
  if (enemyError !== null) {
    return [null, enemyError];
  }
  const [skill, skillError] = parseRange(args[3], 1, 1000);
  if (skillError !== null) {
    return [null, skillError];
  }
  const [time, timeError] = parseRange(args[4], 1, 300);
  if (timeError !== null) {
    return [null, timeError];
  }
  if (store.has(qid)) {
    return [null, "DUPLICATE"];
  }
  if (store.count() >= store.capacity) {
    return [null, "CAPACITY"];
  }
  const quest = new Quest(qid, tier, enemy, skill, time);
  history.record("ADD", null, qid);
  store.put(quest);
  return [createMessage("ADD", quest), null];
}

function updateQuest(store, history, args) {
  const qid = args[0];
  if (!validId(qid)) {
    return [null, "ARG"];
  }
  const [field, fieldError] = parseField(args[1]);
  if (fieldError !== null) {
    return [null, fieldError];
  }
  const [low, high] = fieldRange(field);
  const [value, valueError] = parseRange(args[2], low, high);
  if (valueError !== null) {
    return [null, valueError];
  }
  const quest = store.get(qid);
  if (quest === undefined) {
    return [null, "NOT_FOUND"];
  }
  history.record("UPDATE", quest.clone(), qid);
  if (field === "tier") {
    quest.tier = value;
  } else if (field === "enemy") {
    quest.enemy = value;
  } else if (field === "skill") {
    quest.skill = value;
  } else {
    quest.time = value;
  }
  return [createMessage("UPDATE", quest), null];
}

function deleteQuest(store, history, args) {
  const qid = args[0];
  if (!validId(qid)) {
    return [null, "ARG"];
  }
  const quest = store.get(qid);
  if (quest === undefined) {
    return [null, "NOT_FOUND"];
  }
  history.record("DELETE", quest.clone(), qid);
  store.remove(qid);
  return [`OK DELETE ${qid}`, null];
}

module.exports = { addQuest, updateQuest, deleteQuest };
