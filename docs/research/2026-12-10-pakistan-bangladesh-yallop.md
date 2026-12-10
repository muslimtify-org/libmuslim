# Pakistan and Bangladesh on Yallop's zones

Research date: 2026-12-10. This note records why `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` computes `HIJRI_PREDICATE_YALLOP_A_OR_B` at Islamabad and `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` computes `HIJRI_PREDICATE_YALLOP_A` at Dhaka. It follows `docs/research/2026-11-30-sighting-countries-alignment.md`, where no option in `hijri.h` reached the 90% line for either country.

## What was measured

The starts are the 36 Ramadan, Shawwal and Dhu al-Hijjah starts from 1436 to 1447 H each country announced, the Pakistan and Bangladesh rows of `STARTS` in the round 2 note, whose "Fixtures" section gives every date and its source. Pakistan's are the Central Ruet-e-Hilal Committee's and Bangladesh's the National Moon Sighting Committee's.

Four rules were scored, from Yallop's (1997) and Odeh's (2004) visibility tests as `hijri_yallop_evaluate_evening` and `hijri_odeh_evaluate_evening` compute them:

- Yallop zone A, easily visible.
- Yallop zone A or B, visible in perfect conditions or better.
- Odeh naked eye, `HIJRI_ODEH_VISIBLE_NAKED_EYE`.
- Odeh could be seen by naked eye or better, `HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE` and above.

A start is exact when the rule passes on the evening before it and fails on the evening two days before it. The rule is a day early when it passes two evenings before, so it starts the month a day before the country. It is a day late when it fails on both, so it starts the month a day after the country. The round 2 note counts the same outcomes from the country's side, so its "country a day late" is this note's "rule a day early".

Each entry was also run as a caller runs it, through `hijri_authority_from_gregorian` on each announced start, chained month to month. Its start is exact when that gives day 1 of the announced month, a day late when it gives day 29 or 30 of the month before, and a day early when it gives day 2.

Every row was run with `hijri.h` v0.9.0 by the program under "Program".

## Sites

Each rule is evaluated at the capital and at the westernmost major city, the round 2 note's sites. The coordinates are the library's choice.

| Country | Capital | Westernmost major city |
|---|---|---|
| Pakistan | Islamabad, 33.6844 N, 73.0479 E, 540 m | Karachi, 24.8607 N, 67.0011 E, 10 m |
| Bangladesh | Dhaka, 23.8103 N, 90.4125 E, 4 m | Rajshahi, 24.3745 N, 88.6042 E, 20 m |

## Scores

The program prints everything from here to the end of the cross-validation table.

### Pakistan, 36 starts

| Rule | Site | Exact | Rule a day late | Rule a day early | Exact on starts 1 to 18 | Exact on starts 19 to 36 |
|---|---|---|---|---|---|---|
| Yallop zone A | Islamabad | 29 | 7 | 0 | 15 | 14 |
| Yallop zone A | Karachi | 30 | 6 | 0 | 16 | 14 |
| Yallop zone A or B | Islamabad | 33 | 3 | 0 | 16 | 17 |
| Yallop zone A or B | Karachi | 31 | 2 | 3 | 14 | 17 |
| Odeh naked eye | Islamabad | 30 | 6 | 0 | 15 | 15 |
| Odeh naked eye | Karachi | 31 | 5 | 0 | 16 | 15 |
| Odeh could be naked eye or better | Islamabad | 31 | 2 | 3 | 14 | 17 |
| Odeh could be naked eye or better | Karachi | 29 | 1 | 6 | 12 | 17 |

| Entry, through hijri_authority_from_gregorian | Day 1 on the start | Rule a day late | Rule a day early | Other |
|---|---|---|---|---|
| Ruet-e-Hilal, Pakistan | 33 | 3 | 0 | 0 |

### Bangladesh, 36 starts

| Rule | Site | Exact | Rule a day late | Rule a day early | Exact on starts 1 to 18 | Exact on starts 19 to 36 |
|---|---|---|---|---|---|---|
| Yallop zone A | Dhaka | 35 | 0 | 1 | 17 | 18 |
| Yallop zone A | Rajshahi | 35 | 0 | 1 | 17 | 18 |
| Yallop zone A or B | Dhaka | 29 | 0 | 7 | 14 | 15 |
| Yallop zone A or B | Rajshahi | 29 | 0 | 7 | 14 | 15 |
| Odeh naked eye | Dhaka | 35 | 0 | 1 | 17 | 18 |
| Odeh naked eye | Rajshahi | 35 | 0 | 1 | 17 | 18 |
| Odeh could be naked eye or better | Dhaka | 27 | 0 | 9 | 12 | 15 |
| Odeh could be naked eye or better | Rajshahi | 27 | 0 | 9 | 12 | 15 |

