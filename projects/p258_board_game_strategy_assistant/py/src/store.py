BOARD_SCORE = [
    6, -2, 3, 0, 8, -4, 5, 1, -6, 7, 2, -1,
    9, -3, 4, 6, -5, 10, 0, 3, -7, 5, 2, 8,
]
BOARD_ENERGY = [
    2, 4, -1, 0, -4, 3, -2, 1, 5, -3, 2, -1,
    -5, 2, 0, -2, 4, -4, 1, -1, 6, -2, 2, -5,
]
BOARD_SIZE = 24


def board_score(index):
    return BOARD_SCORE[index]


def board_energy(index):
    return BOARD_ENERGY[index]


class Player:
    def __init__(self, pid):
        self.pid = pid
        self.pos = 0
        self.energy = 20
        self.score = 0
        self.laps = 0
        self.moves = 0

    def clone(self):
        copy = Player(self.pid)
        copy.pos = self.pos
        copy.energy = self.energy
        copy.score = self.score
        copy.laps = self.laps
        copy.moves = self.moves
        return copy

    def ranked_key(self):
        return (-self.score, self.pid)


class GameState:
    def __init__(self):
        self.initialized = False
        self.target = 0
        self.players = {}

    def reset(self, player_count, target):
        self.initialized = True
        self.target = target
        self.players = {}
        for pid in range(1, player_count + 1):
            self.players[pid] = Player(pid)

    def find(self, pid):
        return self.players.get(pid)

    def remove(self, pid):
        self.players.pop(pid, None)

    def count(self):
        return len(self.players)

    def player_list(self):
        return list(self.players.values())
