const { validId, parseTierSpec } = require("./parser");
const { questScore, gradeFor } = require("./ranking");

function formatQuest(quest) {
  const score = questScore(quest);
  return `QUEST ${quest.qid} ${quest.tier} ${quest.enemy} ${quest.skill} ${quest.time} ${score} ${gradeFor(score)}`;
}

function queryOne(store, args) {
  const qid = args[0];
  if (!validId(qid)) {
    return [null, "ARG"];
  }
  const quest = store.get(qid);
  if (quest === undefined) {
    return [null, "NOT_FOUND"];
  }
  return [`OK ${formatQuest(quest)}`, null];
}

function listQuests(store, args) {
  const [tier, error] = parseTierSpec(args[0]);
  if (error !== null) {
    return [null, error];
  }
  const selected = [];
  for (const quest of store.values()) {
    if (tier === 0 || quest.tier === tier) {
      selected.push(quest);
    }
  }
  selected.sort((left, right) => {
    if (left.qid < right.qid) {
      return -1;
    }
    if (left.qid > right.qid) {
      return 1;
    }
    return 0;
  });
  const lines = [`OK LIST ${selected.length}`];
  for (const quest of selected) {
    lines.push(formatQuest(quest));
  }
  return [lines.join("\n"), null];
}

module.exports = { formatQuest, queryOne, listQuests };
