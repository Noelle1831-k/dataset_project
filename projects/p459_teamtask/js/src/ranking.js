const parser = require("./parser");
const { progressOf } = require("./store");

function rankKey(task) {
  return [-task.priority, task.deadline, task.id];
}

function orderedTasks(store) {
  const tasks = Object.keys(store.tasks).map((tid) => store.tasks[tid]);
  tasks.sort((left, right) => {
    if (left.priority !== right.priority) {
      return right.priority - left.priority;
    }
    if (left.deadline !== right.deadline) {
      return left.deadline - right.deadline;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return tasks;
}

function formatRankLine(task) {
  return (
    "RANK " +
    task.id +
    " " +
    String(task.priority) +
    " " +
    String(task.deadline) +
    " " +
    String(progressOf(task))
  );
}

function cmdRank(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const limit = parser.parseIntStrict(args[0]);
  if (limit === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(limit, 0, 100000)) {
    return "ERR RANGE";
  }
  const tasks = orderedTasks(store);
  const lines = [];
  let index = 0;
  while (index < tasks.length && index < limit) {
    lines.push(formatRankLine(tasks[index]));
    index += 1;
  }
  lines.push("END " + String(index));
  return lines.join("\n");
}

module.exports = { rankKey, orderedTasks, formatRankLine, cmdRank };
