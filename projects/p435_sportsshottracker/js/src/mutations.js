const { makeShot } = require("./store");

function addShot(store, history, values) {
  if (store.find(values.id) !== null) {
    return "DUP_ID";
  }
  const shot = makeShot(values, store.nextSequence());
  if (!store.insert(shot)) {
    return "FULL";
  }
  history.record("ADD", shot.id, null);
  return null;
}

function updateShot(store, history, values) {
  const current = store.find(values.id);
  if (current === null) {
    return "NOT_FOUND";
  }
  const previous = { ...current };
  current.player = values.player;
  current.type = values.type;
  current.distance = values.distance;
  current.made = values.made;
  history.record("UPDATE", current.id, previous);
  return null;
}

function deleteShot(store, history, ident) {
  const current = store.find(ident);
  if (current === null) {
    return "NOT_FOUND";
  }
  const previous = { ...current };
  store.remove(ident);
  history.record("DEL", ident, previous);
  return null;
}

module.exports = { addShot, updateShot, deleteShot };
