# Morocco, Algeria, Sudan, Yemen, Uzbekistan, Somalia and Senegal against every calendar in hijri.h, with Oman, Jordan and Afghanistan rescored

Research date: 2026-12-10. This note measures, for seven more countries, which calendar in `hijri.h` best predicts the days they start Ramadan, Shawwal and Dhu al-Hijjah. It scores Oman, Jordan and Afghanistan again, now that `hijri.h` has the Yallop predicates and the Pakistan and Bangladesh entries. It follows `docs/research/2026-11-30-sighting-countries-alignment.md` and uses the same measure.

## What was measured

Day 1 of Ramadan, Shawwal and Dhu al-Hijjah from 1436 to 1447 H, as each country's official body announced it:

- Morocco: the Ministry of Habous and Islamic Affairs.
- Algeria: the Ministry of Religious Affairs and Endowments, through its national crescent commission.
- Sudan: the official moon-sighting body, the Sudanese Islamic Fiqh Academy.
- Yemen: the recognised government's Ministry of Endowments and Guidance. Announcements of the Sanaa (Houthi) authorities are excluded and never scored.
- Uzbekistan: the Muslim Board of Uzbekistan. Many rows quote the presidential decree that takes the Board's decision into account.
- Somalia: the federal Ministry of Religious Affairs and Endowments. Somaliland's announcements, and al-Shabaab's in the areas it controls, are excluded and never scored.
- Senegal: CONACOC, the Commission nationale de concertation sur le croissant lunaire. Days of the Coordination des musulmans du Sénégal and other groups are noted in the fixture, not scored.
- Oman and Jordan: the rows of `docs/research/2026-11-18-gulf-levant-saudi-alignment.md`, unchanged.
- Afghanistan: the rows of `docs/research/2026-11-30-sighting-countries-alignment.md`, unchanged.

Every date was read on a fetched page, and months no page gave are left out. Dhu al-Hijjah is stated or derived as Eid al-Adha minus 9 days, flagged derived. A row the fixture marks "snippet only" rests on a search result rather than a fetched page and is not scored, which removes one Somalia row and one Yemen row. No official body's own site could be read for any of the seven, so nearly every row rests on national press or agency pages that report the announcement. The Saudi Supreme Court rows are the court fixture of the Gulf note.

## Sites

Each local predicate is evaluated at the capital and at the westernmost major city, or at the capital alone where it is the westernmost. The coordinates are the library's choice.

| Country | Capital | Westernmost major city |
|---|---|---|
| Morocco | Rabat, 34.0209 N, 6.8416 W, 75 m | Agadir, 30.4278 N, 9.5981 W, 74 m |
| Algeria | Algiers, 36.7538 N, 3.0588 E, 25 m | Oran, 35.6969 N, 0.6331 W, 101 m |
| Sudan | Khartoum, 15.5007 N, 32.5599 E, 381 m | El Geneina, 13.4525 N, 22.4472 E, 805 m |
| Yemen | Sanaa, 15.3694 N, 44.1910 E, 2250 m | Hodeidah, 14.7978 N, 42.9545 E, 10 m |
| Uzbekistan | Tashkent, 41.2995 N, 69.2401 E, 455 m | Nukus, 42.4531 N, 59.6103 E, 75 m |
| Somalia | Mogadishu, 2.0469 N, 45.3182 E, 9 m | Baidoa, 3.1137 N, 43.6498 E, 487 m |
| Senegal | Dakar, 14.7167 N, 17.4677 W, 22 m | none, Dakar is the westernmost |
| Oman | Muscat, 23.5880 N, 58.3829 E, 15 m | Salalah, 17.0151 N, 54.0924 E, 20 m |
| Jordan | Amman, 31.9454 N, 35.9284 E, 780 m | Irbid, 32.5556 N, 35.8500 E, 620 m |
| Afghanistan | Kabul, 34.5553 N, 69.2075 E, 1791 m | Herat, 34.3529 N, 62.2040 E, 920 m |

## Options and measure