| Entry, through hijri_authority_from_gregorian | Day 1 on the start | Rule a day late | Rule a day early | Other |
|---|---|---|---|---|
| Moon Sighting Committee, Bangladesh | 35 | 0 | 1 | 0 |

### Cross-validation

| Country | Chosen on | Option | Exact there | Exact on the other half |
|---|---|---|---|---|
| Pakistan | starts 1 to 18 | Yallop zone A at Karachi | 16 of 18 | 14 of 18 |
| Pakistan | starts 19 to 36 | Yallop zone A or B at Islamabad | 17 of 18 | 16 of 18 |
| Bangladesh | starts 1 to 18 | Yallop zone A at Dhaka | 17 of 18 | 18 of 18 |
| Bangladesh | starts 19 to 36 | Yallop zone A at Dhaka | 18 of 18 | 17 of 18 |

## The cross-validation

The cross-validation chooses, for each country, the option with the most exact starts on one half of its rows among the 8 above, ties going to the first listed, and scores it on the other half.

For Bangladesh it chooses zone A at Dhaka on both halves, and that scores 18 of 18 and 17 of 18 on the half it was not chosen on, 35 of 36 together.

For Pakistan the halves disagree. Chosen on starts 19 to 36, zone A or B at Islamabad scores 16 of 18 on starts 1 to 18. On starts 1 to 18, three options tie at 16: zone A at Karachi, zone A or B at Islamabad and Odeh naked eye at Karachi. The tie goes to zone A at Karachi, listed first, which scores 14 of 18 on starts 19 to 36. Held out, the choices score 30 of 36 together. Zone A or B at Islamabad is best on all 36, best on starts 19 to 36, and tied for best on starts 1 to 18.

## Why each entry uses its zone

Pakistan uses zone A or B at Islamabad. It is exact on 33 of 36, the most of any option for Pakistan, and it is never a day early: its 3 misses are months where the committee started a day before the rule. Karachi scores one more than Islamabad for zone A and for Odeh naked eye, but no option at Karachi reaches 33, and zone A or B there is a day early on 3 starts. The stricter zone A at Islamabad is a day late on 7.

Bangladesh uses zone A at Dhaka. It is exact on 35 of 36 and a day early on 1. Zone A or B is a day early on 7. Rajshahi scores the same as Dhaka for every rule. Odeh naked eye ties zone A at 35, and Yallop was kept so that both entries use one model.

Both rules are Yallop's published bounds, q above 0.216 for zone A and above -0.014 for zone B, with no threshold fitted to the starts.

## The entries' counts

The registry counts a start supported when the entry's rule passes on the evening before it, whether or not it also passed two evenings before, and counts it early when it passes two evenings before. Supported is exact plus early. For Pakistan that is 33 plus 0, the entry's `validated_supported` of 33 of 36 with 0 early. For Bangladesh it is 35 plus 1, `validated_supported` 36 of 36 with 1 early, the start of 2018-05-18 that `test_bangladesh_official_calendar` pins. Through `hijri_authority_from_gregorian` the entries give day 1 on the start 33 and 35 times, the same as the evening counts at the capital.

## Program

Build and run from the repository root with `cc -O2 -std=c11 -I. -o yallop_score yallop_score.c -lm && ./yallop_score`. Its output is the tables under "Scores". It takes about 2 seconds.

