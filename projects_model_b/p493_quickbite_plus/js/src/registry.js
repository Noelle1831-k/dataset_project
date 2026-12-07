"use strict";

const domain = require("./domain");

function compareIds(left, right) {
  if (left.id < right.id) return -1;
  if (left.id > right.id) return 1;
  return 0;
}

function createRegistry() {
  const dishes = new Map();
  const plans = new Map();
  let commands = 0;
  let mutations = 0;

  function orderedDishes() {
    return Array.from(dishes.values()).sort(compareIds);
  }

  function orderedPlans() {
    return Array.from(plans.values()).sort((left, right) =>
      left.user < right.user ? -1 : (left.user > right.user ? 1 : 0));
  }

  return {
    add(dish) {
      if (dishes.has(dish.id)) return false;
      dishes.set(dish.id, dish);
      mutations += 1;
      return true;
    },
    get(dishId) {
      return dishes.get(dishId) || null;
    },
    remove(dishId) {
      const dish = dishes.get(dishId) || null;
      if (dish !== null) {
        dishes.delete(dishId);
        mutations += 1;
      }
      return dish;
    },
    setPlan(plan) {
      plans.set(plan.user, plan);
      mutations += 1;
    },
    activeDishes() {
      return orderedDishes().filter((dish) => dish.active === 1);
    },
    orderedDishes,
    dishCount() {
      return dishes.size;
    },
    planCount() {
      return plans.size;
    },
    noteCommand() {
      commands += 1;
    },
    noteMutation() {
      mutations += 1;
    },
    commandCount() {
      return commands;
    },
    mutationCount() {
      return mutations;
    },
    capture() {
      return {
        dishes: orderedDishes().map(domain.cloneDish),
        plans: orderedPlans().map(domain.clonePlan),
      };
    },
    restore(snapshot) {
      dishes.clear();
      plans.clear();
      snapshot.dishes.forEach((dish) => dishes.set(dish.id, domain.cloneDish(dish)));
      snapshot.plans.forEach((plan) => plans.set(plan.user, domain.clonePlan(plan)));
    },
  };
}

function cuisineCounts(dishes) {
  const counts = {};
  dishes.forEach((dish) => {
    counts[dish.cuisine] = (counts[dish.cuisine] || 0) + 1;
  });
  return counts;
}

module.exports = { createRegistry, cuisineCounts };
