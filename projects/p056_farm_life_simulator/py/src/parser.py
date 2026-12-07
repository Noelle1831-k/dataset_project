SEASONS = ("SPRING", "SUMMER", "AUTUMN", "WINTER")
WEATHERS = ("SUNNY", "CLOUDY", "RAIN", "STORM")
CROPS = ("WHEAT", "CARROT", "CORN")
ANIMALS = ("CHICKEN", "COW", "SHEEP")
GOODS = ("WHEAT", "CARROT", "CORN", "EGG", "MILK", "WOOL")


def tokenize(line):
    return line.split()


def parse_int(text):
    if not text:
        return None
    i = 0
    sign = 1
    if text[0] == "+" or text[0] == "-":
        sign = -1 if text[0] == "-" else 1
        i = 1
    if i >= len(text) or not text[i].isdigit():
        return None
    while i < len(text) and text[i].isdigit():
        i += 1
    if i != len(text):
        return None
    value = sign * int(text[1:]) if sign < 0 else int(text)
    return value


def upper(token):
    return token.upper()


def index_in(names, token):
    name = token.upper()
    for i in range(len(names)):
        if names[i] == name:
            return i
    return -1


def weather_for(day):
    return WEATHERS[day % len(WEATHERS)]


def next_season(season, day):
    if day > 0 and day % 30 == 0:
        return (season + 1) % len(SEASONS)
    return season


def valid_name(names, token):
    return index_in(names, token) >= 0
