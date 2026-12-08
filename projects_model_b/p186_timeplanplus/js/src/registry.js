"use strict";

const domain = require("./domain");

function createRegistry() {
  const tasks = new Map();
  const habits = new Map();
  let slots = [];

  function addTask(task) {
    tasks.set(task.id, task);
  }

  function getTask(taskId) {
    const task = tasks.get(taskId);
    return task === undefined ? null : task;
  }

  function removeTask(taskId) {
    if (tasks.has(taskId)) {
      tasks.delete(taskId);
      slots = slots.filter((slot) => slot.taskId !== taskId);
    }
  }

  function overlap(start, end) {
    for (let index = 0; index < slots.length; index += 1) {
      const slot = slots[index];
      if (start < domain.slotEnd(slot) && slot.start < end) {
        return slot;
      }
    }
    return null;
  }

  function addSlot(taskId, start, minutes) {
    slots.push(domain.createSlot(taskId, start, minutes));
  }

  function getHabit(habitId) {
    const habit = habits.get(habitId);
    return habit === undefined ? null : habit;
  }

  function putHabit(habit) {
    habits.set(habit.id, habit);
  }

  function taskList() {
    return Array.from(tasks.values());
  }

  function habitList() {
    return Array.from(habits.values());
  }

  function slotList() {
    return slots;
  }

  function slotCount() {
    return slots.length;
  }

  function taskCount() {
    return tasks.size;
  }

  function snapshot() {
    const taskCopy = new Map();
    for (const [taskId, task] of tasks) {
      taskCopy.set(taskId, domain.cloneTask(task));
    }
    const habitCopy = new Map();
    for (const [habitId, habit] of habits) {
      habitCopy.set(habitId, domain.cloneHabit(habit));
    }
    const slotCopy = slots.map((slot) => domain.cloneSlot(slot));
    return {
      tasks: taskCopy,
      habits: habitCopy,
      slots: slotCopy
    };
  }

  function restore(state) {
    tasks.clear();
    for (const [taskId, task] of state.tasks) {
      tasks.set(taskId, task);
    }
    habits.clear();
    for (const [habitId, habit] of state.habits) {
      habits.set(habitId, habit);
    }
    slots = state.slots;
  }

  return {
    addTask,
    getTask,
    removeTask,
    overlap,
    addSlot,
    getHabit,
    putHabit,
    taskList,
    habitList,
    slotList,
    slotCount,
    taskCount,
    snapshot,
    restore
  };
}

module.exports = { createRegistry };
