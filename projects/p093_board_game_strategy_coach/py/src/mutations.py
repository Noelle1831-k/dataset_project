"""Create/update/delete state transitions and affordability guards."""

from parser import parse_int, parse_pid, upper_token, arity
from store import ACTIONS, FIELDS, Player


def cmd_init(game, tokens):
    """INIT <n> — materialize players and clear every counter."""
    if not arity(tokens, 2):
        return ["ERR ARGS"]
    count = parse_int(tokens[1], 1, 8)
    if count is None:
        return ["ERR RANGE"]
    if game.ready:
        return ["ERR STATE"]
    game.begin(count)
    return ["OK INIT " + str(count)]


def cmd_set(game, tokens):
    """SET <pid> <field> <value> — overwrite a raw resource amount."""
    if not game.ready:
        return ["ERR NO_INIT"]
    if not arity(tokens, 4):
        return ["ERR ARGS"]
    pid = parse_pid(tokens[1])
    if pid is None:
        return ["ERR ARGS"]
    field = tokens[2].lower()
    value = parse_int(tokens[3], 0, 1000)
    player = game.find(pid)
    if player is None:
        return ["ERR NO_PLAYER"]
    if field not in FIELDS:
        return ["ERR BAD_FIELD"]
    if value is None:
        return ["ERR RANGE"]
    game.record({"kind": "set", "pid": pid, "before": player.snapshot()})
    player.set_field(field, value)
    game.sets += 1
    return ["OK SET %s %s %d" % (pid, field, value)]


def affordable(player, action):
    """Largest count of a single action the player can currently pay for."""
    if action == "BUILD":
        return min(player.wood, player.stone)
    if action == "TRADE":
        return player.coins // 2
    if action == "RECRUIT":
        return player.coins // 3
    if action == "EXPAND":
        return min(player.coins // 4, player.wood)
    return 0


def can_pay(player, action, amount):
    """Check the full bundle cost before any mutation happens."""
    if amount <= 0:
        return False
    return affordable(player, action) >= amount


def apply_action(player, action, amount):
    """Apply the unit table for the given action and amount."""
    if action == "BUILD":
        player.wood -= amount
        player.stone -= amount
        player.vp += amount * 2
    elif action == "TRADE":
        player.coins -= amount * 2
        player.wood += amount
        player.stone += amount
    elif action == "RECRUIT":
        player.coins -= amount * 3
        player.vp += amount
    elif action == "EXPAND":
        player.coins -= amount * 4
        player.wood -= amount
        player.vp += amount * 5


def cmd_move(game, tokens):
    """MOVE <pid> <action> <amount> — all-or-nothing resource trade."""
    if not game.ready:
        return ["ERR NO_INIT"]
    if not arity(tokens, 4):
        return ["ERR ARGS"]
    pid = parse_pid(tokens[1])
    if pid is None:
        return ["ERR ARGS"]
    action = upper_token(tokens[2])
    amount = parse_int(tokens[3], 1, 20)
    player = game.find(pid)
    if player is None:
        return ["ERR NO_PLAYER"]
    if action not in ACTIONS:
        return ["ERR BAD_ACTION"]
    if amount is None:
        return ["ERR RANGE"]
    if not can_pay(player, action, amount):
        return ["ERR INSUFFICIENT"]
    game.record({"kind": "move", "pid": pid, "before": player.snapshot()})
    apply_action(player, action, amount)
    game.moves += 1
    game.action_counts[action] += 1
    return ["OK MOVE %s %s %d %d %d %d %d" % (
        pid, action, amount, player.vp, player.coins, player.wood, player.stone)]