Callable options are what a caller can run, listed in this order:

1. The Umm al-Qura table, through `hijri_umm_al_qura_from_gregorian`.
2. The Diyanet and KHGT global rules and the Egypt, Pakistan and Bangladesh entries, through `hijri_authority_from_gregorian` with `HIJRI_AUTHORITY_DIYANET`, `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT`, `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA`, `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` and `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING`.
3. Each local predicate at one site through `hijri_from_gregorian_with_local_predicate`, the capital before the western city: `HIJRI_PREDICATE_MABIMS_2021`, `HIJRI_PREDICATE_WUJUDUL_HILAL`, `HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES`, `HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET`, `HIJRI_PREDICATE_ALTITUDE_5_ELONGATION_8`, `HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA`, `HIJRI_PREDICATE_YALLOP_A` and `HIJRI_PREDICATE_YALLOP_A_OR_B`.

For each announced start, the option's date says day 1 of the stated month (exact), day 2 (the country is a day late), day 29 or 30 of the month before (the country is a day early), or anything else, a failed conversion included (other).

Two kinds of option are information only, because no function computes them. The Saudi Supreme Court is compared date against date. "At either site" passes when the predicate passes at either site on the evening before the start and at neither on the evening two days before (exact). Passing two evenings before as well is the country a day late, and failing the evening before is the country a day early. Senegal has one site, so it has no "either site" rows.

The rule for "Use" was fixed before scoring. The best option is the callable option with the most exact starts, ties going to the first listed. It is recommended when exact on at least 90% of the country's sourced starts. Otherwise the row reads "no good fit". Fewer than 12 sourced starts gives "insufficient record".

For each country whose best local-predicate option is exact on at least 90% of its starts, the program runs a half-split check. It takes the country's starts in the order of its fixture table, chooses the best local-predicate option on starts 1 to n/2 (rounded down), and scores that choice on the rest, then does the reverse. It lists every option tied at the top of each half with its score on the other half, and the tie is taken by listing order. The country is a candidate for an entry when its best local-predicate option is exact on at least 90% of all its starts and the two held-out scores of the options taken by listing order add up to at least 90%.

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

### Sudan, 21 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 17 | 4 | 0 | 0 |
| Diyanet global rule | yes | 16 | 4 | 1 | 0 |
| KHGT | yes | 16 | 5 | 0 | 0 |
| Egypt entry | yes | 16 | 4 | 1 | 0 |
| Pakistan entry | yes | 5 | 0 | 16 | 0 |
| Bangladesh entry | yes | 3 | 0 | 18 | 0 |
| MABIMS 2021 at Khartoum | yes | 14 | 1 | 6 | 0 |
| MABIMS 2021 at El Geneina | yes | 15 | 1 | 5 | 0 |
| Wujudul Hilal at Khartoum | yes | 15 | 5 | 1 | 0 |
| Wujudul Hilal at El Geneina | yes | 15 | 5 | 1 | 0 |
| lag at least 5 min at Khartoum | yes | 16 | 4 | 1 | 0 |
| lag at least 5 min at El Geneina | yes | 16 | 4 | 1 | 0 |
| conjunction and moonset at Khartoum | yes | 15 | 5 | 1 | 0 |
| conjunction and moonset at El Geneina | yes | 15 | 5 | 1 | 0 |
| altitude 5, elongation 8 at Khartoum | yes | 13 | 0 | 8 | 0 |
| altitude 5, elongation 8 at El Geneina | yes | 15 | 0 | 6 | 0 |
| Egypt's rule at Khartoum | yes | 12 | 0 | 9 | 0 |
| Egypt's rule at El Geneina | yes | 13 | 0 | 8 | 0 |
| Yallop zone A at Khartoum | yes | 7 | 0 | 14 | 0 |
| Yallop zone A at El Geneina | yes | 8 | 0 | 13 | 0 |
| Yallop zone A or B at Khartoum | yes | 9 | 0 | 12 | 0 |
| Yallop zone A or B at El Geneina | yes | 9 | 0 | 12 | 0 |
| Saudi Supreme Court | no | 19 | 2 | 0 | 0 |
| MABIMS 2021 at either site | no | 15 | 1 | 5 | 0 |
| Wujudul Hilal at either site | no | 16 | 5 | 0 | 0 |
| lag at least 5 min at either site | no | 17 | 4 | 0 | 0 |
| conjunction and moonset at either site | no | 16 | 5 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 15 | 0 | 6 | 0 |
| Egypt's rule at either site | no | 13 | 0 | 8 | 0 |
| Yallop zone A at either site | no | 8 | 0 | 13 | 0 |
| Yallop zone A or B at either site | no | 9 | 0 | 12 | 0 |

