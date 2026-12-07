"""Indexed athlete and episode repository with compact snapshot support."""
from domain import Athlete, Episode


class Repository:
    """Owns all tracked entities and the episode identifier sequence."""

    def __init__(self):
        self.athletes = {}
        self.episodes = {}
        self.next_episode = 1

    def add_athlete(self, athlete):
        """Index an athlete by identifier."""
        self.athletes[athlete.athlete_id] = athlete

    def add_athlete_from(self, athlete_id, sport, readiness, name):
        """Build an athlete from validated protocol fields."""
        self.add_athlete(Athlete(athlete_id, sport, readiness, name))

    def add_episode(self, athlete_id, injury, severity, days, progress=0):
        """Create and index a numbered episode."""
        episode_id = "E" + str(self.next_episode)
        self.next_episode += 1
        episode = Episode(episode_id, athlete_id, injury, severity, days, progress)
        self.episodes[episode_id] = episode
        return episode

    def athlete(self, athlete_id):
        """Look up an athlete or return None."""
        return self.athletes.get(athlete_id)

    def episode(self, episode_id):
        """Look up an episode or return None."""
        return self.episodes.get(episode_id)

    def episodes_for(self, athlete_id):
        """Return episodes belonging to one athlete in identifier order."""
        result = []
        for episode in self.episodes.values():
            if episode.athlete_id == athlete_id:
                result.append(episode)
        return sorted(result, key=lambda item: item.episode_id)

    def counts(self):
        """Expose aggregate entity counts."""
        return len(self.athletes), len(self.episodes)

    def snapshot(self):
        """Capture primitives so rollback does not alias live entities."""
        athletes = {}
        for athlete_id, athlete in self.athletes.items():
            athletes[athlete_id] = (athlete.sport, athlete.readiness, athlete.name)
        episodes = {}
        for episode_id, episode in self.episodes.items():
            episodes[episode_id] = (episode.athlete_id, episode.injury,
                                    episode.severity, episode.days, episode.progress)
        return athletes, episodes, self.next_episode

    def restore(self, snapshot):
        """Replace all state from a snapshot created by this repository."""
        raw_athletes, raw_episodes, next_episode = snapshot
        self.athletes = {}
        for athlete_id, data in raw_athletes.items():
            self.athletes[athlete_id] = Athlete(athlete_id, data[0], data[1], data[2])
        self.episodes = {}
        for episode_id, data in raw_episodes.items():
            self.episodes[episode_id] = Episode(episode_id, data[0], data[1], data[2], data[3], data[4])
        self.next_episode = next_episode
