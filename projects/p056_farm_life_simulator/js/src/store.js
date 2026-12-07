const CROP_COST = [2, 3, 5];
const CROP_GROW = [3, 4, 5];
const CROP_YIELD = [4, 5, 8];
const ANIMAL_COST = [8, 20, 15];
const ANIMAL_MATURE = [2, 3, 4];
const ANIMAL_INTERVAL = [2, 3, 4];
const ANIMAL_RATE = [1, 2, 1];
const ANIMAL_PRODUCT = [3, 4, 5];
const MAX_CROPS = 200;
const MAX_ANIMALS = 100;
const MAX_ENERGY = 200;

class Farm {
  constructor(cash, energy, season) {
    this.cash = cash;
    this.energy = energy;
    this.day = 0;
    this.season = season;
    this.xp = 0;
    this.crops = [];
    this.animals = [];
    this.stock = [0, 0, 0, 0, 0, 0];
    this.nextCropId = 1;
    this.nextAnimalId = 1;
    this.totalHarvested = 0;
    this.totalSold = 0;
    this.totalEarned = 0;
  }

  snapshot() {
    return {
      cash: this.cash,
      energy: this.energy,
      day: this.day,
      season: this.season,
      xp: this.xp,
      crops: this.crops.map((crop) => ({ ...crop })),
      animals: this.animals.map((animal) => ({ ...animal })),
      stock: this.stock.slice(),
      nextCropId: this.nextCropId,
      nextAnimalId: this.nextAnimalId,
      totalHarvested: this.totalHarvested,
      totalSold: this.totalSold,
      totalEarned: this.totalEarned,
    };
  }

  restore(state) {
    this.cash = state.cash;
    this.energy = state.energy;
    this.day = state.day;
    this.season = state.season;
    this.xp = state.xp;
    this.crops = state.crops.map((crop) => ({ ...crop }));
    this.animals = state.animals.map((animal) => ({ ...animal }));
    this.stock = state.stock.slice();
    this.nextCropId = state.nextCropId;
    this.nextAnimalId = state.nextAnimalId;
    this.totalHarvested = state.totalHarvested;
    this.totalSold = state.totalSold;
    this.totalEarned = state.totalEarned;
  }

  cropCapacity() {
    return this.crops.length < MAX_CROPS;
  }

  animalCapacity() {
    return this.animals.length < MAX_ANIMALS;
  }

  level() {
    return 1 + Math.floor(this.xp / 50);
  }
}

module.exports = {
  CROP_COST, CROP_GROW, CROP_YIELD,
  ANIMAL_COST, ANIMAL_MATURE, ANIMAL_INTERVAL, ANIMAL_RATE, ANIMAL_PRODUCT,
  MAX_CROPS, MAX_ANIMALS, MAX_ENERGY, Farm,
};