### Yemen, 11 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 11 | 0 | 0 | 0 |
| Diyanet global rule | yes | 10 | 0 | 1 | 0 |
| KHGT | yes | 11 | 0 | 0 | 0 |
| Egypt entry | yes | 10 | 0 | 1 | 0 |
| Pakistan entry | yes | 2 | 0 | 9 | 0 |
| Bangladesh entry | yes | 0 | 0 | 11 | 0 |
| MABIMS 2021 at Sanaa | yes | 4 | 0 | 7 | 0 |
| MABIMS 2021 at Hodeidah | yes | 4 | 0 | 7 | 0 |
| Wujudul Hilal at Sanaa | yes | 10 | 0 | 1 | 0 |
| Wujudul Hilal at Hodeidah | yes | 10 | 0 | 1 | 0 |
| lag at least 5 min at Sanaa | yes | 10 | 0 | 1 | 0 |
| lag at least 5 min at Hodeidah | yes | 10 | 0 | 1 | 0 |
| conjunction and moonset at Sanaa | yes | 10 | 0 | 1 | 0 |
| conjunction and moonset at Hodeidah | yes | 10 | 0 | 1 | 0 |
| altitude 5, elongation 8 at Sanaa | yes | 3 | 0 | 8 | 0 |
| altitude 5, elongation 8 at Hodeidah | yes | 3 | 0 | 8 | 0 |
| Egypt's rule at Sanaa | yes | 2 | 0 | 9 | 0 |
| Egypt's rule at Hodeidah | yes | 2 | 0 | 9 | 0 |
| Yallop zone A at Sanaa | yes | 2 | 0 | 9 | 0 |
| Yallop zone A at Hodeidah | yes | 2 | 0 | 9 | 0 |
| Yallop zone A or B at Sanaa | yes | 2 | 0 | 9 | 0 |
| Yallop zone A or B at Hodeidah | yes | 2 | 0 | 9 | 0 |
| Saudi Supreme Court | no | 11 | 0 | 0 | 0 |
| MABIMS 2021 at either site | no | 4 | 0 | 7 | 0 |
| Wujudul Hilal at either site | no | 11 | 0 | 0 | 0 |
| lag at least 5 min at either site | no | 10 | 0 | 1 | 0 |
| conjunction and moonset at either site | no | 11 | 0 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 3 | 0 | 8 | 0 |
| Egypt's rule at either site | no | 2 | 0 | 9 | 0 |
| Yallop zone A at either site | no | 2 | 0 | 9 | 0 |
| Yallop zone A or B at either site | no | 2 | 0 | 9 | 0 |

