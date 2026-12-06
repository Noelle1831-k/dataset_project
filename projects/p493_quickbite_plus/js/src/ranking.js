"use strict";

const AFFINITY_POINTS = 400;
const QUALITY_FACTOR = 10;
const WALLET_POINTS = 300;
const WALLET_PENALTY_DIV = 100;
const SPEED_POINTS = 200;
const SPEED_DIV = 5;

function walletPoints(price, budget) {
  if (price <= budget) {
    return WALLET_POINTS;
  }
  const over = price - budget;
  const penalty = Math.floor((over * 3) / WALLET_PENALTY_DIV);
  const points = WALLET_POINTS - penalty;
  if (points < 0) {
    return 0;
  }
  return points;
}

function speedPoints(prep) {
  const points = SPEED_POINTS - Math.floor(prep / SPEED_DIV);
  if (points < 0) {
    return 0;
  }
  return points;
}

function cuisineOf(store, dish) {
  const house = store.restaurant(dish.rid);
  if (house === null) {
    return "";
  }
  return house.cuisine;
}

function recommendScore(store, user, dish) {
  const affinity = cuisineOf(store, dish) === user.cuisine ? AFFINITY_POINTS : 0;
  const quality = dish.score * QUALITY_FACTOR;
  const wallet = walletPoints(dish.price, user.budget);
  const speed = speedPoints(dish.prep);
  return affinity + quality + wallet + speed;
}

function betterMenu(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  if (left.price !== right.price) {
    return left.price < right.price;
  }
  return left.did < right.did;
}

function betterKit(left, right) {
  if (left.score !== right.score) {
    return left.score > right.score;
  }
  if (left.prep !== right.prep) {
    return left.prep < right.prep;
  }
  return left.did < right.did;
}

function betterRecommend(left, right) {
  if (left.total !== right.total) {
    return left.total > right.total;
  }
  if (left.dish.score !== right.dish.score) {
    return left.dish.score > right.dish.score;
  }
  if (left.dish.price !== right.dish.price) {
    return left.dish.price < right.dish.price;
  }
  return left.dish.did < right.dish.did;
}

function stableOrder(items, better) {
  const result = items.slice();
  let index = 1;
  while (index < result.length) {
    const current = result[index];
    let scan = index - 1;
    while (scan >= 0 && better(current, result[scan])) {
      result[scan + 1] = result[scan];
      scan -= 1;
    }
    result[scan + 1] = current;
    index += 1;
  }
  return result;
}

function rankRecommend(store, user, dishes) {
  const rows = [];
  for (const dish of dishes) {
    rows.push({ dish: dish, total: recommendScore(store, user, dish) });
  }
  return stableOrder(rows, betterRecommend);
}

function planKit(store, weeks, budget) {
  const candidates = stableOrder(store.dishes, betterKit);
  const picks = [];
  let spend = 0;
  let scoreSum = 0;
  const limit = weeks * 4;
  let cursor = 0;
  while (cursor < candidates.length) {
    if (picks.length >= limit) {
      break;
    }
    const dish = candidates[cursor];
    cursor += 1;
    const lineTotal = dish.price * weeks;
    if (spend + lineTotal > budget) {
      continue;
    }
    picks.push({ dish: dish, qty: weeks, lineTotal: lineTotal });
    spend += lineTotal;
    scoreSum += dish.score * weeks;
  }
  return { picks: picks, spend: spend, scoreSum: scoreSum };
}

module.exports = {
  walletPoints,
  speedPoints,
  cuisineOf,
  recommendScore,
  betterMenu,
  betterKit,
  betterRecommend,
  stableOrder,
  rankRecommend,
  planKit
};
