// Aggregate integer statistics and report line construction.
const {
  allQuests,
  objectiveCounts,
  progressBp,
  questStatus,
} = require("./store");
const { categoryNames } = require("./query");

function aggregate(state) {
  const quests = allQuests(state);
  let open = 0;
  let done = 0;
  let objectives = 0;
  let doneObjectives = 0;
  let rewardTotal = 0;
  let progressSum = 0;
  for (const quest of quests) {
    if (questStatus(quest) === "DONE") {
      done += 1;
    } else {
      open += 1;
    }
    const counts = objectiveCounts(quest);
    objectives += counts[1];
    doneObjectives += counts[0];
    rewardTotal += quest.reward;
    progressSum += progressBp(quest);
  }
  const average = quests.length === 0 ? 0 : Math.floor(progressSum / quests.length);
  return {
    quests: quests.length,
    open,
    done,
    objs: objectives,
    doneObjs: doneObjectives,
    rewardTotal,
    progressAvg: average,
    categories: categoryNames(state).length,
  };
}

function statsLine(state) {
  const data = aggregate(state);
  return `STATS quests=${data.quests} open=${data.open} done=${data.done} objs=${data.objs} done_objs=${data.doneObjs} reward_total=${data.rewardTotal} progress_avg=${data.progressAvg} categories=${data.categories}`;
}

function completionRatio(state) {
  const data = aggregate(state);
  return data.quests === 0 ? 0 : Math.floor((data.done * 10000) / data.quests);
}

module.exports = { aggregate, statsLine, completionRatio };
