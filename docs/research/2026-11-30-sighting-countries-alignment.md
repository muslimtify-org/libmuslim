# Pakistan, Bangladesh, Nigeria, Iraq and Afghanistan against every calendar in hijri.h

Research date: 2026-11-30. This note measures, for five countries that decide each month by sighting, which calendar in `hijri.h` best predicts the days they start Ramadan, Shawwal and Dhu al-Hijjah. It follows `docs/research/2026-11-18-gulf-levant-saudi-alignment.md` and uses that note's Saudi Supreme Court fixture.

## What was measured

Day 1 of Ramadan, Shawwal and Dhu al-Hijjah from 1436 to 1447 H, as each country's official body announced it:

- Pakistan: the Central Ruet-e-Hilal Committee. The unofficial Peshawar committee's days are noted in the fixture, not scored.
- Bangladesh: the National Moon Sighting Committee.
- Nigeria: the Sultan of Sokoto, through the Nigerian Supreme Council for Islamic Affairs.
- Iraq: the Sunni Endowment. Shia authorities are noted where the press shows them, not scored.
- Afghanistan: the government of the day, the Islamic Republic up to August 2021 and the Taliban administration after. 4 of its 16 sourced starts fall in the Republic era.

Every date was read on a fetched page, and months no page gave are left out. Dhu al-Hijjah is stated or derived as Eid al-Adha minus 9 days, flagged derived. A row the fixture marks "snippet only" rests on a search result rather than a fetched page and is not scored, which removes Iraq's Shawwal 1442. Nearly every source is press: the official sites and agencies of all five countries refused automated fetches or could not be found, except Nigeria's NSCIA site, which gives about 17 of its rows.

## Sites

Each local predicate is evaluated at the capital and at the westernmost major city. The coordinates are the library's choice.

| Country | Capital | Westernmost major city |
|---|---|---|
| Pakistan | Islamabad, 33.6844 N, 73.0479 E, 540 m | Karachi, 24.8607 N, 67.0011 E, 10 m |
| Bangladesh | Dhaka, 23.8103 N, 90.4125 E, 4 m | Rajshahi, 24.3745 N, 88.6042 E, 20 m |
| Nigeria | Abuja, 9.0765 N, 7.3986 E, 476 m | Lagos, 6.5244 N, 3.3792 E, 41 m |
| Iraq | Baghdad, 33.3152 N, 44.3661 E, 34 m | Mosul, 36.3489 N, 43.1577 E, 223 m |
| Afghanistan | Kabul, 34.5553 N, 69.2075 E, 1791 m | Herat, 34.3529 N, 62.2040 E, 920 m |

## Options and measure

Callable options are what a caller can run: the Umm al-Qura table, the Diyanet and KHGT global rules and the Egypt entry through their converters, and each local predicate at one site through `hijri_from_gregorian_with_local_predicate`. For each announced start, the option's date says day 1 of the stated month (exact), day 2 (the country is a day late), day 29 or 30 of the month before (the country is a day early), or anything else, a failed conversion included (other).

Two kinds of option are information only, because no function computes them. The Saudi Supreme Court is compared date against date. "At either site" passes when the predicate passes at either site on the evening before the start and at neither on the evening two days before (exact). Passing two evenings before as well is the country a day late, and failing the evening before is the country a day early.

## Scores

### Pakistan, 36 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 6 | 28 | 0 | 2 |
| Diyanet global rule | yes | 6 | 30 | 0 | 0 |
| KHGT | yes | 5 | 29 | 0 | 2 |
| Egypt entry | yes | 8 | 26 | 0 | 2 |
| MABIMS 2021 at Islamabad | yes | 26 | 10 | 0 | 0 |
| MABIMS 2021 at Karachi | yes | 26 | 10 | 0 | 0 |
| Wujudul Hilal at Islamabad | yes | 10 | 24 | 0 | 2 |
| Wujudul Hilal at Karachi | yes | 9 | 25 | 0 | 2 |
| lag at least 5 min at Islamabad | yes | 12 | 24 | 0 | 0 |
| lag at least 5 min at Karachi | yes | 11 | 25 | 0 | 0 |
| conjunction and moonset at Islamabad | yes | 10 | 24 | 0 | 2 |
| conjunction and moonset at Karachi | yes | 9 | 25 | 0 | 2 |
| altitude 5, elongation 8 at Islamabad | yes | 27 | 9 | 0 | 0 |
| altitude 5, elongation 8 at Karachi | yes | 26 | 10 | 0 | 0 |
| Egypt's rule at Islamabad | yes | 28 | 8 | 0 | 0 |
| Egypt's rule at Karachi | yes | 27 | 9 | 0 | 0 |
| Saudi Supreme Court | no | 7 | 29 | 0 | 0 |
| MABIMS 2021 at either site | no | 26 | 10 | 0 | 0 |
| Wujudul Hilal at either site | no | 8 | 28 | 0 | 0 |
| lag at least 5 min at either site | no | 10 | 26 | 0 | 0 |
| conjunction and moonset at either site | no | 8 | 28 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 26 | 10 | 0 | 0 |
| Egypt's rule at either site | no | 27 | 9 | 0 | 0 |

### Bangladesh, 36 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 0 | 33 | 0 | 3 |
| Diyanet global rule | yes | 1 | 33 | 0 | 2 |
| KHGT | yes | 0 | 32 | 0 | 4 |
| Egypt entry | yes | 2 | 31 | 0 | 3 |
| MABIMS 2021 at Dhaka | yes | 19 | 17 | 0 | 0 |
| MABIMS 2021 at Rajshahi | yes | 19 | 17 | 0 | 0 |
| Wujudul Hilal at Dhaka | yes | 4 | 30 | 0 | 2 |
| Wujudul Hilal at Rajshahi | yes | 4 | 30 | 0 | 2 |
| lag at least 5 min at Dhaka | yes | 7 | 29 | 0 | 0 |
| lag at least 5 min at Rajshahi | yes | 6 | 30 | 0 | 0 |
| conjunction and moonset at Dhaka | yes | 4 | 30 | 0 | 2 |
| conjunction and moonset at Rajshahi | yes | 4 | 30 | 0 | 2 |
| altitude 5, elongation 8 at Dhaka | yes | 23 | 13 | 0 | 0 |
| altitude 5, elongation 8 at Rajshahi | yes | 22 | 14 | 0 | 0 |
| Egypt's rule at Dhaka | yes | 21 | 15 | 0 | 0 |
| Egypt's rule at Rajshahi | yes | 21 | 15 | 0 | 0 |
| Saudi Supreme Court | no | 0 | 36 | 0 | 0 |
| MABIMS 2021 at either site | no | 19 | 17 | 0 | 0 |
| Wujudul Hilal at either site | no | 3 | 33 | 0 | 0 |
| lag at least 5 min at either site | no | 6 | 30 | 0 | 0 |
| conjunction and moonset at either site | no | 3 | 33 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 22 | 14 | 0 | 0 |
| Egypt's rule at either site | no | 21 | 15 | 0 | 0 |

### Nigeria, 35 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 32 | 3 | 0 | 0 |
| Diyanet global rule | yes | 32 | 2 | 1 | 0 |
| KHGT | yes | 31 | 4 | 0 | 0 |
| Egypt entry | yes | 30 | 3 | 2 | 0 |
| MABIMS 2021 at Abuja | yes | 27 | 0 | 8 | 0 |
| MABIMS 2021 at Lagos | yes | 27 | 0 | 8 | 0 |
| Wujudul Hilal at Abuja | yes | 29 | 4 | 2 | 0 |
| Wujudul Hilal at Lagos | yes | 29 | 4 | 2 | 0 |
| lag at least 5 min at Abuja | yes | 29 | 4 | 2 | 0 |
| lag at least 5 min at Lagos | yes | 29 | 4 | 2 | 0 |
| conjunction and moonset at Abuja | yes | 29 | 4 | 2 | 0 |
| conjunction and moonset at Lagos | yes | 29 | 4 | 2 | 0 |
| altitude 5, elongation 8 at Abuja | yes | 22 | 0 | 13 | 0 |
| altitude 5, elongation 8 at Lagos | yes | 24 | 0 | 11 | 0 |
| Egypt's rule at Abuja | yes | 22 | 0 | 13 | 0 |
| Egypt's rule at Lagos | yes | 24 | 0 | 11 | 0 |
| Saudi Supreme Court | no | 35 | 0 | 0 | 0 |
| MABIMS 2021 at either site | no | 27 | 0 | 8 | 0 |
| Wujudul Hilal at either site | no | 28 | 7 | 0 | 0 |
| lag at least 5 min at either site | no | 31 | 4 | 0 | 0 |
| conjunction and moonset at either site | no | 28 | 7 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 24 | 0 | 11 | 0 |
| Egypt's rule at either site | no | 24 | 0 | 11 | 0 |

### Iraq, 22 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 21 | 1 | 0 | 0 |
| Diyanet global rule | yes | 20 | 1 | 1 | 0 |
| KHGT | yes | 21 | 1 | 0 | 0 |
| Egypt entry | yes | 19 | 1 | 2 | 0 |
| MABIMS 2021 at Baghdad | yes | 14 | 0 | 8 | 0 |
| MABIMS 2021 at Mosul | yes | 13 | 0 | 9 | 0 |
| Wujudul Hilal at Baghdad | yes | 19 | 1 | 2 | 0 |
| Wujudul Hilal at Mosul | yes | 19 | 1 | 2 | 0 |
| lag at least 5 min at Baghdad | yes | 19 | 1 | 2 | 0 |
| lag at least 5 min at Mosul | yes | 19 | 1 | 2 | 0 |
| conjunction and moonset at Baghdad | yes | 19 | 1 | 2 | 0 |
| conjunction and moonset at Mosul | yes | 19 | 1 | 2 | 0 |
| altitude 5, elongation 8 at Baghdad | yes | 10 | 0 | 12 | 0 |
| altitude 5, elongation 8 at Mosul | yes | 9 | 0 | 13 | 0 |
| Egypt's rule at Baghdad | yes | 7 | 0 | 15 | 0 |
| Egypt's rule at Mosul | yes | 8 | 0 | 14 | 0 |
| Saudi Supreme Court | no | 21 | 1 | 0 | 0 |
| MABIMS 2021 at either site | no | 14 | 0 | 8 | 0 |
| Wujudul Hilal at either site | no | 21 | 1 | 0 | 0 |
| lag at least 5 min at either site | no | 20 | 1 | 1 | 0 |
| conjunction and moonset at either site | no | 21 | 1 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 10 | 0 | 12 | 0 |
| Egypt's rule at either site | no | 8 | 0 | 14 | 0 |

### Afghanistan, 16 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 12 | 2 | 2 | 0 |
| Diyanet global rule | yes | 10 | 3 | 3 | 0 |
| KHGT | yes | 11 | 3 | 2 | 0 |
| Egypt entry | yes | 12 | 1 | 3 | 0 |
| MABIMS 2021 at Kabul | yes | 5 | 1 | 10 | 0 |
| MABIMS 2021 at Herat | yes | 5 | 1 | 10 | 0 |
| Wujudul Hilal at Kabul | yes | 12 | 1 | 3 | 0 |
| Wujudul Hilal at Herat | yes | 12 | 1 | 3 | 0 |
| lag at least 5 min at Kabul | yes | 10 | 1 | 5 | 0 |
| lag at least 5 min at Herat | yes | 11 | 1 | 4 | 0 |
| conjunction and moonset at Kabul | yes | 12 | 1 | 3 | 0 |
| conjunction and moonset at Herat | yes | 12 | 1 | 3 | 0 |
| altitude 5, elongation 8 at Kabul | yes | 5 | 1 | 10 | 0 |
| altitude 5, elongation 8 at Herat | yes | 5 | 1 | 10 | 0 |
| Egypt's rule at Kabul | yes | 6 | 0 | 10 | 0 |
| Egypt's rule at Herat | yes | 6 | 0 | 10 | 0 |
| Saudi Supreme Court | no | 12 | 2 | 2 | 0 |
| MABIMS 2021 at either site | no | 5 | 1 | 10 | 0 |
| Wujudul Hilal at either site | no | 11 | 2 | 3 | 0 |
| lag at least 5 min at either site | no | 10 | 2 | 4 | 0 |
| conjunction and moonset at either site | no | 11 | 2 | 3 | 0 |
| altitude 5, elongation 8 at either site | no | 5 | 1 | 10 | 0 |
| Egypt's rule at either site | no | 6 | 0 | 10 | 0 |

### Summary

| Country | Starts | Best callable option | Exact | Use |
|---|---|---|---|---|
| Pakistan | 36 | Egypt's rule at Islamabad | 28 | no good fit |
| Bangladesh | 36 | altitude 5, elongation 8 at Dhaka | 23 | no good fit |
| Nigeria | 35 | Umm al-Qura table | 32 | Umm al-Qura table |
| Iraq | 22 | Umm al-Qura table | 21 | Umm al-Qura table |
| Afghanistan | 16 | Umm al-Qura table | 12 | no good fit |

## The map

The rule was fixed before scoring. A country's "Use" is the callable option with the most exact starts, ties going to the first listed, which is the Umm al-Qura table. It is recommended when exact on at least 90% of the country's sourced starts. Otherwise the row reads "no good fit" and names that option. Fewer than 12 sourced starts would read "insufficient record", which no country here hit.

## What the scores say

- Nigeria and Iraq's Sunni Endowment follow the Saudi court: Nigeria on all 35 of its starts, Iraq on 21 of 22. The Umm al-Qura table predicts them at 32 of 35 and 21 of 22, above the 90% line.
- Afghanistan follows the Saudi court on 12 of its 16 starts. The table, the Egypt entry, Wujudul Hilal, and conjunction and moonset tie at 12, below the line. Its record is the thinnest here.
- Pakistan sights for itself and is usually a day after Saudi Arabia: the table is exact on only 6 of 36 and the court on 7. A visibility threshold fits it far better, Egypt's rule at Islamabad at 28 of 36, then the 5 and 8 degree rule at Islamabad at 27, but nothing reaches the line.
- Bangladesh is a day after the Saudi court on every one of its 36 starts. The 5 and 8 degree rule at Dhaka is its best fit at 23 of 36.
- The second site changed little: for any one predicate the two sites differ by at most two starts, and evaluating at either site never beat a country's best callable option.

For Pakistan, Bangladesh and Afghanistan, and for months the table misses elsewhere, pass the country's announced starts to `hijri_authority_from_gregorian_announced`.

Pakistan and Bangladesh have entries on Yallop's visibility zones, scored on these starts in `docs/research/2026-12-10-pakistan-bangladesh-yallop.md`.

## Program

Build from the repository root with `cc -O2 -std=c11 -I. -o score score.c -lm && ./score`. Its output is the tables under "Scores". It takes about 40 seconds, most of it in the two global rules.

