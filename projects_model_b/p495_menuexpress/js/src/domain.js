// Domain entities, status policy constants, and exact quote arithmetic.
const STATUSES = ["DRAFT", "SCHEDULED", "CONFIRMED", "CANCELLED"];
const MODES = ["delivery", "pickup"];
const SORTS = ["total", "eta", "id"];

function makeRestaurant(rid, name, feeCents, minCents, etaMin) {
  return { rid, name, feeCents, minCents, etaMin };
}

function makeDish(did, rid, name, priceCents, prepMin) {
  return { did, rid, name, priceCents, prepMin };
}

function makeMenu(mid, rid, dishIds, mode, quote) {
  return {
    mid,
    rid,
    dishIds: dishIds.slice(),
    mode,
    subtotalCents: quote.subtotal,
    feeCents: quote.fee,
    totalCents: quote.total,
    etaMin: quote.eta,
    status: "DRAFT",
    slot: -1,
  };
}

function cloneMenu(menu) {
  return {
    mid: menu.mid,
    rid: menu.rid,
    dishIds: menu.dishIds.slice(),
    mode: menu.mode,
    subtotalCents: menu.subtotalCents,
    feeCents: menu.feeCents,
    totalCents: menu.totalCents,
    etaMin: menu.etaMin,
    status: menu.status,
    slot: menu.slot,
  };
}

function quoteBuild(restaurant, dishes, mode) {
  const subtotal = dishes.reduce((total, dish) => total + dish.priceCents, 0);
  const fee = mode === "pickup" ? 0 : restaurant.feeCents;
  const travel = mode === "delivery" ? 10 : 0;
  const maxPrep = Math.max(...dishes.map((dish) => dish.prepMin));
  const eta = restaurant.etaMin + maxPrep + travel;
  return { subtotal, fee, total: subtotal + fee, eta };
}

function transitionAllowed(current, target) {
  if (target === "SCHEDULED") {
    return current === "DRAFT";
  }
  if (target === "CONFIRMED") {
    return current === "SCHEDULED";
  }
  if (target === "CANCELLED") {
    return ["DRAFT", "SCHEDULED", "CONFIRMED"].includes(current);
  }
  return false;
}

function isStatus(value) {
  return STATUSES.includes(value);
}

module.exports = {
  STATUSES, MODES, SORTS, makeRestaurant, makeDish, makeMenu,
  cloneMenu, quoteBuild, transitionAllowed, isStatus,
};
