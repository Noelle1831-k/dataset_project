function compareQuests(left, right) {
  const leftPct = left.percent();
  const rightPct = right.percent();
  if (leftPct !== rightPct) {
    return rightPct - leftPct;
  }
  if (left.priority !== right.priority) {
    return right.priority - left.priority;
  }
  return left.qid - right.qid;
}

function orderedQuests(state) {
  return state.quests.slice().sort(compareQuests);
}

function bestQuest(state) {
  if (state.quests.length === 0) {
    return null;
  }
  return orderedQuests(state)[0];
}

function topQuests(state, limit) {
  const ordered = orderedQuests(state);
  const capped = Math.min(limit, ordered.length);
  return ordered.slice(0, capped);
}

function renderRank(state, limit) {
  const lines = [];
  const order = topQuests(state, limit);
  for (let i = 0; i < order.length; i += 1) {
    const quest = order[i];
    lines.push(`R ${i + 1} ${quest.qid} ${quest.percent()} ${quest.priority} ${quest.status()}`);
  }
  return lines;
}

module.exports = { compareQuests, orderedQuests, bestQuest, topQuests, renderRank };
