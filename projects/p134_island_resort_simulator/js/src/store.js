function createFacility(fid, kind, size, appeal, capacity, upkeep) {
  return { fid, kind, size, appeal, capacity, upkeep, income: 0 };
}

function createGuest(gid, party, pref, nights) {
  return { gid, party, pref, nights, stayed: 0, active: true, spent: 0, happySum: 0 };
}

function resetState(capital) {
  return {
    initialized: true,
    capital,
    day: 0,
    facilities: [],
    guests: [],
    revenueTotal: 0,
    upkeepTotal: 0,
    happyTotal: 0,
    stayedTotal: 0,
  };
}

function findFacility(state, fid) {
  for (let i = 0; i < state.facilities.length; i += 1) {
    if (state.facilities[i].fid === fid) {
      return i;
    }
  }
  return -1;
}

function findGuest(state, gid) {
  for (let i = 0; i < state.guests.length; i += 1) {
    if (state.guests[i].gid === gid) {
      return i;
    }
  }
  return -1;
}

function totalCapacity(state) {
  let total = 0;
  for (const item of state.facilities) {
    total += item.capacity;
  }
  return total;
}

function totalAppeal(state) {
  let total = 0;
  for (const item of state.facilities) {
    total += item.appeal;
  }
  return total;
}

function totalUpkeep(state) {
  let total = 0;
  for (const item of state.facilities) {
    total += item.upkeep;
  }
  return total;
}

function activeGuests(state) {
  return state.guests.filter((guest) => guest.active);
}

function occupiedParty(state) {
  let total = 0;
  for (const guest of activeGuests(state)) {
    total += guest.party;
  }
  return total;
}

function typeExists(state, kind) {
  for (const item of state.facilities) {
    if (item.kind === kind) {
      return true;
    }
  }
  return false;
}

module.exports = {
  createFacility, createGuest, resetState, findFacility, findGuest, totalCapacity,
  totalAppeal, totalUpkeep, activeGuests, occupiedParty, typeExists,
};
