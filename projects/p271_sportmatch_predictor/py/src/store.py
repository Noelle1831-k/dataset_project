def make_team(sport, wins, draws, losses, gf, ga):
    return {
        "sport": sport,
        "w": wins,
        "d": draws,
        "l": losses,
        "gf": gf,
        "ga": ga,
    }


def make_fixture(home, away, sport, seq):
    return {
        "home": home,
        "away": away,
        "sport": sport,
        "seq": seq,
        "has_pred": False,
        "ph": 0,
        "pd": 0,
        "pa": 0,
        "pick": "",
        "evaluated": False,
        "actual": "",
        "skill": 0,
    }


class Store:
    def __init__(self):
        self.teams = {}
        self.fixtures = {}
        self.seq = 0
        self.action_seq = 0

    def team_exists(self, tid):
        return tid in self.teams

    def fixture_exists(self, fid):
        return fid in self.fixtures

    def team_ids(self):
        return sorted(self.teams.keys())

    def fixture_ids_sorted(self):
        out = []
        for fid in self.fixtures:
            out.append((self.fixtures[fid]["seq"], fid))
        out.sort()
        ids = []
        for pair in out:
            ids.append(pair[1])
        return ids

    def fixture_count(self):
        count = 0
        for _fid in self.fixtures:
            count += 1
        return count

    def snapshot_team(self, tid):
        team = self.teams[tid]
        return make_team(team["sport"], team["w"], team["d"], team["l"], team["gf"], team["ga"])

    def clear_prediction(self, fid):
        fixture = self.fixtures[fid]
        fixture["has_pred"] = False
        fixture["ph"] = 0
        fixture["pd"] = 0
        fixture["pa"] = 0
        fixture["pick"] = ""

    def clear_evaluation(self, fid):
        fixture = self.fixtures[fid]
        fixture["evaluated"] = False
        fixture["actual"] = ""
        fixture["skill"] = 0
