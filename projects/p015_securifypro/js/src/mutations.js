function addRecord(store, history, record) {
  if (store.exists(record.id)) {
    return "DUP";
  }
  store.add(record);
  history.record("ADD", record.id, null, Object.assign({}, record));
  return null;
}

function updateRecord(store, history, record) {
  const before = store.get(record.id);
  if (before === null) {
    return "NOENT";
  }
  store.update(record);
  history.record("UPDATE", record.id, Object.assign({}, before), Object.assign({}, record));
  return null;
}

function deleteRecord(store, history, recordId) {
  const before = store.get(recordId);
  if (before === null) {
    return "NOENT";
  }
  store.remove(recordId);
  history.record("DELETE", recordId, Object.assign({}, before), null);
  return null;
}

function undoLast(store, history) {
  const snapshot = history.pop();
  if (snapshot === null) {
    return "EMPTY";
  }
  if (snapshot.kind === "ADD") {
    store.remove(snapshot.id);
  } else if (snapshot.kind === "UPDATE") {
    store.update(snapshot.before);
  } else if (snapshot.kind === "DELETE") {
    store.add(snapshot.before);
  }
  return snapshot.kind;
}

function churn(store, history, additions, deletions) {
  let changed = 0;
  for (const record of additions) {
    if (addRecord(store, history, record) === null) {
      changed += 1;
    }
  }
  for (const recordId of deletions) {
    if (deleteRecord(store, history, recordId) === null) {
      changed += 1;
    }
  }
  return changed;
}

module.exports = { addRecord, updateRecord, deleteRecord, undoLast, churn };
