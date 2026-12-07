const { DomainError, basketTotals } = require("./domain");

function createRegistry() {
  const users = new Map();
  const menu = new Map();
  const restaurants = new Map();

  function addUser(user) {
    if (users.has(user.uid)) {
      throw new DomainError("EXISTS");
    }
    users.set(user.uid, user);
    return user;
  }

  function getUser(uid) {
    if (!users.has(uid)) {
      throw new DomainError("NOT_FOUND");
    }
    return users.get(uid);
  }

  function addItem(item) {
    if (menu.has(item.itemId)) {
      throw new DomainError("EXISTS");
    }
    menu.set(item.itemId, item);
    if (!restaurants.has(item.restaurant)) {
      restaurants.set(item.restaurant, []);
    }
    restaurants.get(item.restaurant).push(item.itemId);
    return item;
  }

  function getItem(itemId) {
    if (!menu.has(itemId)) {
      throw new DomainError("NOT_FOUND");
    }
    return menu.get(itemId);
  }

  function basket(user) {
    return basketTotals(user.selections, menu);
  }

  function subscriberCount() {
    return users.size;
  }

  return { users, menu, restaurants, addUser, getUser, addItem, getItem, basket, subscriberCount };
}

module.exports = { createRegistry };
