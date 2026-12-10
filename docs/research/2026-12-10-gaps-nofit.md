# Round 3 gaps filled, and Yallop's and Odeh's zones for the countries with no good fit

Research date: 2026-12-10. This note rescores the round 3 countries of `docs/research/2026-12-10-round3-countries.md` with the Sudan, Yemen, Uzbekistan and Somalia fixtures extended. For each country round 3 left with no good fit or an insufficient record, it also scores six visibility zones that `hijri.h` computes but no predicate exposes.

## What changed in the fixtures

Each of the four fixtures was searched again for the starts in its "Missing starts" list. A start is a day 1 of Ramadan, Shawwal or Dhu al-Hijjah from 1436 to 1447 H, 36 in all.

| Country | Scored in round 3 | Scored now | Added | Still missing |
|---|---|---|---|---|
| Sudan | 21 | 22 | Dhu al-Hijjah 1440, derived | 14 |
| Yemen | 11 | 18 | Shawwal 1438, Ramadan and Shawwal 1439, Ramadan 1440, Shawwal 1441, Ramadan and Shawwal 1443 | 18 |
| Uzbekistan | 24 | 36 | Ramadan 1437 and 1438, Shawwal 1436 to 1440, Dhu al-Hijjah 1436 to 1439 and 1443 | 0 |
| Somalia | 7 | 8 | Shawwal 1447 | 28 |

Still missing:

- Sudan: all three starts of 1436, Ramadan 1440, Shawwal 1439, and Dhu al-Hijjah 1438, 1439 and 1441 to 1447. No page naming Sudan gave these dates.
- Yemen: all six starts of 1436 and 1437, Ramadan 1438, Shawwal 1442, and Dhu al-Hijjah 1438 to 1447. Dhu al-Hijjah 1447 has a row, 2026-05-18, marked "snippet only" and not scored. The Shawwal 1442 page does not say whose crescent committee spoke.
- Somalia: 28 starts, listed year by year in the fixture. Ramadan 1446 has a row marked "snippet only" and not scored. Several leads returned HTTP 403 or 525.
- Uzbekistan: none.

The Uzbekistan table now runs in date order, where round 3 listed its Ramadan rows first. The program reads every country's rows in the order of its fixture table, so Uzbekistan's half-split halves are now 1436 to 1441 H and 1442 to 1447 H.

## Sites

The sites are those of the table under "Sites" in `docs/research/2026-12-10-round3-countries.md`: the capital and the westernmost major city, or Dakar alone for Senegal. The zone models are evaluated at the same sites.

## Options and measure

The callable options, the information-only rows (the Saudi Supreme Court and "at either site"), the measure, the Use rule, the tie order, the half-split check and the 12-start floor are those of the round 3 note, under "Options and measure". In the callable tables, "country a day late" and "country a day early" are from the country's side.

The zone models are scored for Sudan, Yemen, Somalia, Senegal, Oman, Jordan and Afghanistan, the countries whose round 3 Use was "no good fit" or "insufficient record". Each is evaluated at each of the country's sites:

| Zone model | Passes on an evening when |
|---|---|
| Yallop zone A | `hijri_yallop_evaluate_evening` gives `HIJRI_YALLOP_A_EASILY_VISIBLE` |
| Yallop zone A or B | it gives `HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS` or better |
| Yallop zone A to C | it gives `HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID` or better |
| Odeh naked eye | `hijri_odeh_evaluate_evening` gives `HIJRI_ODEH_VISIBLE_NAKED_EYE` |
| Odeh could be naked eye or better | it gives `HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE` or better |
| Odeh optical aid or better | it gives `HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_ONLY` or better |

The measure is the evening support of `docs/research/2026-12-10-pakistan-bangladesh-yallop.md`, with its evening functions and sunset convention. A start is exact when the model passes on the evening before it and fails on the evening two days before. The model is a day early when it passes on both, and a day late when it passes on neither. These columns are from the model's side, so "model a day early" is the same outcome as "country a day late". Yallop zone A and zone A or B are also callable predicates, and their callable rows give the same counts with the two columns swapped.

A zone model has no predicate, so it is never a Use. For a country with 12 or more starts whose best zone model is exact on at least 90% of them, the program runs the half-split check over the zone models, in the listing order of the zone table. The country is a candidate for a new predicate when the two held-out scores of the models taken by listing order add up to at least 90%.

For each zone-model country the program also lists the starts its best callable option and its best zone model miss.

## Scores

### Morocco, 36 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 13 | 23 | 0 | 0 |
| Diyanet global rule | yes | 15 | 21 | 0 | 0 |
| KHGT | yes | 12 | 24 | 0 | 0 |
| Egypt entry | yes | 15 | 21 | 0 | 0 |
| Pakistan entry | yes | 24 | 0 | 12 | 0 |
| Bangladesh entry | yes | 21 | 0 | 15 | 0 |
| MABIMS 2021 at Rabat | yes | 24 | 12 | 0 | 0 |
| MABIMS 2021 at Agadir | yes | 24 | 12 | 0 | 0 |
| Wujudul Hilal at Rabat | yes | 15 | 21 | 0 | 0 |
| Wujudul Hilal at Agadir | yes | 14 | 22 | 0 | 0 |
| lag at least 5 min at Rabat | yes | 15 | 21 | 0 | 0 |
| lag at least 5 min at Agadir | yes | 15 | 21 | 0 | 0 |
| conjunction and moonset at Rabat | yes | 15 | 21 | 0 | 0 |
| conjunction and moonset at Agadir | yes | 14 | 22 | 0 | 0 |
| altitude 5, elongation 8 at Rabat | yes | 29 | 7 | 0 | 0 |
| altitude 5, elongation 8 at Agadir | yes | 27 | 9 | 0 | 0 |
| Egypt's rule at Rabat | yes | 24 | 12 | 0 | 0 |
| Egypt's rule at Agadir | yes | 24 | 12 | 0 | 0 |
| Yallop zone A at Rabat | yes | 26 | 0 | 10 | 0 |
| Yallop zone A at Agadir | yes | 28 | 0 | 8 | 0 |
| Yallop zone A or B at Rabat | yes | 31 | 1 | 4 | 0 |
| Yallop zone A or B at Agadir | yes | 34 | 1 | 1 | 0 |
| Saudi Supreme Court | no | 16 | 20 | 0 | 0 |
| MABIMS 2021 at either site | no | 24 | 12 | 0 | 0 |
| Wujudul Hilal at either site | no | 11 | 25 | 0 | 0 |
| lag at least 5 min at either site | no | 12 | 24 | 0 | 0 |
| conjunction and moonset at either site | no | 11 | 25 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 27 | 9 | 0 | 0 |
| Egypt's rule at either site | no | 24 | 12 | 0 | 0 |
| Yallop zone A at either site | no | 28 | 0 | 8 | 0 |
| Yallop zone A or B at either site | no | 34 | 1 | 1 | 0 |

### Algeria, 36 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 31 | 5 | 0 | 0 |
| Diyanet global rule | yes | 33 | 3 | 0 | 0 |
| KHGT | yes | 30 | 6 | 0 | 0 |
| Egypt entry | yes | 31 | 4 | 1 | 0 |
| Pakistan entry | yes | 6 | 0 | 30 | 0 |
| Bangladesh entry | yes | 3 | 0 | 33 | 0 |
| MABIMS 2021 at Algiers | yes | 29 | 0 | 7 | 0 |
| MABIMS 2021 at Oran | yes | 30 | 0 | 6 | 0 |
| Wujudul Hilal at Algiers | yes | 31 | 4 | 1 | 0 |
| Wujudul Hilal at Oran | yes | 31 | 4 | 1 | 0 |
| lag at least 5 min at Algiers | yes | 32 | 3 | 1 | 0 |
| lag at least 5 min at Oran | yes | 32 | 3 | 1 | 0 |
| conjunction and moonset at Algiers | yes | 31 | 4 | 1 | 0 |
| conjunction and moonset at Oran | yes | 31 | 4 | 1 | 0 |
| altitude 5, elongation 8 at Algiers | yes | 25 | 0 | 11 | 0 |
| altitude 5, elongation 8 at Oran | yes | 25 | 0 | 11 | 0 |
| Egypt's rule at Algiers | yes | 29 | 0 | 7 | 0 |
| Egypt's rule at Oran | yes | 29 | 0 | 7 | 0 |
| Yallop zone A at Algiers | yes | 6 | 0 | 30 | 0 |
| Yallop zone A at Oran | yes | 7 | 0 | 29 | 0 |
| Yallop zone A or B at Algiers | yes | 14 | 0 | 22 | 0 |
| Yallop zone A or B at Oran | yes | 14 | 0 | 22 | 0 |
| Saudi Supreme Court | no | 34 | 2 | 0 | 0 |
| MABIMS 2021 at either site | no | 30 | 0 | 6 | 0 |
| Wujudul Hilal at either site | no | 30 | 6 | 0 | 0 |
| lag at least 5 min at either site | no | 31 | 5 | 0 | 0 |
| conjunction and moonset at either site | no | 30 | 6 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 25 | 0 | 11 | 0 |
| Egypt's rule at either site | no | 29 | 0 | 7 | 0 |
| Yallop zone A at either site | no | 7 | 0 | 29 | 0 |
| Yallop zone A or B at either site | no | 14 | 0 | 22 | 0 |

