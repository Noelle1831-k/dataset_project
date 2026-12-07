"""Statistical rollups and deterministic leaderboard formatting."""

import domain
import lexer


class MetricsCalculator:
    """Computes realm scores and aggregate report statistics."""

    def __init__(self, registry):
        self.registry = registry

    def scores(self):
        """Return realm/score pairs using living army troop counts."""
        result = []
        for realm in self.registry.realms.values():
            troops = self.registry.living_troops(realm.name)
            result.append((realm, domain.realm_score(realm, troops)))
        return result

    def summarise(self, values):
        """Return floor mean, lower median, p90, and high-score outliers."""
        if not values:
            return 0, 0, 0, 0
        ordered = sorted(values)
        count = len(ordered)
        total = 0
        for value in ordered:
            total += value
        mean = total // count
        median = ordered[(count - 1) // 2]
        index = (9 * count) // 10
        if index >= count:
            index = count - 1
        p90 = ordered[index]
        outliers = 0
        for value in ordered:
            if value > mean * 2:
                outliers += 1
        return mean, median, p90, outliers

    def report(self, args):
        """Render a top-K leaderboard plus whole-population statistics."""
        allowed = {"top"}
        if not lexer.accepts(args, allowed, set()):
            return "ERR BAD_ARGS"
        top = lexer.parse_int(args["top"]) if "top" in args else 3
        if top is None or top < 1 or top > 8:
            return "ERR BAD_ARGS"
        if not self.registry.realms:
            return "ERR EMPTY"
        scored = self.scores()
        values = [score for _, score in scored]
        mean, median, p90, outliers = self.summarise(values)
        scored.sort(key=lambda pair: (-pair[1], -pair[0].gold, pair[0].name))
        rows = []
        for realm, score in scored[:top]:
            rows.append("%s:%d:%d:%d:%s" %
                        (realm.name, score, realm.gold, realm.food,
                         realm.status))
        return ("OK REPORT realms=%d armies=%d mean=%d median=%d p90=%d "
                "outliers=%d rows=%s" %
                (len(self.registry.realms), len(self.registry.armies), mean,
                 median, p90, outliers, ";".join(rows)))
