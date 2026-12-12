# Hijri authorities, accuracy and validation

This is the detail behind the `hijri.h` section of [`README.md`](../README.md): how accurate the ephemeris is, what each authority entry computes and was checked against, which entry to use for each country, and the contracts for margins and threads. The mathematics is in [`HIJRI_CALCULATIONS.md`](HIJRI_CALCULATIONS.md).

## Accuracy

The lunar position uses the full Meeus ch. 47 series. Measured against 24 JPL Horizons epochs spanning 1900 to 2100: 0.0051° in longitude, 0.0006° in latitude, 41.9 km in distance. Nutation and aberration are not applied, so these are geometric positions referred to the mean equinox of date. Calendar conversion is measured separately against a different reference. `hijri_umm_al_qura_from_gregorian()` reads the published Umm al-Qura table for 1300 to 1600 AH (1882 to 2174 CE) rather than reconstructing it astronomically: 198 of 198 official month starts over 2015 to 2030, exact. The ~600-byte table is derived from the ICU/CLDR `islamic-umalqura` calendar, verified byte-identical to ICU's own Unicode-licensed data, and corroborated by independently documented Saudi dates for the modern era. One honest caveat: for years before ~1423 AH (2002) the table everyone ships is a retro-computation, and three of five documented historical correspondences (1932, 1979, 1992) differ from it by one day. Outside the table's range the astronomical reconstruction (92.4% measured) takes over. The measurements, anchors, and why reconstruction is capped, including months where the official table departs from its own stated rule, are recorded in [`docs/research/2026-08-01-umm-al-qura-oracle.md`](research/2026-08-01-umm-al-qura-oracle.md).

## Validation against official calendars

Against Indonesia's official calendar (Kemenag, 37 month starts 2024 to 2026, validated via seven independent government announcements), the MABIMS 2021 predicate at the westernmost point is never one day early and supports 33 of 37 official starts. This is measured and fixture-enforced, and deliberately not claimed as exact reproduction: the official calendar includes months the criterion alone does not produce. Details and the geocentric-elongation convention finding are in [`docs/research/2026-08-01-kemenag-reference.md`](research/2026-08-01-kemenag-reference.md).

Against the published calendars of Malaysia, Singapore and Brunei, every month from 2024 to 2026 that each publishes, the same predicate supports every month start and is never one day early, fixture-enforced: JAKIM 37 starts, MUIS 27, Brunei's Taqwim 27. The three calendars agree on every month they share. Malaysia and Brunei are evaluated at Kuala Lumpur and Singapore at Singapore. Brunei uses Kuala Lumpur because its Taqwim follows the regional calendar, and Bandar Seri Begawan misses two months of that shared calendar, one of them in Brunei's own record. See [`docs/research/2026-10-16-mabims-full-calendars.md`](research/2026-10-16-mabims-full-calendars.md).

Against Muhammadiyah's official calendar, the Wujudul Hilal predicate at Yogyakarta reproduces all twelve Maklumat-announced month starts of 1443 to 1446 H, never early, matching every published wujud/belum-wujud verdict, fixture-enforced. See [`docs/research/2026-08-01-muhammadiyah-reference.md`](research/2026-08-01-muhammadiyah-reference.md).

From 1447 H Muhammadiyah follows KHGT (Kalender Hijriah Global Tunggal, Istanbul 2016), which the registry has as `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT`. Wujudul Hilal reproduces the Muhammadiyah calendar through 1446 H and no further. Selecting it for dates after that computes the criterion Muhammadiyah used previously, not the one it uses now.

## Authority registry

`hijri_authority_get()` returns a calculation profile for a named authority: which rule, at which reference point, for which dates, and what it was checked against. `hijri_authority_from_gregorian()` converts a date under that profile.

```c
HijriDate date;
HijriAuthorityStatus status = hijri_authority_from_gregorian(
    HIJRI_AUTHORITY_KEMENAG, 2026, 7, 27, &date);

if (status == HIJRI_AUTHORITY_IN_RULE_PERIOD) {
    /* date is filled, and the rule governed that day */
} else if (status == HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD) {
    /* date is filled, but the library has no source for the rule governing that day */
}
```

