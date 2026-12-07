/* Integer statistical rollups and canonical REPORT/TASK formatting. */
const domain = require("./domain");

function median(values) {
  if (values.length === 0) return 0;
  const ordered = [...values].sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function topCompare(first, second) {
  if (first.priority !== second.priority) return second.priority - first.priority;
  if (first.spent !== second.spent) return second.spent - first.spent;
  if (first.id === second.id) return 0;
  return first.id < second.id ? -1 : 1;
}

function analyze(registry) {
  const tasks = registry.all();
  let totalEst = 0;
  let totalSpent = 0;
  let done = 0;
  let planned = 0;
  let open = 0;
  for (const task of tasks) {
    totalEst += task.est;
    totalSpent += task.spent;
    const status = domain.taskStatus(task);
    if (status === domain.STATUS_DONE) done += 1;
    else if (status === domain.STATUS_PLANNED) planned += 1;
    else if (status === domain.STATUS_OPEN) open += 1;
  }
  let top = null;
  for (const task of tasks) {
    if (top === null || topCompare(task, top) < 0) top = task;
  }
  const count = tasks.length;
  const util = totalEst > 0 ? Math.floor((totalSpent * 10000) / totalEst) : 0;
  const completion = count > 0 ? Math.floor((done * 10000) / count) : 0;
  const spentValues = tasks.map((task) => task.spent);
  return { count, done, planned, open, totalEst, totalSpent,
    mean: count > 0 ? Math.floor(totalSpent / count) : 0,
    median: median(spentValues), util, completion, top };
}

function renderTask(task) {
  return `TASK id=${task.id} title=${task.title} priority=${task.priority} est=${task.est} ` +
    `spent=${task.spent} status=${domain.taskStatus(task)} deadline=${task.deadline} start=${task.start} len=${task.length}`;
}

function render(stats) {
  const topId = stats.top === null ? "-" : stats.top.id;
  const topPriority = stats.top === null ? 0 : stats.top.priority;
  const topSpent = stats.top === null ? 0 : stats.top.spent;
  return [
    `REPORT count=${stats.count} done=${stats.done} planned=${stats.planned} open=${stats.open}`,
    `REPORT total_est=${stats.totalEst} total_spent=${stats.totalSpent} mean=${stats.mean} ` +
      `median=${stats.median} util_bp=${stats.util} completion_bp=${stats.completion}`,
    `REPORT top=${topId} priority=${topPriority} spent=${topSpent}`,
  ];
}

module.exports = { median, analyze, renderTask, render };
