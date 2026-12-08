// Predicate scanning, deterministic multi-key ordering, and top-K rows.
const { DAY_MINUTES } = require("./domain");

function filterTasks(tasks, windowStart, windowEnd, minimumPriority) {
  const selected = tasks.filter((task) => {
    if (task.start >= windowEnd || task.finish() <= windowStart) {
      return false;
    }
    return task.priority >= minimumPriority;
  });
  selected.sort((left, right) => {
    if (left.start !== right.start) return left.start - right.start;
    if (left.priority !== right.priority) return right.priority - left.priority;
    if (left.duration !== right.duration) return right.duration - left.duration;
    return left.taskId - right.taskId;
  });
  return selected;
}

function leaderboard(tasks, limit) {
  const ranked = Array.from(tasks);
  ranked.sort((left, right) => {
    if (left.score() !== right.score()) return right.score() - left.score();
    if (left.priority !== right.priority) return right.priority - left.priority;
    if (left.duration !== right.duration) return right.duration - left.duration;
    if (left.start !== right.start) return left.start - right.start;
    return left.taskId - right.taskId;
  });
  if (limit === 0) {
    return [];
  }
  return ranked.slice(0, limit);
}

function bestTask(tasks) {
  const top = leaderboard(tasks, 1);
  return top.length === 0 ? undefined : top[0];
}

function renderFilter(tasks) {
  const lines = [`RESULT ${tasks.length}`];
  for (const task of tasks) {
    lines.push(`TASK ${task.taskId} ${task.name} ${task.start} ${task.duration} ${task.priority}`);
  }
  return lines;
}

function renderLeaderboard(tasks) {
  const lines = [`LEADERBOARD ${tasks.length}`];
  for (let index = 0; index < tasks.length; index += 1) {
    const task = tasks[index];
    lines.push(`RANK ${index + 1} ${task.taskId} ${task.name} ${task.score()}`);
  }
  return lines;
}

function windowIsFullDay(windowStart, windowEnd) {
  return windowStart === 0 && windowEnd === DAY_MINUTES;
}

module.exports = {
  filterTasks,
  leaderboard,
  bestTask,
  renderFilter,
  renderLeaderboard,
  windowIsFullDay,
};
