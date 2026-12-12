# AGENTS.md – IDATT2202 Operating Systems

## Formål

Dette er et Quarto-prosjekt for eksamensforberedelse i IDATT2202. Pensumnotatene skal støtte repetisjon, selvstendig faglig forståelse og praktisk anvendelse. Studenten har gjennomgått pensum, men behersker ikke nødvendigvis alle mekanismer eller C-syntaks fullt ut.

**Behold kunnskapen. Komprimer formidlingen. Tilpass forklaringsdybden.** Ikke bruk en fast reduksjonsprosent. Målet er minst mulig unødvendig tekst, ikke minst mulig tekst.

## Omfang og arbeidsregler

- Endre kun filer som omfattes av brukerens oppgave. Ikke start en full refaktorering på eget initiativ.
- Undersøk `git status --short` og relevante eksisterende diffs før redigering. Bruk den faktiske filen før redigering som sammenligningsgrunnlag, også dersom den har ucommittede endringer. Ikke overskriv uvedkommende brukerendringer.
- Ikke kjør destructive Git-kommandoer, commit eller push uten eksplisitt instruksjon. Ikke opprett commits eller endre prosjektkonfigurasjon for å forenkle egen arbeidsflyt.
- Behandle hver QMD individuelt. Ved større oppgaver, arbeid i avgrensede grupper og kvalitetssikre hver fil før du går videre.
- Ikke rediger originalt eksamensmateriale, godkjente referanseeksempler, assets eller øvingsfiler uten at oppgaven uttrykkelig omfatter dem.

## Kildegrunnlag

Les hele QMD-filen som skal refaktoreres. Bruk relevante nabofiler ved behov for terminologi, sammenhenger og å unngå gjentakelser. Ikke erstatt pensumets modeller med generelle forklaringer.

Bruk tilgjengelige fagkilder i arbeidsområdet i følgende roller:

- Eksisterende pensum/QMD: faglig dekning, terminologi og mekanismer.
- `C Programming Exam Study Guide.rtf`: prioritering av C-kompetanse.
- Eksamener med løsninger fra 2023, 2024 og 2025: kalibrering av nivå og oppgavetyper.
- `Operativsystemer_alle_quizer_oppdatert.pdf`, `*exercises*.pdf`, `*solution*.pdf`, lab-øvinger og øvrige kursoppgaver: praktisk anvendelse, faglig kontroll og eksamensrelevans.
- `IDATT2202_Kildeanalyse_og_eksamenskartlegging.pdf`: supplerende prioriteringsgrunnlag, ikke en garanti for kommende eksamen.

Supplerende kurskilder ligger normalt under `resources/`; les `resources/README.md` og bruk relevante kilder selektivt. Eksamenene kan også ligge under `exams/`. Snapshot under `resources/pensum-snapshot/` skal ikke overstyre nyere lokale QMD-filer. Behandle `resources/` som skrivebeskyttet referansemateriale. Finn kildene ved behov; ikke anta at de er tilgjengelige. Skill mellom kildebaserte opplysninger og egne faglige vurderinger. Opplys om manglende relevante kilder eller usikkerhet. Ikke konstruer referanser eller eksamenskrav. Korriger dokumenterbare faglige feil og rapporter vesentlige korrigeringer.

## Språk og presentasjon (gjelder alle notater)

- Skriv naturlig norsk med etablerte engelske fagbegreper, f.eks. `process`, `thread`, `kernel`, `address space`, `scheduler`, `pointer`, `stack` og `heap`.
- Skriv som en student som har forstått fagstoffet og systematisert det i egne notater, ikke som en akademisk lærebok eller typisk AI-tekst.
- Bruk korte, presise setninger og konkrete verb. Gjør det tydelig hvem som utfører handlingen, hva som endres og hvorfor.
- Bruk sammenhengende fagavsnitt for årsak og virkning; korte punktlister for selvstendige hovedpoenger; nummererte steg for mekanismer; kompakte tabeller for sammenligninger.
- Unngå fyllord, gjentakelser, unødvendige innledninger, oppsummeringer, mange små overskrifter og store mengder vertikal luft.
- Bruk fet skrift, callouts, figurer og eksempler selektivt. Ikke gjenta samme informasjon i flere formater uten faglig grunn.
- Ikke påtving alle seksjoner samme mal. Notatene skal være naturlige, oversiktlige og selvstendige.