### Uzbekistan, 24 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 22 | 2 | 0 | 0 |
| Diyanet global rule | yes | 23 | 1 | 0 | 0 |
| KHGT | yes | 22 | 2 | 0 | 0 |
| Egypt entry | yes | 22 | 1 | 1 | 0 |
| Pakistan entry | yes | 5 | 0 | 19 | 0 |
| Bangladesh entry | yes | 2 | 0 | 22 | 0 |
| MABIMS 2021 at Tashkent | yes | 14 | 0 | 10 | 0 |
| MABIMS 2021 at Nukus | yes | 15 | 0 | 9 | 0 |
| Wujudul Hilal at Tashkent | yes | 23 | 0 | 1 | 0 |
| Wujudul Hilal at Nukus | yes | 23 | 0 | 1 | 0 |
| lag at least 5 min at Tashkent | yes | 22 | 0 | 2 | 0 |
| lag at least 5 min at Nukus | yes | 23 | 0 | 1 | 0 |
| conjunction and moonset at Tashkent | yes | 23 | 0 | 1 | 0 |
| conjunction and moonset at Nukus | yes | 23 | 0 | 1 | 0 |
| altitude 5, elongation 8 at Tashkent | yes | 10 | 0 | 14 | 0 |
| altitude 5, elongation 8 at Nukus | yes | 10 | 0 | 14 | 0 |
| Egypt's rule at Tashkent | yes | 11 | 0 | 13 | 0 |
| Egypt's rule at Nukus | yes | 11 | 0 | 13 | 0 |
| Yallop zone A at Tashkent | yes | 3 | 0 | 21 | 0 |
| Yallop zone A at Nukus | yes | 3 | 0 | 21 | 0 |
| Yallop zone A or B at Tashkent | yes | 5 | 0 | 19 | 0 |
| Yallop zone A or B at Nukus | yes | 5 | 0 | 19 | 0 |
| Saudi Supreme Court | no | 23 | 1 | 0 | 0 |
| MABIMS 2021 at either site | no | 15 | 0 | 9 | 0 |
| Wujudul Hilal at either site | no | 24 | 0 | 0 | 0 |
| lag at least 5 min at either site | no | 24 | 0 | 0 | 0 |
| conjunction and moonset at either site | no | 24 | 0 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 10 | 0 | 14 | 0 |
| Egypt's rule at either site | no | 11 | 0 | 13 | 0 |
| Yallop zone A at either site | no | 3 | 0 | 21 | 0 |
| Yallop zone A or B at either site | no | 5 | 0 | 19 | 0 |

### Somalia, 7 sourced starts

| Option | Callable | Exact | Country a day late | Country a day early | Other |
|---|---|---|---|---|---|
| Umm al-Qura table | yes | 5 | 2 | 0 | 0 |
| Diyanet global rule | yes | 4 | 2 | 1 | 0 |
| KHGT | yes | 5 | 2 | 0 | 0 |
| Egypt entry | yes | 4 | 2 | 1 | 0 |
| Pakistan entry | yes | 3 | 0 | 4 | 0 |
| Bangladesh entry | yes | 2 | 0 | 5 | 0 |
| MABIMS 2021 at Mogadishu | yes | 4 | 1 | 2 | 0 |
| MABIMS 2021 at Baidoa | yes | 4 | 1 | 2 | 0 |
| Wujudul Hilal at Mogadishu | yes | 4 | 2 | 1 | 0 |
| Wujudul Hilal at Baidoa | yes | 4 | 2 | 1 | 0 |
| lag at least 5 min at Mogadishu | yes | 5 | 1 | 1 | 0 |
| lag at least 5 min at Baidoa | yes | 5 | 1 | 1 | 0 |
| conjunction and moonset at Mogadishu | yes | 4 | 2 | 1 | 0 |
| conjunction and moonset at Baidoa | yes | 4 | 2 | 1 | 0 |
| altitude 5, elongation 8 at Mogadishu | yes | 5 | 0 | 2 | 0 |
| altitude 5, elongation 8 at Baidoa | yes | 5 | 0 | 2 | 0 |
| Egypt's rule at Mogadishu | yes | 5 | 0 | 2 | 0 |
| Egypt's rule at Baidoa | yes | 5 | 0 | 2 | 0 |
| Yallop zone A at Mogadishu | yes | 4 | 0 | 3 | 0 |
| Yallop zone A at Baidoa | yes | 4 | 0 | 3 | 0 |
| Yallop zone A or B at Mogadishu | yes | 4 | 0 | 3 | 0 |
| Yallop zone A or B at Baidoa | yes | 4 | 0 | 3 | 0 |
| Saudi Supreme Court | no | 5 | 2 | 0 | 0 |
| MABIMS 2021 at either site | no | 4 | 1 | 2 | 0 |
| Wujudul Hilal at either site | no | 5 | 2 | 0 | 0 |
| lag at least 5 min at either site | no | 5 | 1 | 1 | 0 |
| conjunction and moonset at either site | no | 5 | 2 | 0 | 0 |
| altitude 5, elongation 8 at either site | no | 5 | 0 | 2 | 0 |
| Egypt's rule at either site | no | 5 | 0 | 2 | 0 |
| Yallop zone A at either site | no | 4 | 0 | 3 | 0 |
| Yallop zone A or B at either site | no | 4 | 0 | 3 | 0 |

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

