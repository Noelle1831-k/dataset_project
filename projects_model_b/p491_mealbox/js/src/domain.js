const CODE_RE = /^[A-Z0-9]{1,10}$/;
const INT_RE = /^-?[0-9]+$/;

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

const PLANS = ["BASIC", "PLUS", "FAMILY"];
const PLAN_CAPACITY = { BASIC: 2, PLUS: 4, FAMILY: 6 };
const PLAN_BUDGET = { BASIC: 6000, PLUS: 12000, FAMILY: 18000 };
const PLAN_FEE = { BASIC: 499, PLUS: 299, FAMILY: 0 };
const STATUS_ACTIVE = "ACTIVE";

function createItem(itemId, restaurant, price, prep, slots) {
  return { itemId, restaurant, price, prep, slots };
}

function createSubscriber(uid, plan, zipcode) {
  return {
    uid,
    plan,
    zipcode,
    version: 1,
    day: -1,
    window: -1,
    status: STATUS_ACTIVE,
    selections: new Map(),
  };
}

function planCapacity(plan) {
  return PLAN_CAPACITY[plan];
}

function planBudget(plan) {
  return PLAN_BUDGET[plan];
}

function deliveryFee(plan) {
  return PLAN_FEE[plan];
}

function basketTotals(selections, menu) {
  let meals = 0;
  let subtotal = 0;
  for (const [itemId, qty] of selections.entries()) {
    const item = menu.get(itemId);
    if (item !== undefined) {
      meals += qty;
      subtotal += item.price * qty;
    }
  }
  return { meals, subtotal };
}

module.exports = {
  DomainError,
  PLANS,
  createItem,
  createSubscriber,
  planCapacity,
  planBudget,
  deliveryFee,
  basketTotals,
};