| Authority | Rule | Reference point | Checked against |
|---|---|---|---|
| `HIJRI_AUTHORITY_KEMENAG` | MABIMS 2021 | Sabang | 33 of 37 official calendar months |
| `HIJRI_AUTHORITY_JAKIM` | MABIMS 2021 | Kuala Lumpur | 37 of 37 official calendar months |
| `HIJRI_AUTHORITY_MUIS` | MABIMS 2021 | Singapore | 27 of 27 official calendar months |
| `HIJRI_AUTHORITY_BRUNEI_KHEU` | MABIMS 2021 | Kuala Lumpur | 27 of 27 official calendar months |
| `HIJRI_AUTHORITY_UMM_AL_QURA` | published table | none | 198 of 198 months |
| `HIJRI_AUTHORITY_MUHAMMADIYAH_WUJUDUL_HILAL` | Wujudul Hilal | Yogyakarta | 12 of 12 announced starts, through 1446 H |
| `HIJRI_AUTHORITY_DIYANET` | global rule, 5° altitude and 8° elongation | none | 184 of 186 official calendar months |
| `HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT` | published table 1447 to 1492 H, then a global rule with geocentric 5° altitude and 8° elongation | none | 552 of 552 published months from the table, 496 of 552 from the rule alone |
| `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA` | conjunction before sunset and moonset after sunset | Cairo | 93 of 94 announced starts, 13 early |
| `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` | Yallop zone A or B | Islamabad | 33 of 36 announced starts, 0 early |
| `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` | Yallop zone A | Dhaka | 36 of 36 announced starts, 1 early |
| `HIJRI_AUTHORITY_MOROCCO_HABOUS` | Yallop zone A or B | Agadir | 35 of 36 announced starts, 1 early |
| `HIJRI_AUTHORITY_GHANA_CHIEF_IMAM` | MABIMS 2021 | Accra | 18 of 18 announced starts, 1 early |

`HIJRI_AUTHORITY_DIYANET` computes the 2016 Istanbul rule Diyanet states in its own bulletin. Day D begins a month when the crescent reaches 5 degrees of altitude and 8 degrees of elongation somewhere on Earth with sunset before 00:00 UT of D, or on the Americas mainland provided the conjunction falls before dawn in Wellington. Checked against Diyanet's published calendar, every month start from 2021-01-14 to 2035-12-31 as printed on two Diyanet sites, it reproduces 184 of the 186. The rule has no end date. Because it searches the globe, a conversion costs about 9 ms. See [`docs/research/2026-10-25-diyanet-global-rule.md`](research/2026-10-25-diyanet-global-rule.md) for the search and the score, and [`docs/research/2026-10-17-diyanet-calendar.md`](research/2026-10-17-diyanet-calendar.md) for the published calendar.

`HIJRI_AUTHORITY_MUHAMMADIYAH_KHGT` reads Muhammadiyah's published calendar from 2025-06-26 to 2070-02-11. Outside those dates it computes the rule the calendar states, the same search as Diyanet's with a geocentric altitude, at about 9 ms a conversion. Dates before 2025-06-26 return `HIJRI_AUTHORITY_OUTSIDE_RULE_PERIOD`. The rule alone reproduces 496 of the 552 published months, starting 51 a day late and 5 a day early, and why the calendar departs from its stated rule is not known, so treat a date past the table as about nine in ten. See [`docs/research/2026-11-03-khgt-calendar.md`](research/2026-11-03-khgt-calendar.md).

`HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA` computes `HIJRI_PREDICATE_CONJUNCTION_AND_MOONSET` at Cairo: the conjunction falls before sunset and the Moon sets after the Sun. That is the part of Dar al-Ifta al-Misriyya's fatwa 12825 of 16 June 2016 its announcements bear out. Dar al-Ifta decides each month by sighting. Against the 94 month starts it announced from Ramadan 1436 to Jumada al-Akhira 1448, the entry gives the announced day on 80, starts 13 a day early and 1 a day late. The fatwa's full condition, which also needs 15 hours 40 minutes or more from the conjunction to moonset, is `HIJRI_PREDICATE_EGYPT_DAR_AL_IFTA`. It gives the announced day on 60 and starts the other 34 a day late, because Dar al-Ifta has accepted sightings it rules out. Pass Dar al-Ifta's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-11-18-egypt-dar-al-ifta.md`](research/2026-11-18-egypt-dar-al-ifta.md).

`HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` computes `HIJRI_PREDICATE_YALLOP_A_OR_B` at Islamabad: Yallop's q above -0.014, his zone A or B, a crescent visible in perfect conditions or better. Pakistan's Central Ruet-e-Hilal Committee decides each month by sighting. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 33 and starts the other 3 a day late, never early. Pass the committee's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-10-pakistan-bangladesh-yallop.md`](research/2026-12-10-pakistan-bangladesh-yallop.md).

`HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` computes `HIJRI_PREDICATE_YALLOP_A` at Dhaka: Yallop's q above 0.216, his zone A, a crescent easily visible. Bangladesh's National Moon Sighting Committee decides each month by sighting. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 35 and starts 1 a day early. Pass the committee's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-10-pakistan-bangladesh-yallop.md`](research/2026-12-10-pakistan-bangladesh-yallop.md).

`HIJRI_AUTHORITY_MOROCCO_HABOUS` computes `HIJRI_PREDICATE_YALLOP_A_OR_B` at Agadir: Yallop's q above -0.014, his zone A or B. Morocco's Ministry of Habous and Islamic Affairs decides each month by sighting. Against the 36 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 34, starts 1 a day early, on 2025-05-29, and 1 a day late, on 2026-03-20. Agadir is the westernmost major city and the round 3 note scored it 34 of 36 against 31 at Rabat. Chosen on each half of the starts and scored on the other, it held at 16 of 18 and 18 of 18, so both halves of the check chose it. Pass the Ministry's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-10-round3-countries.md`](research/2026-12-10-round3-countries.md).

`HIJRI_AUTHORITY_GHANA_CHIEF_IMAM` computes `HIJRI_PREDICATE_MABIMS_2021` at Accra: the MABIMS 2021 criterion of a moon altitude of at least 3 degrees and an elongation of at least 6.4 degrees. Ghana's National Chief Imam decides each month by sighting and publishes no numeric condition, so the criterion is the library's choice. Against the 18 Ramadan, Shawwal and Dhu al-Hijjah starts it announced from 1436 to 1447 H, the entry gives day 1 on 17 and starts 1 a day early, on 2015-07-18. The record is thinner than the 36 starts behind the Pakistan, Bangladesh and Morocco entries: 18 of the 36 starts of 1436 to 1447 H, with 2 Dhu al-Hijjah starts among them. Accra and Sekondi-Takoradi score the same in the round 7 note, and Accra is the capital. Pass the Chief Imam's announcements to `hijri_authority_from_gregorian_announced` for dates they cover. See [`docs/research/2026-12-11-round7-countries.md`](research/2026-12-11-round7-countries.md).

## Countries without their own entry

Egypt, Pakistan, Bangladesh, Morocco and Ghana, which have one, are listed for comparison. The seven rows after Bangladesh, and the Oman and Jordan rows, come from [`docs/research/2026-12-10-round3-countries.md`](research/2026-12-10-round3-countries.md), which scored each against every calendar here. [`docs/research/2026-12-10-gaps-nofit.md`](research/2026-12-10-gaps-nofit.md) searched again for the missing starts of Sudan, Yemen, Uzbekistan and Somalia, rescored them, and scored the zone models, which gave no candidate for a new predicate. The last thirteen rows, Tunisia to India, come from [`docs/research/2026-12-10-round4-countries.md`](research/2026-12-10-round4-countries.md), which measured each against every callable option and marks Lebanon, Kyrgyzstan and India as candidates for an entry, where an existing option already ties or beats the predicate. [`docs/research/2026-12-11-gaps-thin.md`](research/2026-12-11-gaps-thin.md) filled the thin records of Syria, Mali, Chad, Somalia, Lebanon and Kazakhstan and rescored those six rows. [`docs/research/2026-12-11-round5-countries.md`](research/2026-12-11-round5-countries.md) measured the last eleven rows, Guinea to Bosnia and Herzegovina. [`docs/research/2026-12-11-round6-countries.md`](research/2026-12-11-round6-countries.md) measured the last twelve rows, Ethiopia to Russia, and marks Ghana as a candidate for an entry. [`docs/research/2026-12-11-round7-countries.md`](research/2026-12-11-round7-countries.md) rescored the ten rows from Ethiopia to Russia, measured the UK, France, Germany and the USA, and holds the scores behind the last four rows. Ramadan, Shawwal and Dhu al-Hijjah starts from 1436 to 1447 H, as each country announced them, scored against the Umm al-Qura table and against the Saudi Supreme Court's rulings. A country uses `HIJRI_AUTHORITY_UMM_AL_QURA` when the table gives day 1 on at least 90% of its starts.

