// Domain entities and invariant-preserving entity factories.
const DAY_MINUTES = 1440;
const PRIORITY_LABELS = ["MINIMAL", "LOW", "NORMAL", "HIGH", "CRITICAL"];

function createTask(taskId, name, start, duration, priority) {
  const task = {
    taskId: Number(taskId),
    name: String(name),
    start: Number(start),
    duration: Number(duration),
    priority: Number(priority),
  };
  task.finish = () => task.start + task.duration;
  task.score = () => task.priority * 1000 + task.duration * 10 - Math.floor(task.start / 10);
  task.overlaps = (other) => task.start < other.finish() && other.start < task.finish();
  task.clone = () => createTask(task.taskId, task.name, task.start, task.duration, task.priority);
  return task;
}

function buildUpdate(previous, start, duration, priority) {
  return createTask(previous.taskId, previous.name, start, duration, priority);
}

function priorityLabel(priority) {
  const index = Math.max(0, Math.min(4, Number(priority) - 1));
  return PRIORITY_LABELS[index];
}

function taskEnd(task) {
  return task.start + task.duration;
}

function scoreTask(task) {
  return task.score();
}

module.exports = {
  DAY_MINUTES,
  createTask,
  buildUpdate,
  priorityLabel,
  taskEnd,
  scoreTask,
};