```c
/* Scores announced Ramadan, Shawwal and Dhu al-Hijjah starts of five
 * countries that decide by sighting against every calendar in hijri.h.
 * The Saudi rows are the Supreme Court fixture of
 * docs/research/2026-11-18-gulf-levant-saudi-alignment.md.
 * Build from the repository root:
 *   cc -O2 -std=c11 -I. -o score score.c -lm && ./score */
#define HIJRI_IMPLEMENTATION
#include "hijri.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  const char *country;
  int hy, hm, y, m, d;
} Start;

static const Start STARTS[] = {
    {"Pakistan", 1436, 9, 2015, 6, 19},
    {"Pakistan", 1436, 10, 2015, 7, 18},
    {"Pakistan", 1436, 12, 2015, 9, 16},
    {"Pakistan", 1437, 9, 2016, 6, 7},
    {"Pakistan", 1437, 10, 2016, 7, 6},
    {"Pakistan", 1437, 12, 2016, 9, 4},
    {"Pakistan", 1438, 9, 2017, 5, 28},
    {"Pakistan", 1438, 10, 2017, 6, 26},
    {"Pakistan", 1438, 12, 2017, 8, 24},
    {"Pakistan", 1439, 9, 2018, 5, 17},
    {"Pakistan", 1439, 10, 2018, 6, 16},
    {"Pakistan", 1439, 12, 2018, 8, 13},
    {"Pakistan", 1440, 9, 2019, 5, 7},
    {"Pakistan", 1440, 10, 2019, 6, 5},
    {"Pakistan", 1440, 12, 2019, 8, 3},
    {"Pakistan", 1441, 9, 2020, 4, 25},
    {"Pakistan", 1441, 10, 2020, 5, 24},
    {"Pakistan", 1441, 12, 2020, 7, 23},
    {"Pakistan", 1442, 9, 2021, 4, 14},
    {"Pakistan", 1442, 10, 2021, 5, 13},
    {"Pakistan", 1442, 12, 2021, 7, 12},
    {"Pakistan", 1443, 9, 2022, 4, 3},
    {"Pakistan", 1443, 10, 2022, 5, 3},
    {"Pakistan", 1443, 12, 2022, 7, 1},
    {"Pakistan", 1444, 9, 2023, 3, 23},
    {"Pakistan", 1444, 10, 2023, 4, 22},
    {"Pakistan", 1444, 12, 2023, 6, 20},
    {"Pakistan", 1445, 9, 2024, 3, 12},
    {"Pakistan", 1445, 10, 2024, 4, 10},
    {"Pakistan", 1445, 12, 2024, 6, 8},
    {"Pakistan", 1446, 9, 2025, 3, 2},
    {"Pakistan", 1446, 10, 2025, 3, 31},
    {"Pakistan", 1446, 12, 2025, 5, 29},
    {"Pakistan", 1447, 9, 2026, 2, 19},
    {"Pakistan", 1447, 10, 2026, 3, 21},
    {"Pakistan", 1447, 12, 2026, 5, 18},
    {"Bangladesh", 1436, 9, 2015, 6, 19},
    {"Bangladesh", 1436, 10, 2015, 7, 18},
    {"Bangladesh", 1436, 12, 2015, 9, 16},
    {"Bangladesh", 1437, 9, 2016, 6, 7},
    {"Bangladesh", 1437, 10, 2016, 7, 7},
    {"Bangladesh", 1437, 12, 2016, 9, 4},
    {"Bangladesh", 1438, 9, 2017, 5, 28},
    {"Bangladesh", 1438, 10, 2017, 6, 26},
    {"Bangladesh", 1438, 12, 2017, 8, 24},
    {"Bangladesh", 1439, 9, 2018, 5, 18},
    {"Bangladesh", 1439, 10, 2018, 6, 16},
    {"Bangladesh", 1439, 12, 2018, 8, 13},
    {"Bangladesh", 1440, 9, 2019, 5, 7},
    {"Bangladesh", 1440, 10, 2019, 6, 5},
    {"Bangladesh", 1440, 12, 2019, 8, 3},
    {"Bangladesh", 1441, 9, 2020, 4, 25},
    {"Bangladesh", 1441, 10, 2020, 5, 25},
    {"Bangladesh", 1441, 12, 2020, 7, 23},
    {"Bangladesh", 1442, 9, 2021, 4, 14},
    {"Bangladesh", 1442, 10, 2021, 5, 14},
    {"Bangladesh", 1442, 12, 2021, 7, 12},
    {"Bangladesh", 1443, 9, 2022, 4, 3},
    {"Bangladesh", 1443, 10, 2022, 5, 3},
    {"Bangladesh", 1443, 12, 2022, 7, 1},
    {"Bangladesh", 1444, 9, 2023, 3, 24},
    {"Bangladesh", 1444, 10, 2023, 4, 22},
    {"Bangladesh", 1444, 12, 2023, 6, 20},
    {"Bangladesh", 1445, 9, 2024, 3, 12},
    {"Bangladesh", 1445, 10, 2024, 4, 11},
    {"Bangladesh", 1445, 12, 2024, 6, 8},
    {"Bangladesh", 1446, 9, 2025, 3, 2},
    {"Bangladesh", 1446, 10, 2025, 3, 31},
    {"Bangladesh", 1446, 12, 2025, 5, 29},
    {"Bangladesh", 1447, 9, 2026, 2, 19},
    {"Bangladesh", 1447, 10, 2026, 3, 21},
    {"Bangladesh", 1447, 12, 2026, 5, 19},
    {"Nigeria", 1436, 9, 2015, 6, 18},
    {"Nigeria", 1436, 10, 2015, 7, 17},
    {"Nigeria", 1436, 12, 2015, 9, 15},
    {"Nigeria", 1437, 9, 2016, 6, 6},
    {"Nigeria", 1437, 10, 2016, 7, 6},
    {"Nigeria", 1437, 12, 2016, 9, 3},
    {"Nigeria", 1438, 9, 2017, 5, 27},
    {"Nigeria", 1438, 10, 2017, 6, 25},
    {"Nigeria", 1438, 12, 2017, 8, 23},
    {"Nigeria", 1439, 9, 2018, 5, 17},
    {"Nigeria", 1439, 10, 2018, 6, 15},
    {"Nigeria", 1439, 12, 2018, 8, 12},
    {"Nigeria", 1440, 9, 2019, 5, 6},
    {"Nigeria", 1440, 10, 2019, 6, 4},
    {"Nigeria", 1441, 9, 2020, 4, 24},
    {"Nigeria", 1441, 10, 2020, 5, 24},
    {"Nigeria", 1441, 12, 2020, 7, 22},
    {"Nigeria", 1442, 9, 2021, 4, 13},
    {"Nigeria", 1442, 10, 2021, 5, 13},
    {"Nigeria", 1442, 12, 2021, 7, 11},
    {"Nigeria", 1443, 9, 2022, 4, 2},
    {"Nigeria", 1443, 10, 2022, 5, 2},
    {"Nigeria", 1443, 12, 2022, 6, 30},
    {"Nigeria", 1444, 9, 2023, 3, 23},
    {"Nigeria", 1444, 10, 2023, 4, 21},
    {"Nigeria", 1444, 12, 2023, 6, 19},
    {"Nigeria", 1445, 9, 2024, 3, 11},
    {"Nigeria", 1445, 10, 2024, 4, 10},
    {"Nigeria", 1445, 12, 2024, 6, 7},
    {"Nigeria", 1446, 9, 2025, 3, 1},
    {"Nigeria", 1446, 10, 2025, 3, 30},
    {"Nigeria", 1446, 12, 2025, 5, 28},
    {"Nigeria", 1447, 9, 2026, 2, 18},
    {"Nigeria", 1447, 10, 2026, 3, 20},
    {"Nigeria", 1447, 12, 2026, 5, 18},
    {"Iraq", 1438, 9, 2017, 5, 27},
    {"Iraq", 1440, 9, 2019, 5, 6},
    {"Iraq", 1441, 9, 2020, 4, 24},
    {"Iraq", 1442, 9, 2021, 4, 13},
    {"Iraq", 1443, 9, 2022, 4, 2},
    {"Iraq", 1444, 9, 2023, 3, 23},
    {"Iraq", 1445, 9, 2024, 3, 11},
    {"Iraq", 1446, 9, 2025, 3, 1},
    {"Iraq", 1447, 9, 2026, 2, 18},
    {"Iraq", 1438, 10, 2017, 6, 25},
    {"Iraq", 1443, 10, 2022, 5, 2},
    {"Iraq", 1444, 10, 2023, 4, 21},
    {"Iraq", 1445, 10, 2024, 4, 10},
    {"Iraq", 1446, 10, 2025, 3, 31},
    {"Iraq", 1447, 10, 2026, 3, 20},
    {"Iraq", 1440, 12, 2019, 8, 2},
    {"Iraq", 1442, 12, 2021, 7, 11},
    {"Iraq", 1443, 12, 2022, 6, 30},
    {"Iraq", 1444, 12, 2023, 6, 19},
    {"Iraq", 1445, 12, 2024, 6, 7},
    {"Iraq", 1446, 12, 2025, 5, 28},
    {"Iraq", 1447, 12, 2026, 5, 18},
    {"Afghanistan", 1436, 10, 2015, 7, 17},
    {"Afghanistan", 1437, 9, 2016, 6, 6},
    {"Afghanistan", 1437, 10, 2016, 7, 6},
    {"Afghanistan", 1443, 9, 2022, 4, 2},
    {"Afghanistan", 1443, 10, 2022, 5, 1},
    {"Afghanistan", 1444, 9, 2023, 3, 23},
    {"Afghanistan", 1444, 10, 2023, 4, 21},
    {"Afghanistan", 1444, 12, 2023, 6, 19},
    {"Afghanistan", 1445, 9, 2024, 3, 11},
    {"Afghanistan", 1445, 10, 2024, 4, 10},
    {"Afghanistan", 1445, 12, 2024, 6, 8},
    {"Afghanistan", 1446, 10, 2025, 3, 30},
    {"Afghanistan", 1446, 12, 2025, 5, 29},
    {"Afghanistan", 1447, 9, 2026, 2, 18},
    {"Afghanistan", 1447, 10, 2026, 3, 19},
    {"Afghanistan", 1447, 12, 2026, 5, 18},
    {"Saudi", 1436, 9, 2015, 6, 18},
    {"Saudi", 1436, 10, 2015, 7, 17},
    {"Saudi", 1436, 12, 2015, 9, 15},
    {"Saudi", 1437, 9, 2016, 6, 6},
    {"Saudi", 1437, 10, 2016, 7, 6},
    {"Saudi", 1437, 12, 2016, 9, 3},
    {"Saudi", 1438, 9, 2017, 5, 27},
    {"Saudi", 1438, 10, 2017, 6, 25},
    {"Saudi", 1438, 12, 2017, 8, 23},
    {"Saudi", 1439, 9, 2018, 5, 17},
    {"Saudi", 1439, 10, 2018, 6, 15},
    {"Saudi", 1439, 12, 2018, 8, 12},
    {"Saudi", 1440, 9, 2019, 5, 6},
    {"Saudi", 1440, 10, 2019, 6, 4},
    {"Saudi", 1440, 12, 2019, 8, 2},
    {"Saudi", 1441, 9, 2020, 4, 24},
    {"Saudi", 1441, 10, 2020, 5, 24},
    {"Saudi", 1441, 12, 2020, 7, 22},
    {"Saudi", 1442, 9, 2021, 4, 13},
    {"Saudi", 1442, 10, 2021, 5, 13},
    {"Saudi", 1442, 12, 2021, 7, 11},
    {"Saudi", 1443, 9, 2022, 4, 2},
    {"Saudi", 1443, 10, 2022, 5, 2},
    {"Saudi", 1443, 12, 2022, 6, 30},
    {"Saudi", 1444, 9, 2023, 3, 23},
    {"Saudi", 1444, 10, 2023, 4, 21},
    {"Saudi", 1444, 12, 2023, 6, 19},
    {"Saudi", 1445, 9, 2024, 3, 11},
    {"Saudi", 1445, 10, 2024, 4, 10},
    {"Saudi", 1445, 12, 2024, 6, 7},
    {"Saudi", 1446, 9, 2025, 3, 1},
    {"Saudi", 1446, 10, 2025, 3, 30},
    {"Saudi", 1446, 12, 2025, 5, 28},
    {"Saudi", 1447, 9, 2026, 2, 18},
    {"Saudi", 1447, 10, 2026, 3, 20},
    {"Saudi", 1447, 12, 2026, 5, 18}
};
#define N_STARTS (int)(sizeof STARTS / sizeof STARTS[0])

/* Capital first, westernmost major city second. Chosen by the library. */
static const struct {
  const char *country;
  HijriLocation site[2];
} SITES[] = {
    {"Pakistan", {{33.6844, 73.0479, 540.0, "Islamabad"},
                  {24.8607, 67.0011, 10.0, "Karachi"}}},
    {"Bangladesh", {{23.8103, 90.4125, 4.0, "Dhaka"},
                    {24.3745, 88.6042, 20.0, "Rajshahi"}}},
    {"Nigeria", {{9.0765, 7.3986, 476.0, "Abuja"},
                 {6.5244, 3.3792, 41.0, "Lagos"}}},
    {"Iraq", {{33.3152, 44.3661, 34.0, "Baghdad"},
              {36.3489, 43.1577, 223.0, "Mosul"}}},
    {"Afghanistan", {{34.5553, 69.2075, 1791.0, "Kabul"},
                     {34.3529, 62.2040, 920.0, "Herat"}}},
};
#define N_COUNTRIES (int)(sizeof SITES / sizeof SITES[0])

static const struct {
  const char *name;
  HijriLocalPredicate p;
} PREDICATES[] = {
    {"MABIMS 2021", HIJRI_PREDICATE_MABIMS_2021},
    {"Wujudul Hilal", HIJRI_PREDICATE_WUJUDUL_HILAL},
    {"lag at least 5 min", HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES},
    {"conjunction and moonset", HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET},
    {"altitude 5, elongation 8", HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8},
    {"Egypt's rule", HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA},
};
#define N_PREDICATES (int)(sizeof PREDICATES / sizeof PREDICATES[0])

enum { EXACT, LATE, EARLY, OTHER };

/* What the option's date for the announced start says: day 1 of the stated
 * month is exact, day 2 means the country is a day late, day 29 or 30 of
 * the month before means it is a day early, anything else, including a
 * failed conversion, is other. */
static int classify(int ok, const HijriDate *t, const Start *s) {
  int prev_m = s->hm == 1 ? 12 : s->hm - 1;
  int prev_y = s->hm == 1 ? s->hy - 1 : s->hy;
  if (!ok)
    return OTHER;
  if (t->year == s->hy && t->month == s->hm && t->day == 1)
    return EXACT;
  if (t->year == s->hy && t->month == s->hm && t->day == 2)
    return LATE;
  if (t->year == prev_y && t->month == prev_m && t->day >= 29)
    return EARLY;
  return OTHER;
}

static double jd_of(const Start *s) {
  return floor(hijri_jd_from_gregorian(s->y, s->m, (double)s->d));
}

static int evening_passes(const Start *s, int offset,
                          const HijriLocation *loc, HijriLocalPredicate p) {
  int gy, gm;
  double gd;
  hijri_gregorian_from_jd(jd_of(s) - (double)offset + 0.5, &gy, &gm, &gd);
  return hijri_evaluate_evening(gy, gm, (int)floor(gd), loc, p)
      .month_starts_next_day;
}

typedef struct {
  char name[64];
  int callable;
  int n[4];
} Score;

static void add(Score *sc, int k) { sc->n[k]++; }

static void print_row(const Score *sc) {
  printf("| %s | %s | %d | %d | %d | %d |\n", sc->name,
         sc->callable ? "yes" : "no", sc->n[EXACT], sc->n[LATE],
         sc->n[EARLY], sc->n[OTHER]);
}

int main(void) {
  int c, i, k, s;
  char summary[N_COUNTRIES][256];
  for (c = 0; c < N_COUNTRIES; c++) {
    const char *country = SITES[c].country;
    Score sc[4 + 2 * N_PREDICATES + 1 + N_PREDICATES];
    int nsc = 0, total = 0, best = -1;
    memset(sc, 0, sizeof sc);
    snprintf(sc[nsc++].name, 64, "Umm al-Qura table");
    snprintf(sc[nsc++].name, 64, "Diyanet global rule");
    snprintf(sc[nsc++].name, 64, "KHGT");
    snprintf(sc[nsc++].name, 64, "Egypt entry");
    for (k = 0; k < N_PREDICATES; k++)
      for (s = 0; s < 2; s++)
        snprintf(sc[nsc++].name, 64, "%s at %s", PREDICATES[k].name,
                 SITES[c].site[s].name);
    for (k = 0; k < nsc; k++)
      sc[k].callable = 1;
    snprintf(sc[nsc].name, 64, "Saudi Supreme Court");
    sc[nsc++].callable = 0;
    for (k = 0; k < N_PREDICATES; k++) {
      snprintf(sc[nsc].name, 64, "%s at either site", PREDICATES[k].name);
      sc[nsc++].callable = 0;
    }
    for (i = 0; i < N_STARTS; i++) {
      const Start *st = &STARTS[i];
      HijriDate t;
      int j = 0, ok;
      if (strcmp(st->country, country))
        continue;
      total++;
      ok = hijri_umm_al_qura_from_gregorian(st->y, st->m, st->d, &t);
      add(&sc[j++], classify(ok, &t, st));
      ok = hijri_authority_from_gregorian(HIJRI_AUTHORITY_DIYANET, st->y,
                                          st->m, st->d, &t) != 0;
      add(&sc[j++], classify(ok, &t, st));
      ok = hijri_authority_from_gregorian(HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT,
                                          st->y, st->m, st->d, &t) != 0;
      add(&sc[j++], classify(ok, &t, st));
      ok = hijri_authority_from_gregorian(HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA,
                                          st->y, st->m, st->d, &t) != 0;
      add(&sc[j++], classify(ok, &t, st));
      for (k = 0; k < N_PREDICATES; k++)
        for (s = 0; s < 2; s++) {
          ok = hijri_from_gregorian_with_local_predicate(
              st->y, st->m, st->d, &SITES[c].site[s], PREDICATES[k].p, &t);
          add(&sc[j++], classify(ok, &t, st));
        }
      {
        int a;
        const Start *sa = 0;
        for (a = 0; a < N_STARTS; a++)
          if (!strcmp(STARTS[a].country, "Saudi") && STARTS[a].hy == st->hy &&
              STARTS[a].hm == st->hm)
            sa = &STARTS[a];
        if (sa) {
          double diff = jd_of(st) - jd_of(sa);
          add(&sc[j], diff == 0.0   ? EXACT
                      : diff == 1.0 ? LATE
                      : diff == -1.0 ? EARLY
                                     : OTHER);
        }
        j++;
      }
      for (k = 0; k < N_PREDICATES; k++) {
        int before = evening_passes(st, 1, &SITES[c].site[0], PREDICATES[k].p) ||
                     evening_passes(st, 1, &SITES[c].site[1], PREDICATES[k].p);
        int two = evening_passes(st, 2, &SITES[c].site[0], PREDICATES[k].p) ||
                  evening_passes(st, 2, &SITES[c].site[1], PREDICATES[k].p);
        /* Passing two evenings before as well starts the month a day before
         * the country, so the country is a day late. Failing the evening
         * before means the country started a day early. */
        add(&sc[j++], before && !two ? EXACT : !before ? EARLY : LATE);
      }
    }
    printf("### %s, %d sourced starts\n\n", country, total);
    printf("| Option | Callable | Exact | Country a day late | Country a day "
           "early | Other |\n|---|---|---|---|---|---|\n");
    for (k = 0; k < nsc; k++) {
      print_row(&sc[k]);
      if (sc[k].callable && (best < 0 || sc[k].n[EXACT] > sc[best].n[EXACT]))
        best = k;
    }
    printf("\n");
    if (total < 12)
      snprintf(summary[c], 256, "| %s | %d | %s | %d | insufficient record |",
               country, total, sc[best].name, sc[best].n[EXACT]);
    else if (sc[best].n[EXACT] * 10 >= total * 9)
      snprintf(summary[c], 256, "| %s | %d | %s | %d | %s |", country, total,
               sc[best].name, sc[best].n[EXACT], sc[best].name);
    else
      snprintf(summary[c], 256, "| %s | %d | %s | %d | no good fit |",
               country, total, sc[best].name, sc[best].n[EXACT]);
  }
  printf("### Summary\n\n| Country | Starts | Best callable option | Exact | "
         "Use |\n|---|---|---|---|---|\n");
  for (c = 0; c < N_COUNTRIES; c++)
    printf("%s\n", summary[c]);
  return 0;
}
```

## Fixtures

### Pakistan: announced Hijri month starts, 1436 to 1447

