// Factory-style indexed entity registry with aggregate counters.
function createRegistry() {
  const restaurants = Object.create(null);
  const dishes = Object.create(null);
  const menus = Object.create(null);
  const ridDishes = Object.create(null);

  function addRestaurant(restaurant) {
    restaurants[restaurant.rid] = restaurant;
    if (!ridDishes[restaurant.rid]) {
      ridDishes[restaurant.rid] = [];
    }
  }

  function getRestaurant(rid) {
    const found = restaurants[rid];
    return found === undefined ? null : found;
  }

  function addDish(dish) {
    dishes[dish.did] = dish;
    if (!ridDishes[dish.rid]) {
      ridDishes[dish.rid] = [];
    }
    ridDishes[dish.rid].push(dish.did);
  }

  function getDish(did) {
    const found = dishes[did];
    return found === undefined ? null : found;
  }

  function dishesFor(rid) {
    const ids = ridDishes[rid] || [];
    return ids.filter((did) => did in dishes).map((did) => dishes[did]);
  }

  function addMenu(menu) {
    menus[menu.mid] = menu;
  }

  function getMenu(mid) {
    const found = menus[mid];
    return found === undefined ? null : found;
  }

  function removeRestaurant(rid) {
    delete restaurants[rid];
    const ids = ridDishes[rid] || [];
    for (const did of ids) {
      delete dishes[did];
    }
    delete ridDishes[rid];
  }

  function removeDish(did) {
    const dish = dishes[did];
    delete dishes[did];
    if (dish && ridDishes[dish.rid]) {
      ridDishes[dish.rid] = ridDishes[dish.rid].filter((value) => value !== did);
    }
  }

  function removeMenu(mid) {
    delete menus[mid];
  }

  function restoreMenu(menu) {
    menus[menu.mid] = menu;
  }

  function allMenus() {
    return Object.values(menus);
  }

  function counts() {
    return [Object.keys(restaurants).length, Object.keys(dishes).length,
      Object.keys(menus).length];
  }

  return {
    addRestaurant, getRestaurant, addDish, getDish, dishesFor, addMenu,
    getMenu, removeRestaurant, removeDish, removeMenu, restoreMenu,
    allMenus, counts,
  };
}

module.exports = { createRegistry };
