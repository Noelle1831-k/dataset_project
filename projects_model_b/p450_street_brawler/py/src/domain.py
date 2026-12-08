"""Combat entities, constants and invariant helpers."""
ACTIVE = "active"
KO = "ko"
GUARD_NONE = "none"
GUARD_HOLD = "hold"
GUARD_DODGE = "dodge"
MAX_METER = 100
KO_BONUS = 50
STANCES = (GUARD_NONE, GUARD_HOLD, GUARD_DODGE)


class Fighter:
    """A single arena combatant."""

    def __init__(self, fighter_id, hp, max_hp, attack):
        self.id = fighter_id
        self.hp = hp
        self.max_hp = max_hp
        self.attack = attack
        self.status = ACTIVE
        self.guard = GUARD_NONE
        self.meter = 0
        self.score = 0
        self.kos = 0

    def clone(self):
        """Return a detached copy suitable for a journal snapshot."""
        copy = Fighter(self.id, self.hp, self.max_hp, self.attack)
        copy.status = self.status
        copy.guard = self.guard
        copy.meter = self.meter
        copy.score = self.score
        copy.kos = self.kos
        return copy

    def line(self):
        """Canonical single-line representation used by REPORT."""
        return (f"FIGHTER id={self.id} hp={self.hp} maxhp={self.max_hp} "
                f"atk={self.attack} status={self.status} guard={self.guard} "
                f"meter={self.meter} score={self.score} kos={self.kos}")


def make_fighter(fighter_id, hp, max_hp, attack):
    """Build a fresh active fighter."""
    return Fighter(fighter_id, hp, max_hp, attack)


def normalize_guard(mode):
    """Validate and canonicalize a defensive stance."""
    if mode not in STANCES:
        raise ValueError("guard_mode")
    return mode


def active(fighter):
    """True when the fighter may still act or be targeted."""
    return fighter.status == ACTIVE


def apply_stance(target):
    """Consume a stance and return the integer damage divisor."""
    divisor = 1
    if target.guard == GUARD_HOLD:
        divisor = 2
    elif target.guard == GUARD_DODGE:
        divisor = 4
    target.guard = GUARD_NONE
    return divisor


def apply_damage(attacker, target, damage):
    """Reduce HP, award score and settle a possible knockout."""
    target.hp -= damage
    if target.hp < 0:
        target.hp = 0
    attacker.score += damage
    attacker.kos += 1 if target.hp == 0 else 0
    if target.hp == 0:
        target.status = KO
        attacker.score += KO_BONUS
        target.guard = GUARD_NONE
