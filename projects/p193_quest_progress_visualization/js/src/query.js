const store = require("./store");

function progressBar(percent) {
  let filled = Math.floor(percent / 10);
  if (filled < 0) {
    filled = 0;
  }
  if (filled > 10) {
    filled = 10;
  }
  return "[" + "#".repeat(filled) + ".".repeat(10 - filled) + "]";
}

function formatQuest(quest) {
  const pct = quest.percent();
  return `Q ${quest.qid} ${quest.progress}/${quest.target} ${pct} `
    + `${quest.reward} ${quest.priority} ${quest.status()} ${progressBar(pct)}`;
}

function matches(quest, mode) {
  if (mode === "all") {
    return true;
  }
  if (mode === "active") {
    return quest.progress < quest.target;
  }
  if (mode === "done") {
    return quest.progress >= quest.target;
  }
  return false;
}

function selectQuests(state, mode) {
  const chosen = state.quests.filter((quest) => matches(quest, mode));
  chosen.sort((left, right) => left.qid - right.qid);
  return chosen;
}

function renderList(state, mode) {
  return selectQuests(state, mode).map((quest) => formatQuest(quest));
}

function renderOne(state, qid) {
  const quest = store.getQuest(state, qid);
  return quest === null ? "ERR NOT_FOUND" : formatQuest(quest);
}

module.exports = { progressBar, formatQuest, matches, selectQuests, renderList, renderOne };
