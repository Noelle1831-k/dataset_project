const VALID_ACTIONS = ["ADD", "UPDATE", "DELETE"];

function cloneRoad(road) {
  return Object.assign({}, road);
}

function recordAction(history, action, road) {
  if (!VALID_ACTIONS.includes(action)) {
    return false;
  }
  history.push({ action, road: cloneRoad(road) });
  return true;
}

function recordAdd(history, road) {
  return recordAction(history, "ADD", road);
}

function recordUpdate(history, old) {
  return recordAction(history, "UPDATE", old);
}

function recordDelete(history, road) {
  return recordAction(history, "DELETE", road);
}

function applyInverse(store, action, road) {
  if (action === "ADD") {
    store.remove(road.id);
    return true;
  }
  if (action === "UPDATE" || action === "DELETE") {
    store.put(cloneRoad(road));
    return true;
  }
  return false;
}

function undo(store, history) {
  if (history.length === 0) {
    return null;
  }
  const entry = history.pop();
  if (!applyInverse(store, entry.action, entry.road)) {
    return null;
  }
  return { action: entry.action, id: entry.road.id };
}

module.exports = { recordAdd, recordUpdate, recordDelete, undo };