## Velg refaktoreringsstrategi etter filtype

Ved refaktorering, bruk den relevante skillen dersom den finnes. Inntil skillene er opprettet, gjelder reglene nedenfor direkte. Ikke anta at skillene eller referansefilene er installert.

### OS-teori – `pensum/Operating Systems/` og `pensum/Background/`

Skill: `.agents/skills/refactor-os/SKILL.md` (`$refactor-os`).

- Behold alle unike, relevante faglige poeng, tekniske forutsetninger, årsakssammenhenger, regler, begrensninger, fallgruver og beregningsmetoder.
- Pensum bestemmer faglig dekning. Kompleksitet, nødvendige forkunnskaper og eksamensrelevans bestemmer forklaringsdybde. Ikke utelat pensum kun fordi det ikke har kommet på tidligere eksamener.
- Enkle konsepter forklares kort. Avanserte mekanismer skal fortsatt kunne forstås og anvendes uten originalnotatene.
- Bruk hva, hvorfor, hvordan og konsekvens som tankemodell, ikke obligatoriske overskrifter.
- Behold relevante kodeeksempler, formler, pseudokode og figurer. Behold forklaringen på hvorfor en kritisk operasjonsrekkefølge fungerer.
- Komprimer Background særlig der stoffet er grunnleggende eller gjentas senere.

Kvalitetsreferanse: `07-implementing-synchronization-v2.qmd`, helst sammen med originalen, dersom tilgjengelig. V2 er en kvalitativ referanse for språk og dybde, ikke en lengdemal.

### C-programmering – `pensum/C/`

Skill: `.agents/skills/refactor-c/SKILL.md` (`$refactor-c`).

**Kode først. Forklaring ved behov.** Vær mer aggressiv med komprimering enn i OS-teorien. Notatene skal være en praktisk kodereferanse, ikke en C-lærebok.

- Prioriter eksamensrelevante funksjoner, syntaks og programmeringsmønstre. Mindre relevante hjelpefunksjoner kan forkortes, samles eller utelates etter faglig vurdering; rapporter vesentlige utelatelser. Eksamensguidens funksjonsliste er ikke uttømmende.
- For sentrale funksjoner: kort formål, nødvendig header, funksjonssignatur, argumenter, returverdier ved suksess/feil, relevante forutsetninger og praktisk bruk.
- Bruk korte, sammenhengende C-programmer som kombinerer relevante konsepter. Bruk isolerte fragmenter når de er mer hensiktsmessige. Ikke forklar selvforklarende kode linje for linje.
- Bruk korte presiseringer om pointers, type conversions, memory lifetime, bounds, error handling, undefined behavior, synchronization og annen syntaks med faglige konsekvenser.
- Vis output når nyttig; ikke garanter nondeterministic output. Behold nødvendige headers, deklarasjoner, initialisering og relevant error handling.
- Knytt system programming og concurrency til kernel der det er relevant, uten å gjenskape OS-teorien.
- Fjern egne `Sources`, `References` og tilsvarende kildeseksjoner. Behold nødvendige inline-referanser, attribusjoner og tekniske referanser.

Kvalitetsreferanser: `01-introduction-to-c-revidert.qmd` og `02-data-types-and-operators-revidert.qmd`, helst sammen med originalene. Senere filer kan være enda kortere når faglig forsvarlig.

### Praktiske filer

Filer med `practical` i navnet skal være oppgaveorienterte uansett mappe. Behold oppgavetekst, nødvendige forutsetninger, relevante instrukser og eksisterende løsninger. Skill tydelig mellom oppgave og løsning. Ikke erstatt øving med omfattende teori eller legg til fasit der den ikke finnes uten at det er etterspurt.

## Active Recall – obligatorisk etter refaktorering

Skill: `.agents/skills/active-recall/SKILL.md` (`$active-recall`). Etter at faginnholdet i hver målfil er ferdig refaktorert og kontrollert, les og følg denne skillen før oppgaven avsluttes. Bruk **10 spørsmål totalt per QMD-fil**, ikke 10 ekstra, med mindre brukeren angir noe annet. Behold gode spørsmål og suppler eller erstatt slik at sentrale læringsmål dekkes. OS-quizer vektlegger mekanismer, årsakssammenhenger og anvendelse; C-quizer vektlegger syntaks, returverdier, kodeanalyse og praktisk programmering.

