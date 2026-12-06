"""Entity container: ordered game records plus a flat history log."""

MAX_GAMES = 4096


class Game(object):
    __slots__ = ("gid", "team", "goals", "assists", "shots", "possession")

    def __init__(self, gid, team, goals, assists, shots, possession):
        self.gid = gid
        self.team = team
        self.goals = goals
        self.assists = assists
        self.shots = shots
        self.possession = possession

    def points(self):
        return self.goals * 3

    def clone(self):
        return Game(self.gid, self.team, self.goals, self.assists,
                    self.shots, self.possession)


class Store(object):
    def __init__(self, capacity=MAX_GAMES):
        self.games = {}
        self.order = []
        self.capacity = capacity
        self.next_seq = 0

    def find(self, gid):
        return self.games.get(gid)

    def has(self, gid):
        return gid in self.games

    def insert(self, game):
        if len(self.games) >= self.capacity:
            return False
        self.games[game.gid] = game
        self.next_seq += 1
        self.order.append(game.gid)
        return True

    def remove(self, gid):
        if gid not in self.games:
            return None
        game = self.games.pop(gid)
        trimmed = []
        for item in self.order:
            if item != gid:
                trimmed.append(item)
        self.order = trimmed
        return game

    def replace(self, game):
        if game.gid not in self.games:
            return False
        self.games[game.gid] = game
        return True

    def size(self):
        return len(self.games)

    def all_games(self):
        rows = []
        for gid in self.order:
            game = self.games.get(gid)
            if game is not None:
                rows.append(game)
        return rows

    def teams(self):
        names = []
        for game in self.all_games():
            if game.team not in names:
                names.append(game.team)
        return names

    def by_team(self, team):
        rows = []
        for game in self.all_games():
            if game.team == team:
                rows.append(game)
        return rows

    def snapshot(self):
        rows = []
        for game in self.all_games():
            rows.append(game.clone())
        return rows
