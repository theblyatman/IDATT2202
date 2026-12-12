---
name: refactor-os
description: Refaktorer eksisterende QMD-notater under pensum/Operating Systems/ og pensum/Background/ til kompakte norske eksamensnotater med bevart faglig dekning, mekanismer og årsakssammenhenger. Bruk ved omskriving og komprimering av OS-teori, ikke ved refaktorering av pensum/C/.
---

# Refaktorering av OS-notater – IDATT2202

Følg prosjektets `AGENTS.md`. Denne skillen beskriver den fagspesifikke arbeidsmetoden. Endre bare filer brukeren har angitt. Bruk `$refactor-c` for C-mappen; praktiske filer skal være oppgaveorienterte uansett mappe.

## Ønsket resultat

Gjør eksisterende innlæringsnotater om til selvstendige repetisjonsnotater. Studenten har gjennomgått pensum, men kan være usikker på enkelte konsepter og mekanismer. Notatene skal kunne leses raskt når stoffet er kjent, og gjenopprette forståelsen når det ikke er det.

**Behold kunnskapen. Komprimer formidlingen. Tilpass forklaringsdybden.** Pensum bestemmer dekningen; kompleksitet, nødvendige forkunnskaper og eksamensrelevans bestemmer dybden. Ikke bruk en fast reduksjonsprosent. Ikke fjern et pensumtema bare fordi det ikke er testet på tidligere eksamener.

## Referanser og faggrunnlag

Les disse to filene fra skillens egen `references/`-mappe før første refaktorering i oppgaven:

- `07-implementing-synchronization.qmd`: originalen.
- `07-implementing-synchronization-v2.qmd`: ønsket eksempel på språk, struktur og detaljnivå.

Sammenlign dem for å se hva som er komprimert og hva som er bevart. V2 er en stil- og kvalitetsreferanse, ikke en lengdemal eller en ufeilbarlig fagkilde. Ikke rediger referansene eller bruk deres relative bildestier som mal for andre dokumenter.

Bruk hele målfilen som faglig utgangspunkt. Les relevante nabofiler når begreper, modeller eller referanser trenger kontekst. Bruk tilgjengelige kurskilder, quizer, øvinger og tidligere eksamener med løsninger i tråd med `AGENTS.md`. Kontroller faktisk innhold, ikke bare filnavn. Rapporter relevant materiale som mangler; ikke konstruer eksamenskrav. Korriger dokumenterbare feil, men ikke erstatt pensumets modell med en annen uten faglig grunn.

## Språk og presentasjon

Skriv som en student som har forstått fagstoffet og systematisert det i egne notater. Bruk naturlig norsk setningsoppbygging med etablerte engelske fagbegreper (`process`, `thread`, `kernel`, `scheduler`, `page table`, `spinlock`). Behold engelske overskrifter der de samsvarer med pensum.

Bruk konkrete verb: lagrer, allokerer, venter, frigjør, gjenoppretter. Si hvem som utfører handlingen og hva som endres. Unngå akademiske omskrivinger, fyllord, metatekst og oppstykkede stikkord som ikke gir selvstendig mening. Ikke oversett tekniske fagbegreper unødvendig, eller bruk engelsk der naturlig norsk er bedre.

Velg format etter informasjonen:

| Informasjon | Format |
|---|---|
| Definisjon og formål | Én eller noen få presise setninger |
| Uavhengige egenskaper, begrensninger | Kort punktliste |
| Mekanisme og hendelsesrekkefølge | Nummererte steg eller pseudokode |
| Årsak og virkning | Kort sammenhengende fagavsnitt |
| Sammenligning og trade-offs | Kompakt tabell eller avsnitt |
| Beregning og algoritme | Formel, forutsetninger, fremgangsmåte og relevant eksempel |
| Datastruktur eller dynamikk | Figur eller minimalistisk diagram ved behov |

Ikke bruk tabellen som obligatorisk mal for hvert tema. Unngå mange små overskrifter, store mengder luft og gjentakelser mellom tekst, tabell, kode og figur. Bruk fet skrift og callouts selektivt.

## Tilpass forklaringsdybden

- Grunnleggende begreper (CPU, RAM, registers): kort definisjon og relevante egenskaper. Komprimer Background særlig der stoffet gjentas senere.
- Konseptuelle temaer (PCB, TCB, locality): formål, hovedpoenger og nødvendige forskjeller.
- Mekanismer (system calls, context switching, page faults): korrekt hendelsesrekkefølge, aktør, state-endringer og hvorfor sentrale steg trengs.
- Praktisk anvendelse (paging, scheduling, file allocation): behold regnemetode, formler, enheter, regler, tie-breaking og forutsetninger når relevante.
- Komplekse mekanismer (lost wakeup, deadlock avoidance, RCU): behold den nødvendige årsaksforklaringen og et konkret eksempel dersom det gjør mekanismen forståelig.

Bruk hva → hvorfor → hvordan → konsekvens som tankemodell, ikke faste overskrifter. For avanserte mekanismer er det ikke nok å liste opp operasjonene hvis begrunnelsen for rekkefølgen forsvinner.

Eksempel på ønsket komprimering: «Hvis en interrupt handler forsøker å acquire en spinlock som allerede holdes av threaden den avbrøt på samme CPU, oppstår deadlock. Derfor må lokale interrupts deaktiveres når en slik lock holdes.» Her er både forutsetningen, årsaken og løsningen bevart.