### Summary

| Country | Starts | Best callable option | Exact | Use |
|---|---|---|---|---|
| Morocco | 36 | Yallop zone A or B at Agadir | 34 | Yallop zone A or B at Agadir |
| Algeria | 36 | Diyanet global rule | 33 | Diyanet global rule |
| Sudan | 21 | Umm al-Qura table | 17 | no good fit |
| Yemen | 11 | Umm al-Qura table | 11 | insufficient record |
| Uzbekistan | 24 | Diyanet global rule | 23 | Diyanet global rule |
| Somalia | 7 | Umm al-Qura table | 5 | insufficient record |
| Senegal | 29 | Yallop zone A at Dakar | 25 | no good fit |
| Oman | 32 | MABIMS 2021 at Muscat | 28 | no good fit |
| Jordan | 26 | lag at least 5 min at Amman | 21 | no good fit |
| Afghanistan | 16 | Umm al-Qura table | 12 | no good fit |

### Half-split check

| Country | Chosen on | Option tied at the top | Taken by listing order | Exact there | Exact on the other half |
|---|---|---|---|---|---|
| Morocco | starts 1 to 18 | Yallop zone A or B at Agadir | yes | 18 of 18 | 16 of 18 |
| Morocco | starts 19 to 36 | Yallop zone A or B at Agadir | yes | 16 of 18 | 18 of 18 |
| Yemen | starts 1 to 5 | Wujudul Hilal at Sanaa | yes | 5 of 5 | 5 of 6 |
| Yemen | starts 1 to 5 | Wujudul Hilal at Hodeidah | no | 5 of 5 | 5 of 6 |
| Yemen | starts 1 to 5 | lag at least 5 min at Sanaa | no | 5 of 5 | 5 of 6 |
| Yemen | starts 1 to 5 | lag at least 5 min at Hodeidah | no | 5 of 5 | 5 of 6 |
| Yemen | starts 1 to 5 | conjunction and moonset at Sanaa | no | 5 of 5 | 5 of 6 |
| Yemen | starts 1 to 5 | conjunction and moonset at Hodeidah | no | 5 of 5 | 5 of 6 |
| Yemen | starts 6 to 11 | Wujudul Hilal at Sanaa | yes | 5 of 6 | 5 of 5 |
| Yemen | starts 6 to 11 | Wujudul Hilal at Hodeidah | no | 5 of 6 | 5 of 5 |
| Yemen | starts 6 to 11 | lag at least 5 min at Sanaa | no | 5 of 6 | 5 of 5 |
| Yemen | starts 6 to 11 | lag at least 5 min at Hodeidah | no | 5 of 6 | 5 of 5 |
| Yemen | starts 6 to 11 | conjunction and moonset at Sanaa | no | 5 of 6 | 5 of 5 |
| Yemen | starts 6 to 11 | conjunction and moonset at Hodeidah | no | 5 of 6 | 5 of 5 |
| Uzbekistan | starts 1 to 12 | Wujudul Hilal at Tashkent | yes | 12 of 12 | 11 of 12 |
| Uzbekistan | starts 1 to 12 | Wujudul Hilal at Nukus | no | 12 of 12 | 11 of 12 |
| Uzbekistan | starts 1 to 12 | lag at least 5 min at Nukus | no | 12 of 12 | 11 of 12 |
| Uzbekistan | starts 1 to 12 | conjunction and moonset at Tashkent | no | 12 of 12 | 11 of 12 |
| Uzbekistan | starts 1 to 12 | conjunction and moonset at Nukus | no | 12 of 12 | 11 of 12 |
| Uzbekistan | starts 13 to 24 | Wujudul Hilal at Tashkent | yes | 11 of 12 | 12 of 12 |
| Uzbekistan | starts 13 to 24 | Wujudul Hilal at Nukus | no | 11 of 12 | 12 of 12 |
| Uzbekistan | starts 13 to 24 | lag at least 5 min at Tashkent | no | 11 of 12 | 11 of 12 |
| Uzbekistan | starts 13 to 24 | lag at least 5 min at Nukus | no | 11 of 12 | 12 of 12 |
| Uzbekistan | starts 13 to 24 | conjunction and moonset at Tashkent | no | 11 of 12 | 12 of 12 |
| Uzbekistan | starts 13 to 24 | conjunction and moonset at Nukus | no | 11 of 12 | 12 of 12 |

