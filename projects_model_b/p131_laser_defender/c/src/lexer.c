#include "common.h"

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int limit) {
 char work[512]; int count = 0; size_t i = 0, length = 0; bool in_word = false;
 snprintf(work, sizeof(work), "%s", line);
 while (work[i] != '\0' && count < limit) {
  if (isspace((unsigned char)work[i])) { if (in_word) { tokens[count][length] = '\0'; ++count; in_word = false; } }
  else { if (!in_word) { length = 0; in_word = true; }
   if (length + 1 < TOKEN_LEN) { tokens[count][length++] = work[i]; }
  }
  ++i;
 }
 if (in_word && count < limit) { tokens[count][length] = '\0'; ++count; }
 return count;
}

bool lex_int(const char *text, int low, int high, const char *label, Decoded *out) {
 const char *p = text; long long value = 0; bool negative = false; out->ok = false;
 if (*p == '-') { negative = true; ++p; }
 if (*p == '\0') { snprintf(out->error, LINE_LEN, "ERR SYNTAX %s expected integer", label); return false; }
 for (; *p != '\0'; ++p) if (!isdigit((unsigned char)*p)) { snprintf(out->error, LINE_LEN, "ERR SYNTAX %s expected integer", label); return false; }
 p = text + (negative ? 1 : 0);
 for (; *p != '\0'; ++p) value = value * 10 + (*p - '0');
 if (negative) value = -value;
 if (value < low || value > high) { snprintf(out->error, LINE_LEN, "ERR RANGE %s outside %d..%d", label, low, high); return false; }
 out->ok = true; out->value = (int)value; return true;
}

bool lex_name(const char *text) {
 size_t length = strlen(text); if (length == 0 || length > 16) return false;
 for (size_t i = 0; i < length; ++i) if (!isalnum((unsigned char)text[i]) && text[i] != '_') return false;
 return true;
}

bool lex_need(char tokens[][TOKEN_LEN], int got, int want, const char *usage, char *error) {
 (void)tokens;
 if (got == want) return false; snprintf(error, LINE_LEN, "ERR SYNTAX %s", usage); return true;
}

bool lex_upper(const char *text, const char *const *allowed, int count, char *word, char *error) {
 snprintf(word, TOKEN_LEN, "%s", text); for (size_t i = 0; word[i] != '\0'; ++i) word[i] = (char)toupper((unsigned char)word[i]);
 for (int i = 0; i < count; ++i) if (strcmp(word, allowed[i]) == 0) return true;
 snprintf(error, LINE_LEN, "ERR SYNTAX expected %s", allowed[0]);
 for (int i = 1; i < count; ++i) snprintf(error + strlen(error), LINE_LEN - strlen(error), "|%s", allowed[i]);
 return false;
}
