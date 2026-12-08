"""Token decoding and primitive validation for the challenge shell."""

def tokenize(line):
    return [part for part in line.strip().split() if part]

def split_field(token):
    if "=" not in token:
        return None, None
    key, value = token.split("=", 1)
    if not key or not value:
        return None, None
    return key, value

def decode_fields(tokens, allowed):
    fields = {}
    for token in tokens:
        key, value = split_field(token)
        if key is None or key not in allowed or key in fields:
            return None
        fields[key] = value
    return fields

def decode_int(text, low, high):
    if text is None or not text.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value

def decode_id(text):
    if text is None or len(text) > 24:
        return None
    if not text[0].isalnum():
        return None
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return None
    return text

def decode_choice(text, choices):
    if text is None or text not in choices:
        return None
    return text

def require_fields(fields, keys):
    if fields is None:
        return False
    for key in keys:
        if key not in fields:
            return False
    return True