### Sudan, 22 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 18 | 4 | 0 | 0 |
| Diyanet global rule | yes | 17 | 4 | 1 | 0 |
| KHGT | yes | 17 | 5 | 0 | 0 |
| Egypt entry | yes | 17 | 4 | 1 | 0 |
| Pakistan entry | yes | 5 | 0 | 17 | 0 |
| Bangladesh entry | yes | 3 | 0 | 19 | 0 |
| MABIMS 2021 at Khartoum | yes | 15 | 1 | 6 | 0 |
| MABIMS 2021 at El Geneina | yes | 16 | 1 | 5 | 0 |
| Wujudul Hilal at Khartoum | yes | 16 | 5 | 1 | 0 |
| Wujudul Hilal at El Geneina | yes | 16 | 5 | 1 | 0 |
| lag at least 5 min at Khartoum | yes | 17 | 4 | 1 | 0 |
| lag at least 5 min at El Geneina | yes | 17 | 4 | 1 | 0 |
| conjunction and moonset at Khartoum | yes | 16 | 5 | 1 | 0 |
| conjunction and moonset at El Geneina | yes | 16 | 5 | 1 | 0 |
| altitude 5, elongation 8 at Khartoum | yes | 14 | 0 | 8 | 0 |
| altitude 5, elongation 8 at El Geneina | yes | 16 | 0 | 6 | 0 |
| Egypt's rule at Khartoum | yes | 12 | 0 | 10 | 0 |
| Egypt's rule at El Geneina | yes | 13 | 0 | 9 | 0 |
| Yallop zone A at Khartoum | yes | 7 | 0 | 15 | 0 |
| Yallop zone A at El Geneina | yes | 8 | 0 | 14 | 0 |
| Yallop zone A or B at Khartoum | yes | 9 | 0 | 13 | 0 |
| Yallop zone A or B at El Geneina | yes | 9 | 0 | 13 | 0 |
| Saudi Supreme Court | no | 20 | 2 | 0 | 0 |
| MABIMS 2021 at either site | no | 16 | 1 | 5 | 0 |
| Wujudul Hilal at either site | no | 17 | 5 | 0 | 0 |
| lag at least 5 min at either site | no | 18 | 4 | 0 | 0 |
| conjunction and moonset at either site | no | 17 | 5 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 16 | 0 | 6 | 0 |
| Egypt's rule at either site | no | 13 | 0 | 9 | 0 |
| Yallop zone A at either site | no | 8 | 0 | 14 | 0 |
| Yallop zone A or B at either site | no | 9 | 0 | 13 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Khartoum | 7 | 0 | 15 |
| Yallop zone A | El Geneina | 8 | 0 | 14 |
| Yallop zone A or B | Khartoum | 9 | 0 | 13 |
| Yallop zone A or B | El Geneina | 9 | 0 | 13 |
| Yallop zone A to C | Khartoum | 11 | 0 | 11 |
| Yallop zone A to C | El Geneina | 12 | 0 | 10 |
| Odeh naked eye | Khartoum | 8 | 0 | 14 |
| Odeh naked eye | El Geneina | 8 | 0 | 14 |
| Odeh could be naked eye or better | Khartoum | 11 | 0 | 11 |
| Odeh could be naked eye or better | El Geneina | 12 | 0 | 10 |
| Odeh optical aid or better | Khartoum | 16 | 1 | 5 |
| Odeh optical aid or better | El Geneina | 16 | 1 | 5 |

Starts the best callable option, Umm al-Qura table, misses:

- Dhu al-Hijjah 1437, 2016-09-03: country a day late
- Ramadan 1439, 2018-05-17: country a day late
- Shawwal 1440, 2019-06-05: country a day late
- Ramadan 1441, 2020-04-25: country a day late

Starts the best zone model, Odeh optical aid or better at Khartoum, misses:

- Ramadan 1441, 2020-04-25: model a day early
- Ramadan 1443, 2022-04-02: model a day late
- Shawwal 1444, 2023-04-21: model a day late
- Ramadan 1445, 2024-03-11: model a day late
- Shawwal 1446, 2025-03-30: model a day late
- Ramadan 1447, 2026-02-18: model a day late

### Yemen, 18 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 17 | 1 | 0 | 0 |
| Diyanet global rule | yes | 16 | 1 | 1 | 0 |
| KHGT | yes | 17 | 1 | 0 | 0 |
| Egypt entry | yes | 16 | 1 | 1 | 0 |
| Pakistan entry | yes | 3 | 0 | 15 | 0 |
| Bangladesh entry | yes | 1 | 0 | 17 | 0 |
| MABIMS 2021 at Sanaa | yes | 10 | 0 | 8 | 0 |
| MABIMS 2021 at Hodeidah | yes | 10 | 0 | 8 | 0 |
| Wujudul Hilal at Sanaa | yes | 16 | 1 | 1 | 0 |
| Wujudul Hilal at Hodeidah | yes | 16 | 1 | 1 | 0 |
| lag at least 5 min at Sanaa | yes | 17 | 0 | 1 | 0 |
| lag at least 5 min at Hodeidah | yes | 17 | 0 | 1 | 0 |
| conjunction and moonset at Sanaa | yes | 16 | 1 | 1 | 0 |
| conjunction and moonset at Hodeidah | yes | 16 | 1 | 1 | 0 |
| altitude 5, elongation 8 at Sanaa | yes | 8 | 0 | 10 | 0 |
| altitude 5, elongation 8 at Hodeidah | yes | 8 | 0 | 10 | 0 |
| Egypt's rule at Sanaa | yes | 7 | 0 | 11 | 0 |
| Egypt's rule at Hodeidah | yes | 7 | 0 | 11 | 0 |
| Yallop zone A at Sanaa | yes | 3 | 0 | 15 | 0 |
| Yallop zone A at Hodeidah | yes | 3 | 0 | 15 | 0 |
| Yallop zone A or B at Sanaa | yes | 4 | 0 | 14 | 0 |
| Yallop zone A or B at Hodeidah | yes | 5 | 0 | 13 | 0 |
| Saudi Supreme Court | no | 18 | 0 | 0 | 0 |
| MABIMS 2021 at either site | no | 10 | 0 | 8 | 0 |
| Wujudul Hilal at either site | no | 17 | 1 | 0 | 0 |
| lag at least 5 min at either site | no | 17 | 0 | 1 | 0 |
| conjunction and moonset at either site | no | 17 | 1 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 8 | 0 | 10 | 0 |
| Egypt's rule at either site | no | 7 | 0 | 11 | 0 |
| Yallop zone A at either site | no | 3 | 0 | 15 | 0 |
| Yallop zone A or B at either site | no | 5 | 0 | 13 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Sanaa | 3 | 0 | 15 |
| Yallop zone A | Hodeidah | 3 | 0 | 15 |
| Yallop zone A or B | Sanaa | 4 | 0 | 14 |
| Yallop zone A or B | Hodeidah | 5 | 0 | 13 |
| Yallop zone A to C | Sanaa | 5 | 0 | 13 |
| Yallop zone A to C | Hodeidah | 5 | 0 | 13 |
| Odeh naked eye | Sanaa | 3 | 0 | 15 |
| Odeh naked eye | Hodeidah | 3 | 0 | 15 |
| Odeh could be naked eye or better | Sanaa | 5 | 0 | 13 |
| Odeh could be naked eye or better | Hodeidah | 5 | 0 | 13 |
| Odeh optical aid or better | Sanaa | 9 | 0 | 9 |
| Odeh optical aid or better | Hodeidah | 10 | 0 | 8 |

Starts the best callable option, Umm al-Qura table, misses:

- Ramadan 1439, 2018-05-17: country a day late

Starts the best zone model, Odeh optical aid or better at Hodeidah, misses:

- Shawwal 1440, 2019-06-04: model a day late
- Ramadan 1441, 2020-04-24: model a day late
- Ramadan 1442, 2021-04-13: model a day late
- Ramadan 1443, 2022-04-02: model a day late
- Shawwal 1444, 2023-04-21: model a day late
- Ramadan 1445, 2024-03-11: model a day late
- Shawwal 1446, 2025-03-30: model a day late
- Ramadan 1447, 2026-02-18: model a day late

### Uzbekistan, 36 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 29 | 7 | 0 | 0 |
| Diyanet global rule | yes | 31 | 5 | 0 | 0 |
| KHGT | yes | 28 | 8 | 0 | 0 |
| Egypt entry | yes | 29 | 6 | 1 | 0 |
| Pakistan entry | yes | 8 | 0 | 28 | 0 |
| Bangladesh entry | yes | 5 | 0 | 31 | 0 |
| MABIMS 2021 at Tashkent | yes | 23 | 0 | 13 | 0 |
| MABIMS 2021 at Nukus | yes | 24 | 0 | 12 | 0 |
| Wujudul Hilal at Tashkent | yes | 33 | 2 | 1 | 0 |
| Wujudul Hilal at Nukus | yes | 33 | 2 | 1 | 0 |
| lag at least 5 min at Tashkent | yes | 33 | 1 | 2 | 0 |
| lag at least 5 min at Nukus | yes | 34 | 1 | 1 | 0 |
| conjunction and moonset at Tashkent | yes | 33 | 2 | 1 | 0 |
| conjunction and moonset at Nukus | yes | 33 | 2 | 1 | 0 |
| altitude 5, elongation 8 at Tashkent | yes | 14 | 0 | 22 | 0 |
| altitude 5, elongation 8 at Nukus | yes | 13 | 0 | 23 | 0 |
| Egypt's rule at Tashkent | yes | 20 | 0 | 16 | 0 |
| Egypt's rule at Nukus | yes | 20 | 0 | 16 | 0 |
| Yallop zone A at Tashkent | yes | 4 | 0 | 32 | 0 |
| Yallop zone A at Nukus | yes | 5 | 0 | 31 | 0 |
| Yallop zone A or B at Tashkent | yes | 7 | 0 | 29 | 0 |
| Yallop zone A or B at Nukus | yes | 7 | 0 | 29 | 0 |
| Saudi Supreme Court | no | 32 | 4 | 0 | 0 |
| MABIMS 2021 at either site | no | 24 | 0 | 12 | 0 |
| Wujudul Hilal at either site | no | 34 | 2 | 0 | 0 |
| lag at least 5 min at either site | no | 35 | 1 | 0 | 0 |
| conjunction and moonset at either site | no | 34 | 2 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 14 | 0 | 22 | 0 |
| Egypt's rule at either site | no | 20 | 0 | 16 | 0 |
| Yallop zone A at either site | no | 5 | 0 | 31 | 0 |
| Yallop zone A or B at either site | no | 7 | 0 | 29 | 0 |

