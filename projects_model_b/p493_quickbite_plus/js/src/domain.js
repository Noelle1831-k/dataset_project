"use strict";

const lexer = require("./lexer");

const MIN_PRICE = 0;
const MAX_PRICE = 200000;
const MIN_RATING = 0;
const MAX_RATING = 10000;
const MIN_PREP = 1;
const MAX_PREP = 180;
const MAX_COUNT = 12;
const DELIVERY_FEE = 499;
const PREMIUM_RATING = 9000;
const PREMIUM_PRICE = 1500;
const DISH_FIELDS = ["id", "restaurant", "price", "rating", "prep", "cuisine", "diet"];

function makeDish(dishId, restaurant, price, rating, prep, cuisine, diet, active = 1) {
  return { id: dishId, restaurant, price, rating, prep, cuisine, diet, active };
}

function cloneDish(dish) {
  return makeDish(dish.id, dish.restaurant, dish.price, dish.rating, dish.prep,
    dish.cuisine, dish.diet, dish.active);
}

function valueOfDish(dish) {
  return Math.floor((dish.rating * 100000) / (dish.price + 250 * dish.prep + 1));
}

function renderDish(dish, rank = -1) {
  const prefix = rank >= 0 ? `RESULT rank=${rank} ` : "";
  return `${prefix}id=${dish.id} restaurant=${dish.restaurant} price=${dish.price} ` +
    `rating=${dish.rating} prep=${dish.prep} cuisine=${dish.cuisine} diet=${dish.diet} ` +
    `active=${dish.active} value=${valueOfDish(dish)}`;
}

function buildDish(pairs) {
  if (!lexer.requireKeys(pairs, DISH_FIELDS)) return null;
  const dishId = lexer.decodeToken(pairs.id, 1, 16);
  const restaurant = lexer.decodeToken(pairs.restaurant, 1, 20);
  const cuisine = lexer.decodeToken(pairs.cuisine, 1, 20);
  const diet = lexer.decodeToken(pairs.diet, 1, 20);
  const price = lexer.decodeInt(pairs.price, MIN_PRICE, MAX_PRICE);
  const rating = lexer.decodeInt(pairs.rating, MIN_RATING, MAX_RATING);
  const prep = lexer.decodeInt(pairs.prep, MIN_PREP, MAX_PREP);
  if ([dishId, restaurant, cuisine, diet, price, rating, prep].some((item) => item === null)) {
    return null;
  }
  return makeDish(dishId, restaurant, price, rating, prep, cuisine, diet, 1);
}

function makePlan(user, items, spend, fee, mode, value) {
  const plan = { user, items: items.slice(), spend, fee, mode, value, total: spend + fee };
  return plan;
}

function clonePlan(plan) {
  return makePlan(plan.user, plan.items, plan.spend, plan.fee, plan.mode, plan.value);
}

function isPremium(dish) {
  return dish.active === 1 && dish.rating >= PREMIUM_RATING && dish.price <= PREMIUM_PRICE;
}

module.exports = {
  MIN_PRICE, MAX_PRICE, MIN_RATING, MAX_RATING, MIN_PREP, MAX_PREP,
  MAX_COUNT, DELIVERY_FEE, PREMIUM_RATING, PREMIUM_PRICE, DISH_FIELDS,
  makeDish, cloneDish, valueOfDish, renderDish, buildDish, makePlan, clonePlan, isPremium,
};
