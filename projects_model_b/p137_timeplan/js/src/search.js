/* FILTER validation, stable multi-key ordering and top-K slicing. */
const lexer = require("./lexer");
const domain = require("./domain");
const SORT_KEYS = ["id", "priority", "est", "deadline", "spent"];
const ORDERS = ["asc", "desc"];

function decodeFilter(fields) {
  const allowed = ["status", "priority", "sort", "order", "top"];
  if (lexer.unknownKeys(fields, allowed)) return null;
  const status = Object.prototype.hasOwnProperty.call(fields, "status") ? fields.status : null;
  if (status !== null && !domain.STATUSES.includes(status)) return null;
  let priority = null;
  if (Object.prototype.hasOwnProperty.call(fields, "priority")) {
    priority = lexer.decodeInt(fields.priority, 1, 5);
    if (priority === null) return null;
  }
  const sortKey = Object.prototype.hasOwnProperty.call(fields, "sort") ? fields.sort : "id";
  const order = Object.prototype.hasOwnProperty.call(fields, "order") ? fields.order : "asc";
  if (!SORT_KEYS.includes(sortKey) || !ORDERS.includes(order)) return null;
  let top = null;
  if (Object.prototype.hasOwnProperty.call(fields, "top")) {
    top = lexer.decodeInt(fields.top, 1, 1000);
    if (top === null) return null;
  }
  return { status, priority, sortKey, order, top };
}

function matches(task, query) {
  if (query.status !== null && domain.taskStatus(task) !== query.status) return false;
  if (query.priority !== null && task.priority !== query.priority) return false;
  return true;
}

function sortValue(task, key) {
  if (key === "priority") return task.priority;
  if (key === "est") return task.est;
  if (key === "deadline") return task.deadline;
  if (key === "spent") return task.spent;
  return task.id;
}

function select(tasks, query) {
  const rows = tasks.filter((task) => matches(task, query));
  const direction = query.order === "desc" ? -1 : 1;
  rows.sort((first, second) => {
    const left = sortValue(first, query.sortKey);
    const right = sortValue(second, query.sortKey);
    if (left !== right) return left > right ? direction : -direction;
    if (first.id === second.id) return 0;
    return first.id < second.id ? -1 : 1;
  });
  if (query.top !== null) return rows.slice(0, query.top);
  return rows;
}

module.exports = { SORT_KEYS, ORDERS, decodeFilter, matches, sortValue, select };