Official body: Central Ruet-e-Hilal Committee (federal, Ministry of Religious Affairs). All sources below are press reports (Dawn unless stated) of that committee's announcement, fetched and read. No page from the committee itself, APP or Radio Pakistan was fetched. Quotes are as returned by the page reader, so some are partly paraphrased. The unofficial Peshawar Masjid Qasim Ali Khan committee (Mufti Shahabuddin Popalzai) is noted only where the press shows it. All weekdays match the dates. Ramadan 1444 is from The Express Tribune (Dawn blocked nothing there, but the Dawn page for it was not fetched). Business Recorder pages returned 403.

#### 1436
##### Ramadan 1436: 2015-06-19
- URL: https://dawn.com/news/1188761 (press, published 2015-06-17)
- Quote: "the holy month of Ramazan will be observed from Friday, June 19, after the crescent was not sighted across the country"
- Derived: no. Notes: Peshawar Qasim Khan mosque committee announced Thursday June 18 on ten witnesses. Official is June 19.

##### Shawwal 1436: 2015-07-18
- URL: https://dawn.com/news/1195080 (press, published 2015-07-17)
- Quote: "He heralded that Eidul Fitr will be celebrated on Saturday, July 18."
- Derived: no. Notes: Peshawar committee claimed sighting on Thursday, so parts of KP and tribal areas celebrated Friday July 17.

##### Dhu al-Hijjah 1436: 2015-09-16
- URL: https://www.dawn.com/news/1207060 (press, published 2015-09-15)
- Quote: "So first Zilhaj will fall on Wednesday (Sept 16)." and "Eidul Azha would be celebrated across the country on Sept 25 (Friday)."
- Derived: no (stated). Notes: Peshawar committee said Eid in KP on Sept 24.

#### 1437
##### Ramadan 1437: 2016-06-07
- URL: https://dawn.com/news/1263115 (press, published 2016-06-06)
- Quote: "the faithful shall start observing fasts from Tuesday."
- Derived: no. Notes: article gives only "Tuesday", June 7 is the Tuesday after the Monday June 6 publication. Chairman thanked Peshawar's Popalzai for cooperating on one start day.

##### Shawwal 1437: 2016-07-06
- URL: https://www.dawn.com/news/1269253 (press, published 2016-07-05)
- Quote: "Eidul Fitr will be celebrated on Wednesday, July 6."
- Derived: no. Notes: no KP difference reported.

##### Dhu al-Hijjah 1437: 2016-09-04
- URL: https://dawn.com/news/1281585 (press, published 2016-09-02)
- Quote: "Eidul Azha will now be celebrated across the country on September 13" and "Zilhaj begins September 4" (reader summary).
- Derived: no (page states Zilhaj begins Sept 4. Eid Sept 13 minus 9 agrees).

#### 1438
##### Ramadan 1438: 2017-05-28
- URL: https://www.dawn.com/news/1335740 (press, published 2017-05-27)
- Quote: "It has unanimously been decided that the first day of Ramazan will be on Sunday."
- Derived: no. Notes: Peshawar Qasim Ali Khan committee announced Saturday May 27.

##### Shawwal 1438: 2017-06-26
- URL: https://www.dawn.com/news/1341722 (press, published 2017-06-25)
- Quote: "Eid-ul-Fitr will be celebrated on Monday."
- Derived: no. Notes: article gives only "Monday". June 26 is the Monday after Sunday June 25. Parts of KP celebrated Sunday June 25.

##### Dhu al-Hijjah 1438: 2017-08-24
- URL: https://www.dawn.com/news/1353271 (press, published 2017-08-23)
- Quote: "1 Zilhaj (1438 AH) falls on August 24 and Eidul Azha on September 2 (Saturday)" (reader summary of the page).
- Derived: no. Notes: Al Jazeera cited a different Pakistani first-day (Sept 4) in a snippet, which conflicts with Dawn and Eid Sept 2. not used.

#### 1439
##### Ramadan 1439: 2018-05-17
- URL: https://www.dawn.com/news/1408159 (press, published 2018-05-17 in print, "Ramazan begins today")
- Quote: "Therefore, Thursday would be observed as the first day of Ramazan."
- Derived: no. Notes: weekday only on page. May 17 2018 is a Thursday. Search snippets say the announcement was made May 16.

##### Shawwal 1439: 2018-06-16
- URL: https://www.dawn.com/news/1414152 (press, published 2018-06-14)
- Quote: "Eidul Fitr will be celebrated across Pakistan on Saturday."
- Derived: no. Notes: Popalzai's Peshawar committee announced Friday June 15, so much of KP and Fata celebrated Friday.

##### Dhu al-Hijjah 1439: 2018-08-13
- URL: https://tribune.com.pk/story/1779349/entertainment (press, published 2018-08-12)
- Quote: "The Zilhaj moon has been sighted and Eidul Azha will be celebrated across the country on Wednesday, August 22."
- Derived: yes (Eid Aug 22 minus 9). Photo caption on the page says "first Zilhaj on Monday", and Aug 13 2018 is a Monday.

#### 1440
##### Ramadan 1440: 2019-05-07
- URL: https://www.dawn.com/news/1480448 (press, published 2019-05-05)
- Quote: "first Ramazan will be on Tuesday, May 7."
- Derived: no. Notes: snippet only (not fetched page text): Popalzai committee announced Monday May 6 for parts of KP. Article itself does not mention Peshawar.

##### Shawwal 1440: 2019-06-05
- URL: https://www.dawn.com/news/1486501 (press, published 2019-06-04)
- Quote: "Eidul Fitr will be celebrated across Pakistan on Wednesday."
- Derived: no. Notes: KP celebrated Tuesday June 4 (provincial government and Qasim Ali Khan mosque), against the committee.

##### Dhu al-Hijjah 1440: 2019-08-03
- URL: https://www.dawn.com/news/1497819 (press, published 2019-08-03)
- Quote: "the nation will celebrate Eidul Azha on Aug 12 (Monday)." Page states 1 Zilhaj 1440 is Saturday August 3.
- Derived: no.

#### 1441
##### Ramadan 1441: 2020-04-25
- URL: https://www.dawn.com/news/1551648/ramazan-moon-not-sighted-holy-month-to-begin-on-saturday (press, published 2020-04-23)
- Quote: "The holy month will begin in Pakistan on Saturday."
- Derived: no. Notes: date from the page's reference to April 25 being the Saturday. Snippet only: Popalzai announced testimonies and a Friday April 24 start in Peshawar.

##### Shawwal 1441: 2020-05-24
- URL: https://www.dawn.com/news/1559159 (press, published 2020-05-23)
- Quote: "Eidul Fitr will be celebrated tomorrow, May 24."
- Derived: no. Notes: Popalzai also declared Sunday.

##### Dhu al-Hijjah 1441: 2020-07-23
- URL: https://www.dawn.com/news/1570338 (press, published 2020-07-21)
- Quote: "1st Zilhaj, 1441AH would commence from July 23." and "The first day of Eidul Azha will be celebrated across Pakistan on August 1 (Saturday)."
- Derived: no (ministry notification quoted by Dawn).

#### 1442
##### Ramadan 1442: 2021-04-14
- URL: https://www.dawn.com/news/1618028 (press, published 2021-04-13)
- Quote: "The first day of fasting in Ramazan will be tomorrow, April 14, Wednesday."
- Derived: no. Notes: Popalzai also said Wednesday.

##### Shawwal 1442: 2021-05-13
- URL: https://www.dawn.com/news/1623500 (press, published 2021-05-12)
- Quote: "Eidul Fitr will be observed tomorrow."
- Derived: no. Notes: date from Thursday headline and May 12 publication. Popalzai also declared Thursday.

##### Dhu al-Hijjah 1442: 2021-07-12
- URL: https://www.dawn.com/news/1634308 (press, published 2021-07-10)
- Quote: "the first day of Zilhaj would fall on July 12 (Monday)." Eid Azha July 21 (Wednesday).
- Derived: no.

#### 1443
##### Ramadan 1443: 2022-04-03
- URL: https://www.dawn.com/news/1683073 (press, published 2022-04-02)
- Quote: "Therefore, it was decided that first Ramazan will be on April 3, 2022 on Sunday."
- Derived: no.

##### Shawwal 1443: 2022-05-03
- URL: https://www.dawn.com/news/1687749 (press, published 2022-05-01)
- Quote: "No authentic testimony of the moon being sighted was received" (chairman), Eid Tuesday May 3 per headline.
- Derived: no. Notes: KP government celebrated Monday May 2 on a Peshawar cleric's testimonies (official Central date is May 3).

##### Dhu al-Hijjah 1443: 2022-07-01
- URL: https://www.dawn.com/news/1697335 (press, published 2022-06-29)
- Quote: "No testimony of the moon being sighted was received from any part of Pakistan." Eid Azha July 10 (Sunday).
- Derived: yes (July 10 minus 9). Page does not state 1 Zilhaj.

#### 1444
##### Ramadan 1444: 2023-03-23
- URL: https://tribune.com.pk/story/2407502/entertainment (press, Express Tribune, published 2023-03-22)
- Quote: "the holy month will commence in Pakistan from Thursday, March 23."
- Derived: no.

##### Shawwal 1444: 2023-04-22
- URL: https://www.dawn.com/news/1748682 (press, published 2023-04-20)
- Quote: "It was unanimously decided that the first of Shawwal will be on April 22," Maulana Azad said.
- Derived: no. Notes: Peshawar committee agreed.

##### Dhu al-Hijjah 1444: 2023-06-20
- URL: https://www.dawn.com/news/1760628 (press, published 2023-06-19)
- Quote: "the first of Zilhaj ... will fall on June 20, 2023". Eidul Azha June 29.
- Derived: no.

#### 1445
##### Ramadan 1445: 2024-03-12
- URL: https://www.dawn.com/news/1820786 (press, published 2024-03-11)
- Quote: "it was decided through consensus that Ramazan will begin on March 12."
- Derived: no.

##### Shawwal 1445: 2024-04-10
- URL: https://www.dawn.com/news/1826713 (press, published 2024-04-09)
- Quote: "Eidul Fitr would fall on Wednesday (April 10) as the Shawwal moon was sighted."
- Derived: no.

##### Dhu al-Hijjah 1445: 2024-06-08
- URL: https://www.dawn.com/news/1838415 (press, published 2024-06-07)
- Quote: "Eid will be celebrated on June 17 after testimonies of moon sightings were received."
- Derived: yes (June 17 minus 9). Page does not state 1 Zilhaj.

#### 1446
##### Ramadan 1446: 2025-03-02
- URL: https://www.dawn.com/news/1894878 (press, published 2025-02-28)
- Quote: "Ramazan 1 shall commence on Sunday (March 2)." (federal notification quoted)
- Derived: no.

##### Shawwal 1446: 2025-03-31
- URL: https://www.dawn.com/news/1901319 (press, published 2025-03-30)
- Quote: "Therefore, it was decided unanimously that God-willing, Shawaal 1st, 1446 would be observed on Monday March 31, 2025," Azad said.
- Derived: no.

##### Dhu al-Hijjah 1446: 2025-05-29
- URL: https://www.dawn.com/news/1913684 (press, published 2025-05-27)
- Quote: "it was decided with consensus that Zilhaj 1, 1446AH would be on May 29, Thursday"
- Derived: no.

#### 1447
##### Ramadan 1447: 2026-02-19
- URL: https://www.dawn.com/news/1974092 (press, published 2026-02-18)
- Quote: "Therefore, it was decided with consensus that the first day of Ramazan would be on Thursday," said Azad.
- Derived: no. Notes: date Feb 19 from headline and publication date.

##### Shawwal 1447: 2026-03-21
- URL: https://www.dawn.com/news/1983722 (press, published 2026-03-19)
- Quote: "Eidul Fitr would be celebrated on March 21 (Saturday)."
- Derived: no.

##### Dhu al-Hijjah 1447: 2026-05-18
- URL: https://www.dawn.com/news/2000923 (press, published 2026-05-17)
- Quote: "first Zilhaj 1447 AH will be on May 18 (Monday) while Eidul Azha will fall on May 27 (Wednesday)"
- Derived: no.

| country | hijri_year | hijri_month | gregorian | derived | source |
|---|---|---|---|---|---|
| Pakistan | 1436 | 9 | 2015-06-19 | no | https://dawn.com/news/1188761 |
| Pakistan | 1436 | 10 | 2015-07-18 | no | https://dawn.com/news/1195080 |
| Pakistan | 1436 | 12 | 2015-09-16 | no | https://www.dawn.com/news/1207060 |
| Pakistan | 1437 | 9 | 2016-06-07 | no | https://dawn.com/news/1263115 |
| Pakistan | 1437 | 10 | 2016-07-06 | no | https://www.dawn.com/news/1269253 |
| Pakistan | 1437 | 12 | 2016-09-04 | no | https://dawn.com/news/1281585 |
| Pakistan | 1438 | 9 | 2017-05-28 | no | https://www.dawn.com/news/1335740 |
| Pakistan | 1438 | 10 | 2017-06-26 | no | https://www.dawn.com/news/1341722 |
| Pakistan | 1438 | 12 | 2017-08-24 | no | https://www.dawn.com/news/1353271 |
| Pakistan | 1439 | 9 | 2018-05-17 | no | https://www.dawn.com/news/1408159 |
| Pakistan | 1439 | 10 | 2018-06-16 | no | https://www.dawn.com/news/1414152 |
| Pakistan | 1439 | 12 | 2018-08-13 | yes | https://tribune.com.pk/story/1779349/entertainment |
| Pakistan | 1440 | 9 | 2019-05-07 | no | https://www.dawn.com/news/1480448 |
| Pakistan | 1440 | 10 | 2019-06-05 | no | https://www.dawn.com/news/1486501 |
| Pakistan | 1440 | 12 | 2019-08-03 | no | https://www.dawn.com/news/1497819 |
| Pakistan | 1441 | 9 | 2020-04-25 | no | https://www.dawn.com/news/1551648/ramazan-moon-not-sighted-holy-month-to-begin-on-saturday |
| Pakistan | 1441 | 10 | 2020-05-24 | no | https://www.dawn.com/news/1559159 |
| Pakistan | 1441 | 12 | 2020-07-23 | no | https://www.dawn.com/news/1570338 |
| Pakistan | 1442 | 9 | 2021-04-14 | no | https://www.dawn.com/news/1618028 |
| Pakistan | 1442 | 10 | 2021-05-13 | no | https://www.dawn.com/news/1623500 |
| Pakistan | 1442 | 12 | 2021-07-12 | no | https://www.dawn.com/news/1634308 |
| Pakistan | 1443 | 9 | 2022-04-03 | no | https://www.dawn.com/news/1683073 |
| Pakistan | 1443 | 10 | 2022-05-03 | no | https://www.dawn.com/news/1687749 |
| Pakistan | 1443 | 12 | 2022-07-01 | yes | https://www.dawn.com/news/1697335 |
| Pakistan | 1444 | 9 | 2023-03-23 | no | https://tribune.com.pk/story/2407502/entertainment |
| Pakistan | 1444 | 10 | 2023-04-22 | no | https://www.dawn.com/news/1748682 |
| Pakistan | 1444 | 12 | 2023-06-20 | no | https://www.dawn.com/news/1760628 |
| Pakistan | 1445 | 9 | 2024-03-12 | no | https://www.dawn.com/news/1820786 |
| Pakistan | 1445 | 10 | 2024-04-10 | no | https://www.dawn.com/news/1826713 |
| Pakistan | 1445 | 12 | 2024-06-08 | yes | https://www.dawn.com/news/1838415 |
| Pakistan | 1446 | 9 | 2025-03-02 | no | https://www.dawn.com/news/1894878 |
| Pakistan | 1446 | 10 | 2025-03-31 | no | https://www.dawn.com/news/1901319 |
| Pakistan | 1446 | 12 | 2025-05-29 | no | https://www.dawn.com/news/1913684 |
| Pakistan | 1447 | 9 | 2026-02-19 | no | https://www.dawn.com/news/1974092 |
| Pakistan | 1447 | 10 | 2026-03-21 | no | https://www.dawn.com/news/1983722 |
| Pakistan | 1447 | 12 | 2026-05-18 | no | https://www.dawn.com/news/2000923 |

### Bangladesh announced Hijri month starts, 1436 to 1447

Body: National Moon Sighting Committee (Jatiyo Chand Dekha Committee), Baitul Mukarram. Every date below is the committee's decision as reported by the press. BSS pages (bssnews.net) returned HTTP 403 to the fetcher, so no agency page was read. No official-body page (Islamic Foundation, religious ministry) was reached. All rows are therefore source type press, except where noted. Quotes were extracted by the fetch tool from the live page. Weekdays checked with `date`. Where a page gave only a weekday plus its publication date, the date is that weekday following the publication date, and the weekday was checked.

General note: Bangladesh follows its own sighting, normally one day after Saudi Arabia. No source in this file shows a conflicting announcement from another body for the same month, except the notes on 1440 Shawwal and 1436 Ramadan.

#### Ramadan (month 9)

##### 1436 Ramadan: 2015-06-19 (Friday)
- Source: https://en.ntvbd.com/node/672753 and https://www.thedailystar.net/country/news/ramadan-begins-friday-98638 (press, published 17 June 2015)
- Quote: "The holy month of Ramadan begins on Friday as the new moon was not sighted anywhere in Bangladesh sky on Wednesday."
- Derived: no
- Notes: Weekday and date agree. A banglanews24 page (not loadable) was reported by search to say Thursday in its body and Friday in its headline. Two fetched pages say Friday, so Friday is used.

##### 1437 Ramadan: 2016-06-07 (Tuesday)
- Source: https://www.benarnews.org/english/news/indonesian/ramadan-region-06062016153829.html (international press, 2016-06-06)
- Quote: "In Bangladesh, the moon was in the right spot on Monday, heralding the start of Ramadan the next day." Religious Affairs Minister Motior Rahman: "The moon has been seen, so the holy month of Ramadan starts Tuesday."
- Derived: no
- Notes: Only a non-Bangladeshi outlet was fetched for this year. Weekday matches (Tuesday 7 June).

