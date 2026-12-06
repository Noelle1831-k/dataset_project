function newStore() {
  return { items: new Map(), seq: 0 };
}

function makeItem(aid, topic, cat, score, sent, views, seq) {
  return {
    id: aid,
    topic: topic,
    cat: cat,
    score: score,
    sent: sent,
    views: views,
    seq: seq,
  };
}

function copyItem(item) {
  if (item === undefined || item === null) {
    return null;
  }
  return {
    id: item.id,
    topic: item.topic,
    cat: item.cat,
    score: item.score,
    sent: item.sent,
    views: item.views,
    seq: item.seq,
  };
}

function storeGet(store, aid) {
  const item = store.items.get(aid);
  if (item === undefined) {
    return null;
  }
  return item;
}

function storeHas(store, aid) {
  return store.items.has(aid);
}

function storePut(store, item) {
  store.seq = store.seq + 1;
  item.seq = store.seq;
  store.items.set(item.id, item);
  return item;
}

function storeRemove(store, aid) {
  if (!store.items.has(aid)) {
    return null;
  }
  const removed = store.items.get(aid);
  store.items.delete(aid);
  return removed;
}

function storeRestore(store, item) {
  if (item === undefined || item === null) {
    return null;
  }
  const restored = copyItem(item);
  store.items.set(restored.id, restored);
  return restored;
}

function allItems(store) {
  const out = [];
  for (const item of store.items.values()) {
    out.push(item);
  }
  return out;
}

function storeSize(store) {
  return store.items.size;
}

function totalViews(store) {
  let acc = 0;
  const rows = allItems(store);
  for (let idx = 0; idx < rows.length; idx += 1) {
    acc = acc + rows[idx].views;
  }
  return acc;
}

module.exports = {
  newStore,
  makeItem,
  copyItem,
  storeGet,
  storeHas,
  storePut,
  storeRemove,
  storeRestore,
  allItems,
  storeSize,
  totalViews,
};
