// Task container: insertion, lookup, removal and ordered id scans.
"use strict";

const MAX_TASKS = 400;

function new_store() {
  return { tasks: new Map(), count: 0 };
}

function has_task(db, taskId) {
  return db.tasks.has(taskId);
}

function get_task(db, taskId) {
  if (!db.tasks.has(taskId)) {
    return undefined;
  }
  return db.tasks.get(taskId);
}

function task_count(db) {
  return db.count;
}

function insert_task(db, task) {
  if (db.count >= MAX_TASKS) {
    return false;
  }
  if (db.tasks.has(task.id)) {
    return false;
  }
  db.tasks.set(task.id, task);
  db.count += 1;
  return true;
}

function remove_task(db, taskId) {
  if (!db.tasks.has(taskId)) {
    return undefined;
  }
  const task = db.tasks.get(taskId);
  db.tasks.delete(taskId);
  db.count -= 1;
  return task;
}

function sort_ids(db) {
  const ids = [];
  for (const key of db.tasks.keys()) {
    ids.push(key);
  }
  ids.sort((a, b) => a - b);
  return ids;
}

function ordered_tasks(db, wanted) {
  const result = [];
  for (const taskId of sort_ids(db)) {
    if (wanted !== undefined && !wanted.has(taskId)) {
      continue;
    }
    result.push(db.tasks.get(taskId));
  }
  return result;
}

function clone_task(task) {
  return {
    id: task.id,
    priority: task.priority,
    duration: task.duration,
    deadline: task.deadline,
    status: task.status,
    title: task.title,
  };
}

function replace_task(db, task) {
  if (!db.tasks.has(task.id)) {
    return false;
  }
  db.tasks.set(task.id, task);
  return true;
}

module.exports = {
  MAX_TASKS: MAX_TASKS,
  new_store: new_store,
  has_task: has_task,
  get_task: get_task,
  task_count: task_count,
  insert_task: insert_task,
  remove_task: remove_task,
  sort_ids: sort_ids,
  ordered_tasks: ordered_tasks,
  clone_task: clone_task,
  replace_task: replace_task,
};