### Somalia, 8 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 6 | 2 | 0 | 0 |
| Diyanet global rule | yes | 5 | 2 | 1 | 0 |
| KHGT | yes | 6 | 2 | 0 | 0 |
| Egypt entry | yes | 5 | 2 | 1 | 0 |
| Pakistan entry | yes | 3 | 0 | 5 | 0 |
| Bangladesh entry | yes | 2 | 0 | 6 | 0 |
| MABIMS 2021 at Mogadishu | yes | 5 | 1 | 2 | 0 |
| MABIMS 2021 at Baidoa | yes | 5 | 1 | 2 | 0 |
| Wujudul Hilal at Mogadishu | yes | 5 | 2 | 1 | 0 |
| Wujudul Hilal at Baidoa | yes | 5 | 2 | 1 | 0 |
| lag at least 5 min at Mogadishu | yes | 6 | 1 | 1 | 0 |
| lag at least 5 min at Baidoa | yes | 6 | 1 | 1 | 0 |
| conjunction and moonset at Mogadishu | yes | 5 | 2 | 1 | 0 |
| conjunction and moonset at Baidoa | yes | 5 | 2 | 1 | 0 |
| altitude 5, elongation 8 at Mogadishu | yes | 5 | 0 | 3 | 0 |
| altitude 5, elongation 8 at Baidoa | yes | 5 | 0 | 3 | 0 |
| Egypt's rule at Mogadishu | yes | 5 | 0 | 3 | 0 |
| Egypt's rule at Baidoa | yes | 5 | 0 | 3 | 0 |
| Yallop zone A at Mogadishu | yes | 4 | 0 | 4 | 0 |
| Yallop zone A at Baidoa | yes | 4 | 0 | 4 | 0 |
| Yallop zone A or B at Mogadishu | yes | 4 | 0 | 4 | 0 |
| Yallop zone A or B at Baidoa | yes | 4 | 0 | 4 | 0 |
| Saudi Supreme Court | no | 6 | 2 | 0 | 0 |
| MABIMS 2021 at either site | no | 5 | 1 | 2 | 0 |
| Wujudul Hilal at either site | no | 6 | 2 | 0 | 0 |
| lag at least 5 min at either site | no | 6 | 1 | 1 | 0 |
| conjunction and moonset at either site | no | 6 | 2 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 5 | 0 | 3 | 0 |
| Egypt's rule at either site | no | 5 | 0 | 3 | 0 |
| Yallop zone A at either site | no | 4 | 0 | 4 | 0 |
| Yallop zone A or B at either site | no | 4 | 0 | 4 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Mogadishu | 4 | 0 | 4 |
| Yallop zone A | Baidoa | 4 | 0 | 4 |
| Yallop zone A or B | Mogadishu | 4 | 0 | 4 |
| Yallop zone A or B | Baidoa | 4 | 0 | 4 |
| Yallop zone A to C | Mogadishu | 4 | 0 | 4 |
| Yallop zone A to C | Baidoa | 4 | 0 | 4 |
| Odeh naked eye | Mogadishu | 4 | 0 | 4 |
| Odeh naked eye | Baidoa | 4 | 0 | 4 |
| Odeh could be naked eye or better | Mogadishu | 5 | 0 | 3 |
| Odeh could be naked eye or better | Baidoa | 5 | 0 | 3 |
| Odeh optical aid or better | Mogadishu | 4 | 1 | 3 |
| Odeh optical aid or better | Baidoa | 4 | 1 | 3 |

Starts the best callable option, Umm al-Qura table, misses:

- Shawwal 1446, 2025-03-31: country a day late
- Dhu al-Hijjah 1446, 2025-05-29: country a day late

Starts the best zone model, Odeh could be naked eye or better at Mogadishu, misses:

- Ramadan 1445, 2024-03-11: model a day late
- Ramadan 1447, 2026-02-18: model a day late
- Shawwal 1447, 2026-03-20: model a day late

### Senegal, 29 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 8 | 21 | 0 | 0 |
| Diyanet global rule | yes | 8 | 21 | 0 | 0 |
| KHGT | yes | 7 | 22 | 0 | 0 |
| Egypt entry | yes | 10 | 19 | 0 | 0 |
| Pakistan entry | yes | 22 | 1 | 6 | 0 |
| Bangladesh entry | yes | 21 | 0 | 8 | 0 |
| MABIMS 2021 at Dakar | yes | 14 | 15 | 0 | 0 |
| Wujudul Hilal at Dakar | yes | 9 | 20 | 0 | 0 |
| lag at least 5 min at Dakar | yes | 9 | 20 | 0 | 0 |
| conjunction and moonset at Dakar | yes | 9 | 20 | 0 | 0 |
| altitude 5, elongation 8 at Dakar | yes | 14 | 15 | 0 | 0 |
| Egypt's rule at Dakar | yes | 15 | 14 | 0 | 0 |
| Yallop zone A at Dakar | yes | 25 | 2 | 2 | 0 |
| Yallop zone A or B at Dakar | yes | 24 | 5 | 0 | 0 |
| Saudi Supreme Court | no | 8 | 21 | 0 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Dakar | 25 | 2 | 2 |
| Yallop zone A or B | Dakar | 24 | 5 | 0 |
| Yallop zone A to C | Dakar | 21 | 8 | 0 |
| Odeh naked eye | Dakar | 25 | 2 | 2 |
| Odeh could be naked eye or better | Dakar | 21 | 8 | 0 |
| Odeh optical aid or better | Dakar | 13 | 16 | 0 |

Starts the best callable option, Yallop zone A at Dakar, misses:

- Ramadan 1436, 2015-06-19: country a day late
- Shawwal 1442, 2021-05-13: country a day early
- Shawwal 1443, 2022-05-02: country a day early
- Dhu al-Hijjah 1447, 2026-05-19: country a day late

Starts the best zone model, Yallop zone A at Dakar, misses:

- Ramadan 1436, 2015-06-19: model a day early
- Shawwal 1442, 2021-05-13: model a day late
- Shawwal 1443, 2022-05-02: model a day late
- Dhu al-Hijjah 1447, 2026-05-19: model a day early

### Oman, 32 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 16 | 16 | 0 | 0 |
| Diyanet global rule | yes | 18 | 14 | 0 | 0 |
| KHGT | yes | 16 | 16 | 0 | 0 |
| Egypt entry | yes | 18 | 14 | 0 | 0 |
| Pakistan entry | yes | 18 | 0 | 14 | 0 |
| Bangladesh entry | yes | 15 | 0 | 17 | 0 |
| MABIMS 2021 at Muscat | yes | 28 | 1 | 3 | 0 |
| MABIMS 2021 at Salalah | yes | 26 | 3 | 3 | 0 |
| Wujudul Hilal at Muscat | yes | 19 | 13 | 0 | 0 |
| Wujudul Hilal at Salalah | yes | 18 | 14 | 0 | 0 |
| lag at least 5 min at Muscat | yes | 22 | 10 | 0 | 0 |
| lag at least 5 min at Salalah | yes | 22 | 10 | 0 | 0 |
| conjunction and moonset at Muscat | yes | 19 | 13 | 0 | 0 |
| conjunction and moonset at Salalah | yes | 18 | 14 | 0 | 0 |
| altitude 5, elongation 8 at Muscat | yes | 25 | 1 | 6 | 0 |
| altitude 5, elongation 8 at Salalah | yes | 25 | 1 | 6 | 0 |
| Egypt's rule at Muscat | yes | 24 | 1 | 7 | 0 |
| Egypt's rule at Salalah | yes | 24 | 1 | 7 | 0 |
| Yallop zone A at Muscat | yes | 16 | 0 | 16 | 0 |
| Yallop zone A at Salalah | yes | 17 | 0 | 15 | 0 |
| Yallop zone A or B at Muscat | yes | 21 | 0 | 11 | 0 |
| Yallop zone A or B at Salalah | yes | 22 | 0 | 10 | 0 |
| Saudi Supreme Court | no | 18 | 14 | 0 | 0 |
| MABIMS 2021 at either site | no | 26 | 3 | 3 | 0 |
| Wujudul Hilal at either site | no | 16 | 16 | 0 | 0 |
| lag at least 5 min at either site | no | 21 | 11 | 0 | 0 |
| conjunction and moonset at either site | no | 16 | 16 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 25 | 1 | 6 | 0 |
| Egypt's rule at either site | no | 24 | 1 | 7 | 0 |
| Yallop zone A at either site | no | 18 | 0 | 14 | 0 |
| Yallop zone A or B at either site | no | 22 | 0 | 10 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Muscat | 16 | 0 | 16 |
| Yallop zone A | Salalah | 17 | 0 | 15 |
| Yallop zone A or B | Muscat | 21 | 0 | 11 |
| Yallop zone A or B | Salalah | 22 | 0 | 10 |
| Yallop zone A to C | Muscat | 23 | 0 | 9 |
| Yallop zone A to C | Salalah | 23 | 0 | 9 |
| Odeh naked eye | Muscat | 16 | 0 | 16 |
| Odeh naked eye | Salalah | 18 | 0 | 14 |
| Odeh could be naked eye or better | Muscat | 23 | 0 | 9 |
| Odeh could be naked eye or better | Salalah | 23 | 0 | 9 |
| Odeh optical aid or better | Muscat | 28 | 2 | 2 |
| Odeh optical aid or better | Salalah | 28 | 2 | 2 |

Starts the best callable option, MABIMS 2021 at Muscat, misses:

- Dhu al-Hijjah 1439, 2018-08-12: country a day early
- Ramadan 1440, 2019-05-07: country a day late
- Dhu al-Hijjah 1443, 2022-06-30: country a day early
- Dhu al-Hijjah 1444, 2023-06-19: country a day early

Starts the best zone model, Odeh optical aid or better at Muscat, misses:

- Dhu al-Hijjah 1439, 2018-08-12: model a day late
- Ramadan 1440, 2019-05-07: model a day early
- Dhu al-Hijjah 1440, 2019-08-03: model a day early
- Dhu al-Hijjah 1444, 2023-06-19: model a day late