Undersøk det eksisterende quizformatet i målfilen og `active-recall/`. Bevar skjult fasit, identifikatorer, teknisk integrasjon og brukerprogresjon. Oppdater bare den angitte filens quiz og direkte tilhørende quizdata. Ikke endre delt quizmotor eller konfigurasjon. Hvis formatet er uklart, rapporter hindringen fremfor å gjette. Kontroller antall, dekning, fasit og teknisk integrasjon. Ved selvstendig Active Recall-revisjon skal fagteksten ikke omskrives uten godkjenning. Ikke opprett quizer i indeks- eller referansefiler uten uttrykkelig oppdrag.

## Quarto og teknisk integrasjon

- Lever fullstendige QMD-filer. Behold YAML front matter, titler, relevante overskrifter, `.semantic-numbered`, øvrige semantiske klasser og nødvendige callouts.
- Bevar relative bildestier, anchors, cross-references, interne lenker, kodeblokkers språkmarkører og matematisk formatering. Kontroller referanser før en overskrift eller seksjon fjernes eller får nytt navn.
- Slå sammen overflødige underseksjoner når det forbedrer notatene. Behold ikke struktur bare fordi den finnes. Unngå endring av `_quarto.yml`, filnavn, mappestruktur, CSS og templates uten eksplisitt behov og godkjenning.
- Skriv UTF-8. Følg eksisterende Markdown/Quarto-konvensjoner. Ikke legg arbeidsrapporter, endringslogger eller agentinstruksjoner inn i selve pensumnotatene.

## Obligatorisk kvalitetskontroll

For hver fil:

1. Identifiser faglige hovedpoeng, viktige forklaringer, forutsetninger, kode og teknisk struktur før redigering.
2. Refaktorer etter riktig strategi og tilgjengelige godkjente referanser.
3. Sammenlign resultatet med den faktiske originalen seksjon for seksjon. Kontroller unike faglige poeng, årsakssammenhenger, mekanismer, begrensninger og praktiske anvendelser. Legg tilbake nødvendige forklaringer hvis de har gått tapt.
4. Gjennomfør Active Recall etter reglene over og kontroller spørsmål, fasit og integrasjon.
5. Kontroller teknisk korrekthet, konsistent språk, QMD-syntaks og referanser. Gjennomgå diffen for utilsiktede endringer. Ordantall er kun en indikator, ikke et godkjenningskriterium.
6. Kompiler og test nye eller endrede komplette C-eksempler der det er praktisk mulig, med passende standard, warnings og eventuelle POSIX-/pthread-flagg. Skill komplette programmer, illustrerende fragmenter og bevisst feilaktig kode. Kjør kun trygge eksempler i et isolert midlertidig område; ikke kjør kode med destruktive, privilegerte eller ukontrollerte sideeffekter.
7. Bruk prosjektets dokumenterte Quarto-validering dersom tilgjengelig; ellers undersøk om `quarto render` kan brukes for berørte filer. Ikke endre prosjektet eller installer avhengigheter bare for å få en test til å passere. Opplys om hva som ikke kunne testes.

Ved tvil om en nødvendig faglig detalj: behold den kort og presist fremfor å gjette eller fjerne den. Ikke erklær en test bestått dersom den ikke er kjørt. En separat faglig review kan bestilles av brukeren; den skal bruke originalen, den reviderte filen og relevante kurskilder, ikke bare endringsrapporten.

## Rapportering

Avslutt med en kort rapport utenfor QMD-filene: endrede filer, ordantall før/etter (samme tellemetode), vesentlige faglige utelatelser/korrigeringer, strukturelle endringer, faktisk utførte tester og begrensninger. Rapporter også antall Active Recall-spørsmål før/etter, eventuelle quizavvik og relevant validering. Rapporter også relevante manglende kilder eller referansefiler. Ikke påstå at resultatet er faglig komplett hvis kontrollen ikke gir grunnlag for det.

**Godkjenningskriterium:** OS-notater skal kunne leses raskt når studenten kan stoffet, og gjenopprette forståelsen når studenten er usikker. C-notater skal gjøre studenten i stand til å lese, skrive og analysere relevante programmer uten å måtte lese omfattende teori først.
