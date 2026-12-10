/*
 * Pure C example: duplicate-safe Mastermind scoring.
 * Build anywhere: cc -std=c11 -Wall -Wextra -Werror -pedantic
 *                     examples/mastermind_score.c -o /tmp/score && /tmp/score
 *
 * Assumptions: 4 non-empty valid colors, duplicates allowed.
 * Intentionally independent of ESP-IDF and GPIO; adapt to your game API.
 */
#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

enum { CODE_LEN = 4 };
typedef struct { uint8_t exact, misplaced; } score_t;

static score_t score_code(const uint8_t secret[CODE_LEN],
                          const uint8_t guess[CODE_LEN]) {
    bool secret_used[CODE_LEN] = {false};
    bool guess_used[CODE_LEN] = {false};
    score_t score = {0, 0};

    /* First pass: consume position-perfect matches. */
    for (int i = 0; i < CODE_LEN; ++i) {
        if (secret[i] == guess[i]) {
            secret_used[i] = true;
            guess_used[i] = true;
            ++score.exact;
        }
    }

    /* Second pass: consume remaining colors at most once each. */
    for (int g = 0; g < CODE_LEN; ++g) {
        if (guess_used[g]) continue;
        for (int s = 0; s < CODE_LEN; ++s) {
            if (!secret_used[s] && secret[s] == guess[g]) {
                secret_used[s] = true;
                guess_used[g] = true;
                ++score.misplaced;
                break;
            }
        }
    }
    return score;
}

static void expect(const uint8_t secret[CODE_LEN],
                   const uint8_t guess[CODE_LEN],
                   int exact, int misplaced) {
    score_t got = score_code(secret, guess);
    assert(got.exact == exact);
    assert(got.misplaced == misplaced);
}

int main(void) {
    /* R=1 G=2 B=3 Y=4 P=5 C=6 */
    expect((uint8_t[]){1,2,3,4}, (uint8_t[]){1,2,3,4}, 4, 0);
    expect((uint8_t[]){1,2,3,4}, (uint8_t[]){2,3,4,1}, 0, 4);
    expect((uint8_t[]){1,1,3,2}, (uint8_t[]){1,3,1,4}, 1, 2);
    expect((uint8_t[]){1,1,1,1}, (uint8_t[]){1,1,2,2}, 2, 0);
    expect((uint8_t[]){1,2,3,4}, (uint8_t[]){5,5,6,6}, 0, 0);
    expect((uint8_t[]){1,1,2,2}, (uint8_t[]){2,2,1,1}, 0, 4);
    puts("mastermind_score: all tests passed");
    return 0;
}
