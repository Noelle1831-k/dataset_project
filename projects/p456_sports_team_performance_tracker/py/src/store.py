"""Entity containers and index lookups for teams and games."""

MAX_TEAMS = 256
MAX_GAMES = 4096


class Team:
    __slots__ = ("tid", "name", "active")

    def __init__(self, tid, name):
        self.tid = tid
        self.name = name
        self.active = True


class Game:
    __slots__ = ("gid", "tid", "goals", "assists", "shots", "poss", "active")

    def __init__(self, gid, tid, goals, assists, shots, poss):
        self.gid = gid
        self.tid = tid
        self.goals = goals
        self.assists = assists
        self.shots = shots
        self.poss = poss
        self.active = True


class Store:
    def __init__(self):
        self.teams = []
        self.games = []
        self.team_count = 0
        self.game_count = 0

    def find_team(self, tid):
        for team in self.teams:
            if team.active and team.tid == tid:
                return team
        return None

    def find_game(self, gid):
        for game in self.games:
            if game.active and game.gid == gid:
                return game
        return None

    def add_team(self, tid, name):
        if self.find_team(tid) is not None:
            return False
        if len(self.teams) >= MAX_TEAMS:
            return False
        team = Team(tid, name)
        self.teams.append(team)
        self.team_count += 1
        return True

    def add_game(self, gid, tid, goals, assists, shots, poss):
        if self.find_game(gid) is not None:
            return False
        if len(self.games) >= MAX_GAMES:
            return False
        game = Game(gid, tid, goals, assists, shots, poss)
        self.games.append(game)
        self.game_count += 1
        return True

    def remove_game(self, gid):
        game = self.find_game(gid)
        if game is None:
            return False
        game.active = False
        self.game_count -= 1
        return True

    def remove_team(self, tid):
        team = self.find_team(tid)
        if team is None:
            return False
        for game in self.games:
            if game.active and game.tid == tid:
                game.active = False
                self.game_count -= 1
        team.active = False
        self.team_count -= 1
        return True

    def games_of(self, tid):
        result = []
        for game in self.games:
            if game.active and game.tid == tid:
                result.append(game)
        return result
