const { effectiveTime, orderedRoutes } = require("./store");

function matches(route, origin, destination, maxCost) {
  if (route.origin !== origin) {
    return false;
  }
  if (route.destination !== destination) {
    return false;
  }
  if (route.cost > maxCost) {
    return false;
  }
  return true;
}

function select(store, origin, destination, maxCost) {
  const found = [];
  const routes = orderedRoutes(store);
  for (let i = 0; i < routes.length; i += 1) {
    if (matches(routes[i], origin, destination, maxCost)) {
      found.push(routes[i]);
    }
  }
  return found;
}

function render(route) {
  let text = "ROUTE " + route.id + " " + route.origin;
  text += " " + route.destination + " " + route.mode;
  text += " " + String(route.distance) + " " + String(route.duration);
  text += " " + String(route.cost) + " " + String(route.traffic);
  text += " " + String(effectiveTime(route));
  return text;
}

module.exports = { matches, select, render };