| Country | Umm al-Qura table | Saudi court | Best option | Use |
|---|---|---|---|---|
| UAE | 26 of 27 | 27 of 27 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Qatar | 24 of 25 | 25 of 25 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Kuwait | 18 of 19 | 19 of 19 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Bahrain | 12 of 13 | 13 of 13 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Oman | 16 of 32 | 18 of 32 | `HIJRI_PREDICATE_MABIMS_2021` at Muscat, 28 of 32 | no good fit |
| Jordan | 19 of 26 | 20 of 26 | `HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES` at Amman, 21 of 26 | no good fit |
| Egypt | 30 of 36 | 33 of 36 | Umm al-Qura table | its own entry, `HIJRI_AUTHORITY_EGYPT_DAR_AL_IFTA`, listed for comparison. The table and the entry tie on these three months, at 30 each |
| Nigeria | 32 of 35 | 35 of 35 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Iraq (Sunni Endowment) | 21 of 22 | 21 of 22 | Umm al-Qura table | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Afghanistan | 12 of 16 | 12 of 16 | Umm al-Qura table, 12 of 16 | no good fit |
| Pakistan | 6 of 36 | 7 of 36 | `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL`, 33 of 36 | its own entry, `HIJRI_AUTHORITY_PAKISTAN_RUET_E_HILAL` |
| Bangladesh | 0 of 36 | 0 of 36 | `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING`, 35 of 36 | its own entry, `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING` |
| Morocco | 13 of 36 | 16 of 36 | `HIJRI_PREDICATE_YALLOP_A_OR_B` at Agadir, 34 of 36 | its own entry, `HIJRI_AUTHORITY_MOROCCO_HABOUS` |
| Algeria | 31 of 36 | 34 of 36 | `HIJRI_AUTHORITY_DIYANET`, 33 of 36 | `HIJRI_AUTHORITY_DIYANET` |
| Sudan | 18 of 22 | 20 of 22 | Umm al-Qura table, 18 of 22 | no good fit |
| Yemen | 17 of 18 | 18 of 18 | Umm al-Qura table, 17 of 18 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Uzbekistan | 29 of 36 | 32 of 36 | `HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES` at Nukus, 34 of 36 | `HIJRI_PREDICATE_LAG_AT_LEAST_5_MINUTES` at Nukus |
| Somalia | 10 of 13 | 10 of 13 | Umm al-Qura table, 10 of 13 | no good fit |
| Senegal | 8 of 29 | 8 of 29 | `HIJRI_PREDICATE_YALLOP_A` at Dakar, 25 of 29 | no good fit |
| Tunisia | 29 of 35 | 32 of 35 | `HIJRI_AUTHORITY_DIYANET`, 31 of 35 | no good fit |
| Libya | 21 of 26 | 22 of 26 | `HIJRI_AUTHORITY_DIYANET`, 22 of 26 | no good fit |
| Syria | 7 of 9 | 7 of 9 | `HIJRI_AUTHORITY_DIYANET`, 8 of 9 | insufficient record |
| Lebanon | 25 of 25 | 25 of 25 | Umm al-Qura table, 25 of 25 | `HIJRI_AUTHORITY_UMM_AL_QURA`, candidate for an entry |
| Palestine | 20 of 21 | 20 of 21 | Umm al-Qura table, 20 of 21 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Mauritania | 19 of 25 | 20 of 25 | `HIJRI_AUTHORITY_DIYANET`, 21 of 25 | no good fit |
| Mali | 8 of 9 | 8 of 9 | Umm al-Qura table, 8 of 9 | insufficient record |
| Niger | 20 of 29 | 22 of 29 | `HIJRI_AUTHORITY_DIYANET`, 22 of 29 | no good fit |
| Chad | 13 of 13 | 13 of 13 | Umm al-Qura table, 13 of 13 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Kazakhstan | 25 of 29 | 27 of 29 | `HIJRI_AUTHORITY_DIYANET`, 28 of 29 | `HIJRI_AUTHORITY_DIYANET` |
| Tajikistan | 27 of 32 | 29 of 32 | `HIJRI_AUTHORITY_DIYANET`, 28 of 32 | no good fit |
| Kyrgyzstan | 26 of 31 | 27 of 31 | `HIJRI_AUTHORITY_DIYANET`, 28 of 31 | `HIJRI_AUTHORITY_DIYANET`, candidate for an entry |
| India | 0 of 35 | 1 of 35 | `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING`, 35 of 35 | `HIJRI_AUTHORITY_BANGLADESH_MOON_SIGHTING`, candidate for an entry |
| Guinea | 12 of 13 | 12 of 13 | Umm al-Qura table, 12 of 13 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Burkina Faso | 29 of 36 | 32 of 36 | `HIJRI_AUTHORITY_DIYANET`, 31 of 36 | no good fit |
| Sierra Leone | 5 of 5 | 5 of 5 | Umm al-Qura table, 5 of 5 | insufficient record |
| Gambia | 10 of 12 | 11 of 12 | Umm al-Qura table, 10 of 12 | no good fit |
| Djibouti | 3 of 3 | 3 of 3 | Umm al-Qura table, 3 of 3 | insufficient record |
| Comoros | 3 of 19 | 4 of 19 | `HIJRI_PREDICATE_YALLOP_A_OR_B` at Moroni, 17 of 19 | no good fit |
| Maldives | 28 of 29 | 28 of 29 | Umm al-Qura table, 28 of 29 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Turkmenistan | 21 of 22 | 21 of 22 | Umm al-Qura table, 21 of 22 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Albania | 29 of 33 | 30 of 33 | `HIJRI_AUTHORITY_DIYANET`, 33 of 33 | `HIJRI_AUTHORITY_DIYANET` |
| Kosovo | 30 of 34 | 31 of 34 | `HIJRI_AUTHORITY_DIYANET`, 34 of 34 | `HIJRI_AUTHORITY_DIYANET` |
| Bosnia and Herzegovina | 32 of 36 | 33 of 36 | `HIJRI_AUTHORITY_DIYANET`, 36 of 36 | `HIJRI_AUTHORITY_DIYANET` |
| Ethiopia | 9 of 9 | 9 of 9 | Umm al-Qura table, 9 of 9 | insufficient record |
| Tanzania | 3 of 7 | 3 of 7 | Morocco entry, 7 of 7 | insufficient record |
| Kenya | 5 of 13 | 5 of 13 | Morocco entry, 9 of 13 | no good fit |
| Uganda | 22 of 23 | 23 of 23 | Umm al-Qura table, 22 of 23 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Ghana | 12 of 18 | 12 of 18 | `HIJRI_PREDICATE_MABIMS_2021` at Accra, 17 of 18 | its own entry, `HIJRI_AUTHORITY_GHANA_CHIEF_IMAM` |
| Cote d'Ivoire | 30 of 33 | 29 of 33 | Umm al-Qura table, 30 of 33 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Cameroon | 11 of 13 | 11 of 13 | Umm al-Qura table, 11 of 13 | no good fit |
| Benin | 13 of 13 | 12 of 13 | Umm al-Qura table, 13 of 13 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Philippines | 21 of 31 | 23 of 31 | Wujudul Hilal at Manila, 26 of 31 | no good fit |
| Thailand | 4 of 13 | 5 of 13 | Morocco entry, 12 of 13 | `HIJRI_AUTHORITY_MOROCCO_HABOUS` |
| Sri Lanka | 3 of 35 | 5 of 35 | Yallop zone A at Colombo, 31 of 35 | no good fit |
| Russia | 15 of 17 | 15 of 17 | `HIJRI_AUTHORITY_DIYANET`, 17 of 17 | `HIJRI_AUTHORITY_DIYANET` |
| UK | 1 of 1 | 1 of 1 | Umm al-Qura table, 1 of 1 | insufficient record |
| France | 30 of 31 | 31 of 31 | Umm al-Qura table, 30 of 31 | `HIJRI_AUTHORITY_UMM_AL_QURA` |
| Germany | 32 of 36 | 33 of 36 | `HIJRI_AUTHORITY_DIYANET`, 36 of 36 | `HIJRI_AUTHORITY_DIYANET` |
| USA | 34 of 36 | 35 of 36 | Umm al-Qura table, 34 of 36 | `HIJRI_AUTHORITY_UMM_AL_QURA` |