| Country | Best local-predicate option | Exact | Held out | Candidate |
|---|---|---|---|---|
| Morocco | Yallop zone A or B at Agadir | 34 of 36 | 34 of 36 | yes |
| Yemen | Wujudul Hilal at Sanaa | 10 of 11 | 10 of 11 | yes |
| Uzbekistan | Wujudul Hilal at Tashkent | 23 of 24 | 23 of 24 | yes |

## What the scores say

- Morocco: Yallop zone A or B at Agadir is exact on 34 of 36, a day early on 1 and a day late on 1, and is recommended. At Rabat the same rule gives 31. The Umm al-Qura table gives 13 and the Saudi court 16, with Morocco a day late on 23 and 20 of them.
- Algeria: the Diyanet global rule is exact on 33 of 36 and is recommended. The table gives 31, and the Saudi court, information only, gives 34. Its best local predicate, lag at least 5 min, gives 32 at both sites, under the 90% line, so no half-split check ran.
- Sudan: the table is exact on 17 of 21, no good fit. The Saudi court matches 19 of 21. No local predicate gives more than 16.
- Yemen: the table and KHGT are exact on all 11 sourced starts, as is the Saudi court, but 11 starts is an insufficient record. Wujudul Hilal, lag at least 5 min, and conjunction and moonset give 10 of 11 at both sites.
- Uzbekistan: the Diyanet global rule is exact on 23 of 24 and is recommended. Wujudul Hilal and conjunction and moonset at both sites, and lag at least 5 min at Nukus, also give 23. Wujudul Hilal, lag at least 5 min, and conjunction and moonset at either site, information only, give 24 of 24.
- Somalia: 7 sourced starts, an insufficient record. The best callable option gives 5 of 7.
- Senegal: Yallop zone A at Dakar is exact on 25 of 29, no good fit. Zone A or B gives 24, the Pakistan entry 22 and the Bangladesh entry 21. The table and the Saudi court give 8 each, with Senegal a day late on 21.
- Oman: MABIMS 2021 at Muscat is exact on 28 of 32, no good fit. At Salalah it gives 26. The table gives 16 and the Saudi court 18.
- Jordan: lag at least 5 min at Amman is exact on 21 of 26, no good fit. The Saudi court gives 20 and the table 19.
- Afghanistan: the table stays best at 12 of 16, no good fit. The Yallop predicates give 3 and 5 at both sites, the Pakistan entry 5 and the Bangladesh entry 2.

## Candidates for an entry

The program marks three countries:

