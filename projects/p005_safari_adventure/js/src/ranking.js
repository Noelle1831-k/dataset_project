function rank_key(animal) {
  return [-animal.score, -animal.rarity];
}

function compare_animals(left, right) {
  const leftKey = rank_key(left);
  const rightKey = rank_key(right);
  for (let i = 0; i < leftKey.length; i += 1) {
    if (leftKey[i] !== rightKey[i]) {
      return leftKey[i] - rightKey[i];
    }
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function rank_animals(engine, limit) {
  const animals = Array.from(engine.animals.values());
  animals.sort(compare_animals);
  let take = limit;
  if (take > animals.length) {
    take = animals.length;
  }
  const rows = [];
  let index = 0;
  while (index < take) {
    rows.push(animals[index]);
    index += 1;
  }
  return rows;
}

function best_score(engine) {
  let top = 0;
  let first = true;
  for (const animal of engine.animals.values()) {
    if (first || animal.score > top) {
      top = animal.score;
      first = false;
    }
  }
  return top;
}

module.exports = { rank_key, compare_animals, rank_animals, best_score };
