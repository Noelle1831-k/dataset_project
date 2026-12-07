const { push } = require("./history");
const { MAX_HISTORY, addRoute: insertRoute, copyRoute, findRoute, removeRoute } = require("./store");

function addRoute(store, history, route) {
  if (history.ops.length >= MAX_HISTORY) {
    return "ERR FULL_HISTORY";
  }
  const status = insertRoute(store, route);
  if (status !== "OK") {
    return status;
  }
  push(history, "ADD", copyRoute(route));
  return "OK";
}

function updateRoute(store, history, routeId, duration, cost, traffic) {
  const current = findRoute(store, routeId);
  if (current === undefined) {
    return "ERR NOT_FOUND";
  }
  if (history.ops.length >= MAX_HISTORY) {
    return "ERR FULL_HISTORY";
  }
  push(history, "UPDATE", copyRoute(current));
  current.duration = duration;
  current.cost = cost;
  current.traffic = traffic;
  return "OK";
}

function deleteRoute(store, history, routeId) {
  const current = findRoute(store, routeId);
  if (current === undefined) {
    return "ERR NOT_FOUND";
  }
  if (history.ops.length >= MAX_HISTORY) {
    return "ERR FULL_HISTORY";
  }
  push(history, "DEL", copyRoute(current));
  removeRoute(store, routeId);
  return "OK";
}

module.exports = { addRoute, updateRoute, deleteRoute };
