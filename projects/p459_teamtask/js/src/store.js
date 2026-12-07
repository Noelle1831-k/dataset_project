function newStore() {
  return { tasks: {}, members: {}, history: [], now: 0, seq: 0 };
}

function copyTask(task) {
  if (task === null || task === undefined) {
    return null;
  }
  return {
    id: task.id,
    title: task.title,
    assignee: task.assignee,
    priority: task.priority,
    deadline: task.deadline,
    estimate: task.estimate,
    logged: task.logged,
    status: task.status,
  };
}

function copyMember(member) {
  if (member === null || member === undefined) {
    return null;
  }
  return { id: member.id, name: member.name, capacity: member.capacity };
}

function findTask(store, tid) {
  if (Object.prototype.hasOwnProperty.call(store.tasks, tid)) {
    return store.tasks[tid];
  }
  return null;
}

function findMember(store, mid) {
  if (Object.prototype.hasOwnProperty.call(store.members, mid)) {
    return store.members[mid];
  }
  return null;
}

function progressOf(task) {
  const estimate = task.estimate;
  if (estimate <= 0) {
    return 0;
  }
  let value = Math.floor((task.logged * 100) / estimate);
  if (value > 100) {
    value = 100;
  }
  return value;
}

function sortedTaskIds(store) {
  return Object.keys(store.tasks).sort();
}

function bumpSeq(store) {
  store.seq += 1;
  return store.seq;
}

module.exports = {
  newStore,
  copyTask,
  copyMember,
  findTask,
  findMember,
  progressOf,
  sortedTaskIds,
  bumpSeq,
};
