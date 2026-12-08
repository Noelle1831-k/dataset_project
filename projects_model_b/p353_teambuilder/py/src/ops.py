"""State-changing management operations and policy enforcement."""
from lexer import decode_choice, decode_ident, decode_int, ensure_keys
from domain import (DRILLS, ROLES, TRAIN_COST, DomainError, apply_drill,
                    make_athlete, make_team, team_power, total_skill,
                    total_stamina)


class OperationEngine:
    """Applies validated commands to a registry while journaling mutations."""
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        """Create a new club with an opening transfer budget."""
        ensure_keys(args, {"team", "name", "budget"})
        team_id = decode_ident(args, "team", required=True)
        name = decode_ident(args, "name", required=True)
        budget = decode_int(args, "budget", required=True, low=0, high=1000000)
        if self.registry.team(team_id) is not None:
            raise DomainError("CONFLICT")
        self.journal.record(self.registry)
        self.registry.add_team(make_team(team_id, name, budget))
        return ["OK REGISTERED team=%s name=%s budget=%d" % (team_id, name, budget)]

    def recruit(self, args):
        """Sign one athlete and deduct the salary from available budget."""
        ensure_keys(args, {"team", "athlete", "role", "skill", "stamina", "salary"})
        team_id = decode_ident(args, "team", required=True)
        athlete_id = decode_ident(args, "athlete", required=True)
        role = decode_choice(args, "role", ROLES)
        skill = decode_int(args, "skill", required=True, low=0, high=100)
        stamina = decode_int(args, "stamina", required=True, low=0, high=100)
        salary = decode_int(args, "salary", required=True, low=0, high=100000)
        team = self.registry.team(team_id)
        if team is None:
            raise DomainError("NOT_FOUND")
        if self.registry.athlete(athlete_id) is not None:
            raise DomainError("CONFLICT")
        if team["budget"] < salary:
            raise DomainError("BUDGET")
        self.journal.record(self.registry)
        team["budget"] -= salary
        self.registry.add_athlete(make_athlete(athlete_id, team_id, role,
                                               skill, stamina, salary))
        return ["OK RECRUITED athlete=%s team=%s role=%s skill=%d stamina=%d salary=%d"
                % (athlete_id, team_id, role, skill, stamina, salary)]

    def train(self, args):
        """Spend training credits to alter capped athlete statistics."""
        ensure_keys(args, {"team", "athlete", "drill"})
        team_id = decode_ident(args, "team", required=True)
        athlete_id = decode_ident(args, "athlete", required=True)
        drill = decode_choice(args, "drill", DRILLS)
        team = self.registry.team(team_id)
        athlete = self.registry.athlete(athlete_id)
        if team is None or athlete is None or athlete["team"] != team_id:
            raise DomainError("NOT_FOUND")
        if team["budget"] < TRAIN_COST:
            raise DomainError("BUDGET")
        new_skill, new_stamina = apply_drill(athlete, drill)
        self.journal.record(self.registry)
        athlete["skill"] = new_skill
        athlete["stamina"] = new_stamina
        team["budget"] -= TRAIN_COST
        return ["OK TRAINED athlete=%s skill=%d stamina=%d budget=%d"
                % (athlete_id, new_skill, new_stamina, team["budget"])]

    def match(self, args):
        """Run a deterministic fixture and update both clubs' records."""
        ensure_keys(args, {"home", "away"})
        home_id = decode_ident(args, "home", required=True)
        away_id = decode_ident(args, "away", required=True)
        if home_id == away_id:
            raise DomainError("ARG")
        home = self.registry.team(home_id)
        away = self.registry.team(away_id)
        if home is None or away is None:
            raise DomainError("NOT_FOUND")
        home_roster = self.registry.roster(home)
        away_roster = self.registry.roster(away)
        if len(home_roster) < 3 or len(away_roster) < 3:
            raise DomainError("EMPTY")
        self.journal.record(self.registry)
        home_power = team_power(home, home_roster)
        away_power = team_power(away, away_roster)
        home_score = 5 + home_power // 10
        away_score = away_power // 10
        if home_score > away_score:
            winner = home_id
        elif away_score > home_score:
            winner = away_id
        elif total_stamina(home_roster) != total_stamina(away_roster):
            winner = home_id if total_stamina(home_roster) > total_stamina(away_roster) else away_id
        elif total_skill(home_roster) != total_skill(away_roster):
            winner = home_id if total_skill(home_roster) > total_skill(away_roster) else away_id
        else:
            winner = min(home_id, away_id)
        if winner == home_id:
            home["wins"] += 1
            away["losses"] += 1
        else:
            away["wins"] += 1
            home["losses"] += 1
        return ["OK MATCH home=%s away=%s score=%d-%d winner=%s power_home=%d power_away=%d"
                % (home_id, away_id, home_score, away_score, winner,
                   home_power, away_power)]

    def rollback(self, args):
        """Replay journal snapshots without creating a new undo point."""
        ensure_keys(args, {"steps"})
        steps = decode_int(args, "steps", required=True, low=1, high=1000)
        restored = self.journal.rollback(self.registry, steps)
        return ["OK ROLLBACK steps=%d restored=%d history=%d"
                % (steps, restored, self.journal.size())]
