const parser = require("./parser");
const history = require("./history");
const { findMember, findTask } = require("./store");

function cmdMember(store, args) {
  if (args.length !== 3) {
    return "ERR ARG";
  }
  const mid = args[0];
  const name = args[1];
  const capacity = parser.parseIntStrict(args[2]);
  if (!parser.validId(mid) || !parser.validId(name)) {
    return "ERR ARG";
  }
  if (capacity === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(capacity, 0, 100000)) {
    return "ERR RANGE";
  }
  if (findMember(store, mid) !== null) {
    return "ERR EXISTS";
  }
  store.members[mid] = { id: mid, name: name, capacity: capacity };
  history.record(store, "MEMBER_ADD", mid);
  return "OK MEMBER " + mid;
}

function cmdTask(store, args) {
  if (args.length < 6) {
    return "ERR ARG";
  }
  const tid = args[0];
  const assignee = args[1];
  const priority = parser.parseIntStrict(args[2]);
  const deadline = parser.parseIntStrict(args[3]);
  const estimate = parser.parseIntStrict(args[4]);
  const title = parser.joinTitle(args, 5);
  if (!parser.validId(tid) || !parser.validId(assignee)) {
    return "ERR ARG";
  }
  if (title.length > 120) {
    return "ERR ARG";
  }
  if (priority === null || deadline === null || estimate === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(priority, 1, 5)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(deadline, 0, 100000)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(estimate, 1, 100000)) {
    return "ERR RANGE";
  }
  if (findTask(store, tid) !== null) {
    return "ERR EXISTS";
  }
  if (findMember(store, assignee) === null) {
    return "ERR NOTFOUND";
  }
  store.tasks[tid] = {
    id: tid,
    title: title,
    assignee: assignee,
    priority: priority,
    deadline: deadline,
    estimate: estimate,
    logged: 0,
    status: "TODO",
  };
  history.record(store, "TASK_ADD", tid);
  return "OK TASK " + tid;
}

function cmdAssign(store, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const tid = args[0];
  const mid = args[1];
  const task = findTask(store, tid);
  if (task === null) {
    return "ERR NOTFOUND";
  }
  if (findMember(store, mid) === null) {
    return "ERR NOTFOUND";
  }
  if (task.assignee === mid) {
    return "ERR STATE";
  }
  history.record(store, "ASSIGN", tid, task);
  task.assignee = mid;
  return "OK ASSIGN " + tid;
}

function cmdLog(store, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const tid = args[0];
  const minutes = parser.parseIntStrict(args[1]);
  const task = findTask(store, tid);
  if (task === null) {
    return "ERR NOTFOUND";
  }
  if (minutes === null) {
    return "ERR ARG";
  }
  if (!parser.inRange(minutes, 1, 100000)) {
    return "ERR RANGE";
  }
  if (task.status === "DONE") {
    return "ERR STATE";
  }
  if (task.logged + minutes > 1000000) {
    return "ERR RANGE";
  }
  history.record(store, "LOG", tid, task);
  task.logged += minutes;
  return "OK LOG " + tid;
}

function cmdStatus(store, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const tid = args[0];
  const status = parser.parseStatus(args[1]);
  const task = findTask(store, tid);
  if (status === null) {
    return "ERR ARG";
  }
  if (task === null) {
    return "ERR NOTFOUND";
  }
  if (task.status === status) {
    return "ERR STATE";
  }
  history.record(store, "STATUS", tid, task);
  task.status = status;
  return "OK STATUS " + tid;
}

function cmdDel(store, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  const tid = args[0];
  const task = findTask(store, tid);
  if (task === null) {
    return "ERR NOTFOUND";
  }
  history.record(store, "TASK_DEL", tid, task);
  delete store.tasks[tid];
  return "OK DEL " + tid;
}

module.exports = { cmdMember, cmdTask, cmdAssign, cmdLog, cmdStatus, cmdDel };
