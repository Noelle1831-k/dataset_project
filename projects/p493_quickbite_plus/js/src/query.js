"use strict";

const { betterMenu, planKit, rankRecommend, stableOrder } = require("./ranking");

function menuLines(store, rid, maxPrice, limit) {
  const pool = [];
  for (const dish of store.dishes) {
    if (dish.rid !== rid) {
      continue;
    }
    if (dish.price > maxPrice) {
      continue;
    }
    pool.push(dish);
  }
  const ranked = stableOrder(pool, betterMenu);
  const rows = [];
  for (let index = 0; index < ranked.length && index < limit; index += 1) {
    const dish = ranked[index];
    rows.push("DISH " + dish.did + " " + dish.rid + " " + dish.name + " " +
      dish.price + " " + dish.score + " " + dish.prep);
  }
  return { rows: rows, count: rows.length };
}

function recommendLines(store, user, k) {
  const ranked = rankRecommend(store, user, store.dishes);
  const rows = [];
  let count = 0;
  for (const entry of ranked) {
    if (count >= k) {
      break;
    }
    const dish = entry.dish;
    rows.push("REC " + dish.did + " " + entry.total + " " + dish.price + " " + dish.score);
    count += 1;
  }
  return { rows: rows, count: rows.length };
}

function kitLines(store, weeks, budget) {
  const plan = planKit(store, weeks, budget);
  const rows = [];
  for (const pick of plan.picks) {
    rows.push("ITEM " + pick.dish.did + " " + pick.qty + " " + pick.lineTotal);
  }
  const tail = "END " + plan.picks.length + " " + plan.spend + " " + plan.scoreSum;
  return { rows: rows, tail: tail };
}

module.exports = { menuLines, recommendLines, kitLines };