##### 1438 Ramadan: 2017-05-28 (Sunday)
- Source: https://theindependentbd.com/home/printnews/96661 (press, 28 May 2017)
- Quote: Ramadan begins "in the country today" (page does not name the weekday, notes the moon was not sighted on Friday).
- Derived: no
- Notes: Sunday per the search summary of Reuters and Bangladeshi reports. Date comes from the article's own publication date plus "today". Weak on verbatim wording.

##### 1439 Ramadan: 2018-05-18 (Friday)
- Source: https://en.prothomalo.com/amp/story/bangladesh/news/175733/Ramadan-to-begin-Friday (press, 16 May 2018), also https://www.thedailystar.net/frontpage/ramadan-begins-tomorrow-1577491
- Quote: "will begin in the country on Friday as the new moon was not sighted anywhere in Bangladesh sky on Wednesday."
- Derived: no

##### 1440 Ramadan: 2019-05-07 (Tuesday)
- Source: https://en.ntvbd.com/node/895673 (press, 6 May 2019), also https://old.thefinancialexpress.com.bd/national/holy-month-of-ramadan-starts-tuesday-1557150609?amp=true (6 May 2019)
- Quote: "begins in the country on Tuesday as the new crescent moon was sighted in Bangladesh sky on Monday."
- Derived: no

##### 1441 Ramadan: 2020-04-25 (Saturday)
- Source: https://old.thefinancialexpress.com.bd/public/national/ramadan-begins-tomorrow-1587734141?amp=true (press, 24 April 2020)
- Quote: Ramadan "begins in the country on Saturday," after the new crescent moon was sighted on Friday.
- Derived: no

##### 1442 Ramadan: 2021-04-14 (Wednesday)
- Source: https://old.thefinancialexpress.com.bd/national/holy-ramadan-begins-tomorrow-1618321145 (press, 13 April 2021), also https://www.thedailystar.net/node/2077181 ("begins in the country tomorrow", published 13 April 2021)
- Quote: "Muslims in Bangladesh will start observing the holy month of Ramadan from Wednesday."
- Derived: no

##### 1443 Ramadan: 2022-04-03 (Sunday)
- Source: https://old.thefinancialexpress.com.bd/national/ramadan-moon-sighted-in-bangladesh-fasting-begins-sunday-1648908106?amp=true (press, 2 April 2022), also https://en.prothomalo.com/bangladesh/moon-sighted-ramadan-begins-sunday (2 April 2022)
- Quote: "Muslims in Bangladesh will start fasting on Sunday as the moon for their holy month of Ramadan has been sighted."
- Derived: no

##### 1444 Ramadan: 2023-03-24 (Friday)
- Source: https://www.tbsnews.net/node/603966 (press, 22 March 2023), also https://en.prothomalo.com/bangladesh/z9qgjn804q
- Quote: "The holy month of Ramadan will begin on Friday (24 March) as the new crescent moon was not sighted in Bangladesh's sky today."
- Derived: no

##### 1445 Ramadan: 2024-03-12 (Tuesday)
- Source: https://www.tbsnews.net/node/807474 (press, 11 March 2024), also https://thefinancialexpress.com.bd/home/ramadan-from-today (12 March 2024)
- Quote: Ramadan "will begin in the country tomorrow (12 March)".
- Derived: no

##### 1446 Ramadan: 2025-03-02 (Sunday)
- Source: https://thefinancialexpress.com.bd/economy/moon-sighted-in-countrys-sky-ramadan-begins-sunday (press, 1 March 2025), also https://today.thefinancialexpress.com.bd/print/holy-month-of-ramadan-from-today-1740849084 (2 March 2025)
- Quote: Ramadan "will begin in the country on Sunday." The new moon was sighted on the Saturday evening.
- Derived: no

##### 1447 Ramadan: 2026-02-19 (Thursday)
- Source: https://en.prothomalo.com/bangladesh/fqd0qcq8vu (press, 18 Feb 2026)
- Quote: "the counting of the holy month of Ramadan will begin from Thursday, 19 February." "The moon has been sighted in the country's sky today, Wednesday."
- Derived: no

#### Shawwal (month 10), Eid al-Fitr

##### 1436 Shawwal: 2015-07-18 (Saturday)
- Source: https://www.thedailystar.net/country/news/eid-today-113878 (press, 17 July 2015), also https://today.thefinancialexpress.com.bd/print/holy-eid-ul-fitr-saturday (17 July 2015)
- Quote: "The holy Eid-ul-Fitr will be celebrated in the country on Saturday." "the Shawwal moon was sighted in Bangladesh sky on Friday."
- Derived: no

##### 1437 Shawwal: 2016-07-07 (Thursday)
- Source: https://publisher-en.ntvbd.com/bangladesh/26987/Moon-not-sighted-in-Bangladesh-Eid-ul-Fitre-on-Thursday (press, 5 July 2016)
- Quote: "will be celebrated in the country on Thursday" "as the moon of Shawwal month was not sighted in Bangladesh sky on Tuesday."
- Derived: no

##### 1438 Shawwal: 2017-06-26 (Monday)
- Source: https://www.thedailystar.net/node/1425322 (press, 25 June 2017, updated 26 June)
- Quote: "Eid-ul-Fitr, the biggest religious festival of Muslims, is being celebrated in the country today." Minister Matior Rahman: "the Shawal moon was sighted in Bangladesh sky."
- Derived: no
- Notes: Page gives no weekday. Monday 26 June from the update date and search summaries of the announcement (sighted Sunday 25 June).

##### 1439 Shawwal: 2018-06-16 (Saturday)
- Source: https://old.thefinancialexpress.com.bd/national/eid-ul-fitr-tomorrow-1529069734?amp=true (press, 15 June 2018)
- Quote: "Holy Eid-ul-Fitr will be celebrated in the country on Saturday as the Shawwal moon was sighted in Bangladesh sky on Friday."
- Derived: no

##### 1440 Shawwal: 2019-06-05 (Wednesday)
- Source: https://old.thefinancialexpress.com.bd/national/muslims-in-bangladesh-celebrate-eid-ul-fitr-ending-ramadan-holy-month-1559717292?amp=true (press, 5 June 2019)
- Quote: "Initially, the Moonsighting Committee said the Shawwal moon had not been sighted in the country." "However, it held a second meeting after reassessing the information and decided to celebrate the Eid on Wednesday."
- Derived: no
- Notes: The committee first announced Thursday 6 June, then reversed the same night to Wednesday 5 June after northern-district reports. The final decision (Wednesday) is used. Weekday matches.

##### 1441 Shawwal: 2020-05-25 (Monday)
- Source: https://old.thefinancialexpress.com.bd/public/print/eid-ul-fitr-on-monday-1590243768 (press, 23 May 2020)
- Quote: "Muslims in Bangladesh will celebrate the Eid-ul-Fitr on Monday" "the moon of the Islamic calendar month of Shawwal was not sighted on Saturday"
- Derived: no

##### 1442 Shawwal: 2021-05-14 (Friday)
- Source: https://www.tbsnews.net/node/245395 (press, 12 May 2021)
- Quote: Eid falls on Friday because "the moon for the month of Shawwal has not been sighted" (national committee).
- Derived: no
- Notes: Weekday only, date from publication date. Friday 14 May.

##### 1443 Shawwal: 2022-05-03 (Tuesday)
- Source: https://old.thefinancialexpress.com.bd/national/eid-ul-fitr-on-tuesday-1651412988?amp=true (press, 1 May 2022)
- Quote: "The Eid-ul-Fitr will be celebrated on Tuesday as Shawwal moon was sighted nowhere in 64 districts of the country."
- Derived: no

##### 1444 Shawwal: 2023-04-22 (Saturday)
- Source: https://today.thefinancialexpress.com.bd/print/eid-ul-fitr-celebrated-with-due-religious-fervour-1682355255 (press, 25 April 2023), also https://thereport.live/bangladesh/eid-ul-fitr-tomorrow/21781 (21 April 2023)
- Quote: Eid "was celebrated across the country on Saturday" and "began with the sighting of the Shawwal moon on Friday evening"
- Derived: no
- Notes: Looks back at the celebration rather than the announcement. The announcement pages (BSS, Dhaka Tribune) returned 403. Saturday 22 April by weekday and the 21 April report.

##### 1445 Shawwal: 2024-04-11 (Thursday)
- Source: https://unb.com.bd/category/Bangladesh/moon-not-sighted-in-bangladesh-eid-ul-fitr-on-april-11/133805 (press, 9 April 2024)
- Quote: "The Shawwal moon was not seen in the Bangladesh sky this evening." "Eid-up-Fitr will be celebrated in Bangladesh on Thursday, April 11."
- Derived: no

##### 1446 Shawwal: 2025-03-31 (Monday)
- Source: https://timesofoman.com/article/156438-bangladesh-confirms-eid-al-fitr-celebrations-today (international press, Monday 31 March 2025)
- Quote: "Bangladesh will celebrate Eid-ul-Fitr on Monday, March 31, 2025, following the sighting of the Shawwal crescent moon" (sighting Sunday evening).
- Derived: no
- Notes: Weekday matches. The Daily Star page (https://www.thedailystar.net/news/bangladesh/news/eid-tomorrow-moon-sighted-3860926) fetched with date 30 March 2025 and "The Shawwal moon was sighted on this evening" but its date and the 3860926 id look like a different year's article, so it is not relied on.

##### 1447 Shawwal: 2026-03-21 (Saturday)
- Source: https://bdnews24.com/bangladesh/8618af4cfd38 (press, 20 Mar 2026)
- Quote: "The biggest Muslim festival Eid-ul-Fitr will be celebrated in Bangladesh on Saturday" "as the moon for the month Shawwal in the Islamic calendar has not been sighted."
- Derived: no
- Notes: Weekday only, date from publication date. Saturday 21 March. Search results (not fetched) say the committee met Thursday 19 March.

#### Dhu al-Hijjah (month 12)

All rows derived (Eid al-Adha minus 9 days) except 1445, where the page names the first day. The 1436, 1437, 1442 to 1444 and 1446 rows also have the committee's sighting evening stated in the page or search summary, consistent with the derived day.

##### 1436 Dhu al-Hijjah: 2015-09-16 (Wednesday)
- Source: https://www.thedailystar.net/country/eid-ul-azha-september-25-142984?amp (press, 14 September 2015)
- Quote: "The nation will celebrate Eid-ul-Azha, the second biggest religious festival of the Muslims, on September 25," as "the Zilhaj moon was not sighted in the country today."
- Derived: yes (25 Sep minus 9). A bdnews24 search snippet said "Zil Hajj will start from Wednesday", consistent (snippet only).

##### 1437 Dhu al-Hijjah: 2016-09-04 (Sunday)
- Source: https://www.thedailystar.net/node/1279810 (press, 2 September 2016)
- Quote: Eid-ul-Azha "will be celebrated across the country on September 13" as "the moon of Zilhaj was not sighted yesterday anywhere in Bangladesh"
- Derived: yes (13 Sep minus 9)
- Notes: The page says the moon was not sighted "yesterday" while published 2 September, so the print edition was likely 3 September. The count gives 1 Zilhaj on 4 September, which fits a non-sighting on 2 September then a 30-day month. Treat the derived date as consistent but note the timing wording.

##### 1438 Dhu al-Hijjah: 2017-08-24 (Thursday)
- Source: https://www.thedailystar.net/node/1452955 (press, 23 August 2017)
- Quote: "will be celebrated across the country on September 2 as the moon of Zilhaj was sighted in Bangladesh today."
- Derived: yes (2 Sep minus 9). Sighting 23 August fits 1 Zilhaj on 24 August.

##### 1439 Dhu al-Hijjah: 2018-08-13 (Monday)
- Source: https://en.prothomalo.com/bangladesh/Eid-ul-Azha-on-22-Aug (press, 12 Aug 2018)
- Quote: "is set to be celebrated in Bangladesh on 22 August, Wednesday," "as the Zil-Hajj moon was sighted in Dhaka and elsewhere in the country this evening."
- Derived: yes (22 Aug minus 9). Sighting Sunday 12 August fits.

##### 1440 Dhu al-Hijjah: 2019-08-03 (Saturday)
- Source: https://www.thedailystar.net/node/1781020 (press, 2 August 2019)
- Quote: "will be celebrated across the country on August 12" "as the new moon of the Arabic month of Zilhaj was sighted in Bangladesh sky yesterday"
- Derived: yes (12 Aug minus 9)
- Notes: Page says "yesterday" while dated 2 August. A sighting on 1 August would give Eid on 11 August, so the print edition is probably 3 August (sighting Friday 2 August). Weekday for 12 August is Monday. The derived date rests on the stated Eid date.

##### 1441 Dhu al-Hijjah: 2020-07-23 (Thursday)
- Source: https://old.thefinancialexpress.com.bd/national/eid-ul-azha-on-august-1-1595345333?amp=true (press, 21 July 2020)
- Quote: Eid-ul-Azha "will be celebrated across the country on August 1 (Saturday)" "as the new moon of the Arabic month of Zilhaj was not sighted in Bangladesh sky on Tuesday."
- Derived: yes (1 Aug minus 9). Weekday matches.

##### 1442 Dhu al-Hijjah: 2021-07-12 (Monday)
- Source: https://en.prothomalo.com/bangladesh/eid-ul-azha-on-21-july (press, 11 July 2021)
- Quote: "The Eid-ul-Azha will be celebrated in Bangladesh on 21 July 2021 (Wednesday)" "as the moon of month of Zilhajj was sighted on the sky of Bangladesh on Sunday evening."
- Derived: yes (21 Jul minus 9)

##### 1443 Dhu al-Hijjah: 2022-07-01 (Friday)
- Source: https://thefinancialexpress.com.bd/home/moon-sighted-in-bangladesh-eid-ul-azha-on-july-10-1656598765 (press, 30 June 2022)
- Quote: "Bangladesh will celebrate Eid-ul-Azha on Jul 10 as the moon for the month of Zil Hajj has been sighted."
- Derived: yes (10 Jul minus 9). The page says the committee met "on Thursday" (30 June). Weekday for 10 July is Sunday.

##### 1444 Dhu al-Hijjah: 2023-06-20 (Tuesday)
- Source: https://bdnews24.com/bangladesh/cf3qk92esa (press, 19 Jun 2023)
- Quote: "Bangladesh will celebrate Eid-ul-Azha on Jun 29 as the moon for the month of Zil Hajj has been sighted."
- Derived: yes (29 Jun minus 9). Committee met Monday 19 June.

##### 1445 Dhu al-Hijjah: 2024-06-08 (Saturday)
- Source: https://en.prothomalo.com/bangladesh/42p4k5xeld (press, 7 Jun 2024)
- Quote: "will be celebrated across the country on 17 June as the crescent moon of Zilhajj has been sighted in Bangladesh." "The month of Zilhajj begins from Saturday, 8 June,"
- Derived: no (stated), and 17 Jun minus 9 agrees.

##### 1446 Dhu al-Hijjah: 2025-05-29 (Thursday)
- Source: https://en.prothomalo.com/bangladesh/jx0k82jxvm (press, 28 May 2025)
- Quote: "Bangladesh will celebrate Eid-ul-Azha on 7 June, as the crescent moon of Zilhajj was sighted Wednesday."
- Derived: yes (7 Jun minus 9). Wednesday 28 May sighting fits.

##### 1447 Dhu al-Hijjah: 2026-05-19 (Tuesday)
- Source: https://www.thedailystar.net/news/bangladesh/news/zilhajj-moon-sighted-eid-ul-azha-bangladesh-may-28-4178621 (press, 18 May 2026)
- Quote: "The holy Eid-ul-Azha will be celebrated in Bangladesh on May 28, as the crescent moon of Zilhajj was sighted"
- Derived: yes (28 May minus 9). Page gives no weekday. Search results (not fetched) say the committee met Monday 18 May.

#### Missing
None. Weakest rows: 1437 Ramadan (international press only), 1438 Ramadan (no weekday on page), 1444 Shawwal (celebration report), 1446 Shawwal (preview or later page only), 1440 and 1437 Dhu al-Hijjah (timing wording).

| country | hijri_year | hijri_month | gregorian | derived | source |
|---|---|---|---|---|---|
| Bangladesh | 1436 | 9 | 2015-06-19 | no | https://www.thedailystar.net/country/news/ramadan-begins-friday-98638 |
| Bangladesh | 1436 | 10 | 2015-07-18 | no | https://www.thedailystar.net/country/news/eid-today-113878 |
| Bangladesh | 1436 | 12 | 2015-09-16 | yes | https://www.thedailystar.net/country/eid-ul-azha-september-25-142984?amp |
| Bangladesh | 1437 | 9 | 2016-06-07 | no | https://www.benarnews.org/english/news/indonesian/ramadan-region-06062016153829.html |
| Bangladesh | 1437 | 10 | 2016-07-07 | no | https://publisher-en.ntvbd.com/bangladesh/26987/Moon-not-sighted-in-Bangladesh-Eid-ul-Fitre-on-Thursday |
| Bangladesh | 1437 | 12 | 2016-09-04 | yes | https://www.thedailystar.net/node/1279810 |
| Bangladesh | 1438 | 9 | 2017-05-28 | no | https://theindependentbd.com/home/printnews/96661 |
| Bangladesh | 1438 | 10 | 2017-06-26 | no | https://www.thedailystar.net/node/1425322 |
| Bangladesh | 1438 | 12 | 2017-08-24 | yes | https://www.thedailystar.net/node/1452955 |
| Bangladesh | 1439 | 9 | 2018-05-18 | no | https://en.prothomalo.com/amp/story/bangladesh/news/175733/Ramadan-to-begin-Friday |
| Bangladesh | 1439 | 10 | 2018-06-16 | no | https://old.thefinancialexpress.com.bd/national/eid-ul-fitr-tomorrow-1529069734?amp=true |
| Bangladesh | 1439 | 12 | 2018-08-13 | yes | https://en.prothomalo.com/bangladesh/Eid-ul-Azha-on-22-Aug |
| Bangladesh | 1440 | 9 | 2019-05-07 | no | https://en.ntvbd.com/node/895673 |
| Bangladesh | 1440 | 10 | 2019-06-05 | no | https://old.thefinancialexpress.com.bd/national/muslims-in-bangladesh-celebrate-eid-ul-fitr-ending-ramadan-holy-month-1559717292?amp=true |
| Bangladesh | 1440 | 12 | 2019-08-03 | yes | https://www.thedailystar.net/node/1781020 |
| Bangladesh | 1441 | 9 | 2020-04-25 | no | https://old.thefinancialexpress.com.bd/public/national/ramadan-begins-tomorrow-1587734141?amp=true |
| Bangladesh | 1441 | 10 | 2020-05-25 | no | https://old.thefinancialexpress.com.bd/public/print/eid-ul-fitr-on-monday-1590243768 |
| Bangladesh | 1441 | 12 | 2020-07-23 | yes | https://old.thefinancialexpress.com.bd/national/eid-ul-azha-on-august-1-1595345333?amp=true |
| Bangladesh | 1442 | 9 | 2021-04-14 | no | https://old.thefinancialexpress.com.bd/national/holy-ramadan-begins-tomorrow-1618321145 |
| Bangladesh | 1442 | 10 | 2021-05-14 | no | https://www.tbsnews.net/node/245395 |
| Bangladesh | 1442 | 12 | 2021-07-12 | yes | https://en.prothomalo.com/bangladesh/eid-ul-azha-on-21-july |
| Bangladesh | 1443 | 9 | 2022-04-03 | no | https://old.thefinancialexpress.com.bd/national/ramadan-moon-sighted-in-bangladesh-fasting-begins-sunday-1648908106?amp=true |
| Bangladesh | 1443 | 10 | 2022-05-03 | no | https://old.thefinancialexpress.com.bd/national/eid-ul-fitr-on-tuesday-1651412988?amp=true |
| Bangladesh | 1443 | 12 | 2022-07-01 | yes | https://thefinancialexpress.com.bd/home/moon-sighted-in-bangladesh-eid-ul-azha-on-july-10-1656598765 |
| Bangladesh | 1444 | 9 | 2023-03-24 | no | https://www.tbsnews.net/node/603966 |
| Bangladesh | 1444 | 10 | 2023-04-22 | no | https://today.thefinancialexpress.com.bd/print/eid-ul-fitr-celebrated-with-due-religious-fervour-1682355255 |
| Bangladesh | 1444 | 12 | 2023-06-20 | yes | https://bdnews24.com/bangladesh/cf3qk92esa |
| Bangladesh | 1445 | 9 | 2024-03-12 | no | https://www.tbsnews.net/node/807474 |
| Bangladesh | 1445 | 10 | 2024-04-11 | no | https://unb.com.bd/category/Bangladesh/moon-not-sighted-in-bangladesh-eid-ul-fitr-on-april-11/133805 |
| Bangladesh | 1445 | 12 | 2024-06-08 | no | https://en.prothomalo.com/bangladesh/42p4k5xeld |
| Bangladesh | 1446 | 9 | 2025-03-02 | no | https://thefinancialexpress.com.bd/economy/moon-sighted-in-countrys-sky-ramadan-begins-sunday |
| Bangladesh | 1446 | 10 | 2025-03-31 | no | https://timesofoman.com/article/156438-bangladesh-confirms-eid-al-fitr-celebrations-today |
| Bangladesh | 1446 | 12 | 2025-05-29 | yes | https://en.prothomalo.com/bangladesh/jx0k82jxvm |
| Bangladesh | 1447 | 9 | 2026-02-19 | no | https://en.prothomalo.com/bangladesh/fqd0qcq8vu |
| Bangladesh | 1447 | 10 | 2026-03-21 | no | https://bdnews24.com/bangladesh/8618af4cfd38 |
| Bangladesh | 1447 | 12 | 2026-05-19 | yes | https://www.thedailystar.net/news/bangladesh/news/zilhajj-moon-sighted-eid-ul-azha-bangladesh-may-28-4178621 |

### Nigeria: announced Hijri month starts, 1436 to 1447

Official body: Sultan of Sokoto as President-General of the NSCIA, with the Sultanate Council and National Moon Sighting Committee. The NSCIA site (nscia.com.ng) carries press releases for many months and is used where possible. Search was in English only. NAN (nannews.ng) pages were not reached directly. Several outlets (TheCable, Premium Times partly, Pressreader, Legit older pages) block the fetch tool, so most press rows are from pages that loaded. Wayback was used for one dead page.

Every date below was checked against its weekday and all match. No row is derived from an Eid al-Adha date: every 1 Dhu al-Hijjah is stated directly (1436 by 'tomorrow (Tuesday)').

#### Ramadan 1436 AH: 2015-06-18

- Gregorian date: 2015-06-18
- Source URL: https://web.archive.org/web/2015/https://www.legit.ng/464294-sultan-announces-the-start-of-ramadan.html
- Source type: press (Legit.ng, via Wayback)
- Publication date: 2015-06-17
- Quote: "I have the greatest pleasure to announce to you that today June 17, marked the end of Shaaban and therefore Thursday June 18 marks the beginning of Ramadan 1436."
- Derived: no
- Notes: Sultan of Sokoto announcement. Thursday matches. Original legit.ng URL returns 410, archive copy read.

#### Shawwal (Eid al-Fitr) 1436 AH: 2015-07-17

- Gregorian date: 2015-07-17
- Source URL: https://theeagleonline.com.ng/breaking-news-sultan-announces-sighting-of-moon-end-of-fast/
- Source type: press (The Eagle Online, relays NAN)
- Publication date: 2015-07-16
- Quote: "Consequent upon this, tomorrow Friday, 17th day of July becomes the first day of Shawwal 1436 AH and the day of the Eid el Fitr"
- Derived: no
- Notes: Weekday matches.

#### Dhu al-Hijjah 1436 AH: 2015-09-15

- Gregorian date: 2015-09-15
- Source URL: https://www.okaynews.com/nscia-overrules-jni-statement-says-eid-el-kabir-day-is-sept-24-not-sept-23
- Source type: press (Okay.ng) quoting NSCIA
- Publication date: 2015-09-14
- Quote: "the month of Dhul Hajj begins tomorrow (Tuesday) ... Eid-El-Kabir would be observed on Thursday September 24, while Wednesday is Arafat day"
- Derived: no
- Notes: DISAGREEMENT: the Jama'atu Nasril Islam (JNI) statement named Monday 14 Sept as 1 Dhul Hajj and Wed 23 Sept as Eid. NSCIA (the Sultan's council, the official body) overruled it: 1 Dhul Hajj = Tue 15 Sept, Eid = Thu 24 Sept. NSCIA date used. Date taken from 'tomorrow (Tuesday)' on a page published Mon 14 Sept, and agrees with Eid 24 Sept minus 9. Quote is by NSCIA Secretary General Ishaq Oloyede, not the Sultan personally. The page does not name the Sultan.

