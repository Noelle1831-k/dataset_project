const MAX_ROUTES = 1024;
const MAX_HISTORY = 1024;

function createStore() {
  return { routes: [] };
}

function findRoute(store, routeId) {
  for (let i = 0; i < store.routes.length; i += 1) {
    if (store.routes[i].id === routeId) {
      return store.routes[i];
    }
  }
  return undefined;
}

function addRoute(store, route) {
  if (store.routes.length >= MAX_ROUTES) {
    return "ERR FULL";
  }
  if (findRoute(store, route.id) !== undefined) {
    return "ERR DUP_ID";
  }
  store.routes.push(copyRoute(route));
  return "OK";
}

function removeRoute(store, routeId) {
  for (let i = 0; i < store.routes.length; i += 1) {
    if (store.routes[i].id === routeId) {
      const removed = store.routes[i];
      store.routes.splice(i, 1);
      return removed;
    }
  }
  return undefined;
}

function routeCount(store) {
  let total = 0;
  for (let i = 0; i < store.routes.length; i += 1) {
    total += 1;
  }
  return total;
}

function orderedRoutes(store) {
  const items = store.routes.slice();
  items.sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  return items;
}

function effectiveTime(route) {
  const extra = Math.floor((route.duration * route.traffic) / 100);
  return route.duration + extra;
}

function copyRoute(route) {
  return {
    id: route.id,
    origin: route.origin,
    destination: route.destination,
    mode: route.mode,
    distance: route.distance,
    duration: route.duration,
    cost: route.cost,
    traffic: route.traffic,
  };
}

module.exports = { MAX_ROUTES, MAX_HISTORY, createStore, findRoute, addRoute, removeRoute, routeCount, orderedRoutes, effectiveTime, copyRoute };
