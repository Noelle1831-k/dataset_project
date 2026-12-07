const { GOODS, SEASONS, WEATHERS } = require("./parser");
const { ANIMAL_COST, CROP_GROW, CROP_YIELD } = require("./store");

const GOOD_BASE = [3, 4, 5, 6, 9, 7];
const SEASON_BASIS = [
  [10000, 9000, 11000, 10000, 9500, 10500],
  [9500, 10500, 10000, 9500, 9000, 11000],
  [11000, 10000, 9000, 10500, 10000, 9500],
  [12000, 11500, 10500, 11000, 12000, 10000],
];
const WEATHER_BASIS = [10000, 10000, 9500, 11500];

function weatherData(day) {
  return WEATHERS[day % WEATHERS.length];
}

function marketPrice(farm, good) {
  const weatherIdx = WEATHERS.indexOf(weatherData(farm.day));
  let total = GOOD_BASE[good] * SEASON_BASIS[farm.season][good];
  total = total * WEATHER_BASIS[weatherIdx];
  const price = Math.floor(total / 100000000);
  return price > 0 ? price : 1;
}

function demandBasis(farm, good) {
  return SEASON_BASIS[farm.season][good];
}

function cropValue(farm, crop) {
  return crop.qty * CROP_YIELD[crop.kind] * marketPrice(farm, crop.kind);
}

function stockValue(farm) {
  let total = 0;
  for (let good = 0; good < GOODS.length; good += 1) {
    total += farm.stock[good] * marketPrice(farm, good);
  }
  return total;
}

function animalValue(farm) {
  let total = 0;
  for (const animal of farm.animals) {
    total += ANIMAL_COST[animal.kind] * animal.qty;
  }
  return total;
}

function netWorth(farm) {
  return farm.cash + stockValue(farm) + animalValue(farm);
}

function growthLabel(crop) {
  return crop.age >= CROP_GROW[crop.kind] ? "READY" : "GROWING";
}

function statsText(farm) {
  const stockUnits = farm.stock.reduce((sum, value) => sum + value, 0);
  const animalUnits = farm.animals.reduce((sum, animal) => sum + animal.qty, 0);
  return [
    `STATS day=${farm.day} cash=${farm.cash} energy=${farm.energy} xp=${farm.xp} level=${farm.level()}`,
    `FARM crops=${farm.crops.length} animals=${animalUnits} stock_units=${stockUnits} net_worth=${netWorth(farm)}`,
    `TOTALS harvested=${farm.totalHarvested} sold=${farm.totalSold} earned=${farm.totalEarned}`,
  ];
}

module.exports = {
  GOOD_BASE, SEASON_BASIS, WEATHER_BASIS, weatherData, marketPrice,
  demandBasis, cropValue, stockValue, animalValue, netWorth, growthLabel, statsText,
};
