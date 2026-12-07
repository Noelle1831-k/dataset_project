const parser = require("./parser");
const { findMember, progressOf, sortedTaskIds } = require("./store");

function selectRows(store, member, status) {
  const rows = [];
  const ids = sortedTaskIds(store);
  for (let i = 0; i < ids.length; i += 1) {
    const task = store.tasks[ids[i]];
    if (member !== null && task.assignee !== member) {
      continue;
    }
    if (status !== null && task.status !== status) {
      continue;
    }
    rows.push(task);
  }
  return rows;
}

function formatListLine(task) {
  return (
    "LIST " +
    task.id +
    " " +
    task.assignee +
    " " +
    task.status +
    " " +
    String(task.priority) +
    " " +
    String(task.deadline) +
    " " +
    String(progressOf(task))
  );
}

function cmdList(store, args) {
  if (args.length > 2) {
    return "ERR ARG";
  }
  let member = null;
  let status = null;
  if (args.length >= 1) {
    if (args[0].toUpperCase() !== "ALL") {
      member = args[0];
      if (findMember(store, member) === null) {
        return "ERR NOTFOUND";
      }
    }
  }
  if (args.length === 2) {
    status = parser.parseStatus(args[1]);
    if (status === null) {
      return "ERR ARG";
    }
  }
  const rows = selectRows(store, member, status);
  const lines = [];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(formatListLine(rows[i]));
  }
  lines.push("END " + String(rows.length));
  return lines.join("\n");
}

module.exports = { selectRows, formatListLine, cmdList };