The four Gulf states started every sourced month on the Saudi court's day. The table misses only the months where the court itself started a day after the table, 3 of its 36 here. For those months, and for any country above, pass the country's announced starts to `hijri_authority_from_gregorian_announced`. Most of these dates come from press reports of the announcement, since several official sites could not be fetched. See [`docs/research/2026-11-18-gulf-levant-saudi-alignment.md`](research/2026-11-18-gulf-levant-saudi-alignment.md) for every date, its source and the scoring program.

Nigeria, Iraq, Afghanistan, Pakistan and Bangladesh decide by sighting, so they were also scored against every other calendar here: the Diyanet and KHGT rules, the Egypt entry, and each local predicate through `hijri_from_gregorian_with_local_predicate` at the capital and at the westernmost major city. "Best option" is the one that gives day 1 on the most of the country's starts, and it becomes the "Use" when it reaches the same 90% line. Nigeria and Iraq's Sunni Endowment follow the Saudi court closely enough for the table. Pakistan and Bangladesh start most months a day after Saudi Arabia, and Bangladesh every one sourced here, and no other calendar here reaches the 90% line for them. Yallop's visibility zones at the capital do, which is what their entries compute. See [`docs/research/2026-11-30-sighting-countries-alignment.md`](research/2026-11-30-sighting-countries-alignment.md) and [`docs/research/2026-12-10-pakistan-bangladesh-yallop.md`](research/2026-12-10-pakistan-bangladesh-yallop.md).

