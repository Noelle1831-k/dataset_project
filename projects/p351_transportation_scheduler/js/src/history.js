const { addRoute, copyRoute, findRoute, removeRoute } = require("./store");

function createHistory() {
  return { ops: [] };
}

function push(history, kind, route) {
  history.ops.push({ kind, route: copyRoute(route) });
}

function undo(history, store) {
  if (history.ops.length === 0) {
    return "ERR EMPTY_HISTORY";
  }
  const op = history.ops.pop();
  const kind = op.kind;
  const route = op.route;
  if (kind === "ADD") {
    removeRoute(store, route.id);
  } else if (kind === "UPDATE") {
    const current = findRoute(store, route.id);
    if (current !== undefined) {
      current.duration = route.duration;
      current.cost = route.cost;
      current.traffic = route.traffic;
    }
  } else {
    addRoute(store, route);
  }
  return "OK UNDO " + kind + " " + route.id;
}

module.exports = { createHistory, push, undo };
