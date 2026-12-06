"use strict";

const MAX_LISTS = 256;
const MAX_ITEMS = 2048;

const db = { lists: [], items: [] };

function reset() {
  db.lists.length = 0;
  db.items.length = 0;
}

function makeItem(itemId, listId, name, category, qty, price, zone, priority, done) {
  return {
    id: itemId,
    list_id: listId,
    name: name,
    category: category,
    qty: qty,
    price: price,
    zone: zone,
    priority: priority,
    done: done,
  };
}

function findList(listId) {
  for (const entry of db.lists) {
    if (entry.id === listId) {
      return entry;
    }
  }
  return null;
}

function findItem(itemId) {
  for (const entry of db.items) {
    if (entry.id === itemId) {
      return entry;
    }
  }
  return null;
}

function listIndex(listId) {
  for (let pos = 0; pos < db.lists.length; pos += 1) {
    if (db.lists[pos].id === listId) {
      return pos;
    }
  }
  return -1;
}

function itemIndex(itemId) {
  for (let pos = 0; pos < db.items.length; pos += 1) {
    if (db.items[pos].id === itemId) {
      return pos;
    }
  }
  return -1;
}

function addList(listId, name, capacity) {
  if (db.lists.length >= MAX_LISTS || findList(listId) !== null) {
    return false;
  }
  db.lists.push({ id: listId, name: name, capacity: capacity });
  return true;
}

function addItem(record) {
  if (db.items.length >= MAX_ITEMS || findItem(record.id) !== null) {
    return false;
  }
  db.items.push(record);
  return true;
}

function removeItem(itemId) {
  const pos = itemIndex(itemId);
  if (pos < 0) {
    return null;
  }
  const removed = db.items[pos];
  db.items.splice(pos, 1);
  return removed;
}

function removeList(listId) {
  const pos = listIndex(listId);
  if (pos < 0) {
    return false;
  }
  db.lists.splice(pos, 1);
  const keep = [];
  for (const entry of db.items) {
    if (entry.list_id !== listId) {
      keep.push(entry);
    }
  }
  db.items.length = 0;
  for (const entry of keep) {
    db.items.push(entry);
  }
  return true;
}

function countInList(listId) {
  let total = 0;
  for (const entry of db.items) {
    if (entry.list_id === listId) {
      total += 1;
    }
  }
  return total;
}

function itemsOfList(listId) {
  const picked = [];
  for (const entry of db.items) {
    if (entry.list_id === listId) {
      picked.push(entry);
    }
  }
  return picked;
}

module.exports = {
  MAX_LISTS,
  MAX_ITEMS,
  db,
  reset,
  makeItem,
  findList,
  findItem,
  listIndex,
  itemIndex,
  addList,
  addItem,
  removeItem,
  removeList,
  countInList,
  itemsOfList,
};
