const { cropValue, demandBasis, growthLabel, marketPrice } = require("./analytics");
const { ANIMALS, CROPS, GOODS } = require("./parser");
const { sortCrops, sortGoods } = require("./ranking");
const { ANIMAL_INTERVAL, ANIMAL_MATURE, ANIMAL_PRODUCT, CROP_GROW } = require("./store");

function queryCrops(farm, mode) {
  const items = [];
  for (const crop of farm.crops) {
    const status = growthLabel(crop);
    if (mode && mode !== status) {
      continue;
    }
    items.push({
      id: crop.id, kind: crop.kind, qty: crop.qty, age: crop.age,
      grow: CROP_GROW[crop.kind], value: cropValue(farm, crop), status,
    });
  }
  if (items.length === 0) {
    return ["CROPS EMPTY"];
  }
  return sortCrops(items).map((item) => (
    `CROP id=${item.id} kind=${CROPS[item.kind]} qty=${item.qty} age=${item.age} grow=${item.grow} value=${item.value} status=${item.status}`
  ));
}

function queryAnimals(farm, mode) {
  const items = [];
  for (const animal of farm.animals) {
    const kind = animal.kind;
    const status = animal.age >= ANIMAL_MATURE[kind] ? "PRODUCING" : "YOUNG";
    if (mode && mode !== status) {
      continue;
    }
    items.push({
      id: animal.id, kind, qty: animal.qty, age: animal.age, status,
    });
  }
  if (items.length === 0) {
    return ["ANIMALS EMPTY"];
  }
  items.sort((left, right) => left.id - right.id);
  return items.map((item) => (
    `ANIMAL id=${item.id} kind=${ANIMALS[item.kind]} qty=${item.qty} age=${item.age} mature=${ANIMAL_MATURE[item.kind]} interval=${ANIMAL_INTERVAL[item.kind]} product=${GOODS[ANIMAL_PRODUCT[item.kind]]} status=${item.status}`
  ));
}

function queryInventory(farm) {
  const items = [];
  for (let good = 0; good < GOODS.length; good += 1) {
    const qty = farm.stock[good];
    if (qty > 0) {
      const price = marketPrice(farm, good);
      items.push({ name: GOODS[good], qty, price, value: qty * price });
    }
  }
  if (items.length === 0) {
    return ["INVENTORY EMPTY"];
  }
  return sortGoods(items).map((item) => (
    `GOOD name=${item.name} qty=${item.qty} price=${item.price} value=${item.value}`
  ));
}

function queryMarket(farm) {
  const lines = [];
  for (let good = 0; good < GOODS.length; good += 1) {
    lines.push(`MARKET ${GOODS[good]} price=${marketPrice(farm, good)} demand=${demandBasis(farm, good)}`);
  }
  return lines;
}

module.exports = { queryCrops, queryAnimals, queryInventory, queryMarket };
