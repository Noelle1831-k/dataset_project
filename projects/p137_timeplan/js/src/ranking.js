"use strict";

function comesBefore(left, right) {
  if (left.priority !== right.priority) {
    return left.priority > right.priority;
  }
  if (left.deadline !== right.deadline) {
    return left.deadline < right.deadline;
  }
  if (left.duration !== right.duration) {
    return left.duration < right.duration;
  }
  return left.id < right.id;
}

function merge(left, right) {
  const result = [];
  let i = 0;
  let j = 0;
  while (i < left.length && j < right.length) {
    if (comesBefore(left[i], right[j])) {
      result.push(left[i]);
      i += 1;
    } else {
      result.push(right[j]);
      j += 1;
    }
  }
  while (i < left.length) {
    result.push(left[i]);
    i += 1;
  }
  while (j < right.length) {
    result.push(right[j]);
    j += 1;
  }
  return result;
}

function mergeSort(items) {
  if (items.length <= 1) {
    return items.slice();
  }
  const middle = Math.floor(items.length / 2);
  const left = mergeSort(items.slice(0, middle));
  const right = mergeSort(items.slice(middle));
  return merge(left, right);
}

function scheduleOrder(tasks) {
  const eligible = tasks.filter((task) => !task.done);
  return mergeSort(eligible);
}

module.exports = { comesBefore, mergeSort, scheduleOrder };
