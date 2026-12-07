const { cropValue, marketPrice } = require("./analytics");
const { CROPS, GOODS } = require("./parser");

function sortCrops(items) {
  return items.slice().sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    return left.id - right.id;
  });
}

function sortGoods(items) {
  return items.slice().sort((left, right) => {
    if (left.value !== right.value) {
      return right.value - left.value;
    }
    if (left.name < right.name) {
      return -1;
    }
    if (left.name > right.name) {
      return 1;
    }
    return 0;
  });
}

function bestCrop(farm) {
  if (farm.crops.length === 0) {
    return null;
  }
  let choice = null;
  let choiceValue = -1;
  for (const crop of farm.crops) {
    const value = cropValue(farm, crop);
    if (value > choiceValue) {
      choice = crop;
      choiceValue = value;
    } else if (value === choiceValue && crop.id < choice.id) {
      choice = crop;
    }
  }
  return { crop: choice, value: choiceValue };
}

function topGood(farm) {
  let choice = -1;
  let choiceValue = -1;
  for (let good = 0; good < GOODS.length; good += 1) {
    const value = farm.stock[good] * marketPrice(farm, good);
    if (value > choiceValue) {
      choice = good;
      choiceValue = value;
    } else if (value === choiceValue && choice >= 0 && GOODS[good] < GOODS[choice]) {
      choice = good;
    }
  }
  if (choice < 0 || farm.stock[choice] <= 0) {
    return null;
  }
  return { good: choice, qty: farm.stock[choice], value: choiceValue };
}

function rankLines(farm) {
  const lines = [];
  const best = bestCrop(farm);
  if (best === null) {
    lines.push("BEST CROP NONE");
  } else {
    lines.push(`BEST CROP kind=${CROPS[best.crop.kind]} id=${best.crop.id} value=${best.value}`);
  }
  const top = topGood(farm);
  if (top === null) {
    lines.push("BEST GOOD NONE");
  } else {
    lines.push(`BEST GOOD name=${GOODS[top.good]} qty=${top.qty} value=${top.value}`);
  }
  return lines;
}

module.exports = { sortCrops, sortGoods, bestCrop, topGood, rankLines };
