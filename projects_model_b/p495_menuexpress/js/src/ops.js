// Stateful command operations and MenuExpress policy enforcement.
const { MODES, makeRestaurant, makeDish, makeMenu, quoteBuild,
  transitionAllowed } = require("./domain");
const { checkSchema, decodeCsv, decodeEnum, decodeId, decodeInt,
  decodeName } = require("./lexer");

function fail(code) {
  return ["ERR " + code];
}

function hasKey(pairs, key) {
  return Object.prototype.hasOwnProperty.call(pairs, key);
}

function createOperationEngine(repository, journal) {
  function register(pairs) {
    const schemaError = checkSchema(pairs, ["r", "name", "fee", "min", "eta"]);
    if (schemaError) {
      return fail(schemaError);
    }
    const rid = decodeId(pairs.r);
    if (rid.error) {
      return fail(rid.error);
    }
    const name = decodeName(pairs.name);
    if (name.error) {
      return fail(name.error);
    }
    const fee = decodeInt(pairs.fee, 0, 100000);
    if (fee.error) {
      return fail(fee.error);
    }
    const minimum = decodeInt(pairs.min, 0, 100000);
    if (minimum.error) {
      return fail(minimum.error);
    }
    const eta = decodeInt(pairs.eta, 1, 240);
    if (eta.error) {
      return fail(eta.error);
    }
    if (repository.getRestaurant(rid.value) !== null) {
      return fail("CONFLICT");
    }
    journal.recordRegister(rid.value);
    repository.addRestaurant(makeRestaurant(rid.value, name.value,
      fee.value, minimum.value, eta.value));
    return [`OK REGISTER r=${rid.value} fee_cents=${fee.value} min_cents=${minimum.value} eta_min=${eta.value}`];
  }

  function addDish(pairs) {
    const schemaError = checkSchema(pairs, ["r", "d", "name", "price", "prep"]);
    if (schemaError) {
      return fail(schemaError);
    }
    const rid = decodeId(pairs.r);
    if (rid.error) {
      return fail(rid.error);
    }
    const did = decodeId(pairs.d);
    if (did.error) {
      return fail(did.error);
    }
    const name = decodeName(pairs.name);
    if (name.error) {
      return fail(name.error);
    }
    const price = decodeInt(pairs.price, 1, 100000);
    if (price.error) {
      return fail(price.error);
    }
    const prep = decodeInt(pairs.prep, 0, 120);
    if (prep.error) {
      return fail(prep.error);
    }
    if (repository.getRestaurant(rid.value) === null) {
      return fail("NOT_FOUND");
    }
    if (repository.getDish(did.value) !== null) {
      return fail("CONFLICT");
    }
    journal.recordDish(did.value);
    repository.addDish(makeDish(did.value, rid.value, name.value,
      price.value, prep.value));
    const count = repository.dishesFor(rid.value).length;
    return [`OK ADD_DISH r=${rid.value} d=${did.value} price_cents=${price.value} prep_min=${prep.value} dish_count=${count}`];
  }

  function build(pairs) {
    const schemaError = checkSchema(pairs, ["m", "r", "dishes", "mode"]);
    if (schemaError) {
      return fail(schemaError);
    }
    const mid = decodeId(pairs.m);
    if (mid.error) {
      return fail(mid.error);
    }
    const rid = decodeId(pairs.r);
    if (rid.error) {
      return fail(rid.error);
    }
    const dishIds = decodeCsv(pairs.dishes, 8);
    if (dishIds.error) {
      return fail(dishIds.error);
    }
    const mode = decodeEnum(pairs.mode, MODES);
    if (mode.error) {
      return fail(mode.error);
    }
    const restaurant = repository.getRestaurant(rid.value);
    if (restaurant === null) {
      return fail("NOT_FOUND");
    }
    if (repository.getMenu(mid.value) !== null) {
      return fail("CONFLICT");
    }
    const dishes = [];
    for (const did of dishIds.value) {
      const dish = repository.getDish(did);
      if (dish === null || dish.rid !== rid.value) {
        return fail("NOT_FOUND");
      }
      dishes.push(dish);
    }
    const quote = quoteBuild(restaurant, dishes, mode.value);
    if (quote.subtotal < restaurant.minCents) {
      return fail("MIN_ORDER");
    }
    journal.recordBuild(mid.value);
    repository.addMenu(makeMenu(mid.value, rid.value, dishIds.value,
      mode.value, quote));
    return [`OK BUILD m=${mid.value} subtotal_cents=${quote.subtotal} fee_cents=${quote.fee} total_cents=${quote.total} eta_min=${quote.eta} status=DRAFT`];
  }

  function update(pairs) {
    const schemaError = checkSchema(pairs, ["m", "status"], ["slot"]);
    if (schemaError) {
      return fail(schemaError);
    }
    const mid = decodeId(pairs.m);
    if (mid.error) {
      return fail(mid.error);
    }
    const target = decodeEnum(pairs.status,
      ["SCHEDULED", "CONFIRMED", "CANCELLED"]);
    if (target.error) {
      return fail(target.error);
    }
    let slot = -1;
    if (target.value === "SCHEDULED") {
      if (!hasKey(pairs, "slot")) {
        return fail("ARG");
      }
      const decoded = decodeInt(pairs.slot, 0, 1440);
      if (decoded.error) {
        return fail(decoded.error);
      }
      slot = decoded.value;
    } else if (hasKey(pairs, "slot")) {
      return fail("ARG");
    }
    const menu = repository.getMenu(mid.value);
    if (menu === null) {
      return fail("NOT_FOUND");
    }
    if (!transitionAllowed(menu.status, target.value)) {
      return fail("STATE");
    }
    journal.recordUpdate(menu);
    menu.status = target.value;
    menu.slot = slot;
    return [`OK UPDATE m=${mid.value} status=${target.value} slot=${slot} eta_min=${menu.etaMin} total_cents=${menu.totalCents}`];
  }

  return { register, addDish, build, update };
}

module.exports = { createOperationEngine };
