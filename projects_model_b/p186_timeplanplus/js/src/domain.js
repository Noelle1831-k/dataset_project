"use strict";

const OPEN = "OPEN";
const DONE = "DONE";
const CHECK = "check";
const SKIP = "skip";

function createTask(id, title, priority, estimate, deadline) {
  return {
    id: id,
    title: title,
    priority: priority,
    estimate: estimate,
    deadline: deadline,
    done: 0
  };
}

function cloneTask(task) {
  return {
    id: task.id,
    title: task.title,
    priority: task.priority,
    estimate: task.estimate,
    deadline: task.deadline,
    done: task.done
  };
}

function taskStatus(task) {
  return task.done >= task.estimate ? DONE : OPEN;
}

function taskRatioBp(task) {
  const raw = task.estimate === 0 ? 10000 : Math.floor((task.done * 10000) / task.estimate);
  return raw < 10000 ? raw : 10000;
}

function createHabit(id, target) {
  return {
    id: id,
    target: target,
    checks: 0,
    streak: 0,
    best: 0
  };
}

function cloneHabit(habit) {
  return {
    id: habit.id,
    target: habit.target,
    checks: habit.checks,
    streak: habit.streak,
    best: habit.best
  };
}

function recordHabit(habit, action) {
  if (action === CHECK) {
    habit.checks += 1;
    habit.streak += 1;
    if (habit.streak > habit.best) {
      habit.best = habit.streak;
    }
  } else {
    habit.streak = 0;
  }
}

function createSlot(taskId, start, minutes) {
  return {
    taskId: taskId,
    start: start,
    minutes: minutes
  };
}

function cloneSlot(slot) {
  return {
    taskId: slot.taskId,
    start: slot.start,
    minutes: slot.minutes
  };
}

function slotEnd(slot) {
  return slot.start + slot.minutes;
}

module.exports = {
  OPEN,
  DONE,
  CHECK,
  SKIP,
  createTask,
  cloneTask,
  taskStatus,
  taskRatioBp,
  createHabit,
  cloneHabit,
  recordHabit,
  createSlot,
  cloneSlot,
  slotEnd
};