### Jordan, 26 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 19 | 6 | 1 | 0 |
| Diyanet global rule | yes | 20 | 5 | 1 | 0 |
| KHGT | yes | 19 | 6 | 1 | 0 |
| Egypt entry | yes | 19 | 5 | 2 | 0 |
| Pakistan entry | yes | 9 | 0 | 17 | 0 |
| Bangladesh entry | yes | 6 | 0 | 20 | 0 |
| MABIMS 2021 at Amman | yes | 20 | 1 | 5 | 0 |
| MABIMS 2021 at Irbid | yes | 20 | 1 | 5 | 0 |
| Wujudul Hilal at Amman | yes | 20 | 4 | 2 | 0 |
| Wujudul Hilal at Irbid | yes | 20 | 4 | 2 | 0 |
| lag at least 5 min at Amman | yes | 21 | 3 | 2 | 0 |
| lag at least 5 min at Irbid | yes | 21 | 3 | 2 | 0 |
| conjunction and moonset at Amman | yes | 20 | 4 | 2 | 0 |
| conjunction and moonset at Irbid | yes | 20 | 4 | 2 | 0 |
| altitude 5, elongation 8 at Amman | yes | 17 | 1 | 8 | 0 |
| altitude 5, elongation 8 at Irbid | yes | 17 | 1 | 8 | 0 |
| Egypt's rule at Amman | yes | 14 | 1 | 11 | 0 |
| Egypt's rule at Irbid | yes | 14 | 1 | 11 | 0 |
| Yallop zone A at Amman | yes | 9 | 0 | 17 | 0 |
| Yallop zone A at Irbid | yes | 9 | 0 | 17 | 0 |
| Yallop zone A or B at Amman | yes | 9 | 0 | 17 | 0 |
| Yallop zone A or B at Irbid | yes | 9 | 0 | 17 | 0 |
| Saudi Supreme Court | no | 20 | 5 | 1 | 0 |
| MABIMS 2021 at either site | no | 20 | 1 | 5 | 0 |
| Wujudul Hilal at either site | no | 20 | 5 | 1 | 0 |
| lag at least 5 min at either site | no | 22 | 3 | 1 | 0 |
| conjunction and moonset at either site | no | 20 | 5 | 1 | 0 |
| altitude 5, elongation 8 at either site | no | 17 | 1 | 8 | 0 |
| Egypt's rule at either site | no | 14 | 1 | 11 | 0 |
| Yallop zone A at either site | no | 9 | 0 | 17 | 0 |
| Yallop zone A or B at either site | no | 9 | 0 | 17 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Amman | 9 | 0 | 17 |
| Yallop zone A | Irbid | 9 | 0 | 17 |
| Yallop zone A or B | Amman | 9 | 0 | 17 |
| Yallop zone A or B | Irbid | 9 | 0 | 17 |
| Yallop zone A to C | Amman | 13 | 0 | 13 |
| Yallop zone A to C | Irbid | 13 | 0 | 13 |
| Odeh naked eye | Amman | 9 | 0 | 17 |
| Odeh naked eye | Irbid | 9 | 0 | 17 |
| Odeh could be naked eye or better | Amman | 14 | 0 | 12 |
| Odeh could be naked eye or better | Irbid | 14 | 0 | 12 |
| Odeh optical aid or better | Amman | 18 | 1 | 7 |
| Odeh optical aid or better | Irbid | 18 | 1 | 7 |

Starts the best callable option, lag at least 5 min at Amman, misses:

- Ramadan 1440, 2019-05-07: country a day late
- Shawwal 1441, 2020-05-23: country a day early
- Ramadan 1443, 2022-04-03: country a day late
- Dhu al-Hijjah 1445, 2024-06-07: country a day early
- Shawwal 1446, 2025-03-31: country a day late

Starts the best zone model, Odeh optical aid or better at Amman, misses:

- Shawwal 1436, 2015-07-17: model a day late
- Ramadan 1440, 2019-05-07: model a day early
- Ramadan 1441, 2020-04-24: model a day late
- Shawwal 1441, 2020-05-23: model a day late
- Ramadan 1442, 2021-04-13: model a day late
- Shawwal 1444, 2023-04-21: model a day late
- Ramadan 1445, 2024-03-11: model a day late
- Dhu al-Hijjah 1445, 2024-06-07: model a day late

### Afghanistan, 16 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 12 | 2 | 2 | 0 |
| Diyanet global rule | yes | 10 | 3 | 3 | 0 |
| KHGT | yes | 11 | 3 | 2 | 0 |
| Egypt entry | yes | 12 | 1 | 3 | 0 |
| Pakistan entry | yes | 5 | 0 | 11 | 0 |
| Bangladesh entry | yes | 2 | 0 | 14 | 0 |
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
| Yallop zone A at Kabul | yes | 3 | 0 | 13 | 0 |
| Yallop zone A at Herat | yes | 3 | 0 | 13 | 0 |
| Yallop zone A or B at Kabul | yes | 5 | 0 | 11 | 0 |
| Yallop zone A or B at Herat | yes | 5 | 0 | 11 | 0 |
| Saudi Supreme Court | no | 12 | 2 | 2 | 0 |
| MABIMS 2021 at either site | no | 5 | 1 | 10 | 0 |
| Wujudul Hilal at either site | no | 11 | 2 | 3 | 0 |
| lag at least 5 min at either site | no | 10 | 2 | 4 | 0 |
| conjunction and moonset at either site | no | 11 | 2 | 3 | 0 |
| altitude 5, elongation 8 at either site | no | 5 | 1 | 10 | 0 |
| Egypt's rule at either site | no | 6 | 0 | 10 | 0 |
| Yallop zone A at either site | no | 3 | 0 | 13 | 0 |
| Yallop zone A or B at either site | no | 5 | 0 | 11 | 0 |

Zone models, no predicate:

| Zone model | Site | Exact | Model a day early | Model a day late |
|---|---|---|---|---|
| Yallop zone A | Kabul | 3 | 0 | 13 |
| Yallop zone A | Herat | 3 | 0 | 13 |
| Yallop zone A or B | Kabul | 5 | 0 | 11 |
| Yallop zone A or B | Herat | 5 | 0 | 11 |
| Yallop zone A to C | Kabul | 6 | 0 | 10 |
| Yallop zone A to C | Herat | 6 | 0 | 10 |
| Odeh naked eye | Kabul | 3 | 0 | 13 |
| Odeh naked eye | Herat | 3 | 0 | 13 |
| Odeh could be naked eye or better | Kabul | 6 | 0 | 10 |
| Odeh could be naked eye or better | Herat | 6 | 0 | 10 |
| Odeh optical aid or better | Kabul | 5 | 2 | 9 |
| Odeh optical aid or better | Herat | 6 | 2 | 8 |

Starts the best callable option, Umm al-Qura table, misses:

- Shawwal 1443, 2022-05-01: country a day early
- Dhu al-Hijjah 1445, 2024-06-08: country a day late
- Dhu al-Hijjah 1446, 2025-05-29: country a day late
- Shawwal 1447, 2026-03-19: country a day early

Starts the best zone model, Yallop zone A to C at Kabul, misses:

- Shawwal 1436, 2015-07-17: model a day late
- Ramadan 1437, 2016-06-06: model a day late
- Ramadan 1443, 2022-04-02: model a day late
- Shawwal 1443, 2022-05-01: model a day late
- Shawwal 1444, 2023-04-21: model a day late
- Dhu al-Hijjah 1444, 2023-06-19: model a day late
- Ramadan 1445, 2024-03-11: model a day late
- Shawwal 1446, 2025-03-30: model a day late
- Ramadan 1447, 2026-02-18: model a day late
- Shawwal 1447, 2026-03-19: model a day late

### Summary

| Country | Starts | Best callable option | Exact | Use |
|---|---|---|---|---|
| Morocco | 36 | Yallop zone A or B at Agadir | 34 | Yallop zone A or B at Agadir |
| Algeria | 36 | Diyanet global rule | 33 | Diyanet global rule |
| Sudan | 22 | Umm al-Qura table | 18 | no good fit |
| Yemen | 18 | Umm al-Qura table | 17 | Umm al-Qura table |
| Uzbekistan | 36 | lag at least 5 min at Nukus | 34 | lag at least 5 min at Nukus |
| Somalia | 8 | Umm al-Qura table | 6 | insufficient record |
| Senegal | 29 | Yallop zone A at Dakar | 25 | no good fit |
| Oman | 32 | MABIMS 2021 at Muscat | 28 | no good fit |
| Jordan | 26 | lag at least 5 min at Amman | 21 | no good fit |
| Afghanistan | 16 | Umm al-Qura table | 12 | no good fit |

### Best zone model, no predicate

| Country | Starts | Best zone model | Exact |
|---|---|---|---|
| Sudan | 22 | Odeh optical aid or better at Khartoum | 16 |
| Yemen | 18 | Odeh optical aid or better at Hodeidah | 10 |
| Somalia | 8 | Odeh could be naked eye or better at Mogadishu | 5 |
| Senegal | 29 | Yallop zone A at Dakar | 25 |
| Oman | 32 | Odeh optical aid or better at Muscat | 28 |
| Jordan | 26 | Odeh optical aid or better at Amman | 18 |
| Afghanistan | 16 | Yallop zone A to C at Kabul | 6 |

### Half-split check over the zone models

No country with 12 or more starts has a zone model exact on 90% of them.

### Half-split check

| Country | Chosen on | Option tied at the top | Taken by listing order | Exact there | Exact on the other half |
|---|---|---|---|---|---|
| Morocco | starts 1 to 18 | Yallop zone A or B at Agadir | yes | 18 of 18 | 16 of 18 |
| Morocco | starts 19 to 36 | Yallop zone A or B at Agadir | yes | 16 of 18 | 18 of 18 |
| Yemen | starts 1 to 9 | lag at least 5 min at Sanaa | yes | 9 of 9 | 8 of 9 |
| Yemen | starts 1 to 9 | lag at least 5 min at Hodeidah | no | 9 of 9 | 8 of 9 |
| Yemen | starts 10 to 18 | Wujudul Hilal at Sanaa | yes | 8 of 9 | 8 of 9 |
| Yemen | starts 10 to 18 | Wujudul Hilal at Hodeidah | no | 8 of 9 | 8 of 9 |
| Yemen | starts 10 to 18 | lag at least 5 min at Sanaa | no | 8 of 9 | 9 of 9 |
| Yemen | starts 10 to 18 | lag at least 5 min at Hodeidah | no | 8 of 9 | 9 of 9 |
| Yemen | starts 10 to 18 | conjunction and moonset at Sanaa | no | 8 of 9 | 8 of 9 |
| Yemen | starts 10 to 18 | conjunction and moonset at Hodeidah | no | 8 of 9 | 8 of 9 |
| Uzbekistan | starts 1 to 18 | lag at least 5 min at Tashkent | yes | 17 of 18 | 16 of 18 |
| Uzbekistan | starts 1 to 18 | lag at least 5 min at Nukus | no | 17 of 18 | 17 of 18 |
| Uzbekistan | starts 19 to 36 | Wujudul Hilal at Tashkent | yes | 17 of 18 | 16 of 18 |
| Uzbekistan | starts 19 to 36 | Wujudul Hilal at Nukus | no | 17 of 18 | 16 of 18 |
| Uzbekistan | starts 19 to 36 | lag at least 5 min at Nukus | no | 17 of 18 | 17 of 18 |
| Uzbekistan | starts 19 to 36 | conjunction and moonset at Tashkent | no | 17 of 18 | 16 of 18 |
| Uzbekistan | starts 19 to 36 | conjunction and moonset at Nukus | no | 17 of 18 | 16 of 18 |

