"use strict";

const WORLD = [
  [1, "Greenfields", 40, 25, 120],
  [2, "Riverwatch", 70, 40, 200],
  [3, "Iron_Hills", 110, 60, 320],
  [4, "Sun_Coast", 150, 85, 450],
  [5, "Frost_Pass", 200, 110, 600],
  [6, "Ember_Plain", 260, 140, 800],
  [7, "Crownlands", 340, 190, 1100],
  [8, "Ashen_Throne", 430, 250, 1500],
];

const BUILDING_COSTS = {
  farm: [20, 40, 0],
  market: [30, 60, 0],
  lumber: [50, 20, 0],
  barracks: [50, 70, 0],
};
const UNIT_COSTS = { infantry: [15, 10], archer: [25, 15], cavalry: [40, 25] };
const UNIT_POWER = { infantry: 3, archer: 5, cavalry: 8 };
const BUILDING_FIELD = { farm: "farm", market: "market", lumber: "lumber", barracks: "barracks" };
const UNIT_FIELD = { infantry: "inf", archer: "arc", cavalry: "cav" };
const DEVELOP_KINDS = ["farm", "market", "lumber", "barracks", "infantry", "archer", "cavalry"];
const SORT_KEYS = ["def", "income", "loot", "id"];
const RESOURCE_MAX = 1000000;

function createState() {
  return {
    inited: false, turn: 0, gold: 0, food: 0, wood: 0, pop: 0, land: 0,
    owned: [], farm: 0, market: 0, lumber: 0, barracks: 0,
    inf: 0, arc: 0, cav: 0, wins: 0, losses: 0, marches: 0,
    develops: 0, steps: 0, undos: 0,
  };
}

function newState(gold, food, wood, pop, land) {
  const state = createState();
  state.inited = true;
  state.turn = 1;
  state.gold = gold;
  state.food = food;
  state.wood = wood;
  state.pop = pop;
  state.land = land;
  return state;
}

function cloneState(state) {
  return { ...state, owned: state.owned.slice() };
}

function troopTotal(state) {
  return state.inf + state.arc + state.cav;
}

function armyCapacity(state) {
  return 50 + state.land * 10 + state.barracks * 20;
}

function provinceOf(tid) {
  for (const row of WORLD) {
    if (row[0] === tid) return row;
  }
  return null;
}

function scoreOf(state) {
  return state.gold + state.food + state.wood + 2 * state.pop + 25 * state.land
    + 4 * troopTotal(state) + 250 * state.owned.length
    + 20 * state.farm + 25 * state.market + 15 * state.lumber
    + 40 * state.barracks;
}

module.exports = {
  WORLD, BUILDING_COSTS, UNIT_COSTS, UNIT_POWER, BUILDING_FIELD, UNIT_FIELD,
  DEVELOP_KINDS, SORT_KEYS, RESOURCE_MAX, createState, newState, cloneState,
  troopTotal, armyCapacity, provinceOf, scoreOf,
};