An entry is a calculation profile, not the authority. The result is the rule computed at one point and chained month to month, and each authority can and does depart from it by ruling. The counts above are read from the entry itself, and the test suite recomputes them from the fixtures, so the table in the header cannot drift from the tests. Only authorities with a fixture have an entry. The sourced period for each rule is in [`docs/research/2026-10-10-authority-rule-periods.md`](research/2026-10-10-authority-rule-periods.md), and why one reference point stands in for a territory is in [`docs/research/2026-10-10-region-aggregation-measured.md`](research/2026-10-10-region-aggregation-measured.md).

## Announced month starts

An authority rules on a month, and the ruling can differ from the calculation. `hijri_authority_from_gregorian_announced()` takes the caller's list of announced starts and applies it over the registry. A month an announcement moves keeps the month after it at 29 or 30 days, and once a month start agrees with the calculation again the registry's own answer is returned. The next announced start after a date holds the months before it the same way, so the day before an announced start is always the last day of the month before it, also for dates before every entry.

```c
/* 1 Ramadan 1446 as Kemenag announced it, a day before the calculation. */
static const HijriAnnouncedStart announced[] = {{{2025, 3, 1}, 1446, 9}};
HijriDate date;
HijriAnnouncedStatus status = hijri_authority_from_gregorian_announced(
    HIJRI_AUTHORITY_KEMENAG, announced, 1, 2025, 3, 1, &date);
/* status == HIJRI_ANNOUNCED_FROM_ANNOUNCEMENT, date is 1446-09-01 */
```

The header ships no announcements and never judges one. The caller decides where announcements come from and whether to trust them. A list out of date order, with two entries whose gap cannot fit 29 or 30 days a month, or whose entry in effect or next entry names a Hijri month the calculation does not place within two days of its date, is rejected with `HIJRI_ANNOUNCED_INVALID_LIST`. Against the official Kemenag calendar from Rajab 1445 to Rajab 1448, the seven starts the government announced bring the days the registry gets wrong from 90 to 30. The 30 left are the two Rajab months, which nobody announced.

A calculated result is still not an observation, and nothing here decides religious validity.

## Numerical uncertainty and policy

`hijri_predicate_margins()` reports how far each term of a predicate sits from its own threshold, in that term's own units, and nothing else. It does not combine terms, convert between units, or label a margin as near, so it cannot change a decision. Whether a margin is small enough to be unsafe is left to the application, and whether a term sitting at exactly its threshold passes is a convention the criterion states, not a measurement, which is why `HijriDecisionTermMargin` reports `strict` per term. The error bars a margin should be read against are the ones documented in `hijri.h` itself, under NUMERICAL UNCERTAINTY AND POLICY and ACCURACY CAVEAT, and are not repeated here, so they cannot drift apart. That section also records that the solar longitude residual is biased rather than symmetric, so a margin should be weighed against the relevant side of that range, not against a symmetric tolerance.

## Thread safety and determinism

Every public function in `hijri.h` is a pure function of its arguments, keeps no state between calls, and is safe to call from any number of threads at once. Results are bit-identical run to run on the same platform, same compiler, and same flags, which is exactly what `make baseline` checks on every run. Measured between glibc 2.44 and musl 1.2.6 on x86-64, the baseline CSV is byte-identical and Julian Day instants never differ across a 336-row sweep, though angular quantities occasionally differ by 1 to 2 units in the last place. Other platforms and architectures are not measured. This determinism claim is specific to `hijri.h`, see `hijri.h` itself for the full contract.