#### Ramadan 1437 AH: 2016-06-06

- Gregorian date: 2016-06-06
- Source URL: https://thisdaylive.com/index.php/2016/06/06/sultan-declares-today-first-day-of-ramadan-fast
- Source type: press (ThisDay)
- Publication date: 2016-06-06 (URL date, page shows none)
- Quote: "Consequent upon this, Monday, June 6, 2016 becomes the first day of Ramadan 1437 after Hijra"
- Derived: no
- Notes: Statement dated 'Sunday the 29th day of Shaaban 1437 after Hijra which is equivalent to June 5, 2016'. Also ICIR https://www.icirnigeria.org/?p=16025 (2016-06-06) says Muslims began Ramadan on Monday.

#### Shawwal (Eid al-Fitr) 1437 AH: 2016-07-06

- Gregorian date: 2016-07-06
- Source URL: https://theeagleonline.com.ng/sultan-declares-wednesday-eid-el-fitr-2
- Source type: press (The Eagle Online)
- Publication date: 2016-07-04
- Quote: "Consequently, Wednesday, July 6 is the first day of Shawwal,1437 AH, and Eid-el-Fitr day."
- Derived: no
- Notes: No sighting, 30 days completed.

#### Dhu al-Hijjah 1437 AH: 2016-09-03

- Gregorian date: 2016-09-03
- Source URL: https://www.icirnigeria.org/september-12-eid-el-kabir/
- Source type: press (ICIR) quoting Sultanate statement
- Publication date: 2016-09-03
- Quote: "The Sultan and President, Supreme Council for Islamic Affairs (NSCIA), accepted the reports and accordingly declared Saturday, September 3, as the first day of Zulhijja, 1437 AH."
- Derived: no
- Notes: Also states Eid Mon 12 Sept = 10 Zulhijja. Consistent. Second source: https://guardian.ng/news/sultan-announces-monday-september-12-as-eid-el-kabir-day/ (snippet only, page 403).

#### Ramadan 1438 AH: 2017-05-27

- Gregorian date: 2017-05-27
- Source URL: https://nscia.com.ng/ramadan-press-release/
- Source type: official (NSCIA)
- Publication date: 2017-05-26
- Quote: "His Eminence, the President-General of NSCIA and Sultan of Sokoto, has approved Saturday, 27th May, 2017 as the 1st day of Ramadan, 1438AH."
- Derived: no
- Notes: ThisDay also: https://thisdaylive.com/index.php/2017/05/27/sultan-declares-today-ramadan-urges-muslims-to-commence-fast

#### Shawwal (Eid al-Fitr) 1438 AH: 2017-06-25

- Gregorian date: 2017-06-25
- Source URL: https://nscia.com.ng/shawwal-press-release/
- Source type: official (NSCIA)
- Publication date: 2017-06-24
- Quote: "His Eminence, the President-General of NSCIA and Sultan of Sokoto, has approved Sunday, 25th June, 2017 as the 1st day of Shawwal, 1438AH."
- Derived: no
- Notes: none

#### Dhu al-Hijjah 1438 AH: 2017-08-23

