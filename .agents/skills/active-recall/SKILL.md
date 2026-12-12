---
name: active-recall
description: Forbedre eksisterende Active Recall-quizer for QMD-notater i IDATT2202 til 10 faglig korrekte, eksamensrettede spørsmål per fil. Bruk etter refaktorering med refactor-os eller refactor-c, eller selvstendig ved revisjon av eksisterende quizer. Bevar prosjektets faktiske quizformat og integrasjon.
---

# Active Recall – IDATT2202

Følg prosjektets `AGENTS.md`. Denne skillen brukes etter at faginnholdet i en QMD er ferdig refaktorert og kontrollert, eller selvstendig på en allerede ferdig QMD. Ved selvstendig quizrevisjon skal fagteksten ikke omskrives uten brukerens godkjenning. Endre kun de angitte filenes quizer og direkte tilhørende quizdata som er nødvendige for oppgaven.

## Ønsket resultat

**10 spørsmål totalt per QMD-fil.** Ikke legg til 10 spørsmål oppå de eksisterende. Gjenbruk gode spørsmål, rett mangelfulle spørsmål og erstatt svake eller overlappende spørsmål. Bruk nøyaktig 10 selvstendige, meningsfulle spørsmål som standard; brukerens eksplisitte instruksjon har forrang. Ikke tell svaralternativer, forklaringer eller fasit som egne spørsmål. Unngå kunstig oppsplitting eller fyllspørsmål for å nå antallet.

Spørsmålene skal teste om studenten kan hente frem og anvende fagstoff uten å se i notatene. De skal dekke de viktigste delene av den ferdige filen og variere mellom grunnleggende kunnskap og forståelse/anvendelse. De skal ikke være et nytt teorikapittel eller en full eksamen. For praktiske filer: bruk relevante korte kode-, beregnings- eller analyseoppgaver uten å erstatte de eksisterende øvingene. Ikke opprett quizer i indeks-, navigasjons- eller referansefiler uten eksplisitt oppdrag. Dersom faginnholdet reelt ikke gir grunnlag for 10 ulike relevante spørsmål, rapporter det fremfor å dikte opp stoff eller repetere samme spørsmål i ulike ord.

## Undersøk prosjektets implementasjon først

Les målfilens eksisterende Active Recall og minst ett fungerende lokalt eksempel av samme type. Undersøk `active-recall/`, `_quarto.yml` og relevante extensions, shortcodes, scripts, datafiler eller dokumentasjon når nødvendig. Fastslå hvor spørsmål, svar, identifikatorer og koblinger lagres, og hvilken syntaks og hvilke spørsmålsformer implementasjonen støtter. Ikke anta at quizene er inline Markdown, JSON, JavaScript eller et bestemt skjema.

Behold eksisterende plassering og format, skjult fasit, interaksjoner, scoring, lenker, semantiske klasser og ID-er. Bevar ID for et spørsmål som fortsatt tester samme faglige poeng, dersom dette er forenlig med implementasjonen. Ikke gjenbruk gamle ID-er for helt nye spørsmål hvis de kan være knyttet til tidligere progresjon. Tildel eventuelle nye ID-er i tråd med eksisterende konvensjon. Kontroller unikhet innenfor relevant namespace. Endre ikke delt quizmotor, JavaScript, CSS, templates, database/schema, prosjektkonfigurasjon eller lagret progresjon. Hvis en teknisk endring er nødvendig, rapporter behovet og be om særskilt godkjenning; ikke innfør et nytt quizformat. Dersom lokal quizstruktur er uklar eller utilgjengelig, rapporter hva som mangler og ikke erstatt eksisterende quiz med en gjettet løsning.

## Faggrunnlag og prioritering

1. Les hele ferdig refaktorerte QMD, også kode, formler og relevante figurer. Kartlegg sentrale konsepter, mekanismer, forutsetninger, anvendelser og fallgruver. Spørsmålene skal kunne besvares ut fra faginnholdet i målfilen og nødvendige opplysninger gitt i oppgaven.
2. Bruk originalfilen (dersom tilgjengelig) for å oppdage viktige konsepter som er oversett. Hvis et relevant spørsmål avslører et faglig hull i refaktorert tekst, korriger hullet som del av en pågående refaktorering. Ved selvstendig quizrevisjon: rapporter hullet uten å omskrive teorien.
3. Les `resources/README.md` og relevante utdrag fra `resources/quizzes/`, `resources/exams/` eller prosjektets `exams/`, `resources/exercises/`, `resources/labs/`, `resources/solutions/` og for C `resources/c-programming/`. Bruk kildene selektivt til eksamensnivå, spørsmålsformer og kontroll av fasit. Bruk `resources/analysis/` som supplerende prioriteringsgrunnlag, ikke som en garanti for eksamen. Snapshot er ikke autoritativt over nyere lokale QMD-filer.
4. Prioriter fagets originale spørsmål når de er relevante, men ikke tving inn et spørsmål som tester andre kapitler. Kontroller original ordlyd og fasit før gjenbruk. Tilpass eller lag egne spørsmål for manglende dekning. Skill mellom originalt, modifisert og egenprodusert i rapporten eller eksisterende metadata; ikke opprett et nytt skjema eller en synlig Sources-seksjon bare for dette. Oppgi kilde og oppgavenummer der det er kjent. Ikke påstå at et egenprodusert spørsmål er fra en eksamen.

## Spørsmålstyper og nivå

Tilpass fordelingen til faktisk fagstoff, ikke et fast antall per kategori. En nyttig startfordeling for 10 spørsmål er 3 grunnleggende, 4 forståelses-/mekanismespørsmål og 3 anvendelsesspørsmål. Dette er veiledende. Unngå en quiz som kun tester definisjoner. Ta med sammenligninger og viktige fallgruver når relevante. Ikke gjenta samme læringsmål i flere nesten identiske spørsmål.