- Morocco: Yallop zone A or B at Agadir, exact on 34 of 36. Chosen on both halves, it scores 16 of 18 and 18 of 18 held out, 34 of 36 together.
- Yemen: Wujudul Hilal at Sanaa, exact on 10 of 11 and 10 of 11 held out. Its 11 starts are under the 12-start floor of the Use rule, which the candidate rule does not repeat, so its map row reads "insufficient record".
- Uzbekistan: Wujudul Hilal at Tashkent, exact on 23 of 24 and 23 of 24 held out. Its Use is the Diyanet global rule, which is exact on 23 of 24 already. Uzbekistan's fixture lists its Ramadan rows first, so starts 1 to 12 are 10 Ramadan and 2 Shawwal rows, and starts 13 to 24 are the other Shawwal and Dhu al-Hijjah rows.

## Decisions on the data

Rows dropped as "snippet only":

- Somalia, Ramadan 1446, 2025-03-01: Eastleigh Voice returned HTTP 403, and the quote is from a search result.
- Yemen, Dhu al-Hijjah 1447, 2026-05-18: an Al Mukalla TV post on X that failed to load with HTTP 402.

Disagreements between sources:

- Sudan, Shawwal 1440: the official council's Wednesday 2019-06-05 is scored. Arabi21 reports an opposition alliance calling Tuesday 2019-06-04 the first day, a claim not in the fetched text.
- Somalia, Shawwal 1446: FTL Somalia, naming the federal government, gives 2025-03-31, which is scored. Mustaqbal Media gives 2025-03-30 without naming a body, and a Hiiraan headline seen in search results suggests most of the country kept Sunday 30 March. The conflict is unresolved.
- Senegal: the Coordination des musulmans du Sénégal or other groups kept a different day for Ramadan 1436, 1441, 1446 and 1447, Shawwal 1440, 1442, 1444, 1446 and 1447, and Dhu al-Hijjah 1440, 1445 and 1446. CONACOC's date is scored in every case.
- Yemen, Shawwal 1440: the page speaks of a split among Yemenis, which fits the Sanaa authorities choosing another day. That date was not read and is not scored.
- Jordan, Ramadan 1445: carried over from the Gulf note, where the Iftaa' Board's 2024-03-11 is scored and same-night press says 2024-03-12.
- Morocco, Algeria and Uzbekistan: no source disagreed on a date.

Rows the researchers flagged as weak, all scored:

- Sudan: Dhu al-Hijjah 1437 is derived from a list page with no sentence about Sudan, and Shawwal 1445 rests on a third-party list from the International Astronomy Center. Shawwal 1438, Shawwal 1443, Ramadan 1445, Shawwal 1446 and Ramadan 1447 also rest on pages that list Sudan among several countries.
- Somalia: Ramadan 1444 and 1445 come from pages that do not name the announcing body. Dhu al-Hijjah 1446 is derived from a public holiday announced by the Ministry of Labor and Social Affairs and is low confidence. Ramadan 1438 names the government, not the ministry.
- Senegal: in Ramadan 1437 the subject of the quoted clause is not fully certain. Shawwal 1440 is the reporter's wording, and Dhu al-Hijjah 1440 is derived from CONACOC's date given as reported fact.
- Uzbekistan: Ramadan 1439 is read as the first fasting day after the month entered at sunset on 16 May. Dhu al-Hijjah 1440, 1442 and 1445 are derived from the Eid al-Adha date of a presidential decree.
- Morocco: the Ramadan 1441 quote as fetched reads 1440 and is cut short, so the date rests on the page's other text and its publication date.

## Program

Build from the repository root with `cc -O2 -std=c11 -I. -o score score.c -lm && nice -n 19 ./score`. Its output is the tables under "Scores". It takes about a minute, most of it in the global rules.