| Country | Best local-predicate option | Exact | Held out | Candidate |
|---|---|---|---|---|
| Morocco | Yallop zone A or B at Agadir | 34 of 36 | 34 of 36 | yes |
| Yemen | lag at least 5 min at Sanaa | 17 of 18 | 16 of 18 | no |
| Uzbekistan | lag at least 5 min at Nukus | 34 of 36 | 32 of 36 | no |

## Zone-model candidates

None. No country with 12 or more starts has a zone model exact on 90% of them, so the half-split check over the zone models did not run.

## What the scores say

- Sudan: the Umm al-Qura table is exact on 18 of 22, no good fit. It misses Dhu al-Hijjah 1437, Ramadan 1439, Shawwal 1440 and Ramadan 1441, with Sudan a day late on all 4. The best zone model, Odeh optical aid or better at Khartoum, gives 16. It is a day late on 5 starts, Ramadan 1443, Shawwal 1444, Ramadan 1445, Shawwal 1446 and Ramadan 1447, and a day early on Ramadan 1441. The Saudi Supreme Court, information only, matches 20 of 22.
- Senegal: Yallop zone A at Dakar is exact on 25 of 29, no good fit. Senegal is a day late on Ramadan 1436 and Dhu al-Hijjah 1447, and a day early on Shawwal 1442 and 1443. The best zone model is the same Yallop zone A, 25, with the same 4 misses. Odeh naked eye also gives 25, and no zone model gives more.
- Oman: MABIMS 2021 at Muscat is exact on 28 of 32, no good fit. Oman is a day early on Dhu al-Hijjah 1439, 1443 and 1444, and a day late on Ramadan 1440. The best zone model, Odeh optical aid or better at Muscat, also gives 28, as it does at Salalah. It is a day late on Dhu al-Hijjah 1439 and 1444, and a day early on Ramadan 1440 and Dhu al-Hijjah 1440.
- Oman's rise: the Gulf note scored only the Umm al-Qura table, 16 of 32, and the Saudi Supreme Court, 18 of 32. On the same 32 starts, the table leaves Oman a day late on 16 and the court on 14. The entries do no better than 18. Round 3 added the local predicates, and MABIMS 2021 at Muscat leaves Oman a day late on 1 and a day early on 3, which gives 28.
- Jordan: lag at least 5 min at Amman is exact on 21 of 26, no good fit. Jordan is a day late on Ramadan 1440, Ramadan 1443 and Shawwal 1446, and a day early on Shawwal 1441 and Dhu al-Hijjah 1445. The best zone model, Odeh optical aid or better at Amman, gives 18. It is a day late on 7 starts and a day early on Ramadan 1440. Lag at least 5 min at either site, information only, gives 22.
- Afghanistan: the Umm al-Qura table is exact on 12 of 16, no good fit. The Egypt entry, Wujudul Hilal and conjunction and moonset at both sites also give 12. Afghanistan is a day early on Shawwal 1443 and 1447, and a day late on Dhu al-Hijjah 1445 and 1446. The best zone model, Yallop zone A to C at Kabul, gives 6, and is a day late on the other 10. No zone model gives more than 6.
- Yemen: with 18 starts it is past the 12-start floor. The Umm al-Qura table is exact on 17 of 18 and is the Use, as KHGT and lag at least 5 min at both sites also give 17. The table misses Ramadan 1439, with Yemen a day late. Lag at least 5 min at Sanaa scores 16 of 18 held out, so Yemen is not a candidate for an entry. The best zone model, Odeh optical aid or better at Hodeidah, gives 10.
- Somalia: 8 starts, still an insufficient record. The table gives 6 of 8 and the best zone model 5.
- Uzbekistan: with 36 starts the Diyanet global rule gives 31, under the 90% line. Lag at least 5 min at Nukus is exact on 34 of 36 and is the Use. Its half-split held-out score is 32 of 36, so Uzbekistan is not a candidate for an entry.
- Morocco and Algeria have the same rows as in round 3 and the same scores.

## Program

Build from the repository root with `cc -O2 -std=c11 -I. -o score score.c -lm && nice -n 19 ./score`. Its output is the tables under "Scores". It takes about a minute.