### Operating Systems og Background

- Definisjon og formål: presise fagbegreper og hvorfor mekanismen finnes.
- Mekanisme: hendelsesrekkefølge, aktør, state-endringer og hvorfor et steg er nødvendig.
- Sammenligning: forskjeller, fordeler, begrensninger og trade-offs.
- Scenario og årsak/virkning: hva skjer under gitte forutsetninger, hvorfor, og hva kan gå galt?
- Beregninger: korte, løselige eksempler med alle nødvendige opplysninger (f.eks. page size, initial state, arrival time, tie-breaking) og kontrollerte svar.

### C-programmering

**Praktisk anvendelse fremfor ren teori.** La en vesentlig del av spørsmålene bruke kode når fagstoffet egner seg. Test sentrale funksjoner, argumenter, returverdier og nødvendig syntaks, men ikke krev memorering av alle API-er.

- Forutsi output eller state under kjøring.
- Fullfør eller skriv korte kodefragmenter, kombiner relevante funksjoner.
- Identifiser og korriger feil (pointers, bounds, lifetime, error handling, synchronization).
- Test funksjoners formål, argumenter, returverdier og viktige forutsetninger.
- Skill garantert oppførsel fra mulig output, implementation-defined behavior, unspecified behavior og undefined behavior. Spør ikke etter én bestemt output når den ikke kan garanteres.

Bruk bare spørsmålsformer som den eksisterende quizimplementasjonen faktisk støtter. Dersom kun åpne spørsmål eller flervalg støttes, uttrykk oppgavetypene innenfor dette formatet. Ved flervalg: realistiske distraktorer, entydig riktig alternativ (eller presist angitt flersvar dersom støttet), ingen utilsiktede fasithint. Ikke gjør alle spørsmål til flervalg hvis åpne spørsmål allerede er en del av formatet.

## Språk og fasit

Bruk naturlig norsk med etablerte engelske fagbegreper. Bruk engelsk i originale kursoppgaver når dette følger kilden og prosjektets konvensjon. Formuler korte, konkrete, selvstendige spørsmål uten unødvendig introduksjon. Ikke avslør fasit eller hint i spørsmålet. Oppgi alle nødvendige forutsetninger og unngå tvetydig ordlyd. Nummerer eller identifiser i tråd med eksisterende format.

Fasit skal være skjult gjennom prosjektets eksisterende mekanisme til studenten selv velger å se den. Gi et kort, presist svar som dekker nødvendig faglig resonnement; ved mekanismer behold årsaken, ved beregning vis nødvendige steg, og ved kode vis en gyldig løsning eller forklar hvorfor oppførselen ikke er bestemt. Godta alternative faglig korrekte løsninger der det er relevant. Ikke gi en lang teorigjennomgang i fasiten. Ikke reduser fasiten til et stikkord når en begrunnelse er nødvendig.

## Arbeidsflyt per fil

1. Undersøk Git-status og eksisterende endringer. Les ferdig faginnhold, eksisterende quiz og lokal quizimplementasjon. Bevar brukerendringer og ta utgangspunkt i faktisk innhold før redigering.
2. Lag en intern dekningsplan for 10 spørsmål, med læringsmål og relevant kilde per spørsmål. Fordel dem på de viktigste seksjonene etter faglig betydning. Behold gode eksisterende spørsmål der de passer.
3. Skriv eller oppdater spørsmål og fasit i prosjektets etablerte format. Bevar teknisk kobling og eksisterende funksjonalitet. Legg ikke arbeidsnotater eller dekningsplan i QMD.
4. Løs alle spørsmål selv. Kontroller fasit mot faginnhold og relevante kurskilder; dobbeltsjekk beregninger, kodesyntaks og antakelser. Kompiler og test trygge komplette kodeeksempler når mulig etter `AGENTS.md`; ikke kjør bevisst feilaktig eller unsafe kode. Bruk statisk resonnement der kjøring ikke er forsvarlig.
5. Kontroller at det er 10 selvstendige spørsmål totalt, uten overlapp, med relevant dekning og ingen synlig fasit før avsløring. Kontroller quizdata mot lokalt skjema, identifikatorer, koblinger og eventuelle valideringsskript. Kjør relevant prosjektvalidering og Quarto-rendering når tilgjengelig; test quizinteraksjon hvis mulig. Ikke installer avhengigheter, endre infrastruktur eller påstå at funksjonalitet er testet uten faktisk test.
6. Gjennomgå diffen og kontroller at andre quizer, noter, referansefiler, ressurser og brukerprogresjon ikke er endret. Ved refaktorering: avslutt først når både notatene og quizkontrollen er gjennomført. Rapporter hindringer og begrensninger.

## Godkjenningskriterier og rapport

- 10 relevante spørsmål totalt (eller en eksplisitt begrunnet avvikssituasjon), med korrekte og konsise fasiter.
- Viktige læringsmål i ferdig QMD er dekket. Spørsmålene tester både recall og anvendelse når relevant, uten overflødig repetisjon eller ubesvarbare spørsmål.
- Naturlig språk, riktig vanskelighetsgrad, tydelige forutsetninger, ingen utilsiktede fasithint.
- Eksisterende quizformat, skjult fasit, ID-er og integrasjon er ivaretatt. Ingen uvedkommende endringer.

Rapporter kort utenfor QMD: berørte filer, antall spørsmål før/etter, antall beholdt/forbedret/nye, eventuell kilde/opprinnelse, relevante læringsmål, faglige korrigeringer og faktisk gjennomførte kontroller. Oppgi tekniske begrensninger og avvik. Ikke commit eller push automatisk.
