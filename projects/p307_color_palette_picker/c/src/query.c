#include "app.h"

void print_palette(const Photo *photo)
{
    printf("PALETTE %s %d\n", photo->pid, photo->palette_count);
    for (int i = 0; i < photo->palette_count; i += 1) {
        Color color;
        char buffer[8];
        color.r = photo->palette[i].r;
        color.g = photo->palette[i].g;
        color.b = photo->palette[i].b;
        format_hex(&color, buffer);
        printf("%s %d\n", buffer, photo->palette[i].count);
    }
}

static int distance_sq(const Color *a, const Color *b)
{
    int dr = a->r - b->r;
    int dg = a->g - b->g;
    int db = a->b - b->b;
    return dr * dr + dg * dg + db * db;
}

int match_best(const Photo *photo, const Color *target, Color *best)
{
    char best_text[8];
    char candidate_text[8];
    int best_dist = 0;
    *best = (Color){photo->palette[0].r, photo->palette[0].g, photo->palette[0].b};
    best_dist = distance_sq(best, target);
    format_hex(best, best_text);
    for (int i = 1; i < photo->palette_count; i += 1) {
        Color candidate;
        candidate.r = photo->palette[i].r;
        candidate.g = photo->palette[i].g;
        candidate.b = photo->palette[i].b;
        int dist = distance_sq(&candidate, target);
        if (dist < best_dist) {
            *best = candidate;
            best_dist = dist;
            format_hex(best, best_text);
            continue;
        }
        if (dist == best_dist) {
            format_hex(&candidate, candidate_text);
            if (strcmp(candidate_text, best_text) < 0) {
                *best = candidate;
                best_dist = dist;
                format_hex(best, best_text);
            }
        }
    }
    return best_dist;
}

void print_match(const Photo *photo, const Color *target)
{
    Color best;
    char buffer[8];
    int dist = match_best(photo, target, &best);
    format_hex(&best, buffer);
    printf("MATCH %s %d\n", buffer, dist);
}