```c
/* Scores announced Ramadan, Shawwal and Dhu al-Hijjah starts of Morocco,
 * Algeria, Sudan, Yemen, Uzbekistan, Somalia and Senegal, and again of Oman,
 * Jordan and Afghanistan, against every calendar in hijri.h. The Oman,
 * Jordan and Saudi rows are those of
 * docs/research/2026-11-18-gulf-levant-saudi-alignment.md, the Afghanistan
 * rows those of docs/research/2026-11-30-sighting-countries-alignment.md.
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
    {"Yemen", 1440, 10, 2019, 6, 4},
    {"Yemen", 1441, 9, 2020, 4, 24},
    {"Yemen", 1442, 9, 2021, 4, 13},
    {"Yemen", 1444, 9, 2023, 3, 23},
    {"Yemen", 1444, 10, 2023, 4, 21},
    {"Yemen", 1445, 9, 2024, 3, 11},
    {"Yemen", 1445, 10, 2024, 4, 10},
    {"Yemen", 1446, 9, 2025, 3, 1},
    {"Yemen", 1446, 10, 2025, 3, 30},
    {"Yemen", 1447, 9, 2026, 2, 18},
    {"Yemen", 1447, 10, 2026, 3, 20},
    {"Uzbekistan", 1436, 9, 2015, 6, 18},
    {"Uzbekistan", 1439, 9, 2018, 5, 17},
    {"Uzbekistan", 1440, 9, 2019, 5, 6},
    {"Uzbekistan", 1441, 9, 2020, 4, 24},
    {"Uzbekistan", 1442, 9, 2021, 4, 13},
    {"Uzbekistan", 1443, 9, 2022, 4, 2},
    {"Uzbekistan", 1444, 9, 2023, 3, 23},
    {"Uzbekistan", 1445, 9, 2024, 3, 11},
    {"Uzbekistan", 1446, 9, 2025, 3, 1},
    {"Uzbekistan", 1447, 9, 2026, 2, 19},
    {"Uzbekistan", 1441, 10, 2020, 5, 24},
    {"Uzbekistan", 1442, 10, 2021, 5, 13},
    {"Uzbekistan", 1443, 10, 2022, 5, 2},
    {"Uzbekistan", 1444, 10, 2023, 4, 21},
    {"Uzbekistan", 1445, 10, 2024, 4, 10},
    {"Uzbekistan", 1446, 10, 2025, 3, 30},
    {"Uzbekistan", 1447, 10, 2026, 3, 20},
    {"Uzbekistan", 1440, 12, 2019, 8, 2},
    {"Uzbekistan", 1441, 12, 2020, 7, 22},
    {"Uzbekistan", 1442, 12, 2021, 7, 11},
    {"Uzbekistan", 1444, 12, 2023, 6, 19},
    {"Uzbekistan", 1445, 12, 2024, 6, 7},
    {"Uzbekistan", 1446, 12, 2025, 5, 28},
    {"Uzbekistan", 1447, 12, 2026, 5, 18},
    {"Somalia", 1438, 9, 2017, 5, 27},
    {"Somalia", 1442, 10, 2021, 5, 13},
    {"Somalia", 1444, 9, 2023, 3, 23},
    {"Somalia", 1445, 9, 2024, 3, 11},
    {"Somalia", 1446, 10, 2025, 3, 31},
    {"Somalia", 1446, 12, 2025, 5, 29},
    {"Somalia", 1447, 9, 2026, 2, 18},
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
  int nsplit = 0, ncand = 0;
  for (c = 0; c < N_COUNTRIES; c++) {
    const char *country = SITES[c].country;
    int nsite = SITES[c].nsite;
    Score sc[MAX_OPTIONS];
    static int out[MAX_OPTIONS][MAX_ROWS];
    int nsc = 0, ncall, nlocal, total = 0, best = -1, lbest = -1;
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
    if (sc[lbest].n[EXACT] * 10 >= total * 9) {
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

Each file below holds one country's sources, quotes and notes, ending in the table the program's rows were taken from.

- [Morocco](2026-12-10-round3-fixtures/morocco.md)
- [Algeria](2026-12-10-round3-fixtures/algeria.md)
- [Sudan](2026-12-10-round3-fixtures/sudan.md)
- [Yemen](2026-12-10-round3-fixtures/yemen.md)
- [Uzbekistan](2026-12-10-round3-fixtures/uzbekistan.md)
- [Somalia](2026-12-10-round3-fixtures/somalia.md)
- [Senegal](2026-12-10-round3-fixtures/senegal.md)