- Gregorian date: 2017-08-23
- Source URL: https://nscia.com.ng/dhul-hijjah-press-release/
- Source type: official (NSCIA)
- Publication date: 2017-08-23
- Quote: "His Eminence, the President-General of NSCIA and Sultan of Sokoto, has approved Wednesday, 23rd August, 2017 as the 1st day of Dhul-Hijjah, 1438AH."
- Derived: no
- Notes: The release says there was no positive sighting on 22 Aug and the date follows Saudi calculation. Press (Sahara Reporters/NAN, https://saharareporters.com/2017/08/23/sultan-sokoto-declares-september-1-sallah-day) says Eid Fri 1 Sept, which is 10th, consistent.

#### Ramadan 1439 AH: 2018-05-17

- Gregorian date: 2018-05-17
- Source URL: https://nscia.com.ng/ramadan-1439ah-press-release/
- Source type: official (NSCIA)
- Publication date: 2018-05-16
- Quote: "His Eminence, the President-General of NSCIA and Sultan of Sokoto, has approved Thursday, 17th May, 2018 as the 1st day of Ramadan, 1439AH."
- Derived: no
- Notes: none

#### Shawwal (Eid al-Fitr) 1439 AH: 2018-06-15

- Gregorian date: 2018-06-15
- Source URL: https://guardian.ng/?p=661387
- Source type: press (The Guardian Nigeria)
- Publication date: 2018-06-14
- Quote: "The Sultan of Sokoto, Alhaji Sa’ad Abubakar III, has declared Friday, June 15, 2018, as the day to mark the Eid-el-Fitr, and the end of Ramadan fast."
- Derived: no
- Notes: NSCIA site only has the advisory (https://nscia.com.ng/end-of-ramadan-1439ah-2018g-fast-and-idul-fitr-celebrations/) naming Friday 15 June if sighted, not the declaration itself. Eid day equals 1 Shawwal.

#### Dhu al-Hijjah 1439 AH: 2018-08-12

- Gregorian date: 2018-08-12
- Source URL: https://nscia.com.ng/dhul-hijjah-1439ah-press-release/
- Source type: official (NSCIA)
- Publication date: 2018-08-12
- Quote: "His Eminence, the President-General of NSCIA has approved today Sunday, 12th of August, 2018, as the 1st day of Dhul-Hijjah, 1439 AH."
- Derived: no
- Notes: Release says Dhul-Qa'adah dates were adjusted to follow Saudi authorities, not a Nigerian sighting. Daily Trust (Wayback copy https://web.archive.org/web/2018/https://www.dailytrust.com.ng/eid-el-kabir-to-hold-august-21-265451.html) gives Eid Tue 21 Aug.

#### Ramadan 1440 AH: 2019-05-06

- Gregorian date: 2019-05-06
- Source URL: https://newsexpressngr.com/news/76408/sallah-today-is-eid-il-fitri
- Source type: press (News Express)
- Publication date: 2019-06-04 (page shows none. text refers to the day)
- Quote: "marking the end of this year’s Ramadan Fasting which commended on Monday, May 6, after the moon was sighted."
- Derived: no
- Notes: ThisDay (https://thisdaylive.com/index.php/2019/05/06/sultan-declares-today-as-first-day-of-ramadan): 'Alhaji Sa’ad Abubakar III, the Sultan of Sokoto has declared Monday as the first day of Ramadan fast in Nigeria.' Search titles from Pulse also read 'Monday May 6'. No NSCIA page found with the declaration itself.

#### Shawwal (Eid al-Fitr) 1440 AH: 2019-06-04

- Gregorian date: 2019-06-04
- Source URL: https://prnigeria.com/2019/06/03/sallah-eid-el-fitr-tuesday
- Source type: press (PRNigeria)
- Publication date: 2019-06-03
- Quote: "Finally, Tuesday is Sallah Day of Eid-El-Fitr in Nigeria"
- Derived: no
- Notes: Also News Express: 'Nigerian Muslims will today, Tuesday, June 4, 2019, celebrate the Eid-il-fitri'. NSCIA site has only the advisory with Tue 4 June as the date if sighted.

#### Ramadan 1441 AH: 2020-04-24

- Gregorian date: 2020-04-24
- Source URL: https://muslimnews.com.ng/2020/04/23/breaking-nigerian-muslims-commence-ramadan-fast-on-friday-as-sultan-announces-sighting-of-new-crescent/
- Source type: press (Muslim News Nigeria)
- Publication date: 2020-04-23
- Quote: "The Sultan of Sokoto and President-General of the Nigerian Supreme Council for Islamic Affairs (NSCIA), Alhaji Muhammad Abubakar Sa’ad III has declared tomorrow, Friday, 1st of Ramadan 1441 A.H"
- Derived: no
- Notes: Date 24 April from 'tomorrow, Friday' on a page published 23 April. Also Ripples Nigeria https://ripplesnigeria.com/sultan-of-sokoto-declares-friday-first-day-of-ramadan (2020-04-23).

#### Shawwal (Eid al-Fitr) 1441 AH: 2020-05-24

- Gregorian date: 2020-05-24
- Source URL: https://nscia.com.ng/shawwal-1441-ah-press-release/
- Source type: official (NSCIA)
- Publication date: 2020-05-22
- Quote: "Sunday 24th May, 2020 is hereby declared as 1st Shawwal, 1441 AH and the day of Eid-il-fitr."
- Derived: no
- Notes: No sighting, Ramadan completed 30 days on Sat 23 May. Channels TV https://www.channelstv.com/2020/05/22/sultan-declares-sunday-as-eid-el-fitr agrees.

#### Dhu al-Hijjah 1441 AH: 2020-07-22

- Gregorian date: 2020-07-22
- Source URL: https://nscia.com.ng/dhul-hijjah-1441ah-press-release/
- Source type: official (NSCIA)
- Publication date: 2020-07-21
- Quote: "His Eminence, the President-General of NSCIA and Sultan of Sokoto, has approved tomorrow Wednesday, 22nd July, 2020 as the 1st day of Dhul-Hijjah, 1441 AH."
- Derived: no
- Notes: Press: Nairametrics says Eid Fri 31 July, consistent.

#### Ramadan 1442 AH: 2021-04-13

- Gregorian date: 2021-04-13
- Source URL: https://nscia.com.ng/ramadan-1442-ah-moon-sighting/
- Source type: official (NSCIA)
- Publication date: 2021-04-12
- Quote: "Therefore, tomorrow Tuesday, 13th April, 1442 AH is the 1st day of Ramadan, 1442 AH."
- Derived: no
- Notes: Also VON https://von.gov.ng/ramadan-sultan-of-sokoto-declares-sighting-of-moon/ and Muslim News Nigeria.

#### Shawwal (Eid al-Fitr) 1442 AH: 2021-05-13

- Gregorian date: 2021-05-13
- Source URL: https://nscia.com.ng/shawwal-1442-ah-press-release/
- Source type: official (NSCIA)
- Publication date: 2021-05-11
- Quote: "Consequently, Thursday 13th May, 2021 is hereby declared as 1st of Shawwal, 1442 AH and the day of Eid-il-fitr."
- Derived: no
- Notes: Gazette NG agrees.

#### Dhu al-Hijjah 1442 AH: 2021-07-11

- Gregorian date: 2021-07-11
- Source URL: https://saharareporters.com/2021/07/11/new-moon-sighted-sultan-sokoto-announces-eid-el-kabir%E2%80%99s-date
- Source type: press (Sahara Reporters, Sultanate statement)
- Publication date: 2021-07-11
- Quote: "The Sultan accepted the report and accordingly declared Sunday, July 11, as the first day of Dhul-Hijja 1442AH,"
- Derived: no
- Notes: Eid Tue 20 July stated as 10th. Gazette NG https://gazettengr.com/sallah-muslims-to-celebrate-eid-el-kabir-july-20/ same quote.

#### Ramadan 1443 AH: 2022-04-02

- Gregorian date: 2022-04-02
- Source URL: https://thisdaylive.com/index.php/2022/04/02/moon-sighted-ramadan-starts-today-says-sultan
- Source type: press (ThisDay)
- Publication date: 2022-04-02
- Quote: "The Sultan of Sokoto, Sultan Sa’ad Abubakar III, has announced today, April 2, 2022 the first day of the Holy Month of Ramadan following the sighting of the moon"
- Derived: no
- Notes: Daily Trust and The Nigeria Lawyer (2022-04-01) say Ramadan fasting starts Saturday.

#### Shawwal (Eid al-Fitr) 1443 AH: 2022-05-02

- Gregorian date: 2022-05-02
- Source URL: https://saharareporters.com/2022/05/01/sultan-sokoto-declares-monday-eid-el-fitr-celebration
- Source type: press (Sahara Reporters, Sultanate statement)
- Publication date: 2022-05-01
- Quote: "The Sultanate Council Sokoto, has declared Monday 2/5/2022 as the first day of Shuwal 1443 AH"
- Derived: no
- Notes: Channels TV https://www.channelstv.com/2022/04/30/eid-el-fitr-sultan-declares-monday-as-sallah-day-in-nigeria/ (2022-04-30): 'has declared Monday as the first day of Shawwal 1443AH'. Some Sokoto clerics observed Eid a day earlier (not the official body).

#### Dhu al-Hijjah 1443 AH: 2022-06-30

- Gregorian date: 2022-06-30
- Source URL: https://www.legit.ng/nigeria/1477269-sultan-declares-thursday-dhul-hijjah-1-announces-date-2022-eid-el-kabir
- Source type: press (Legit.ng, NMSC statement)
- Publication date: page meta 2022-07-09, event 2022-06-29/30
- Quote: "has declared Thursday, June 30, as Dhul Hijjah 1, 1443AH."
- Derived: no
- Notes: Sahara Reporters https://saharareporters.com/2022/06/30/pray-against-kidnappings-terrorists-bandits-others-ransom-–-islamic-leader-sultan-tells (Thursday statement announcing 1st day of Dhul-Hijjah 1443AH). Eid Sat 9 July consistent.

#### Ramadan 1444 AH: 2023-03-23

- Gregorian date: 2023-03-23
- Source URL: https://von.gov.ng/sultan-of-sokoto-declares-thursday-as-first-day-of-ramadan/
- Source type: agency/state broadcaster (Voice of Nigeria)
- Publication date: 2023-03-22
- Quote: "has declared Thursday, March 23, 2023 as the first day of Ramadan, 1444 AH."
- Derived: no
- Notes: The Eagle Online (2023-03-22) quotes the Sultan: 'commence fasting of Ramadan tomorrow Thursday March 23, 2023'.

#### Shawwal (Eid al-Fitr) 1444 AH: 2023-04-21

- Gregorian date: 2023-04-21
- Source URL: https://www.channelstv.com/2023/04/20/sultan-declares-friday-eid-fitr-in-nigeria
- Source type: press (Channels TV)
- Publication date: 2023-04-20
- Quote: "has declared Friday 21st of April 2023 as the first day of Shawwal 1444AH in Nigeria."
- Derived: no
- Notes: none

#### Dhu al-Hijjah 1444 AH: 2023-06-19

- Gregorian date: 2023-06-19
- Source URL: https://guardian.ng/?p=2123963
- Source type: press (The Guardian Nigeria)
- Publication date: 2023-06-19
- Quote: "The NSCIA president in the statement also declared Monday, June 19 as the first day of Dhul-Hijjah 1444 AH."
- Derived: no
- Notes: Same page: 'Wednesday 28/June/2023 will be the day of Eidul Adha 1444 AH.'

#### Ramadan 1445 AH: 2024-03-11

- Gregorian date: 2024-03-11
- Source URL: https://www.legit.ng/nigeria/1582869-breaking-sultan-declares-day-ramadan-2024-nigeria
- Source type: press (Legit.ng)
- Publication date: 2024-03-10
- Quote: "has declared Monday, March 11, as the commencement of the 2024 Ramadan fasting"
- Derived: no
- Notes: Channels TV (2024-03-10, 'Ramadan begins Monday, Sultan declares') appeared in search but the page returned 403 to the fetch tool.

#### Shawwal (Eid al-Fitr) 1445 AH: 2024-04-10

- Gregorian date: 2024-04-10
- Source URL: https://nscia.com.ng/eid-fitr-2024-no-positive-moonsighting-in-nigeria-nscia/
- Source type: official (NSCIA)
- Publication date: 2024-04-08
- Quote: "Therefore, Wednesday, 10th April 2024 is hereby declared as the 1st day of Shawwal 1445 AH and the day of Eid-il-fitr."
- Derived: no
- Notes: Channels TV https://www.channelstv.com/2024/04/08/sultan-declares-wednesday-eid-el-fitr-celebration/ agrees.

#### Dhu al-Hijjah 1445 AH: 2024-06-07

- Gregorian date: 2024-06-07
- Source URL: https://www.withinnigeria.com/news/2024/06/07/sultan-declares-june-16-eidul-adha/?amp=1
- Source type: press (Within Nigeria, NMSC statement)
- Publication date: 2024-06-07
- Quote: "has declared Friday, June 7, 2024, as the first day of Zul-Hijjah 1445 AH,” stated Malam Boyi."
- Derived: no
- Notes: Statement by National Moon Sighting Committee secretary. Legit.ng https://www.legit.ng/nigeria/1596209-just-sultan-declares-eid-il-adha-day-dhu-al-hijjah-begins (2024-06-07) gives Eid Sun 16 June.

#### Ramadan 1446 AH: 2025-03-01

- Gregorian date: 2025-03-01
- Source URL: https://www.arise.tv/nigeria-marks-start-of-ramadan-on-saturday-as-sultan-confirms-moon-sighting
- Source type: press (Arise TV)
- Publication date: 2025-03-01
- Quote: "The Sultan of Sokoto, His Eminence Sa’ad Abubakar III, has officially declared Saturday as the first day of the Holy Month of Ramadan."
- Derived: no
- Notes: The pages say only 'Saturday'. 1 March comes from the Saturday after publication on 28 Feb (Premium Times, https://www.premiumtimesng.com/news/top-news/777606-breaking-ramadan-begins-in-nigeria-saturday-sultan.html: 'The Islamic month of Ramadan will begin in Nigeria on Saturday', published 2025-02-28. Tribune 2025-02-28). Date is by weekday, not printed in the quote.

#### Shawwal (Eid al-Fitr) 1446 AH: 2025-03-30

- Gregorian date: 2025-03-30
- Source URL: https://saharareporters.com/2025/03/29/sultan-confirms-sunday-eid-el-fitr-nigerian-muslims
- Source type: press (Sahara Reporters)
- Publication date: 2025-03-29
- Quote: "With the sighting of the moon, Sunday, March 30, 2025, will be the 1st of Shawwal, 1446 AH, marking the day for the Eid-el-Fitr celebration"
- Derived: no
- Notes: ICIR and Legit.ng agree.

#### Dhu al-Hijjah 1446 AH: 2025-05-28

- Gregorian date: 2025-05-28
- Source URL: https://tribuneonlineng.com/sultan-declares-may-28-as-first-day-of-dhul-hijjah-1446-ah
- Source type: press (Tribune)
- Publication date: 2025-05-27
- Quote: "has officially declared Wednesday, 28 May 2025, as the first day of Dhul Hijjah 1446 After Hijrah (AH)."
- Derived: no
- Notes: Legit.ng (2025-05-28) agrees. Eid Fri 6 June.

#### Ramadan 1447 AH: 2026-02-18

- Gregorian date: 2026-02-18
- Source URL: https://von.gov.ng/sultan-of-sokoto-announces-commencement-of-ramadan/
- Source type: agency/state broadcaster (Voice of Nigeria)
- Publication date: 2026-02-18
- Quote: "Muslim faithful are therefore expected to begin fasting 18, feb 2026."
- Derived: no
- Notes: Page gives no weekday (18 Feb 2026 is a Wednesday). Search summary for Guardian Nigeria/NAN-style reports also says Wednesday 18 Feb. Only the VON page was read directly.

#### Shawwal (Eid al-Fitr) 1447 AH: 2026-03-20

- Gregorian date: 2026-03-20
- Source URL: https://www.legit.ng/nigeria/1701796-breaking-nigeria-finally-announces-eid-al-fitr-2026-day/
- Source type: press (Legit.ng)
- Publication date: 2026-03-18 (updated 2026-03-19)
- Quote: "has declared Friday, March 20, as Eid al-Fitr for Muslims in Nigeria."
- Derived: no
- Notes: Page published 18 March, before the sighting night of 19 March, and says 'Sultan of Sokoto confirms Eid al-Fitr 2026 will be observed on Friday, March 20'. Only this source read for this start. NSCIA site has only the search advisory. Treat as less certain than other rows.

#### Dhu al-Hijjah 1447 AH: 2026-05-18

- Gregorian date: 2026-05-18
- Source URL: https://allafrica.com/stories/202605180030.html
- Source type: press (AllAfrica reprint)
- Publication date: 2026-05-18
- Quote: "has declared Monday, May 18, 2026, as the first day of Dhul Hijjah 1447 After Hijrah (AH), following the sighting of the crescent moon."
- Derived: no
- Notes: Legit.ng https://www.legit.ng/nigeria/1710483-breaking-sultan-announces-dhul-hijjah-date-eid-al-adha-2026/ and Pulse agree.

#### Missing

- Dhu al-Hijjah 1440 (Aug 2019): no Sultan, NSCIA or Sultanate statement of 1 Dhu al-Hijjah or the Eid date was found. Only indirect items: FG holidays on 12 and 13 Aug 2019 with 'Eid-el-Kabir prayers will be on August 11' (Sahara Reporters 2019-08-07, a government, not the official body), and NSCIA's Eid goodwill message (https://nscia.com.ng/1440ah-eidel-adha-goodwill-message/) which gives no date. Left out. If Eid was Sun 11 Aug, 1 Dhu al-Hijjah would be 2 Aug, but that is an inference from a non-official source and is not recorded.

#### Disagreements

- Dhu al-Hijjah 1436: JNI said Mon 14 Sept 2015 (Eid Wed 23 Sept). NSCIA overruled with Tue 15 Sept (Eid Thu 24 Sept). NSCIA used.
- Several years had local clerics (Sokoto, Bauchi, Agege) observe a day earlier or later than the Sultan: noted in 1441 Shawwal, 1443 Shawwal and 1440 Shawwal pages. The Sultan's date is recorded.
- 1438 and 1439 Dhu al-Hijjah followed Saudi calculation, with no Nigerian sighting (NSCIA releases say so).

| country | hijri_year | hijri_month | gregorian | derived | source |
|---|---|---|---|---|---|
| Nigeria | 1436 | 9 | 2015-06-18 | no | https://web.archive.org/web/2015/https://www.legit.ng/464294-sultan-announces-the-start-of-ramadan.html |
| Nigeria | 1436 | 10 | 2015-07-17 | no | https://theeagleonline.com.ng/breaking-news-sultan-announces-sighting-of-moon-end-of-fast/ |
| Nigeria | 1436 | 12 | 2015-09-15 | no | https://www.okaynews.com/nscia-overrules-jni-statement-says-eid-el-kabir-day-is-sept-24-not-sept-23 |
| Nigeria | 1437 | 9 | 2016-06-06 | no | https://thisdaylive.com/index.php/2016/06/06/sultan-declares-today-first-day-of-ramadan-fast |
| Nigeria | 1437 | 10 | 2016-07-06 | no | https://theeagleonline.com.ng/sultan-declares-wednesday-eid-el-fitr-2 |
| Nigeria | 1437 | 12 | 2016-09-03 | no | https://www.icirnigeria.org/september-12-eid-el-kabir/ |
| Nigeria | 1438 | 9 | 2017-05-27 | no | https://nscia.com.ng/ramadan-press-release/ |
| Nigeria | 1438 | 10 | 2017-06-25 | no | https://nscia.com.ng/shawwal-press-release/ |
| Nigeria | 1438 | 12 | 2017-08-23 | no | https://nscia.com.ng/dhul-hijjah-press-release/ |
| Nigeria | 1439 | 9 | 2018-05-17 | no | https://nscia.com.ng/ramadan-1439ah-press-release/ |
| Nigeria | 1439 | 10 | 2018-06-15 | no | https://guardian.ng/?p=661387 |
| Nigeria | 1439 | 12 | 2018-08-12 | no | https://nscia.com.ng/dhul-hijjah-1439ah-press-release/ |
| Nigeria | 1440 | 9 | 2019-05-06 | no | https://newsexpressngr.com/news/76408/sallah-today-is-eid-il-fitri |
| Nigeria | 1440 | 10 | 2019-06-04 | no | https://prnigeria.com/2019/06/03/sallah-eid-el-fitr-tuesday |
| Nigeria | 1441 | 9 | 2020-04-24 | no | https://muslimnews.com.ng/2020/04/23/breaking-nigerian-muslims-commence-ramadan-fast-on-friday-as-sultan-announces-sighting-of-new-crescent/ |
| Nigeria | 1441 | 10 | 2020-05-24 | no | https://nscia.com.ng/shawwal-1441-ah-press-release/ |
| Nigeria | 1441 | 12 | 2020-07-22 | no | https://nscia.com.ng/dhul-hijjah-1441ah-press-release/ |
| Nigeria | 1442 | 9 | 2021-04-13 | no | https://nscia.com.ng/ramadan-1442-ah-moon-sighting/ |
| Nigeria | 1442 | 10 | 2021-05-13 | no | https://nscia.com.ng/shawwal-1442-ah-press-release/ |
| Nigeria | 1442 | 12 | 2021-07-11 | no | https://saharareporters.com/2021/07/11/new-moon-sighted-sultan-sokoto-announces-eid-el-kabir%E2%80%99s-date |
| Nigeria | 1443 | 9 | 2022-04-02 | no | https://thisdaylive.com/index.php/2022/04/02/moon-sighted-ramadan-starts-today-says-sultan |
| Nigeria | 1443 | 10 | 2022-05-02 | no | https://saharareporters.com/2022/05/01/sultan-sokoto-declares-monday-eid-el-fitr-celebration |
| Nigeria | 1443 | 12 | 2022-06-30 | no | https://www.legit.ng/nigeria/1477269-sultan-declares-thursday-dhul-hijjah-1-announces-date-2022-eid-el-kabir |
| Nigeria | 1444 | 9 | 2023-03-23 | no | https://von.gov.ng/sultan-of-sokoto-declares-thursday-as-first-day-of-ramadan/ |
| Nigeria | 1444 | 10 | 2023-04-21 | no | https://www.channelstv.com/2023/04/20/sultan-declares-friday-eid-fitr-in-nigeria |
| Nigeria | 1444 | 12 | 2023-06-19 | no | https://guardian.ng/?p=2123963 |
| Nigeria | 1445 | 9 | 2024-03-11 | no | https://www.legit.ng/nigeria/1582869-breaking-sultan-declares-day-ramadan-2024-nigeria |
| Nigeria | 1445 | 10 | 2024-04-10 | no | https://nscia.com.ng/eid-fitr-2024-no-positive-moonsighting-in-nigeria-nscia/ |
| Nigeria | 1445 | 12 | 2024-06-07 | no | https://www.withinnigeria.com/news/2024/06/07/sultan-declares-june-16-eidul-adha/?amp=1 |
| Nigeria | 1446 | 9 | 2025-03-01 | no | https://www.arise.tv/nigeria-marks-start-of-ramadan-on-saturday-as-sultan-confirms-moon-sighting |
| Nigeria | 1446 | 10 | 2025-03-30 | no | https://saharareporters.com/2025/03/29/sultan-confirms-sunday-eid-el-fitr-nigerian-muslims |
| Nigeria | 1446 | 12 | 2025-05-28 | no | https://tribuneonlineng.com/sultan-declares-may-28-as-first-day-of-dhul-hijjah-1446-ah |
| Nigeria | 1447 | 9 | 2026-02-18 | no | https://von.gov.ng/sultan-of-sokoto-announces-commencement-of-ramadan/ |
| Nigeria | 1447 | 10 | 2026-03-20 | no | https://www.legit.ng/nigeria/1701796-breaking-nigeria-finally-announces-eid-al-fitr-2026-day/ |
| Nigeria | 1447 | 12 | 2026-05-18 | no | https://allafrica.com/stories/202605180030.html |

### Iraq: Sunni Endowment (ديوان الوقف السني) announced month starts

Body scored: Diwan of the Sunni Endowment (Sunni Endowment Office) and its committee for determining the start of Hijri months. Shia authorities (Sistani's office in Najaf) are noted only where the press showed both and are NOT scored. Primary INA (ina.iq) pages returned HTTP 403 to the fetcher, so INA is not used except as a headline seen in a search listing (marked snippet only). Official diwan site and social accounts were not reachable. All other rows are press (Shafaq News, Alsumaria, Al-Hurra-type outlets, Anadolu via press, Gulf News, Al Jazeera, 964media).

Weekday and date check: every date below was checked against the weekday the source names. No mismatch found. Where a source gave only a weekday, the date was resolved from the publication date (noted in each section).

#### Ramadan

##### Ramadan 1438 (2017): 2017-05-27
- Source: https://al3omk.com/180138.html
- Type: press (reports Anadolu Agency), published 2017-05-27 03:23
- Quote: "أعلن الوقف السني في بغداد" with the Kurdistan Region naming Saturday as the first day of Ramadan (page says Saturday, 19 countries fasting that day)
- Derived: no
- Notes: Quote is the fetcher's paraphrase of the Baghdad line, the page names Saturday 27 May 2017. Sistani's office said Sunday 28 May (imamhussain.org snippet, not scored).

##### Ramadan 1440 (2019): 2019-05-06
- Source: https://arabicpost.net/منوعات/2019/05/06/رمضان-يبدأ-في-معظم-دول-العالم-العربي/
- Type: press, published 2019-05-06 14:23 GMT
- Quote: "وفي بغداد، قال ديوان الوقف السُّنِّي، عبر بيان، أن الإثنين هو أول أيام رمضان."
- Derived: no
- Notes: Monday 6 May 2019 matches.

##### Ramadan 1441 (2020): 2020-04-24
- Source: https://islamicmedia.org/2020/04/24/الجمعة-بداية-رمضان-في-14-دولة-عربية-والس/ (second: https://www.livehod.com/news7576.html)
- Type: press, 2020-04-24 (livehod page undated, "6 years ago")
- Quote: "أن الجمعة هو أول أيام شهر رمضان المبارك" (Sunni Endowment Diwan, announced Wednesday 22 April). Livehod: Saad Kambash said "إن رمضان يبدأ الجمعة، إثر عدم ثبوت رؤية هلال الشهر مساء الأربعاء"
- Derived: no
- Notes: Friday 24 April 2020 matches.

##### Ramadan 1442 (2021): 2021-04-13
- Source: https://shafaq.com/en/Iraq/Iraq-s-Sunni-and-Kurdistan-s-Endowment-announce-Tuesday-as-Ramadan-s-first-day (second: https://www.thenationalnews.com/mena/iraq/iraq-s-sunnis-to-start-observing-ramadan-on-tuesday-1.1201740)
- Type: press, published 2021-04-11 (Sunday)
- Quote: "the first day of the holy month of Ramadan will be on Tuesday next week." The National: "Sunnis in Iraq will start Ramadan on Tuesday, the Sunni Endowment said on Sunday."
- Derived: no
- Notes: Neither page prints the calendar date. Tuesday after Sunday 11 April is 13 April. The National said Shia likely Wednesday (not scored).

##### Ramadan 1443 (2022): 2022-04-02
- Source: https://shafaq.com/en/Iraq/Ayatollah-Al-Sistani-announced-that-Sunday-is-the-first-day-of-Ramadan (second: https://www.alsumaria.tv/news/localnews/416222/...)
- Type: press, Shafaq published 2022-04-01, Alsumaria 2022-04-02 01:06
- Quote: "Earlier, the Sunni Endowment of Iraq announced that the first day of the holy month of Ramadan is Saturday." Alsumaria: "يوم غد السبت هو أول أيام شهر رمضان الفضيل"
- Derived: no
- Notes: Saturday 2 April 2022. Sistani said Sunday 3 April (not scored).

##### Ramadan 1444 (2023): 2023-03-23
- Source: https://shafaq.com/en/Iraq/Ramadan-begins-on-Thursday-in-Iraq-Kurdistan-Sunni-Endowment (second: Sky News Arabia 1606897)
- Type: press, published 2023-03-21 (Tuesday)
- Quote: "Iraq and Kurdistan will start the Muslim fasting month of Ramadan on Thursday". Sky News Arabia: "كما أعلن ديوان الوقف السني في العراق، الخميس، أول أيام شهر رمضان."
- Derived: no
- Notes: Thursday after Tuesday 21 March is 23 March. Page prints no calendar date. Sistani's office also said Thursday that year (annahar headline seen in search, not scored).

##### Ramadan 1445 (2024): 2024-03-11
- Source: https://www.alsumaria.tv/news/localnews/483713/العراق-الوقف-السني-يعلن-رسمياً-موعد-رمضان
- Type: press, published 2024-03-11 01:26
- Quote: "يوم غد الاثنين الموافق 11 اذار 2024 هو أول أيام غرة شهر رمضان للعام الحالي 1445هـ"
- Derived: no
- Notes: Announced Sunday 10 March. Sistani's office was reported as Tuesday (New Arab / IraqiNews snippets, not scored). The Fatwa head disputed the sighting per the New Arab snippet, the Endowment head took responsibility.

##### Ramadan 1446 (2025): 2025-03-01
- Source: https://shafaq.com/en/Iraq/Sunni-Endowment-confirms-Ramadan-start-on-Saturday-Al-Sistani-declares-Sunday (second: https://964media.com/519794/)
- Type: press, published 2025-02-28
- Quote: "Ramadan will begin on Saturday". 964media: "أعلن ديوان الوقف السني في العراق، اليوم الجمعة، ثبوت رؤية هلال شهر رمضان وأن يوم غد السبت هو غرة الشهر."
- Derived: no
- Notes: Saturday 1 March 2025. Sistani's office said Sunday 2 March (not scored).

##### Ramadan 1447 (2026): 2026-02-18
- Source: https://shafaq.com/ar/ (Shafaq Arabic, "Sistani/Mufti/Endowment" report on the Ramadan crescent), published 2026-02-17 16:54 UTC. Also https://www.aljazeera.com/news/2026/2/18/palestinians-in-gaza-face-food-shortages-restrictions-as-ramadan-begins and https://en.964media.com/45257/
- Type: press
- Quote: Sunni Endowment at Abu Hanifa: "يوم غد الأربعاء هو غرة شهر رمضان، وذلك لثبوت رؤية الهلال". Al Jazeera (18 Feb 2026): "Iraq's Sunni Endowment Diwan also announced that Ramadan would begin on Wednesday."
- Derived: no
- Notes: DISAGREEMENT inside the Sunni side: the Grand Mufti of the Supreme Council for Fatwa (Rafi al-Rifai) said "يوم غد الأربعاء متمماً لشهر شعبان وإنَّ يوم الخميس هو أول أيام شهر رمضان". Scored the Endowment: Wednesday 18 February. A later Shafaq English piece (https://api.shafaq.com/en/Report/Ramadan-starts-in-Iraq-Families-revive-traditions-and-authorities-monitor-prices, 2026-02-20) says Ramadan "began across Iraq on Thursday", which contradicts the 17 February Endowment announcement. Shia day not confirmed in the pages read.

#### Shawwal (Eid al-Fitr)

##### Shawwal 1438 (2017): 2017-06-25
- Source: https://www.alsumaria.tv/news/localnews/207941/الوقف-السني-يعلن-يوم-غد-أول-أيام-عيد-الفطر
- Type: press, 2017-06-25 02:05
- Quote: "اعلن ديوان الوقف السني، السبت، ان يوم غد الاحد اول ايام عيد الفطر المبارك." and chairman Abdul Latif al-Hamim: "يوم غد الاحد هو غرة شهر شوال واول ايام عيد الفطر المبارك"
- Derived: no
- Notes: Sunday 25 June 2017 matches.

##### Shawwal 1442 (2021): 2021-05-13 (snippet only)
- Source: https://ina.iq/ar/local/125667--.html (page returned 403, headline seen in search listing)
- Type: agency (INA), snippet only
- Quote (listing title): "ديوان الوقف السني يعلن الخميس المقبل أول أيام عيد الفطر". Search summary: announced Tuesday 11 May 2021 that Wednesday completes Ramadan and Thursday is the first day of Eid.
- Derived: no
- Notes: SNIPPET ONLY, page not read. Thursday 13 May 2021 matches the weekday. Verify before use.

##### Shawwal 1443 (2022): 2022-05-02
- Source: https://shafaq.com/en/Iraq/Monday-is-the-first-day-of-Eid-Al-Fitr-in-Iraq-Kurdistan
- Type: press, published 2022-04-30
- Quote: "The Sunni Endowments in Iraq and the Kurdish Ministry of Endowment announced that Monday is the first day of Eid al-Fitr." and "Monday, May 2, will be celebrated as the first day of Eid Al Fitr."
- Derived: no
- Notes: Monday 2 May 2022 matches.

##### Shawwal 1444 (2023): 2023-04-21
- Source: https://www.alsumaria.tv/news/localnews/453816/الوقف-السني-غدا-غرة-شهر-شوال-واول-أيام-عيد-الفطر (second: https://shafaq.com/en/Iraq/Iraq-s-top-religious-authority-announces-Saturday-as-Eid-al-Fitr-diverging-from-other-institutions)
- Type: press, 2023-04-21 01:25 (Shafaq 2023-04-20)
- Quote: "اعلن ديوان الوقف السني، اليوم الخميس، ان يوم غد الجمعة هو غرة شهر شوال وأول أيام عيد الفطر." Shafaq: "Sunni Endowment Diwan ... had previously announced that Friday would be the first day of Eid al-Fitr holidays."
- Derived: no
- Notes: Friday 21 April 2023. Sistani's office said Saturday 22 April (not scored). A related-news headline on a Shafaq page reads "Thursday will be the first day of Eid al-Fitr, the Sunni endowment office announces" with no date, probably an older year.

##### Shawwal 1445 (2024): 2024-04-10
- Source: https://www.arabiaweather.com/ar/content/العراق-غدا-الثلاثاء-المتمم-لشهر-رمضان-ويوم-الأربعاء-أول-أيام-شهر-شوال-وعيد-الفطر
- Type: press, published 2024-04-07
- Quote: "ويوم الأربعاء هو أول أيام شهر شوال لعام 2024" (headline: Iraq, Sunni Endowment Diwan announces Wednesday as first of Shawwal and Eid al-Fitr, Tuesday completes Ramadan)
- Derived: no
- Notes: Page published 7 April 2024, Wednesday after it is 10 April. The page date is earlier than the sighting evening of 9 April, so the announcement text may have been updated. Weekday and date agree with Tuesday 9 April completing Ramadan (Sky News Arabia search snippet).

##### Shawwal 1446 (2025): 2025-03-31
- Source: https://shafaq.com/en/Iraq/Iraq-announces-Sunday-as-first-day-of-Eid-al-Fitr (second: https://gulfnews.com/world/gulf/saudi/eid-al-fitr-2025-11-countries-to-celebrate-on-sunday-13-on-monday-1.500076947, third: https://aawsat.com/node/5127230)
- Type: press, 2025-03-29 (Shafaq), 2025-03-30 (Asharq Al-Awsat)
- Quote: Shafaq: Sunni Endowment stated that "Ramadan will be completed as a full 30-day month," making Monday 31 March the first day of Eid. Gulf News: "the Sunni Endowment Office and the office of Grand Ayatollah Ali Al Sistani" both declared Monday. Asharq Al-Awsat: "باعتبار الأحد مكملاً لرمضان والعيد الاثنين"
- Derived: no
- Notes: The Endowment first issued a statement then retracted it (Asharq Al-Awsat). Kurdistan Region Endowment and several Sunni voices said Sunday 30 March. Final scored: Monday 31 March 2025. In this year Sistani agreed with the Endowment per Gulf News.

##### Shawwal 1447 (2026): 2026-03-20
- Source: https://shafaq.com/ar/ (Shafaq Arabic, "ديوان الوقف السني يعلن الجمعة أول أيام عيد الفطر"), published 2026-03-18. Also https://gulfnews.com/uae/eid-al-fitr-2026-in-uae-shawwal-crescent-moon-sighting-across-the-world-1.500478348
- Type: press
- Quote: "يوم غدٍ الخميس متممٌ لشهر رمضان المبارك، والجمعة غرة شهر شوال وأول أيام عيد الفطر المبارك". Gulf News: "The Sunni Endowment Diwan in Iraq officially announces that Friday, March 20, is the day of Eid Al Fitr."
- Derived: no
- Notes: Friday 20 March 2026 matches. Page of Ramadan 1447 start in 2026 is the Endowment Wednesday 18 February, so 29 or 30 days fits Thursday 19 March as the 30th day.

#### Dhu al-Hijjah

##### Dhu al-Hijjah 1440 (2019): 2019-08-02
- Source: https://ajel.sa/misc/qtsykx
- Type: press, published 2019-08-09 (page date, post-event)
- Quote: "تعلن أن يوم الجمعة الموافق 2 أغسطس هو غرة شهر ذي الحجة للعام الحالي 1440 هـ" and "يوم الأحد الموافق 11 أغسطس هو أول أيام عيد الأضحى المبارك"
- Derived: no
- Notes: Friday 2 August 2019 matches. Sistani's office said Eid Monday 12 August (not scored).

##### Dhu al-Hijjah 1442 (2021): 2021-07-11
- Source: https://www.akhbarona.com/world/329950.html
- Type: press, 2021-07-10 22:09
- Quote: "نظرا لثبوت رؤية الهلال بالوجهين الشرعي والفلكي فإن لجنة تحديد أوائل الأشهر الهجرية في ديوان الوقف السني" then Sunday is the first day of Dhu al-Hijjah 1442, per the fetched summary (Sunday 11 July 2021)
- Derived: no
- Notes: The fetched summary says Eid al-Adha "Tuesday, 20 July", but a search summary said Iraq's Sunni Eid was Monday 19 July (Sunni-Sunni split reported by Asharq Al-Awsat). The Dhu al-Hijjah 1 date is the one scored. Weekday Sunday 11 July 2021 matches.

##### Dhu al-Hijjah 1443 (2022): 2022-06-30
- Source: https://www.alsumaria.tv/news/localnews/425037/الوقف-السني-في-العراق-يعلن-موعد-عيد-الأضحى
- Type: press, 2022-06-30 02:45
- Quote: "تعلن أن يوم غد الخميس الموافق 30 / 6 / 2022 هو أول أيام غرة شهر ذو الحجة للعام الحالي 1443هـ" and "سيكون يوم السبت الموافق 9 تموز هو أول أيام عيد الأضحى المبارك"
- Derived: no
- Notes: Thursday 30 June 2022 matches. Sistani's office said Friday 1 July / Eid Sunday 10 July (not scored).

##### Dhu al-Hijjah 1444 (2023): 2023-06-19
- Source: https://www.shafaq.com/en/Iraq/Eid-al-Adha-Coincides-With-June-28-Iraq-s-Sunni-Endowment
- Type: press, published 2023-06-18
- Quote: "Wednesday, 28th June 2023, will be celebrated as the inaugural day of the revered Eid al-Adha festival." and the Diwan's committee said the first day of Dhu al-Hijjah 1444 "will commence on Monday."
- Derived: no
- Notes: Monday after Sunday 18 June is 19 June, consistent with Eid on 28 June (19 June + 9). Page prints no calendar date for the month start. Sistani's office: Eid 29 June (not scored).

##### Dhu al-Hijjah 1445 (2024): 2024-06-07
- Source: https://shafaq.com/ar/ (Shafaq Arabic "الوقف السني والسعودية يعلنان موعد العيد"), published 2024-06-06 19:35 UTC
- Type: press
- Quote: "أعلن ديوان الوقف السني في العراق، والمملكة العربية السعودية، يوم غد الجمعة، أول أيام شهر ذي الحجة"
- Derived: no
- Notes: Friday 7 June 2024 matches. A Kurdistan24 Arabic search snippet (page 403) says Eid Sunday 16 June.

##### Dhu al-Hijjah 1446 (2025): 2025-05-28
- Source: https://shafaq.com/ar/ (Shafaq Arabic, "الوقف السني يعلن غدا أول أيام ذي الحجة"), published 2025-05-27 18:15 UTC. Also https://alssaa.com/post/show/34343, https://kalimaiq.com/news/details/40650, https://miliq.news/local/46688--.html
- Type: press
- Quote: "تعلن أن يوم غد الأربعاء، هو أول أيام شهر ذي الحجة" and Eid on 6 June. Kalimaiq: "يوم غد الأربعاء الموافق 28 من أيار الحالي، هو غرة شهر ذي الحجة للعام الهجري 1446"
- Derived: no
- Notes: Wednesday 28 May 2025 matches. Four outlets agree.

##### Dhu al-Hijjah 1447 (2026): 2026-05-18
- Source: https://shafaq.com/ar/ (Shafaq Arabic Dhu al-Hijjah report), published 2026-05-17 16:23 UTC. Also https://kalimaiq.net/news/details/61752
- Type: press
- Quote: "قال ديوان الوقف السني في العراق، إن يوم غد الاثنين هو غرة شهر ذي الحجة نظراً لثبوت دخول شهر ذي الحجة بالوجه الشرعي". Kalimaiq: "أعلن ديوان الوقف السني، اليوم الأحد، أن يوم غدٍ الاثنين سيكون غرة شهر ذي الحجة لعام 1447 للهجرة"
- Derived: no
- Notes: Monday 18 May 2026 matches. Arafah 26 May, Eid 27 May.

#### Missing

- Ramadan: 1436 (2015), 1437 (2016), 1439 (2018). For 2018 a search summary (dpa) said Thursday 17 May, not read on a page, so not recorded.
- Shawwal: 1436 (2015), 1437 (2016), 1439 (2018), 1440 (2019), 1441 (2020). For 2019 a search summary said Tuesday 4 June (Sunni Endowment head al-Humaim), for 2020 a search summary said the Fiqh Council (Sunni Endowment) gave Sunday 24 May. Neither page was read, so neither is recorded.
- Dhu al-Hijjah: 1436 (2015), 1437 (2016), 1438 (2017), 1439 (2018), 1441 (2020). For 2020 only Sistani's office (Wednesday 22 July) was found, which is not scored.

| country | hijri_year | hijri_month | gregorian | derived | source |
|---|---|---|---|---|---|
| Iraq | 1438 | 9 | 2017-05-27 | no | https://al3omk.com/180138.html |
| Iraq | 1440 | 9 | 2019-05-06 | no | https://arabicpost.net/منوعات/2019/05/06/رمضان-يبدأ-في-معظم-دول-العالم-العربي/ |
| Iraq | 1441 | 9 | 2020-04-24 | no | https://islamicmedia.org/2020/04/24/الجمعة-بداية-رمضان-في-14-دولة-عربية-والس/ |
| Iraq | 1442 | 9 | 2021-04-13 | no | https://shafaq.com/en/Iraq/Iraq-s-Sunni-and-Kurdistan-s-Endowment-announce-Tuesday-as-Ramadan-s-first-day |
| Iraq | 1443 | 9 | 2022-04-02 | no | https://shafaq.com/en/Iraq/Ayatollah-Al-Sistani-announced-that-Sunday-is-the-first-day-of-Ramadan |
| Iraq | 1444 | 9 | 2023-03-23 | no | https://shafaq.com/en/Iraq/Ramadan-begins-on-Thursday-in-Iraq-Kurdistan-Sunni-Endowment |
| Iraq | 1445 | 9 | 2024-03-11 | no | https://www.alsumaria.tv/news/localnews/483713/العراق-الوقف-السني-يعلن-رسمياً-موعد-رمضان |
| Iraq | 1446 | 9 | 2025-03-01 | no | https://shafaq.com/en/Iraq/Sunni-Endowment-confirms-Ramadan-start-on-Saturday-Al-Sistani-declares-Sunday |
| Iraq | 1447 | 9 | 2026-02-18 | no | https://www.aljazeera.com/news/2026/2/18/palestinians-in-gaza-face-food-shortages-restrictions-as-ramadan-begins |
| Iraq | 1438 | 10 | 2017-06-25 | no | https://www.alsumaria.tv/news/localnews/207941/الوقف-السني-يعلن-يوم-غد-أول-أيام-عيد-الفطر |
| Iraq | 1442 | 10 | 2021-05-13 | no | https://ina.iq/ar/local/125667--.html (snippet only) | DROPPED
| Iraq | 1443 | 10 | 2022-05-02 | no | https://shafaq.com/en/Iraq/Monday-is-the-first-day-of-Eid-Al-Fitr-in-Iraq-Kurdistan |
| Iraq | 1444 | 10 | 2023-04-21 | no | https://www.alsumaria.tv/news/localnews/453816/الوقف-السني-غدا-غرة-شهر-شوال-واول-أيام-عيد-الفطر |
| Iraq | 1445 | 10 | 2024-04-10 | no | https://www.arabiaweather.com/ar/content/العراق-غدا-الثلاثاء-المتمم-لشهر-رمضان-ويوم-الأربعاء-أول-أيام-شهر-شوال-وعيد-الفطر |
| Iraq | 1446 | 10 | 2025-03-31 | no | https://shafaq.com/en/Iraq/Iraq-announces-Sunday-as-first-day-of-Eid-al-Fitr |
| Iraq | 1447 | 10 | 2026-03-20 | no | https://gulfnews.com/uae/eid-al-fitr-2026-in-uae-shawwal-crescent-moon-sighting-across-the-world-1.500478348 |
| Iraq | 1440 | 12 | 2019-08-02 | no | https://ajel.sa/misc/qtsykx |
| Iraq | 1442 | 12 | 2021-07-11 | no | https://www.akhbarona.com/world/329950.html |
| Iraq | 1443 | 12 | 2022-06-30 | no | https://www.alsumaria.tv/news/localnews/425037/الوقف-السني-في-العراق-يعلن-موعد-عيد-الأضحى |
| Iraq | 1444 | 12 | 2023-06-19 | no | https://www.shafaq.com/en/Iraq/Eid-al-Adha-Coincides-With-June-28-Iraq-s-Sunni-Endowment |
| Iraq | 1445 | 12 | 2024-06-07 | no | https://shafaq.com/ar/ (Shafaq Arabic, Sunni Endowment and Saudi first of Dhu al-Hijjah, published 2024-06-06) |
| Iraq | 1446 | 12 | 2025-05-28 | no | https://kalimaiq.com/news/details/40650 |
| Iraq | 1447 | 12 | 2026-05-18 | no | https://kalimaiq.net/news/details/61752 |

### Afghanistan: announced Hijri month starts

Government of the day announces. Up to August 2021 the Islamic Republic (Supreme Court, Ministry of Hajj and Religious Affairs). From August 2021 the Taliban administration (Supreme Court / Central Moon Sighting Committee). Quotes were read through a page-fetch tool that returns excerpts, so quotes are as returned by it. Weekdays checked against dates.

#### Ramadan 1437 (2016-06-06)
- Source: https://www.khaama.com/afghanistan-declares-monday-first-day-of-ramadan-01174/ (press, Khaama Press), also https://pajhwok.com/2016/06/05/monday-first-day-ramadan-declares-supreme-court/ (press)
- Published: 2016-06-05
- Quote: "Monday, the 6th of June, the first day of the holy month of Ramadan"
- Derived: no
- Notes: Islamic Republic. Supreme Court announced. Pajhwok says the fatwa department head said on state TV that Saudi Arabia had declared Monday, so the Afghan court followed the Saudi sighting. Monday 6 June 2016 matches.

#### Shawwal 1436 (2015-07-17)
- Source: https://www.khaama.com/afghanistan-supreme-court-confirms-friday-as-first-day-of-eid-1293/ (press)
- Published: 2015-07-16
- Quote: "The Supreme Court of Afghanistan confirmed Friday 17th July as the first day of Eid-ul-Fitr."
- Derived: no
- Notes: Islamic Republic. Friday 17 July 2015 matches. TOLOnews snippet (not fetched, 403) agrees: 26 Saratan 1394 = 17 July 2015.

#### Shawwal 1437 (2016-07-06)
- Source: https://pajhwok.com/2016/07/04/eid-be-celebrated-wednesday-sc-announces/ (press, Pajhwok)
- Published: 2016-07-04
- Quote: "Eidul Fitr will be celebrated on Wednesday, as the moon could not be sighted on Tuesday evening, the Supreme Court announced."
- Derived: no (Gregorian date inferred from the weekday)
- Notes: Islamic Republic. The page gives only "Wednesday". Date 2016-07-06 follows from publication on Monday 4 July and from 30 days after 6 June. Flag: the text says "Tuesday evening" but the page is dated Monday 4 July, so the weekday wording is inconsistent. The 30-day count from Ramadan 1437 (1 Ramadan = 6 June) gives Eid on 6 July, so the date holds.

#### Ramadan 1443 (2022-04-02)
- Source: https://pajhwok.com/2022/04/02/ramazan-fasting-begins-from-saturday-in-afghanistan-gvot/ (press)
- Published: 2022-04-02
- Quote: "announced Saturday as the first day of the holy month of Ramazan"
- Derived: no
- Notes: Taliban administration. Announced late Friday 1 April by spokesperson Zabihullah Mujahid on Twitter, after the Saudi sighting. Saturday 2 April 2022 matches.

#### Shawwal 1443 (2022-05-01)
- Source: https://pajhwok.com/2022/05/01/shawal-moon-sighted-eid-today-announces-sc/ (press)
- Published: 2022-05-01
- Quote: "Eid-ul-Fitr will be celebrated on Sunday, May 1."
- Derived: no
- Notes: Taliban administration. Supreme Court (moon sighting committee) announced on Saturday 30 April after witnesses in provinces. Sunday 1 May 2022 matches.

#### Ramadan 1444 (2023-03-23)
- Source: https://pajhwok.com/2023/03/23/apex-court-declares-thursday-first-day-of-ramadan/ (press)
- Published: 2023-03-23
- Quote: "The country's Supreme Court has declared Thursday March 23, 2023 as the first day of the holy month of Ramadan"
- Derived: no
- Notes: Taliban administration. Announced by Mujahid on Twitter. Thursday 23 March 2023 matches.

#### Shawwal 1444 (2023-04-21)
- Source: https://www.khaama.com/afghans-celebrate-friday-first-day-of-eid-ul-fitr/ (press)
- Published: 2023-04-21
- Quote: "after the supreme court confirmed the 21st of April as the first day of Eid in the country"
- Derived: no
- Notes: Taliban administration. Friday 21 April 2023 matches.

#### Dhu al-Hijjah 1444 (2023-06-19)
- Source: https://pajhwok.com/2023/06/30/government-extends-eid-holidays-to-five-days/ (press)
- Published: 2023-06-30
- Quote: "official work will resume on Sunday (14th of Dhul-Hijjah)"
- Derived: yes. Sunday 2 July 2023 is stated as 14 Dhu al-Hijjah, so 1 Dhu al-Hijjah = 2 July minus 13 days = 19 June.
- Notes: Taliban administration (a government ministry notice, not the moon committee's own statement). Weak. Consistent with Pajhwok 2023-06-19 saying the Zilhajj crescent was sighted in Saudi Arabia on 18 June and Saudi Eid on 28 June. Pajhwok's Afghan Eid sentence was cut off by a paywall, so no Afghan announcement quote was read. Pajhwok 2023-06-28 prisoner-release article and TOLOnews/Khaama (2023-06-28) refer to Eid al-Adha that day but I did not read an explicit Afghan Eid date.

#### Ramadan 1445 (2024-03-11)
- Source: https://www.khaama.com/taliban-supreme-court-declares-monday-as-start-of-ramadan-in-afghanistan/ (press)
- Published: 2024-03-11
- Quote: "The Taliban Supreme Court declared Monday, March 11, the 21st of Ramadan, as the first day of the month."
- Derived: no
- Notes: Taliban administration. The "21st of Ramadan" wording is a Khaama error (the "21st" is likely the Hijri-solar day or a typo). Article says the court had earlier indicated Monday was not the first day, then reversed after Kandahar (Maiwand) witnesses. Monday 11 March 2024 matches.

#### Shawwal 1445 (2024-04-10)
- Source: https://pajhwok.com/2024/04/09/eid-ul-fitr-to-be-celebrated-tomorrow-sc-announces/ (press). also https://amu.tv/?p=91046 (press)
- Published: 2024-04-09
- Quote: "Eid-ul-Fitr will be celebrated on Wednesday (tomorrow)"
- Derived: no (page gives weekday and "tomorrow". date inferred)
- Notes: Taliban administration. Wednesday 10 April 2024 matches. Amu (2024-04-08): "Taliban supreme court also announced Wednesday as the first day of Eid al-Fitr in Afghanistan." Khaama 2024-04-10 also quotes the court as saying "Wednesday is Eid ul-Fitr".

#### Dhu al-Hijjah 1445 (2024-06-08)
- Source: https://amu.tv/104183/ (press)
- Published: 2024-06-15
- Quote: "Sunday, June 16, will be the Day of Arafah, and Monday, June 17, will mark the beginning of Eid al-Adha."
- Derived: yes. Eid al-Adha 17 June minus 9 days = 8 June.
- Notes: Taliban administration. Announced by Mujahid on Twitter, with a Supreme Court statement. Afghanistan differed from Saudi Arabia (Eid 16 June). Afghanistan International (afintl.com/202406140000) agrees the court declared Sunday Arafah and Monday Eid.

#### Shawwal 1446 (2025-03-30)
- Source: https://amu.tv/165891/ (press)
- Published: 2025-03-29
- Quote: "The Taliban's Supreme Court declared Sunday, March 30, as the first day of Eid al-Fitr"
- Derived: no
- Notes: Taliban administration. Statement issued Saturday evening. Sunday 30 March 2025 matches.

#### Dhu al-Hijjah 1446 (2025-05-29)
- Source: https://amu.tv/176918/ (press)
- Published: 2025-05-28
- Quote: "designated Saturday, June 7, as the first day of Eid" (and, per the fetch, that Wednesday would be the final day of Dhu al-Qi'dah)
- Derived: yes. Eid 7 June minus 9 days = 29 May, which agrees with 28 May (Wednesday) being the last day of Dhu al-Qi'dah.
- Notes: Taliban administration (Supreme Court). Afghanistan International (afintl.com/202506021193) quotes the court: Saturday 17 Jawza, 10 Dhul Hijjah, is Eid al-Adha. Saturday 7 June 2025 matches. Saudi Eid was 6 June.

#### Ramadan 1447 (2026-02-18)
- Source: https://amu.tv/226831/ (press)
- Published: 2026-02-17
- Quote: "Saudi Arabia and the Taliban declared Wednesday, Feb. 18, as the first day of Ramadan"
- Derived: no
- Notes: Taliban administration. Taliban-run Supreme Court said provincial reports of the crescent were confirmed. Wednesday 18 February 2026 matches.

#### Shawwal 1447 (2026-03-19)
- Source: https://www.khaama.com/afghanistan-declares-eid-al-fitr-on-thursday-saudi-arabia-sets-friday/ (press)
- Published: 2026-03-19
- Quote: "Eid al-Fitr will be observed on Thursday in Afghanistan."
- Derived: no (page gives weekday only. date from publication day Thursday 19 March 2026)
- Notes: Taliban administration. Supreme Court cited sightings in Farah, Helmand, Ghor. Saudi Arabia set Friday 20 March. Agrees with Dunya News and Pajhwok 2026-03-18 prisoner release article ahead of Eid.

#### Dhu al-Hijjah 1447 (2026-05-18)
- Source: https://www.khaama.com/afghanistan-declares-tuesday-as-day-of-arafah-wednesday-as-eid-al-adha/ (press)
- Published: 2026-05-17
- Quote: "Monday, corresponding to May 18, will mark the first day of Dhul Hijjah in Afghanistan."
- Derived: no
- Notes: Taliban administration, Supreme Court central moon-sighting committee. Eid Wednesday = 27 May (18 May + 9. the fetch tool said 20 May, which is wrong: Arafah Tuesday 26 May, Eid Wednesday 27 May). Monday 18 May 2026 matches.

#### Missing (no Afghan official announcement read on a fetched page)
- Ramadan: 1436 (2015), 1438 (2017), 1439 (2018), 1440 (2019), 1441 (2020), 1442 (2021), 1446 (2025).
- Shawwal: 1438 (2017), 1439 (2018), 1440 (2019), 1441 (2020), 1442 (2021).
- Dhu al-Hijjah: 1436, 1437, 1438, 1439, 1440, 1441, 1442, 1443 (2022, see weak leads).

Weak leads left out because no Afghan official announcement was read:
- Ramadan 1442: Khaama 2021-04-13 mentions an attack "on the first day of Ramadan", Tuesday 13 April 2021. Incidental press only.
- Shawwal 1441: 24 May 2020 reported as Eid in Afghanistan by AP/Ariana (Pajhwok 2020-05-22 only reports the Saudi sighting). Not an Afghan announcement.
- Dhu al-Hijjah 1443: Pajhwok 2022-07-09 says Afghans celebrated Eid that day (9 July 2022), no announcing body named.
- Dhu al-Hijjah 1439: Khaama 2018-08-19 says Ghani's ceasefire begins "Monday, the day of Arafa" (20 August 2018), so Eid 21 August and 1 Dhu al-Hijjah 12 August. Presidential statement, not the Supreme Court. Left out.
- Ramadan 1438: Pajhwok 2017-05-21 carries only an astrologer's prediction (Kandahari, Saturday 27 May). Not official.
- Pre-2015 Pajhwok pages (2011 to 2014) are outside the range.

#### Disagreements
- Taliban era differs from Saudi Arabia: Shawwal 1447 (Afghanistan 19 March, Saudi 20 March), Dhu al-Hijjah 1445 (Eid 17 June vs Saudi 16 June), Dhu al-Hijjah 1446 (Eid 7 June vs 6 June). Official Afghan body dates are recorded.
- Ramadan 1445: Khaama says the court first indicated Monday was not the first day, then declared Monday 11 March.

| country | hijri_year | hijri_month | gregorian | derived | source |
|---|---|---|---|---|---|
| Afghanistan | 1436 | 10 | 2015-07-17 | no | https://www.khaama.com/afghanistan-supreme-court-confirms-friday-as-first-day-of-eid-1293/ |
| Afghanistan | 1437 | 9 | 2016-06-06 | no | https://www.khaama.com/afghanistan-declares-monday-first-day-of-ramadan-01174/ |
| Afghanistan | 1437 | 10 | 2016-07-06 | no | https://pajhwok.com/2016/07/04/eid-be-celebrated-wednesday-sc-announces/ |
| Afghanistan | 1443 | 9 | 2022-04-02 | no | https://pajhwok.com/2022/04/02/ramazan-fasting-begins-from-saturday-in-afghanistan-gvot/ |
| Afghanistan | 1443 | 10 | 2022-05-01 | no | https://pajhwok.com/2022/05/01/shawal-moon-sighted-eid-today-announces-sc/ |
| Afghanistan | 1444 | 9 | 2023-03-23 | no | https://pajhwok.com/2023/03/23/apex-court-declares-thursday-first-day-of-ramadan/ |
| Afghanistan | 1444 | 10 | 2023-04-21 | no | https://www.khaama.com/afghans-celebrate-friday-first-day-of-eid-ul-fitr/ |
| Afghanistan | 1444 | 12 | 2023-06-19 | yes | https://pajhwok.com/2023/06/30/government-extends-eid-holidays-to-five-days/ |
| Afghanistan | 1445 | 9 | 2024-03-11 | no | https://www.khaama.com/taliban-supreme-court-declares-monday-as-start-of-ramadan-in-afghanistan/ |
| Afghanistan | 1445 | 10 | 2024-04-10 | no | https://pajhwok.com/2024/04/09/eid-ul-fitr-to-be-celebrated-tomorrow-sc-announces/ |
| Afghanistan | 1445 | 12 | 2024-06-08 | yes | https://amu.tv/104183/ |
| Afghanistan | 1446 | 10 | 2025-03-30 | no | https://amu.tv/165891/ |
| Afghanistan | 1446 | 12 | 2025-05-29 | yes | https://amu.tv/176918/ |
| Afghanistan | 1447 | 9 | 2026-02-18 | no | https://amu.tv/226831/ |
| Afghanistan | 1447 | 10 | 2026-03-19 | no | https://www.khaama.com/afghanistan-declares-eid-al-fitr-on-thursday-saudi-arabia-sets-friday/ |
| Afghanistan | 1447 | 12 | 2026-05-18 | no | https://www.khaama.com/afghanistan-declares-tuesday-as-day-of-arafah-wednesday-as-eid-al-adha/ |
