#include "app.h"

void format_book(const Book *book, char *out, size_t cap) {
    char tags[MAX_FIELD_LEN];
    tag_str(book, tags);
    snprintf(out, cap, "BOOK %s|%s|%s|%d|%d|%d|%s|%d",
             book->id, book->title, book->author, book->year,
             book->rating, book->pages, tags, score_book(book));
}

static int compare_ints(const void *left, const void *right) {
    int first = *(const int *)left;
    int second = *(const int *)right;
    if (first < second) {
        return -1;
    }
    if (first > second) {
        return 1;
    }
    return 0;
}

int median_pages(int *pages, int count) {
    int middle = 0;
    if (count == 0) {
        return 0;
    }
    qsort(pages, (size_t)count, sizeof(int), compare_ints);
    middle = count / 2;
    if (count % 2 == 1) {
        return pages[middle];
    }
    return (pages[middle - 1] + pages[middle]) / 2;
}

static int count_tag(const Book *books, int count, const char *tag) {
    int total = 0;
    int index = 0;
    while (index < count) {
        int tagIndex = 0;
        while (tagIndex < books[index].tag_count) {
            if (strcmp(books[index].tags[tagIndex], tag) == 0) {
                total += 1;
                break;
            }
            tagIndex += 1;
        }
        index += 1;
    }
    return total;
}

static int appeared_before(const Book *books, int limit, const char *tag) {
    int index = 0;
    while (index < limit) {
        int tagIndex = 0;
        while (tagIndex < books[index].tag_count) {
            if (strcmp(books[index].tags[tagIndex], tag) == 0) {
                return 1;
            }
            tagIndex += 1;
        }
        index += 1;
    }
    return 0;
}

void top_tag(const Book *books, int count, char *out, size_t cap) {
    int bestCount = 0;
    int bookIndex = 0;
    safe_copy(out, cap, "-");
    while (bookIndex < count) {
        int tagIndex = 0;
        while (tagIndex < books[bookIndex].tag_count) {
            const char *tag = books[bookIndex].tags[tagIndex];
            if (!appeared_before(books, bookIndex, tag)) {
                int total = count_tag(books, count, tag);
                if (total > bestCount || (total == bestCount && strcmp(tag, out) < 0)) {
                    bestCount = total;
                    safe_copy(out, cap, tag);
                }
            }
            tagIndex += 1;
        }
        bookIndex += 1;
    }
}

Stats compute_stats(const Book *books, int count) {
    Stats stats;
    int index = 0;
    int ratingSum = 0;
    int *pages = NULL;
    stats.count = count;
    stats.total_pages = 0;
    stats.avg_rating = 0;
    stats.median_pages = 0;
    stats.min_year = 0;
    stats.max_year = 0;
    safe_copy(stats.top_tag, sizeof(stats.top_tag), "-");
    if (count == 0) {
        return stats;
    }
    pages = (int *)malloc(sizeof(int) * (size_t)count);
    if (pages == NULL) {
        return stats;
    }
    stats.min_year = books[0].year;
    stats.max_year = books[0].year;
    while (index < count) {
        stats.total_pages += books[index].pages;
        ratingSum += books[index].rating;
        pages[index] = books[index].pages;
        if (books[index].year < stats.min_year) {
            stats.min_year = books[index].year;
        }
        if (books[index].year > stats.max_year) {
            stats.max_year = books[index].year;
        }
        index += 1;
    }
    stats.avg_rating = ratingSum / count;
    stats.median_pages = median_pages(pages, count);
    top_tag(books, count, stats.top_tag, sizeof(stats.top_tag));
    free(pages);
    return stats;
}

void format_stats(const Stats *stats, char *out, size_t cap) {
    snprintf(out, cap, "STATS %d|%d|%d|%d|%d|%d|%s", stats->count,
             stats->total_pages, stats->avg_rating, stats->median_pages,
             stats->min_year, stats->max_year, stats->top_tag);
}
