from parser import token_ok

MAX_POOL = 2048


class Player:
    def __init__(self, pid, name, role, skill, potential, cost):
        self.id = pid
        self.name = name
        self.role = role
        self.skill = skill
        self.potential = potential
        self.cost = cost
        self.signed = False

    def copy(self):
        clone = Player(self.id, self.name, self.role, self.skill,
                       self.potential, self.cost)
        clone.signed = self.signed
        return clone


class State:
    def __init__(self):
        self.initialized = False
        self.budget = 0
        self.cap = 0
        self.players = []
        self.history = []

    def reset(self, budget, cap):
        self.initialized = True
        self.budget = budget
        self.cap = cap
        self.players = []
        self.history = []

    def find(self, pid):
        for player in self.players:
            if player.id == pid:
                return player
        return None

    def find_index(self, pid):
        for index in range(len(self.players)):
            if self.players[index].id == pid:
                return index
        return -1

    def add_player(self, player):
        self.players.append(player)
        return True

    def remove_at(self, index):
        if index < 0 or index >= len(self.players):
            return None
        player = self.players[index]
        del self.players[index]
        return player

    def roster_count(self):
        count = 0
        for player in self.players:
            if player.signed:
                count += 1
        return count

    def unsigned(self):
        result = []
        for player in self.players:
            if not player.signed:
                result.append(player)
        return result

    def signed(self):
        result = []
        for player in self.players:
            if player.signed:
                result.append(player)
        return result

    def role_totals(self):
        totals = {}
        for player in self.unsigned():
            totals[player.role] = totals.get(player.role, 0) + player.skill * 3 + player.potential * 2 - player.cost
        return totals
