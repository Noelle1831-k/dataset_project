const MAX_EVENTS = 64;
const MAX_TEAMS = 16;
const MAX_ACTIONS = 512;

class Store {
  constructor() {
    this.events = [];
  }

  reset() {
    this.events = [];
  }

  findIndex(eventId) {
    for (let index = 0; index < this.events.length; index += 1) {
      if (this.events[index].id === eventId) {
        return index;
      }
    }
    return -1;
  }

  get(eventId) {
    const index = this.findIndex(eventId);
    return index < 0 ? null : this.events[index];
  }

  add(eventId, sport, date, location, capacity) {
    if (this.events.length >= MAX_EVENTS) {
      return null;
    }
    const event = {
      id: eventId,
      sport,
      date,
      location,
      capacity,
      totalPlayers: 0,
      teamIds: [],
      referee: "",
      played: 0,
      homeScore: 0,
      awayScore: 0,
    };
    this.events.push(event);
    return event;
  }

  restore(snapshot) {
    if (this.events.length >= MAX_EVENTS) {
      return false;
    }
    this.events.push({
      ...snapshot,
      teamIds: snapshot.teamIds.slice(),
    });
    return true;
  }

  remove(eventId) {
    const index = this.findIndex(eventId);
    if (index < 0) {
      return null;
    }
    return this.events.splice(index, 1)[0];
  }

  teamIndex(event, teamId) {
    return event.teamIds.indexOf(teamId);
  }

  addTeam(event, teamId, players) {
    if (event.teamIds.length >= MAX_TEAMS) {
      return false;
    }
    event.teamIds.push(teamId);
    event.totalPlayers += players;
    return true;
  }

  removeTeam(event, teamId, players) {
    const index = this.teamIndex(event, teamId);
    if (index < 0) {
      return false;
    }
    event.teamIds.splice(index, 1);
    event.totalPlayers -= players;
    return true;
  }
}

module.exports = { Store, MAX_EVENTS, MAX_TEAMS, MAX_ACTIONS };