```c
/* Scores Yallop's and Odeh's zones against the Ramadan, Shawwal and
 * Dhu al-Hijjah starts Pakistan and Bangladesh announced, 1436 to 1447 H,
 * then the two registry entries, then a half-split cross-validation. The
 * starts are the Pakistan and Bangladesh rows of STARTS in
 * docs/research/2026-11-30-sighting-countries-alignment.md.
 * Build from the repository root:
 *   cc -O2 -std=c11 -I. -o yallop_score yallop_score.c -lm && ./yallop_score */
#define HIJRI_IMPLEMENTATION
#include "hijri.h"
#include <stdio.h>

#define N 36

/* Hijri year, Hijri month, Gregorian y, m, d of day 1, in fixture order. */
static const int PAKISTAN[N][5] = {
    {1436, 9, 2015, 6, 19},  {1436, 10, 2015, 7, 18}, {1436, 12, 2015, 9, 16},
    {1437, 9, 2016, 6, 7},   {1437, 10, 2016, 7, 6},  {1437, 12, 2016, 9, 4},
    {1438, 9, 2017, 5, 28},  {1438, 10, 2017, 6, 26}, {1438, 12, 2017, 8, 24},
    {1439, 9, 2018, 5, 17},  {1439, 10, 2018, 6, 16}, {1439, 12, 2018, 8, 13},
    {1440, 9, 2019, 5, 7},   {1440, 10, 2019, 6, 5},  {1440, 12, 2019, 8, 3},
    {1441, 9, 2020, 4, 25},  {1441, 10, 2020, 5, 24}, {1441, 12, 2020, 7, 23},
    {1442, 9, 2021, 4, 14},  {1442, 10, 2021, 5, 13}, {1442, 12, 2021, 7, 12},
    {1443, 9, 2022, 4, 3},   {1443, 10, 2022, 5, 3},  {1443, 12, 2022, 7, 1},
    {1444, 9, 2023, 3, 23},  {1444, 10, 2023, 4, 22}, {1444, 12, 2023, 6, 20},
    {1445, 9, 2024, 3, 12},  {1445, 10, 2024, 4, 10}, {1445, 12, 2024, 6, 8},
    {1446, 9, 2025, 3, 2},   {1446, 10, 2025, 3, 31}, {1446, 12, 2025, 5, 29},
    {1447, 9, 2026, 2, 19},  {1447, 10, 2026, 3, 21}, {1447, 12, 2026, 5, 18},
};
static const int BANGLADESH[N][5] = {
    {1436, 9, 2015, 6, 19},  {1436, 10, 2015, 7, 18}, {1436, 12, 2015, 9, 16},
    {1437, 9, 2016, 6, 7},   {1437, 10, 2016, 7, 7},  {1437, 12, 2016, 9, 4},
    {1438, 9, 2017, 5, 28},  {1438, 10, 2017, 6, 26}, {1438, 12, 2017, 8, 24},
    {1439, 9, 2018, 5, 18},  {1439, 10, 2018, 6, 16}, {1439, 12, 2018, 8, 13},
    {1440, 9, 2019, 5, 7},   {1440, 10, 2019, 6, 5},  {1440, 12, 2019, 8, 3},
    {1441, 9, 2020, 4, 25},  {1441, 10, 2020, 5, 25}, {1441, 12, 2020, 7, 23},
    {1442, 9, 2021, 4, 14},  {1442, 10, 2021, 5, 14}, {1442, 12, 2021, 7, 12},
    {1443, 9, 2022, 4, 3},   {1443, 10, 2022, 5, 3},  {1443, 12, 2022, 7, 1},
    {1444, 9, 2023, 3, 24},  {1444, 10, 2023, 4, 22}, {1444, 12, 2023, 6, 20},
    {1445, 9, 2024, 3, 12},  {1445, 10, 2024, 4, 11}, {1445, 12, 2024, 6, 8},
    {1446, 9, 2025, 3, 2},   {1446, 10, 2025, 3, 31}, {1446, 12, 2025, 5, 29},
    {1447, 9, 2026, 2, 19},  {1447, 10, 2026, 3, 21}, {1447, 12, 2026, 5, 19},
};

/* Capital first, western city second, as in the round 2 note. */
static const struct {
  const char *name;
  const int (*rows)[5];
  HijriAuthority entry;
  HijriLocation site[2];
} COUNTRIES[] = {
    {"Pakistan", PAKISTAN, HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL,
     {{33.6844, 73.0479, 540.0, "Islamabad"},
      {24.8607, 67.0011, 10.0, "Karachi"}}},
    {"Bangladesh", BANGLADESH, HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING,
     {{23.8103, 90.4125, 4.0, "Dhaka"}, {24.3745, 88.6042, 20.0, "Rajshahi"}}},
};

#define N_RULES 4
static const char *RULES[N_RULES] = {
    "Yallop zone A", "Yallop zone A or B", "Odeh naked eye",
    "Odeh could be naked eye or better"};

/* Whether rule r passes on the evening `back` days before row i's start. */
static int passes(const int (*rows)[5], int i, int back, int r,
                  const HijriLocation *loc) {
  int y, m;
  double d;
  hijri_gregorian_from_jd(
      floor(hijri_jd_from_gregorian(rows[i][2], rows[i][3], rows[i][4])) -
          back + 0.5,
      &y, &m, &d);
  if (r < 2) {
    HijriYallopZone z =
        hijri_yallop_evaluate_evening(y, m, (int)floor(d), loc).zone;
    return r == 0 ? z == HIJRI_YALLOP_A_EASILY_VISIBLE
                  : z <= HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS;
  } else {
    HijriOdehZone z = hijri_odeh_evaluate_evening(y, m, (int)floor(d), loc).zone;
    return r == 2 ? z == HIJRI_ODEH_VISIBLE_NAKED_EYE
                  : z >= HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE;
  }
}

enum { EXACT, LATE, EARLY };

/* Exact: passes the evening before, fails two before. Early: passes two
 * before, so the rule starts the month a day before the country. Late:
 * fails both, so the rule starts it a day after. */
static int outcome[2][2 * N_RULES][N];

int main(void) {
  int c, o, i, h;
  for (c = 0; c < 2; c++) {
    const int (*rows)[5] = COUNTRIES[c].rows;
    int n[4] = {0, 0, 0, 0};
    printf("### %s, %d starts\n\n", COUNTRIES[c].name, N);
    printf("| Rule | Site | Exact | Rule a day late | Rule a day early | "
           "Exact on starts 1 to 18 | Exact on starts 19 to 36 |\n"
           "|---|---|---|---|---|---|---|\n");
    for (o = 0; o < 2 * N_RULES; o++) {
      int k[3] = {0, 0, 0}, first = 0;
      const HijriLocation *loc = &COUNTRIES[c].site[o % 2];
      for (i = 0; i < N; i++) {
        int r = o / 2;
        int v = passes(rows, i, 2, r, loc)   ? EARLY
                : passes(rows, i, 1, r, loc) ? EXACT
                                             : LATE;
        outcome[c][o][i] = v;
        k[v]++;
        first += i < N / 2 && v == EXACT;
      }
      printf("| %s | %s | %d | %d | %d | %d | %d |\n", RULES[o / 2],
             loc->name, k[EXACT], k[LATE], k[EARLY], first, k[EXACT] - first);
    }
    /* The entry, chained month to month: the day it gives for the start. */
    for (i = 0; i < N; i++) {
      HijriDate t;
      int pm = rows[i][1] == 1 ? 12 : rows[i][1] - 1;
      int ok = hijri_authority_from_gregorian(COUNTRIES[c].entry, rows[i][2],
                                              rows[i][3], rows[i][4], &t) ==
               HIJRI_AUTHORITY_IN_RULE_PERIOD;
      if (ok && t.year == rows[i][0] && t.month == rows[i][1] && t.day == 1)
        n[0]++;
      else if (ok && t.month == pm && t.day >= 29)
        n[1]++;
      else if (ok && t.month == rows[i][1] && t.day == 2)
        n[2]++;
      else
        n[3]++;
    }
    printf("\n| Entry, through hijri_authority_from_gregorian | Day 1 on the "
           "start | Rule a day late | Rule a day early | Other |\n"
           "|---|---|---|---|---|\n| %s | %d | %d | %d | %d |\n\n",
           hijri_authority_get(COUNTRIES[c].entry)->name, n[0], n[1], n[2],
           n[3]);
  }
  printf("### Cross-validation\n\n| Country | Chosen on | Option | Exact "
         "there | Exact on the other half |\n|---|---|---|---|---|\n");
  for (c = 0; c < 2; c++)
    for (h = 0; h < 2; h++) {
      int from = h ? N / 2 : 0, to = from + N / 2;
      int ofrom = h ? 0 : N / 2, oto = ofrom + N / 2;
      int best = -1, best_n = -1, held = 0;
      for (o = 0; o < 2 * N_RULES; o++) {
        int k = 0;
        for (i = from; i < to; i++)
          k += outcome[c][o][i] == EXACT;
        if (k > best_n) {
          best_n = k;
          best = o;
        }
      }
      for (i = ofrom; i < oto; i++)
        held += outcome[c][best][i] == EXACT;
      printf("| %s | starts %d to %d | %s at %s | %d of %d | %d of %d |\n",
             COUNTRIES[c].name, from + 1, to, RULES[best / 2],
             COUNTRIES[c].site[best % 2].name, best_n, N / 2, held, N / 2);
    }
  return 0;
}
```
