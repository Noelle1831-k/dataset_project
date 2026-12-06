"use strict";

const MAX_REST = 48;
const MAX_DISH = 128;
const MAX_MENU = 32;
const MAX_LINE = 24;
const MAX_QTY = 99;

function newState() {
  return { rest: [], dish: [], menu: [] };
}

function findRest(st, rid) {
  for (let i = 0; i < st.rest.length; i += 1) {
    if (st.rest[i].id === rid) {
      return st.rest[i];
    }
  }
  return null;
}

function findDish(st, did) {
  for (let i = 0; i < st.dish.length; i += 1) {
    if (st.dish[i].id === did) {
      return st.dish[i];
    }
  }
  return null;
}

function findMenu(st, mid) {
  for (let i = 0; i < st.menu.length; i += 1) {
    if (st.menu[i].id === mid) {
      return st.menu[i];
    }
  }
  return null;
}

function findLine(menu, did) {
  for (let i = 0; i < menu.lines.length; i += 1) {
    if (menu.lines[i].did === did) {
      return menu.lines[i];
    }
  }
  return null;
}

function menuItems(menu) {
  let total = 0;
  for (let i = 0; i < menu.lines.length; i += 1) {
    total += menu.lines[i].qty;
  }
  return total;
}

function menuSubtotal(st, menu) {
  let total = 0;
  for (let i = 0; i < menu.lines.length; i += 1) {
    const dish = findDish(st, menu.lines[i].did);
    if (dish !== null) {
      total += dish.price * menu.lines[i].qty;
    }
  }
  return total;
}

function dishCountOf(st, rid) {
  let total = 0;
  for (let i = 0; i < st.dish.length; i += 1) {
    if (st.dish[i].rid === rid) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  MAX_REST, MAX_DISH, MAX_MENU, MAX_LINE, MAX_QTY,
  newState, findRest, findDish, findMenu, findLine,
  menuItems, menuSubtotal, dishCountOf,
};
