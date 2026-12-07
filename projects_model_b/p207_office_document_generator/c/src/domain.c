#include "common.h"

static const char *const kKinds[] = {"LETTER", "MEMO", "REPORT", "SLIDES"};
static const char *const kStyles[] = {"BASIC", "PRO", "POLISHED"};
static const int64_t kAlertScore = 2000;

static int dom_cmp_id(const void *left, const void *right) {
  const Document *a = (const Document *)left;
  const Document *b = (const Document *)right;
  return strcmp(a->id, b->id);
}

static void dom_copy(char *target, size_t cap, const char *source) {
  size_t length = strlen(source);
  if (length >= cap) {
    length = cap - 1;
  }
  memcpy(target, source, length);
  target[length] = '\0';
}

static int64_t dom_number(const char *text) {
  int64_t value = 0;
  const char *cursor = text;
  for (cursor = text; *cursor != '\0'; cursor++) {
    value = value * 10 + (int64_t)(*cursor - '0');
  }
  return value;
}

static int64_t dom_bonus(const char *style) {
  if (strcmp(style, "PRO") == 0) {
    return 250;
  }
  if (strcmp(style, "POLISHED") == 0) {
    return 500;
  }
  return 0;
}

bool dom_kind_ok(const char *kind) {
  size_t index = 0;
  for (index = 0; index < sizeof(kKinds) / sizeof(kKinds[0]); index++) {
    if (strcmp(kind, kKinds[index]) == 0) {
      return true;
    }
  }
  return false;
}

bool dom_style_ok(const char *style) {
  size_t index = 0;
  for (index = 0; index < sizeof(kStyles) / sizeof(kStyles[0]); index++) {
    if (strcmp(style, kStyles[index]) == 0) {
      return true;
    }
  }
  return false;
}

int64_t dom_score(const Document *doc) {
  return doc->words * 3 + doc->tables * 150 + doc->images * 120 +
         dom_bonus(doc->style);
}

bool dom_alert(const Document *doc) { return dom_score(doc) >= kAlertScore; }

char *dom_encode(const Registry *reg) {
  size_t cap = 32 + (size_t)reg->count * 160;
  char *buffer = malloc(cap);
  size_t offset = 0;
  Document *sorted = NULL;
  int index = 0;
  if (buffer == NULL) {
    return NULL;
  }
  offset += (size_t)snprintf(buffer + offset, cap - offset, "v%" PRId64,
                             reg->version);
  if (reg->count > 0) {
    sorted = malloc(sizeof(Document) * (size_t)reg->count);
    if (sorted == NULL) {
      free(buffer);
      return NULL;
    }
    memcpy(sorted, reg->docs, sizeof(Document) * (size_t)reg->count);
    qsort(sorted, (size_t)reg->count, sizeof(Document), dom_cmp_id);
    for (index = 0; index < reg->count; index++) {
      const Document *doc = &sorted[index];
      offset += (size_t)snprintf(
          buffer + offset, cap - offset,
          ";%s|%s|%s|%" PRId64 "|%" PRId64 "|%" PRId64 "|%" PRId64 "|%" PRId64,
          doc->id, doc->kind, doc->style, doc->words, doc->tables, doc->images,
          doc->created, doc->updated);
    }
    free(sorted);
  }
  return buffer;
}

static char *dom_cut(char **cursor, char sep) {
  char *start = *cursor;
  char *hit = NULL;
  if (start == NULL) {
    return NULL;
  }
  hit = strchr(start, sep);
  if (hit != NULL) {
    *hit = '\0';
    *cursor = hit + 1;
  } else {
    *cursor = NULL;
  }
  return start;
}

StatusCode dom_decode(const char *text, Registry *out) {
  Registry decoded;
  size_t size = strlen(text) + 1;
  char *copy = malloc(size);
  char *cursor = NULL;
  char *chunk = NULL;
  if (copy == NULL) {
    return ST_BAD_ARG;
  }
  memcpy(copy, text, size);
  reg_init(&decoded);
  cursor = copy;
  chunk = dom_cut(&cursor, ';');
  if (chunk == NULL || chunk[0] != 'v') {
    free(copy);
    return ST_BAD_ARG;
  }
  decoded.version = dom_number(chunk + 1);
  while ((chunk = dom_cut(&cursor, ';')) != NULL) {
    Document doc;
    char *fields = chunk;
    char *value = NULL;
    if (decoded.count >= REG_MAX_DOCS) {
      free(copy);
      return ST_EMPTY;
    }
    memset(&doc, 0, sizeof(doc));
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    dom_copy(doc.id, DOC_ID_CAP, value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    dom_copy(doc.kind, DOC_KIND_CAP, value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    dom_copy(doc.style, DOC_STYLE_CAP, value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    doc.words = dom_number(value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    doc.tables = dom_number(value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    doc.images = dom_number(value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    doc.created = dom_number(value);
    value = dom_cut(&fields, '|');
    if (value == NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    doc.updated = dom_number(value);
    if (fields != NULL) {
      free(copy);
      return ST_BAD_ARG;
    }
    decoded.docs[decoded.count] = doc;
    decoded.count += 1;
  }
  free(copy);
  *out = decoded;
  return ST_OK;
}
