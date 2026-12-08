"""Stateful mission operations and deterministic ballistics policy."""

import lexer
import domain
from journal import JournalLog
from registry import Repository

DEFAULT_DIFFICULTY = 2
DEFAULT_WIND = 0
DEFAULT_VISIBILITY = 80
DEFAULT_AMMO = 30
DEFAULT_SEED = 0
MAX_EXPOSURE = 100


class OperationEngine:
    """Owns mission state and applies validated domain transitions."""

    def __init__(self):
        self.mission = domain.Mission()
        self.registry = Repository()
        self.journal = JournalLog()

    def initialize(self, line):
        """Reset the full simulation from optional bounded parameters."""
        lexer.ensure_keys(
            line, {"difficulty", "wind", "visibility", "ammo", "seed"}
        )
        difficulty = lexer.optional_int(line, "difficulty", 1, 5, DEFAULT_DIFFICULTY)
        wind = lexer.optional_int(line, "wind", -50, 50, DEFAULT_WIND)
        visibility = lexer.optional_int(line, "visibility", 1, 100, DEFAULT_VISIBILITY)
        ammo = lexer.optional_int(line, "ammo", 1, 100, DEFAULT_AMMO)
        seed = lexer.optional_int(line, "seed", 0, 999999, DEFAULT_SEED)
        self.mission = domain.Mission(
            initialized=True,
            difficulty=difficulty,
            wind=wind,
            visibility=visibility,
            ammo=ammo,
            seed=seed,
        )
        self.registry = Repository()
        self.journal = JournalLog()
        return (
            f"MISSION difficulty={difficulty} wind={wind} visibility={visibility} "
            f"ammo={ammo} seed={seed} targets=0 status=ACTIVE"
        )

    def add_target(self, line):
        """Validate and register one target while journaling its prior state."""
        lexer.ensure_keys(line, {"id", "distance", "threat", "priority", "armor"})
        ident = lexer.require_text(line, "id", 15)
        if not domain.valid_ident(ident):
            raise ValueError("BAD_ARG")
        distance = lexer.require_int(line, "distance", 100, 2500)
        threat = lexer.require_int(line, "threat", 0, 100)
        priority = lexer.require_int(line, "priority", 1, 5)
        armor = lexer.optional_int(line, "armor", 0, 20, 1)
        if not self.mission.initialized:
            raise ValueError("NO_MISSION")
        if self.mission.status != domain.MISSION_ACTIVE:
            raise ValueError("MISSION_END")
        if self.registry.find(ident) is not None:
            raise ValueError("DUPLICATE")
        if self.registry.total() >= 128:
            raise ValueError("FULL")
        target = domain.build_target(ident, distance, threat, priority, armor)
        self.journal.record("TARGET", self.mission, self.registry)
        self.registry.add(target)
        return (
            f"TARGET id={ident} distance={distance} threat={threat} "
            f"priority={priority} armor={armor} hp={target.hp} status=ACTIVE"
        )

    def engage(self, line):
        """Fire one deterministic shot and apply hit, exposure and score rules."""
        lexer.ensure_keys(line, {"id", "aim"})
        ident = lexer.require_text(line, "id", 15)
        aim = lexer.require_int(line, "aim", 0, 100)
        if not self.mission.initialized:
            raise ValueError("NO_MISSION")
        if self.mission.status != domain.MISSION_ACTIVE:
            raise ValueError("MISSION_END")
        target = self.registry.require(ident)
        if target.status != domain.ACTIVE:
            raise ValueError("TARGET_DOWN")
        if self.mission.ammo <= 0:
            raise ValueError("NO_AMMO")
        accuracy = self._accuracy(target, aim)
        roll = self._dispersion(target)
        hit = roll < accuracy
        head = 1 if hit and roll * 5 < accuracy else 0
        self.journal.record("ENGAGE", self.mission, self.registry)
        damage = 0
        if hit:
            damage = 15 + accuracy // 150 + target.priority * 2
            if head:
                damage += 40
            target.hp = max(0, target.hp - damage)
            self.mission.hits += 1
            if target.hp == 0:
                target.status = domain.ELIMINATED
                self.mission.kills += 1
                self.registry.eliminated += 1
                one_shot = target.shots == 0
                reward = target.priority * 150 + target.threat * 5
                reward += max(0, 2000 - target.distance) // 10
                reward += 100 if one_shot else 0
                self.mission.score += reward
                if self.registry.active_count() == 0:
                    self.mission.score += 500
                    self.mission.status = domain.MISSION_COMPLETED
        else:
            self.mission.misses += 1
            gain = 6 + target.threat // 10 + self.mission.difficulty * 3
            self.mission.exposure = min(MAX_EXPOSURE, self.mission.exposure + gain)
            if self.mission.exposure >= MAX_EXPOSURE:
                self.mission.status = domain.MISSION_FAILED
        target.shots += 1
        target.best = max(target.best, accuracy)
        self.mission.shots += 1
        self.mission.ammo -= 1
        label = domain.target_label(target)
        state = domain.mission_label(self.mission.status)
        return (
            f"SHOT id={ident} hit={1 if hit else 0} head={head} damage={damage} "
            f"hp={target.hp} status={label} ammo={self.mission.ammo} "
            f"accuracy={accuracy} roll={roll} exposure={self.mission.exposure} "
            f"score={self.mission.score} mission={state}"
        )

    def _accuracy(self, target, aim):
        """Integer accuracy in basis points for the current environment."""
        value = 6000 + aim * 35
        value -= max(0, target.distance - 300) * 2
        value -= abs(self.mission.wind) * 40
        value -= (100 - self.mission.visibility) * 20
        value -= self.mission.difficulty * 100
        return max(50, min(9900, value))

    def _dispersion(self, target):
        """Deterministic arithmetic dispersion in the range 0..9999."""
        value = self.mission.seed * 1103515245
        value += self.mission.shots * 12345
        value += domain.ident_checksum(target.ident) * 7919
        value += 65537
        return value % 10000

    def undo(self, line):
        """Restore the most recent journal snapshot."""
        lexer.require_no_args(line)
        label, mission, items, added, eliminated = self.journal.undo()
        self.mission = mission
        self.registry.restore(items, added, eliminated)
        return (
            f"UNDO action={label} ammo={self.mission.ammo} "
            f"score={self.mission.score} targets={self.registry.total()} "
            f"status={domain.mission_label(self.mission.status)}"
        )

    def report(self):
        """Render mission counters with integer accuracy basis points."""
        if not self.mission.initialized:
            raise ValueError("NO_MISSION")
        accuracy = 0
        if self.mission.shots > 0:
            accuracy = self.mission.hits * 10000 // self.mission.shots
        return (
            f"REPORT status={domain.mission_label(self.mission.status)} "
            f"score={self.mission.score} kills={self.mission.kills} "
            f"shots={self.mission.shots} hits={self.mission.hits} "
            f"misses={self.mission.misses} ammo={self.mission.ammo} "
            f"exposure={self.mission.exposure} active={self.registry.active_count()} "
            f"total={self.registry.total()} accuracy={accuracy}"
        )