Behold skillet mellom eksempelimplementasjoner og generelle garantier. Skill mellom mode switch og context switch, wakeup og scheduling, lokal og global beskyttelse, og andre nærliggende konsepter når de er relevante. Ikke generaliser fra én historisk Linux-implementasjon til alle systemer.

## Hva skal fjernes, og hva skal beskyttes?

Fjern lange introduksjoner, fyllord, oppsummeringer som gjentar teksten, overflødige analogier, flere eksempler på samme mekanisme og gjentatte forklaringer av grunnleggende begreper. Slå sammen nærliggende forklaringer dersom det gir bedre flyt.

Behold alle unike relevante faglige poenger, nødvendige tekniske detaljer, vilkår, unntak, begrensninger og fallgruver. Behold viktige figurer, formler, regneeksempler, algoritmer, relevant kode og kildeattribusjon. Ikke fjern eksisterende kildeseksjoner automatisk for OS-teori. Behold forklaringen av hvorfor mekanismen virker, ikke bare resultatet. Prioriter eksamensstoff uten å lage nye generiske «Viktig til eksamen»-seksjoner i hvert kapittel.

## Obligatorisk Active Recall etter refaktorering

Etter at faginnholdet er refaktorert og sammenlignet med originalen, les og følg `.agents/skills/active-recall/SKILL.md`. Dette er et obligatorisk steg i samme oppgave; brukeren trenger ikke aktivere skillen separat.

- Oppdater Active Recall for hver målfil til **10 spørsmål totalt**, ikke 10 ekstra. Behold gode eksisterende spørsmål, forbedre eller erstatt svake, og suppler med manglende faglig dekning.
- Bruk ferdig refaktorert faginnhold som grunnlag. Bruk originalen og relevante kilder under `resources/` for kontroll og eksamenskalibrering. Skillen bestemmer spørsmålsform, fasit og teknisk integrasjon.
- Undersøk eksisterende quizformat, kobling mellom QMD og `active-recall/`, identifikatorer og fasitmekanisme før redigering. Endre kun målfilens egen quiz og nødvendige tilhørende quizdata innenfor oppgaven; ikke endre delt infrastruktur eller andre kapitler. Hvis formatet ikke kan fastslås, rapporter hindringen uten å konstruere et nytt format.
- Kontroller quizens faglige korrekthet, dekning, antall, skjult fasit og tekniske integrasjon før neste fil. Rapporter status og eventuelle begrensninger. Rapportér gjerne ordantall for faginnhold separat fra quiz, slik at quizutvidelsen ikke skjuler komprimeringen.

## Arbeidsflyt per fil

1. Undersøk Git-status og eksisterende diffs. Les hele originalen og ta vare på en uendret sammenligningskopi utenfor prosjektet. Bruk faktisk innhold før redigering, inkludert brukerens eventuelle ucommittede endringer.
2. Kartlegg seksjonenes unike faglige påstander, mekanismer, forutsetninger, beregninger, kode og tekniske referanser. Identifiser redundans før du forkorter.
3. Skriv den nye QMD-filen. Velg passende dybde og format per konsept. Behold nødvendig YAML, `.semantic-numbered`, anchors, cross-references, callouts og relative bildestier. Ikke endre konfigurasjon eller filnavn.
4. Gjennomfør en egen sammenligningsrunde mot originalen. Kontroller hver faglig påstand og årsakssammenheng, også på tvers av sammenslåtte seksjoner. Gjeninnfør manglende detaljer kort og presist. Sjekk også nye påstander mot kurskildene.
5. Gjennomfør obligatorisk Active Recall etter reglene over.
6. Kontroller språk, QMD-syntaks, relevante lenker, formler, algoritmer og kode. Kompiler endrede komplette C-programmer når mulig; skill dem fra pseudokode. Bruk trygt midlertidig arbeidsområde og prosjektets Quarto-validering når tilgjengelig. Følg `AGENTS.md` for sikker testing.
7. Gjennomgå diffen og kontroller at kun avtalte filer er endret. Gjenta per fil før neste fil påbegynnes. Ikke commit eller push automatisk.

For `practical`-filer: behold oppgaver, instruksjoner, forutsetninger, eksisterende løsninger og skille mellom oppgave og løsning. Ikke komprimer bort oppgavedata eller legg til fasit uoppfordret.

## Godkjenningskriterier

- 10 faglig korrekte Active Recall-spørsmål med kontrollert fasit og bevart quizintegrasjon, eller eksplisitt rapportert teknisk hindring.

- Alle nødvendige faglige poeng er bevart eller bevisst korrigert; ingen uforklarte faglige tap.
- Mekanismer kan forklares og anvendes selvstendig uten originalen.
- Naturlig norsk, konsekvente engelske fagbegreper og tydelig hvem som gjør hva.
- Mindre unødvendig tekst, uten fragmenterte forklaringer eller rigid mal.
- Tekniske referanser og Quarto-integrasjon er ivaretatt.

Avslutt med kort rapport utenfor QMD: endrede filer, ordantall før/etter med samme metode, faglige korrigeringer eller utelatelser, strukturelle endringer, faktisk utførte tester og begrensninger. Oppgi ikke bestått testing eller full faglig dekning uten grunnlag. Ved usikkerhet: behold nødvendig detalj og rapporter usikkerheten.
