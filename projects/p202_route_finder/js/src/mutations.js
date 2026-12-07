const { recordAdd, recordUpdate, recordDelete } = require("./history");

function cloneRoad(road) {
  return Object.assign({}, road);
}

function addRoad(store, history, road) {
  if (road.a === road.b) {
    return "DOMAIN";
  }
  if (store.get(road.id) !== undefined) {
    return "DUPLICATE";
  }
  if (store.count() >= 2000) {
    return "LIMIT";
  }
  const value = cloneRoad(road);
  store.put(value);
  recordAdd(history, value);
  return null;
}

function updateRoad(store, history, update) {
  const road = store.get(update.id);
  if (road === undefined) {
    return "NOT_FOUND";
  }
  const old = cloneRoad(road);
  road.distance = update.distance;
  road.traffic = update.traffic;
  road.quality = update.quality;
  recordUpdate(history, old);
  return null;
}

function deleteRoad(store, history, roadId) {
  const road = store.get(roadId);
  if (road === undefined) {
    return "NOT_FOUND";
  }
  store.remove(roadId);
  recordDelete(history, road);
  return null;
}

module.exports = { addRoad, updateRoad, deleteRoad };