```c
/* Scores announced Ramadan, Shawwal and Dhu al-Hijjah starts of the round 3
 * countries against every calendar in hijri.h, as the program of
 * docs/research/2026-12-10-round3-countries.md does, with the Sudan, Yemen,
 * Uzbekistan and Somalia rows of the extended round 3 fixtures. For the
 * countries round 3 left with no good fit or an insufficient record, it also
 * scores Yallop's and Odeh's zones, which no predicate exposes, on the
 * evening support of docs/research/2026-12-10-pakistan-bangladesh-yallop.md.
 * Build from the repository root:
 *   cc -O2 -std=c11 -I. -o score score.c -lm && nice -n 19 ./score */
#define HIJRI_IMPLEMENTATION
#include "hijri.h"
#include <stdio.h>
#include <string.h>

typedef struct {
  const char *country;
  int hy, hm, y, m, d;
} Start;

/* Each country's rows in the order of its fixture table. The half-split
 * check splits them in this order. */
static const Start STARTS[] = {
    {"Morocco", 1436, 9, 2015, 6, 18},
    {"Morocco", 1436, 10, 2015, 7, 18},
    {"Morocco", 1436, 12, 2015, 9, 15},
    {"Morocco", 1437, 9, 2016, 6, 7},
    {"Morocco", 1437, 10, 2016, 7, 6},
    {"Morocco", 1437, 12, 2016, 9, 3},
    {"Morocco", 1438, 9, 2017, 5, 27},
    {"Morocco", 1438, 10, 2017, 6, 26},
    {"Morocco", 1438, 12, 2017, 8, 23},
    {"Morocco", 1439, 9, 2018, 5, 17},
    {"Morocco", 1439, 10, 2018, 6, 15},
    {"Morocco", 1439, 12, 2018, 8, 13},
    {"Morocco", 1440, 9, 2019, 5, 7},
    {"Morocco", 1440, 10, 2019, 6, 5},
    {"Morocco", 1440, 12, 2019, 8, 3},
    {"Morocco", 1441, 9, 2020, 4, 25},
    {"Morocco", 1441, 10, 2020, 5, 24},
    {"Morocco", 1441, 12, 2020, 7, 22},
    {"Morocco", 1442, 9, 2021, 4, 14},
    {"Morocco", 1442, 10, 2021, 5, 13},
    {"Morocco", 1442, 12, 2021, 7, 12},
    {"Morocco", 1443, 9, 2022, 4, 3},
    {"Morocco", 1443, 10, 2022, 5, 2},
    {"Morocco", 1443, 12, 2022, 7, 1},
    {"Morocco", 1444, 9, 2023, 3, 23},
    {"Morocco", 1444, 10, 2023, 4, 22},
    {"Morocco", 1444, 12, 2023, 6, 20},
    {"Morocco", 1445, 9, 2024, 3, 12},
    {"Morocco", 1445, 10, 2024, 4, 10},
    {"Morocco", 1445, 12, 2024, 6, 8},
    {"Morocco", 1446, 9, 2025, 3, 2},
    {"Morocco", 1446, 10, 2025, 3, 31},
    {"Morocco", 1446, 12, 2025, 5, 29},
    {"Morocco", 1447, 9, 2026, 2, 19},
    {"Morocco", 1447, 10, 2026, 3, 20},
    {"Morocco", 1447, 12, 2026, 5, 18},
    {"Algeria", 1436, 9, 2015, 6, 18},
    {"Algeria", 1436, 10, 2015, 7, 17},
    {"Algeria", 1436, 12, 2015, 9, 15},
    {"Algeria", 1437, 9, 2016, 6, 6},
    {"Algeria", 1437, 10, 2016, 7, 6},
    {"Algeria", 1437, 12, 2016, 9, 3},
    {"Algeria", 1438, 9, 2017, 5, 27},
    {"Algeria", 1438, 10, 2017, 6, 25},
    {"Algeria", 1438, 12, 2017, 8, 23},
    {"Algeria", 1439, 9, 2018, 5, 17},
    {"Algeria", 1439, 10, 2018, 6, 15},
    {"Algeria", 1439, 12, 2018, 8, 12},
    {"Algeria", 1440, 9, 2019, 5, 6},
    {"Algeria", 1440, 10, 2019, 6, 4},
    {"Algeria", 1440, 12, 2019, 8, 2},
    {"Algeria", 1441, 9, 2020, 4, 24},
    {"Algeria", 1441, 10, 2020, 5, 24},
    {"Algeria", 1441, 12, 2020, 7, 22},
    {"Algeria", 1442, 9, 2021, 4, 13},
    {"Algeria", 1442, 10, 2021, 5, 13},
    {"Algeria", 1442, 12, 2021, 7, 11},
    {"Algeria", 1443, 9, 2022, 4, 2},
    {"Algeria", 1443, 10, 2022, 5, 2},
    {"Algeria", 1443, 12, 2022, 6, 30},
    {"Algeria", 1444, 9, 2023, 3, 23},
    {"Algeria", 1444, 10, 2023, 4, 21},
    {"Algeria", 1444, 12, 2023, 6, 19},
    {"Algeria", 1445, 9, 2024, 3, 11},
    {"Algeria", 1445, 10, 2024, 4, 10},
    {"Algeria", 1445, 12, 2024, 6, 7},
    {"Algeria", 1446, 9, 2025, 3, 1},
    {"Algeria", 1446, 10, 2025, 3, 31},
    {"Algeria", 1446, 12, 2025, 5, 28},
    {"Algeria", 1447, 9, 2026, 2, 19},
    {"Algeria", 1447, 10, 2026, 3, 20},
    {"Algeria", 1447, 12, 2026, 5, 18},
    {"Sudan", 1437, 9, 2016, 6, 6},
    {"Sudan", 1437, 10, 2016, 7, 6},
    {"Sudan", 1437, 12, 2016, 9, 3},
    {"Sudan", 1438, 9, 2017, 5, 27},
    {"Sudan", 1438, 10, 2017, 6, 25},
    {"Sudan", 1439, 9, 2018, 5, 17},
    {"Sudan", 1440, 10, 2019, 6, 5},
    {"Sudan", 1440, 12, 2019, 8, 2},
    {"Sudan", 1441, 9, 2020, 4, 25},
    {"Sudan", 1441, 10, 2020, 5, 24},
    {"Sudan", 1442, 9, 2021, 4, 13},
    {"Sudan", 1442, 10, 2021, 5, 13},
    {"Sudan", 1443, 9, 2022, 4, 2},
    {"Sudan", 1443, 10, 2022, 5, 2},
    {"Sudan", 1444, 9, 2023, 3, 23},
    {"Sudan", 1444, 10, 2023, 4, 21},
    {"Sudan", 1445, 9, 2024, 3, 11},
    {"Sudan", 1445, 10, 2024, 4, 10},
    {"Sudan", 1446, 9, 2025, 3, 1},
    {"Sudan", 1446, 10, 2025, 3, 30},
    {"Sudan", 1447, 9, 2026, 2, 18},
    {"Sudan", 1447, 10, 2026, 3, 20},
    {"Yemen", 1438, 10, 2017, 6, 25},
    {"Yemen", 1439, 9, 2018, 5, 17},
    {"Yemen", 1439, 10, 2018, 6, 15},
    {"Yemen", 1440, 9, 2019, 5, 6},
    {"Yemen", 1440, 10, 2019, 6, 4},
    {"Yemen", 1441, 9, 2020, 4, 24},
    {"Yemen", 1441, 10, 2020, 5, 24},
    {"Yemen", 1442, 9, 2021, 4, 13},
    {"Yemen", 1443, 9, 2022, 4, 2},
    {"Yemen", 1443, 10, 2022, 5, 2},
    {"Yemen", 1444, 9, 2023, 3, 23},
    {"Yemen", 1444, 10, 2023, 4, 21},
    {"Yemen", 1445, 9, 2024, 3, 11},
    {"Yemen", 1445, 10, 2024, 4, 10},
    {"Yemen", 1446, 9, 2025, 3, 1},
    {"Yemen", 1446, 10, 2025, 3, 30},
    {"Yemen", 1447, 9, 2026, 2, 18},
    {"Yemen", 1447, 10, 2026, 3, 20},
    {"Uzbekistan", 1436, 9, 2015, 6, 18},
    {"Uzbekistan", 1436, 10, 2015, 7, 18},
    {"Uzbekistan", 1436, 12, 2015, 9, 15},
    {"Uzbekistan", 1437, 9, 2016, 6, 6},
    {"Uzbekistan", 1437, 10, 2016, 7, 6},
    {"Uzbekistan", 1437, 12, 2016, 9, 3},
    {"Uzbekistan", 1438, 9, 2017, 5, 27},
    {"Uzbekistan", 1438, 10, 2017, 6, 26},
    {"Uzbekistan", 1438, 12, 2017, 8, 23},
    {"Uzbekistan", 1439, 9, 2018, 5, 17},
    {"Uzbekistan", 1439, 10, 2018, 6, 15},
    {"Uzbekistan", 1439, 12, 2018, 8, 12},
    {"Uzbekistan", 1440, 9, 2019, 5, 6},
    {"Uzbekistan", 1440, 10, 2019, 6, 5},
    {"Uzbekistan", 1440, 12, 2019, 8, 2},
    {"Uzbekistan", 1441, 9, 2020, 4, 24},
    {"Uzbekistan", 1441, 10, 2020, 5, 24},
    {"Uzbekistan", 1441, 12, 2020, 7, 22},
    {"Uzbekistan", 1442, 9, 2021, 4, 13},
    {"Uzbekistan", 1442, 10, 2021, 5, 13},
    {"Uzbekistan", 1442, 12, 2021, 7, 11},
    {"Uzbekistan", 1443, 9, 2022, 4, 2},
    {"Uzbekistan", 1443, 10, 2022, 5, 2},
    {"Uzbekistan", 1443, 12, 2022, 6, 30},
    {"Uzbekistan", 1444, 9, 2023, 3, 23},
    {"Uzbekistan", 1444, 10, 2023, 4, 21},
    {"Uzbekistan", 1444, 12, 2023, 6, 19},
    {"Uzbekistan", 1445, 9, 2024, 3, 11},
    {"Uzbekistan", 1445, 10, 2024, 4, 10},
    {"Uzbekistan", 1445, 12, 2024, 6, 7},
    {"Uzbekistan", 1446, 9, 2025, 3, 1},
    {"Uzbekistan", 1446, 10, 2025, 3, 30},
    {"Uzbekistan", 1446, 12, 2025, 5, 28},
    {"Uzbekistan", 1447, 9, 2026, 2, 19},
    {"Uzbekistan", 1447, 10, 2026, 3, 20},
    {"Uzbekistan", 1447, 12, 2026, 5, 18},
    {"Somalia", 1438, 9, 2017, 5, 27},
    {"Somalia", 1442, 10, 2021, 5, 13},
    {"Somalia", 1444, 9, 2023, 3, 23},
    {"Somalia", 1445, 9, 2024, 3, 11},
    {"Somalia", 1446, 10, 2025, 3, 31},
    {"Somalia", 1446, 12, 2025, 5, 29},
    {"Somalia", 1447, 9, 2026, 2, 18},
    {"Somalia", 1447, 10, 2026, 3, 20},
    {"Senegal", 1436, 9, 2015, 6, 19},
    {"Senegal", 1437, 9, 2016, 6, 7},
    {"Senegal", 1437, 10, 2016, 7, 6},
    {"Senegal", 1438, 9, 2017, 5, 27},
    {"Senegal", 1438, 10, 2017, 6, 26},
    {"Senegal", 1439, 10, 2018, 6, 15},
    {"Senegal", 1440, 9, 2019, 5, 7},
    {"Senegal", 1440, 10, 2019, 6, 5},
    {"Senegal", 1440, 12, 2019, 8, 3},
    {"Senegal", 1441, 9, 2020, 4, 25},
    {"Senegal", 1441, 10, 2020, 5, 24},
    {"Senegal", 1442, 9, 2021, 4, 14},
    {"Senegal", 1442, 10, 2021, 5, 13},
    {"Senegal", 1442, 12, 2021, 7, 12},
    {"Senegal", 1443, 9, 2022, 4, 3},
    {"Senegal", 1443, 10, 2022, 5, 2},
    {"Senegal", 1443, 12, 2022, 7, 1},
    {"Senegal", 1444, 9, 2023, 3, 23},
    {"Senegal", 1444, 10, 2023, 4, 22},
    {"Senegal", 1444, 12, 2023, 6, 20},
    {"Senegal", 1445, 9, 2024, 3, 12},
    {"Senegal", 1445, 10, 2024, 4, 10},
    {"Senegal", 1445, 12, 2024, 6, 8},
    {"Senegal", 1446, 9, 2025, 3, 2},
    {"Senegal", 1446, 10, 2025, 3, 31},
    {"Senegal", 1446, 12, 2025, 5, 29},
    {"Senegal", 1447, 9, 2026, 2, 19},
    {"Senegal", 1447, 10, 2026, 3, 21},
    {"Senegal", 1447, 12, 2026, 5, 19},
    {"Oman", 1436, 10, 2015, 7, 18},
    {"Oman", 1437, 9, 2016, 6, 7},
    {"Oman", 1437, 12, 2016, 9, 3},
    {"Oman", 1438, 9, 2017, 5, 27},
    {"Oman", 1438, 10, 2017, 6, 26},
    {"Oman", 1439, 9, 2018, 5, 17},
    {"Oman", 1439, 10, 2018, 6, 15},
    {"Oman", 1439, 12, 2018, 8, 12},
    {"Oman", 1440, 9, 2019, 5, 7},
    {"Oman", 1440, 10, 2019, 6, 5},
    {"Oman", 1440, 12, 2019, 8, 3},
    {"Oman", 1441, 9, 2020, 4, 25},
    {"Oman", 1441, 10, 2020, 5, 24},
    {"Oman", 1441, 12, 2020, 7, 22},
    {"Oman", 1442, 9, 2021, 4, 14},
    {"Oman", 1442, 10, 2021, 5, 13},
    {"Oman", 1442, 12, 2021, 7, 11},
    {"Oman", 1443, 9, 2022, 4, 3},
    {"Oman", 1443, 10, 2022, 5, 2},
    {"Oman", 1443, 12, 2022, 6, 30},
    {"Oman", 1444, 9, 2023, 3, 23},
    {"Oman", 1444, 10, 2023, 4, 22},
    {"Oman", 1444, 12, 2023, 6, 19},
    {"Oman", 1445, 9, 2024, 3, 12},
    {"Oman", 1445, 10, 2024, 4, 10},
    {"Oman", 1445, 12, 2024, 6, 8},
    {"Oman", 1446, 9, 2025, 3, 1},
    {"Oman", 1446, 10, 2025, 3, 31},
    {"Oman", 1446, 12, 2025, 5, 28},
    {"Oman", 1447, 9, 2026, 2, 19},
    {"Oman", 1447, 10, 2026, 3, 20},
    {"Oman", 1447, 12, 2026, 5, 18},
    {"Jordan", 1436, 9, 2015, 6, 18},
    {"Jordan", 1436, 10, 2015, 7, 17},
    {"Jordan", 1438, 9, 2017, 5, 27},
    {"Jordan", 1439, 9, 2018, 5, 17},
    {"Jordan", 1439, 10, 2018, 6, 15},
    {"Jordan", 1440, 9, 2019, 5, 7},
    {"Jordan", 1440, 10, 2019, 6, 5},
    {"Jordan", 1441, 9, 2020, 4, 24},
    {"Jordan", 1441, 10, 2020, 5, 23},
    {"Jordan", 1442, 9, 2021, 4, 13},
    {"Jordan", 1442, 10, 2021, 5, 13},
    {"Jordan", 1442, 12, 2021, 7, 11},
    {"Jordan", 1443, 9, 2022, 4, 3},
    {"Jordan", 1443, 10, 2022, 5, 2},
    {"Jordan", 1443, 12, 2022, 6, 30},
    {"Jordan", 1444, 9, 2023, 3, 23},
    {"Jordan", 1444, 10, 2023, 4, 21},
    {"Jordan", 1445, 9, 2024, 3, 11},
    {"Jordan", 1445, 10, 2024, 4, 10},
    {"Jordan", 1445, 12, 2024, 6, 7},
    {"Jordan", 1446, 9, 2025, 3, 1},
    {"Jordan", 1446, 10, 2025, 3, 31},
    {"Jordan", 1446, 12, 2025, 5, 28},
    {"Jordan", 1447, 9, 2026, 2, 19},
    {"Jordan", 1447, 10, 2026, 3, 20},
    {"Jordan", 1447, 12, 2026, 5, 18},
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
    {"Saudi", 1447, 12, 2026, 5, 18},
};
#define N_STARTS (int)(sizeof STARTS / sizeof STARTS[0])

/* Capital first, westernmost major city second. Chosen by the library.
 * Dakar is Senegal's capital and its westernmost city, so Senegal has one
 * site. */
static const struct {
  const char *country;
  int nsite;
  HijriLocation site[2];
} SITES[] = {
    {"Morocco", 2, {{34.0209, -6.8416, 75.0, "Rabat"},
                    {30.4278, -9.5981, 74.0, "Agadir"}}},
    {"Algeria", 2, {{36.7538, 3.0588, 25.0, "Algiers"},
                    {35.6969, -0.6331, 101.0, "Oran"}}},
    {"Sudan", 2, {{15.5007, 32.5599, 381.0, "Khartoum"},
                  {13.4525, 22.4472, 805.0, "El Geneina"}}},
    {"Yemen", 2, {{15.3694, 44.1910, 2250.0, "Sanaa"},
                  {14.7978, 42.9545, 10.0, "Hodeidah"}}},
    {"Uzbekistan", 2, {{41.2995, 69.2401, 455.0, "Tashkent"},
                       {42.4531, 59.6103, 75.0, "Nukus"}}},
    {"Somalia", 2, {{2.0469, 45.3182, 9.0, "Mogadishu"},
                    {3.1137, 43.6498, 487.0, "Baidoa"}}},
    {"Senegal", 1, {{14.7167, -17.4677, 22.0, "Dakar"}}},
    {"Oman", 2, {{23.5880, 58.3829, 15.0, "Muscat"},
                 {17.0151, 54.0924, 20.0, "Salalah"}}},
    {"Jordan", 2, {{31.9454, 35.9284, 780.0, "Amman"},
                   {32.5556, 35.8500, 620.0, "Irbid"}}},
    {"Afghanistan", 2, {{34.5553, 69.2075, 1791.0, "Kabul"},
                        {34.3529, 62.2040, 920.0, "Herat"}}},
};
#define N_COUNTRIES (int)(sizeof SITES / sizeof SITES[0])

static const struct {
  const char *name;
  HijriAuthority a;
} ENTRIES[] = {
    {"Diyanet global rule", HIJRI_AUTHORITY_DIYANET},
    {"KHGT", HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT},
    {"Egypt entry", HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA},
    {"Pakistan entry", HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL},
    {"Bangladesh entry", HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING},
};
#define N_ENTRIES (int)(sizeof ENTRIES / sizeof ENTRIES[0])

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
    {"Yallop zone A", HIJRI_PREDICATE_YALLOP_A},
    {"Yallop zone A or B", HIJRI_PREDICATE_YALLOP_A_OR_B},
};
#define N_PREDICATES (int)(sizeof PREDICATES / sizeof PREDICATES[0])

/* Countries whose round 3 Use was "no good fit" or "insufficient record".
 * Only these get the zone models. */
static const char *ZONE_COUNTRIES[] = {"Sudan",   "Yemen",  "Somalia",
                                       "Senegal", "Oman",   "Jordan",
                                       "Afghanistan"};
#define N_ZONE_COUNTRIES                                                      \
  (int)(sizeof ZONE_COUNTRIES / sizeof ZONE_COUNTRIES[0])

/* Published visibility zones with no predicate in hijri.h, in listing
 * order: three Yallop thresholds, then three Odeh thresholds. */
#define N_ZONES 6
static const char *ZONES[N_ZONES] = {
    "Yallop zone A",      "Yallop zone A or B",
    "Yallop zone A to C", "Odeh naked eye",
    "Odeh could be naked eye or better", "Odeh optical aid or better"};

/* Options before the local predicates: the table and the entries. */
#define FIRST_LOCAL (1 + N_ENTRIES)
#define MAX_OPTIONS (FIRST_LOCAL + 2 * N_PREDICATES + 1 + N_PREDICATES)
#define MAX_ROWS 64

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

/* Whether zone model z passes on the evening `back` days before the start,
 * the same evening and sunset convention as evening_passes. */
static int zone_passes(const Start *s, int back, const HijriLocation *loc,
                       int z) {
  int gy, gm;
  double gd;
  hijri_gregorian_from_jd(jd_of(s) - (double)back + 0.5, &gy, &gm, &gd);
  if (z < 3) {
    HijriYallopZone y =
        hijri_yallop_evaluate_evening(gy, gm, (int)floor(gd), loc).zone;
    return z == 0   ? y == HIJRI_YALLOP_A_EASILY_VISIBLE
           : z == 1 ? y <= HIJRI_YALLOP_B_VISIBLE_PERFECT_CONDITIONS
                    : y <= HIJRI_YALLOP_C_MAY_NEED_OPTICAL_AID;
  } else {
    HijriOdehZone o =
        hijri_odeh_evaluate_evening(gy, gm, (int)floor(gd), loc).zone;
    return z == 3   ? o == HIJRI_ODEH_VISIBLE_NAKED_EYE
           : z == 4 ? o >= HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_COULD_BE_NAKED_EYE
                    : o >= HIJRI_ODEH_VISIBLE_WITH_OPTICAL_AID_ONLY;
  }
}

static const char *MONTHS[13] = {"", "", "", "", "", "", "", "", "",
                                 "Ramadan", "Shawwal", "", "Dhu al-Hijjah"};

typedef struct {
  char name[64];
  int callable;
  int n[4];
} Score;

static void print_row(const Score *sc) {
  printf("| %s | %s | %d | %d | %d | %d |\n", sc->name,
         sc->callable ? "yes" : "no", sc->n[EXACT], sc->n[LATE],
         sc->n[EARLY], sc->n[OTHER]);
}

/* Exact starts of option o on rows [from, to). */
static int exact_in(int out[][MAX_ROWS], int o, int from, int to) {
  int i, k = 0;
  for (i = from; i < to; i++)
    k += out[o][i] == EXACT;
  return k;
}

int main(void) {
  int c, i, k, s, h;
  char summary[N_COUNTRIES][256];
  char split[N_COUNTRIES * 2 * 2 * N_PREDICATES][256];
  char cand[N_COUNTRIES][256];
  char zsummary[N_ZONE_COUNTRIES][256];
  char zsplit[N_ZONE_COUNTRIES * 2 * 2 * N_ZONES][256];
  char zcand[N_ZONE_COUNTRIES][256];
  int nsplit = 0, ncand = 0, nzsum = 0, nzsplit = 0, nzcand = 0;
  for (c = 0; c < N_COUNTRIES; c++) {
    const char *country = SITES[c].country;
    int nsite = SITES[c].nsite;
    Score sc[MAX_OPTIONS];
    static int out[MAX_OPTIONS][MAX_ROWS];
    int nsc = 0, ncall, nlocal, total = 0, best = -1, lbest = -1;
    int zone = 0, nz, zbest = -1;
    static int zout[2 * N_ZONES][MAX_ROWS];
    int zn[2 * N_ZONES][3];
    const Start *row[MAX_ROWS];
    for (k = 0; k < N_ZONE_COUNTRIES; k++)
      zone |= !strcmp(ZONE_COUNTRIES[k], country);
    nz = zone ? N_ZONES * nsite : 0;
    memset(zn, 0, sizeof zn);
    memset(sc, 0, sizeof sc);
    snprintf(sc[nsc++].name, 64, "Umm al-Qura table");
    for (k = 0; k < N_ENTRIES; k++)
      snprintf(sc[nsc++].name, 64, "%s", ENTRIES[k].name);
    for (k = 0; k < N_PREDICATES; k++)
      for (s = 0; s < nsite; s++)
        snprintf(sc[nsc++].name, 64, "%s at %s", PREDICATES[k].name,
                 SITES[c].site[s].name);
    ncall = nsc;
    nlocal = ncall - FIRST_LOCAL;
    for (k = 0; k < ncall; k++)
      sc[k].callable = 1;
    snprintf(sc[nsc++].name, 64, "Saudi Supreme Court");
    if (nsite == 2)
      for (k = 0; k < N_PREDICATES; k++)
        snprintf(sc[nsc++].name, 64, "%s at either site", PREDICATES[k].name);
    for (i = 0; i < N_STARTS; i++) {
      const Start *st = &STARTS[i];
      HijriDate t;
      int j = 0, ok, a;
      const Start *sa = 0;
      if (strcmp(st->country, country))
        continue;
      ok = hijri_umm_al_qura_from_gregorian(st->y, st->m, st->d, &t);
      out[j++][total] = classify(ok, &t, st);
      for (k = 0; k < N_ENTRIES; k++) {
        ok = hijri_authority_from_gregorian(ENTRIES[k].a, st->y, st->m, st->d,
                                            &t) != 0;
        out[j++][total] = classify(ok, &t, st);
      }
      for (k = 0; k < N_PREDICATES; k++)
        for (s = 0; s < nsite; s++) {
          ok = hijri_from_gregorian_with_local_predicate(
              st->y, st->m, st->d, &SITES[c].site[s], PREDICATES[k].p, &t);
          out[j++][total] = classify(ok, &t, st);
        }
      for (j = 0; j < ncall; j++)
        sc[j].n[out[j][total]]++;
      for (a = 0; a < N_STARTS; a++)
        if (!strcmp(STARTS[a].country, "Saudi") && STARTS[a].hy == st->hy &&
            STARTS[a].hm == st->hm)
          sa = &STARTS[a];
      if (sa) {
        double diff = jd_of(st) - jd_of(sa);
        sc[j].n[diff == 0.0    ? EXACT
                : diff == 1.0  ? LATE
                : diff == -1.0 ? EARLY
                               : OTHER]++;
      }
      j++;
      if (nsite == 2)
        for (k = 0; k < N_PREDICATES; k++) {
          int before =
              evening_passes(st, 1, &SITES[c].site[0], PREDICATES[k].p) ||
              evening_passes(st, 1, &SITES[c].site[1], PREDICATES[k].p);
          int two = evening_passes(st, 2, &SITES[c].site[0], PREDICATES[k].p) ||
                    evening_passes(st, 2, &SITES[c].site[1], PREDICATES[k].p);
          /* Passing two evenings before as well starts the month a day
           * before the country, so the country is a day late. Failing the
           * evening before means the country started a day early. */
          sc[j++].n[before && !two ? EXACT : !before ? EARLY : LATE]++;
        }
      /* Zone models, from the model's side: exact when it passes the
       * evening before and fails two before, a day early when it passes
       * both, a day late when it passes neither. */
      for (k = 0; k < nz; k++) {
        const HijriLocation *loc = &SITES[c].site[k % nsite];
        int v = zone_passes(st, 2, loc, k / nsite)   ? EARLY
                : zone_passes(st, 1, loc, k / nsite) ? EXACT
                                                     : LATE;
        zout[k][total] = v;
        zn[k][v]++;
      }
      row[total] = st;
      total++;
    }
    printf("### %s, %d sourced starts\n\n", country, total);
    printf("| Option | Callable | Exact | Country a day late | Country a day "
           "early | Other |\n|---|---|---|---|---|---|\n");
    for (k = 0; k < nsc; k++) {
      print_row(&sc[k]);
      if (k < ncall && (best < 0 || sc[k].n[EXACT] > sc[best].n[EXACT]))
        best = k;
      if (k >= FIRST_LOCAL && k < ncall &&
          (lbest < 0 || sc[k].n[EXACT] > sc[lbest].n[EXACT]))
        lbest = k;
    }
    printf("\n");
    if (zone) {
      printf("Zone models, no predicate:\n\n| Zone model | Site | Exact | "
             "Model a day early | Model a day late |\n|---|---|---|---|---|\n");
      for (k = 0; k < nz; k++) {
        printf("| %s | %s | %d | %d | %d |\n", ZONES[k / nsite],
               SITES[c].site[k % nsite].name, zn[k][EXACT], zn[k][EARLY],
               zn[k][LATE]);
        if (zbest < 0 || zn[k][EXACT] > zn[zbest][EXACT])
          zbest = k;
      }
      printf("\nStarts the best callable option, %s, misses:\n\n",
             sc[best].name);
      for (i = 0; i < total; i++)
        if (out[best][i] != EXACT)
          printf("- %s %d, %04d-%02d-%02d: %s\n", MONTHS[row[i]->hm],
                 row[i]->hy, row[i]->y, row[i]->m, row[i]->d,
                 out[best][i] == LATE    ? "country a day late"
                 : out[best][i] == EARLY ? "country a day early"
                                         : "other");
      if (sc[best].n[EXACT] == total)
        printf("- none\n");
      printf("\nStarts the best zone model, %s at %s, misses:\n\n",
             ZONES[zbest / nsite], SITES[c].site[zbest % nsite].name);
      for (i = 0; i < total; i++)
        if (zout[zbest][i] != EXACT)
          printf("- %s %d, %04d-%02d-%02d: %s\n", MONTHS[row[i]->hm],
                 row[i]->hy, row[i]->y, row[i]->m, row[i]->d,
                 zout[zbest][i] == EARLY ? "model a day early"
                                         : "model a day late");
      if (zn[zbest][EXACT] == total)
        printf("- none\n");
      printf("\n");
      snprintf(zsummary[nzsum++], 256, "| %s | %d | %s at %s | %d |", country,
               total, ZONES[zbest / nsite], SITES[c].site[zbest % nsite].name,
               zn[zbest][EXACT]);
      /* The half-split check of the callable options, over the zone
       * models. */
      if (total >= 12 && zn[zbest][EXACT] * 10 >= total * 9) {
        int held = 0;
        for (h = 0; h < 2; h++) {
          int from = h ? total / 2 : 0, to = h ? total : total / 2;
          int ofrom = h ? 0 : total / 2, oto = h ? total / 2 : total;
          int top = -1, first = 1;
          for (k = 0; k < nz; k++)
            if (exact_in(zout, k, from, to) > top)
              top = exact_in(zout, k, from, to);
          for (k = 0; k < nz; k++) {
            int there = exact_in(zout, k, from, to);
            int other = exact_in(zout, k, ofrom, oto);
            if (there != top)
              continue;
            if (first)
              held += other;
            snprintf(zsplit[nzsplit++], 256,
                     "| %s | starts %d to %d | %s at %s | %s | %d of %d | %d "
                     "of %d |",
                     country, from + 1, to, ZONES[k / nsite],
                     SITES[c].site[k % nsite].name, first ? "yes" : "no",
                     there, to - from, other, oto - ofrom);
            first = 0;
          }
        }
        snprintf(zcand[nzcand++], 256,
                 "| %s | %s at %s | %d of %d | %d of %d | %s |", country,
                 ZONES[zbest / nsite], SITES[c].site[zbest % nsite].name,
                 zn[zbest][EXACT], total, held, total,
                 held * 10 >= total * 9 ? "yes" : "no");
      }
    }
    if (total < 12)
      snprintf(summary[c], 256, "| %s | %d | %s | %d | insufficient record |",
               country, total, sc[best].name, sc[best].n[EXACT]);
    else if (sc[best].n[EXACT] * 10 >= total * 9)
      snprintf(summary[c], 256, "| %s | %d | %s | %d | %s |", country, total,
               sc[best].name, sc[best].n[EXACT], sc[best].name);
    else
      snprintf(summary[c], 256, "| %s | %d | %s | %d | no good fit |",
               country, total, sc[best].name, sc[best].n[EXACT]);
    /* Half-split check: choose among the local predicates on one half, in
     * listing order, and score the choice on the other half. */
    if (total >= 12 && sc[lbest].n[EXACT] * 10 >= total * 9) {
      int held = 0;
      for (h = 0; h < 2; h++) {
        int from = h ? total / 2 : 0, to = h ? total : total / 2;
        int ofrom = h ? 0 : total / 2, oto = h ? total / 2 : total;
        int top = -1, first = 1;
        for (k = FIRST_LOCAL; k < ncall; k++)
          if (exact_in(out, k, from, to) > top)
            top = exact_in(out, k, from, to);
        for (k = FIRST_LOCAL; k < FIRST_LOCAL + nlocal; k++) {
          int there = exact_in(out, k, from, to);
          int other = exact_in(out, k, ofrom, oto);
          if (there != top)
            continue;
          if (first)
            held += other;
          snprintf(split[nsplit++], 256,
                   "| %s | starts %d to %d | %s | %s | %d of %d | %d of %d |",
                   country, from + 1, to, sc[k].name, first ? "yes" : "no",
                   there, to - from, other, oto - ofrom);
          first = 0;
        }
      }
      snprintf(cand[ncand++], 256, "| %s | %s | %d of %d | %d of %d | %s |",
               country, sc[lbest].name, sc[lbest].n[EXACT], total, held, total,
               held * 10 >= total * 9 ? "yes" : "no");
    }
  }
  printf("### Summary\n\n| Country | Starts | Best callable option | Exact | "
         "Use |\n|---|---|---|---|---|\n");
  for (c = 0; c < N_COUNTRIES; c++)
    printf("%s\n", summary[c]);
  printf("\n### Best zone model, no predicate\n\n| Country | Starts | Best "
         "zone model | Exact |\n|---|---|---|---|\n");
  for (k = 0; k < nzsum; k++)
    printf("%s\n", zsummary[k]);
  printf("\n### Half-split check over the zone models\n\n");
  if (!nzcand)
    printf("No country with 12 or more starts has a zone model exact on 90%% "
           "of them.\n");
  else {
    printf("| Country | Chosen on | Zone model tied at the top | Taken by "
           "listing order | Exact there | Exact on the other half |\n"
           "|---|---|---|---|---|---|\n");
    for (k = 0; k < nzsplit; k++)
      printf("%s\n", zsplit[k]);
    printf("\n| Country | Best zone model | Exact | Held out | Candidate for a "
           "new predicate |\n|---|---|---|---|---|\n");
    for (k = 0; k < nzcand; k++)
      printf("%s\n", zcand[k]);
  }
  printf("\n### Half-split check\n\n");
  if (!ncand) {
    printf("No country's best local-predicate option is exact on 90%% of its "
           "starts.\n");
    return 0;
  }
  printf("| Country | Chosen on | Option tied at the top | Taken by listing "
         "order | Exact there | Exact on the other half |\n"
         "|---|---|---|---|---|---|\n");
  for (k = 0; k < nsplit; k++)
    printf("%s\n", split[k]);
  printf("\n| Country | Best local-predicate option | Exact | Held out | "
         "Candidate |\n|---|---|---|---|---|\n");
  for (k = 0; k < ncand; k++)
    printf("%s\n", cand[k]);
  return 0;
}
```

## Fixtures

Each file below holds one country's sources, quotes and notes, ending in the table the program's rows were taken from. Rows marked "snippet only" are not scored.

- [Sudan](2026-12-10-round3-fixtures/sudan.md)
- [Yemen](2026-12-10-round3-fixtures/yemen.md)
- [Uzbekistan](2026-12-10-round3-fixtures/uzbekistan.md)
- [Somalia](2026-12-10-round3-fixtures/somalia.md)

The other countries' rows are those of the round 3 program, whose fixtures are listed in `docs/research/2026-12-10-round3-countries.md`.
