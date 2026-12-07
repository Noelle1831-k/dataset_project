const { progressOf } = require("./store");

function summarize(store) {
  const ids = Object.keys(store.tasks);
  let openCount = 0;
  let doneCount = 0;
  let estimateSum = 0;
  let loggedSum = 0;
  let progressSum = 0;
  let overdue = 0;
  for (let i = 0; i < ids.length; i += 1) {
    const task = store.tasks[ids[i]];
    if (task.status === "DONE") {
      doneCount += 1;
    } else {
      openCount += 1;
      if (task.deadline < store.now) {
        overdue += 1;
      }
    }
    estimateSum += task.estimate;
    loggedSum += task.logged;
    progressSum += progressOf(task);
  }
  let average = 0;
  if (ids.length > 0) {
    average = Math.floor(progressSum / ids.length);
  }
  return {
    tasks: ids.length,
    members: Object.keys(store.members).length,
    open: openCount,
    done: doneCount,
    est: estimateSum,
    logged: loggedSum,
    avg: average,
    overdue: overdue,
  };
}

function formatStats(info) {
  const labels = ["tasks", "members", "open", "done", "est", "logged", "avg_progress", "overdue"];
  const keys = ["tasks", "members", "open", "done", "est", "logged", "avg", "overdue"];
  const parts = [];
  for (let i = 0; i < keys.length; i += 1) {
    parts.push(labels[i] + "=" + String(info[keys[i]]));
  }
  return "STATS " + parts.join(" ");
}

function cmdStats(store, args) {
  if (args.length !== 0) {
    return "ERR ARG";
  }
  return formatStats(summarize(store));
}

module.exports = { summarize, formatStats, cmdStats };
