const { marketPrice } = require("./analytics");
const { ANIMALS, CROPS, GOODS, SEASONS, WEATHERS } = require("./parser");
const {
  ANIMAL_COST, ANIMAL_INTERVAL, ANIMAL_MATURE, ANIMAL_PRODUCT, ANIMAL_RATE,
  CROP_COST, CROP_GROW, CROP_YIELD, MAX_ENERGY,
} = require("./store");

function plant(farm, kind, qty) {
  if (qty <= 0) {
    return { ok: false, message: "ERR ARGS" };
  }
  if (!farm.cropCapacity()) {
    return { ok: false, message: "ERR CAPACITY" };
  }
  const cost = CROP_COST[kind] * qty;
  if (farm.cash < cost) {
    return { ok: false, message: "ERR CASH" };
  }
  if (farm.energy < qty) {
    return { ok: false, message: "ERR ENERGY" };
  }
  farm.cash -= cost;
  farm.energy -= qty;
  const crop = { id: farm.nextCropId, kind, qty, age: 0 };
  farm.nextCropId += 1;
  farm.crops.push(crop);
  const message = `OK PLANT id=${crop.id} kind=${CROPS[kind]} qty=${qty} age=0`;
  return { ok: true, message };
}

function step(farm, days) {
  if (days <= 0 || days > 60) {
    return { ok: false, message: "ERR ARGS" };
  }
  const produced = [0, 0, 0];
  for (let d = 0; d < days; d += 1) {
    farm.day += 1;
    farm.energy = Math.min(MAX_ENERGY, farm.energy + 3);
    if (farm.day % 30 === 0) {
      farm.season = (farm.season + 1) % 4;
    }
    const weatherIdx = farm.day % WEATHERS.length;
    let growth = 0;
    if (weatherIdx === 0 || weatherIdx === 1) {
      growth = 1;
    } else if (weatherIdx === 2) {
      growth = 2;
    }
    for (const crop of farm.crops) {
      crop.age = Math.min(CROP_GROW[crop.kind], crop.age + growth);
    }
    for (const animal of farm.animals) {
      animal.age += 1;
      const kind = animal.kind;
      if (animal.age >= ANIMAL_MATURE[kind] && animal.age % ANIMAL_INTERVAL[kind] === 0) {
        const units = ANIMAL_RATE[kind] * animal.qty;
        const good = ANIMAL_PRODUCT[kind];
        farm.stock[good] += units;
        produced[good - 3] += units;
      }
    }
  }
  let matured = 0;
  for (const crop of farm.crops) {
    if (crop.age >= CROP_GROW[crop.kind]) {
      matured += 1;
    }
  }
  const weather = WEATHERS[farm.day % WEATHERS.length];
  const message = [
    `OK STEP days=${days} day=${farm.day} weather=${weather} season=${SEASONS[farm.season]}`,
    `GROWTH crops=${farm.crops.length} matured=${matured}`,
    `PRODUCE EGG=${produced[0]} MILK=${produced[1]} WOOL=${produced[2]}`,
  ].join("\n");
  return { ok: true, message };
}

function harvest(farm, cropId) {
  let found = -1;
  for (let i = 0; i < farm.crops.length; i += 1) {
    if (farm.crops[i].id === cropId) {
      found = i;
      break;
    }
  }
  if (found < 0) {
    return { ok: false, message: "ERR NOT_FOUND" };
  }
  const crop = farm.crops[found];
  if (crop.age < CROP_GROW[crop.kind]) {
    return { ok: false, message: "ERR NOT_READY" };
  }
  const units = crop.qty * CROP_YIELD[crop.kind];
  farm.stock[crop.kind] += units;
  farm.totalHarvested += units;
  const gain = crop.qty * 2;
  farm.xp += gain;
  farm.crops.splice(found, 1);
  const message = `OK HARVEST id=${cropId} ${GOODS[crop.kind]}=${units} xp=${gain}`;
  return { ok: true, message };
}

function buy(farm, kind, qty) {
  if (qty <= 0) {
    return { ok: false, message: "ERR ARGS" };
  }
  if (!farm.animalCapacity()) {
    return { ok: false, message: "ERR CAPACITY" };
  }
  const cost = ANIMAL_COST[kind] * qty;
  if (farm.cash < cost) {
    return { ok: false, message: "ERR CASH" };
  }
  farm.cash -= cost;
  const animal = { id: farm.nextAnimalId, kind, qty, age: 0 };
  farm.nextAnimalId += 1;
  farm.animals.push(animal);
  const message = `OK BUY id=${animal.id} kind=${ANIMALS[kind]} qty=${qty}`;
  return { ok: true, message };
}

function sell(farm, good, qty) {
  if (qty <= 0) {
    return { ok: false, message: "ERR ARGS" };
  }
  if (farm.stock[good] < qty) {
    return { ok: false, message: "ERR STOCK" };
  }
  const unit = marketPrice(farm, good);
  const total = unit * qty;
  farm.stock[good] -= qty;
  farm.cash += total;
  farm.totalSold += qty;
  farm.totalEarned += total;
  farm.xp += Math.floor(total / 10);
  const message = `OK SELL ${GOODS[good]} qty=${qty} price=${unit} total=${total} cash=${farm.cash}`;
  return { ok: true, message };
}

module.exports = { plant, step, harvest, buy, sell };
