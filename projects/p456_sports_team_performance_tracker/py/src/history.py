"""Inverse-action history stack supporting single-step rollback."""

MAX_HISTORY = 4096


class History:
    def __init__(self):
        self.records = []

    def record(self, entry):
        if len(self.records) >= MAX_HISTORY:
            self.records.pop(0)
        self.records.append(entry)

    def undo(self, st):
        if len(self.records) == 0:
            return "ERR NOTHING"
        entry = self.records.pop()
        kind = entry["kind"]
        if kind == "team":
            st.remove_team(entry["tid"])
        elif kind == "game":
            st.remove_game(entry["gid"])
        elif kind == "update":
            game = st.find_game(entry["gid"])
            if game is not None:
                game.goals = entry["goals"]
                game.assists = entry["assists"]
                game.shots = entry["shots"]
                game.poss = entry["poss"]
        elif kind == "del":
            if st.find_game(entry["gid"]) is None:
                st.add_game(
                    entry["gid"],
                    entry["tid"],
                    entry["goals"],
                    entry["assists"],
                    entry["shots"],
                    entry["poss"],
                )
        return "OK UNDO " + str(len(self.records))
