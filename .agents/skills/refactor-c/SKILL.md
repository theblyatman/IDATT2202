---
name: refactor-c
description: Refaktorer QMD-notater under pensum/C/ til korte, kodeorienterte eksamensreferanser med relevant C/POSIX-syntaks, argumenter, returverdier, sammenhengende programmer og korte fallgruver. Bruk ved komprimering av C fundamentals, system programming og concurrency/memory safety; ikke ved generell OS-teori.
---

# Refaktorering av C-notater – IDATT2202

Følg prosjektets `AGENTS.md`. Denne skillen gjelder `pensum/C/01-c-fundamentals/`, `02-system-programming/` og `03-concurrency-and-memory-safety/`. Endre bare filer brukeren har angitt. Bruk `$refactor-os` for teoretiske OS-notater. Praktiske filer skal være oppgaveorienterte.

## Ønsket resultat

**Kode først. Forklaring ved behov.** Gjør eksisterende C-notater om til en kompakt praktisk referanse for å lese, skrive, analysere og modifisere programmer. Studenten kjenner grunnleggende programmering, men kan være usikker på C-syntaks, pointers, argumenter, returverdier og samspillet mellom funksjoner.

Vær mer aggressiv med komprimeringen enn i OS-teorien. Studenten lærer programmering ved å programmere, ikke ved å lese lange fagavsnitt. Prioriter syntaks, kode, tabeller og korte presiseringer. Ikke dokumenter hele C-språket eller alle funksjonene i libc. Det finnes ingen fast reduksjonsprosent.

## Referanser og faggrunnlag

Les de relevante før/etter-parene fra skillens egen `references/`-mappe:

- `01-introduction-to-c.qmd` og `01-introduction-to-c-revidert.qmd`.
- `02-data-types-and-operators.qmd` og `02-data-types-and-operators-revidert.qmd`.

Bruk dem som kvalitetsreferanser for kodeorientert struktur, norsk språk, kompakte tabeller og syntakspresiseringer. Les minst ett par før første refaktorering i oppgaven. Senere filer kan gjerne bli enda kortere. Referansene har fortsatt egne Sources-seksjoner; **fjern slike seksjoner i nye C-notater**. Denne nyere instruksjonen har forrang fremfor eksemplene. Referansene er ikke ufeilbarlige fagkilder og skal ikke endres.

Les hele målfilen og relevante nabofiler. Bruk tilgjengelig `C Programming Exam Study Guide.rtf`, eksamener med løsninger, quizer, lab-øvinger og kursoppgaver som faglig prioriteringsgrunnlag. Finn faktisk innhold i kurskildene når relevans må vurderes. Eksamensguiden er ikke uttømmende. Ikke påstå at noe ikke kan komme på eksamen uten grunnlag. Rapporter manglende relevante kilder og vesentlige bevisste utelatelser. Hvis relevansen er usikker, behold en kort referanse fremfor å fjerne nødvendig stoff.

## Språk og struktur

Skriv naturlig norsk med etablerte engelske fagbegreper (`pointer`, `array`, `string`, `stack`, `heap`, `buffer`, `file descriptor`, `process`, `thread`). Bruk konkrete verb, korte fullstendige setninger og tydelig aktør når en mekanisme forklares. Unngå akademisk lærebokspråk, typiske AI-innledninger og gjentatte oppsummeringer.

Bruk få presise, gjerne engelske, overskrifter. Velg format etter innhold:

| Informasjon | Format |
|---|---|
| Grunnleggende syntaks | Kort kodefragment med kommentar |
| Datatyper, operators, flags | Kompakt referansetabell |
| Sentrale funksjoner | Kort formål, header, signatur, argumenter, returverdier |
| Praktisk anvendelse | Sammenhengende C-program |
| Syntaks og fallgruver | Korte punktlister eller kodekommentarer |
| Execution flow | Kort forklaring eller nummererte steg ved behov |
| Linux-kommandoer | Bash-kodeblokk med nødvendige argumenter |

Dette er en verktøykasse, ikke et obligatorisk seksjonsformat. Ikke presenter samme informasjon flere ganger. Unngå å forklare selvforklarende kode linje for linje. En funksjon kan trenge bare én setning og en signatur; andre krever et komplett program og presiseringer.

## Prioriter nødvendig programmeringskompetanse

- C fundamentals: deklarasjoner, typer, control flow, functions, arrays, strings, pointers, dereferencing, memory allocation, structs, function pointers, standard I/O og command-line arguments.
- System programming: libc vs. system calls, file descriptors, `open`, `read`, `write`, `close`, `fork`, `execve`/relevante exec-varianter, `wait`, `pipe`, `dup2`, shell, signals og `mmap`.
- Concurrency og memory safety: POSIX threads, mutexes, condition variables, semaphores, shared state, race conditions, bounds og memory lifetime.

Ikke behandle alle API-er likt. Mindre relevante hjelpefunksjoner kan samles i tabeller, nevnes kort eller utelates når kursgrunnlaget støtter det. Behold nødvendig grunnleggende syntaks også når den ikke har vært en selvstendig eksamensoppgave.

## Sentrale funksjoner: syntaks og bruk

Gjør følgende lett å finne når det er relevant: kort formål, nødvendig header, korrekt funksjonssignatur, hva argumentene betyr, returverdier ved suksess og feil, og viktige regler for bruk. Bruk tabeller til relaterte funksjoner. Forklar eksempelvis forskjellen mellom `errno` ved system call-feil og pthread-funksjoner som returnerer feilkoder direkte. Ikke gi alle mindre hjelpefunksjoner en full API-gjennomgang.

Eksempel på ønsket format:

### malloc() and free()

`malloc()` allokerer dynamisk memory; `free()` frigjør tidligere allokert memory.

```c
#include <stdlib.h>

void *malloc(size_t size);
void free(void *ptr);
```

| Funksjon | Argument | Return value |
|---|---|---|
| `malloc()` | Antall bytes | Pointer, eller `NULL` ved feil for en ikke-null størrelse |
| `free()` | Pointer til allokert memory eller `NULL` | `void` |

Bruk praktiske eksempler som kombinerer funksjoner:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    int *arr = malloc(5 * sizeof(*arr));
    if (arr == NULL)
        return 1;

    for (int i = 0; i < 5; i++)
        arr[i] = i * 10;

    for (int i = 0; i < 5; i++)
        printf("%d\n", arr[i]);

    free(arr);
    return 0;
}
```

- `sizeof(*arr)` gir størrelsen på én `int`; `arr[i]` tilsvarer `*(arr + i)`.
- `free(arr)` frigjør memory, men setter ikke pointeren til `NULL`. Ikke bruk pointeren etter frigjøring.

Eksempelet illustrerer ønsket informasjonstetthet, ikke en mal for alle funksjoner. Behold andre nødvendige regler fra målfilen (f.eks. allocation-size overflow eller zero-size allocation) når relevante.

## Kode og faglige fallgruver

Prioriter ett kort sammenhengende program per naturlig gruppe av konsepter fremfor mange nesten identiske programmer. Bruk korte fragmenter når målet bare er en syntaktisk operasjon. Gjenbruk programmer på tvers av relaterte forklaringer når det gir mening.

Behold nødvendige headers, deklarasjoner, initialiseringer og relevant error handling. Ikke gjør kode mer avansert enn nødvendig. Vis output når nyttig, men ikke garanter rekkefølge ved nondeterministic execution. Marker ufullstendige og bevisst feilaktige eksempler tydelig. Ikke presentér undefined behavior som forutsigbart.

Behold korte presiseringer om syntaks og oppførsel som kan være vanskelig å utlede: `*` vs. `&`, pointer declarations, pass by value, array bounds, null-terminated strings, type conversions, integer division/overflow, bitwise flags, ownership og lifetime, dangling pointers, error handling, race conditions, blocking og korrekt synchronization. Behold relevante forutsetninger om C-standard, plattform og POSIX. Skill mellom språklige garantier og typisk Linux-oppførsel.

I system programming og concurrency: forklar kort hva programmet, C-biblioteket og kernel gjør, når dette har betydning for koden. Behold nødvendige state-endringer og sammenhenger mellom funksjoner. Ikke gjenskap OS-teorien som allerede finnes i `Operating Systems/`.

## Komprimer og fjern

Fjern lange innledninger, pedagogiske analogier, gjentatt teori, linje-for-linje-forklaringer av kjent syntaks, overflødige diagrammer og funksjonskataloger med lav nytteverdi. Fjern egne `Sources`, `References` og tilsvarende kildeseksjoner. Behold nødvendig inline-attribusjon og tekniske lenker. Ikke behold underseksjoner bare fordi de finnes i originalen; kontroller referanser før du slår sammen eller fjerner dem.

## Obligatorisk Active Recall etter refaktorering

Etter at faginnholdet er refaktorert og sammenlignet med originalen, les og følg `.agents/skills/active-recall/SKILL.md`. Dette er et obligatorisk steg i samme oppgave; brukeren trenger ikke aktivere skillen separat.

- Oppdater Active Recall for hver målfil til **10 spørsmål totalt**, ikke 10 ekstra. Behold gode eksisterende spørsmål, forbedre eller erstatt svake, og suppler med manglende faglig dekning.
- Bruk ferdig refaktorert faginnhold som grunnlag. Bruk originalen og relevante kilder under `resources/` for kontroll og eksamenskalibrering. Skillen bestemmer spørsmålsform, fasit og teknisk integrasjon.
- Undersøk eksisterende quizformat, kobling mellom QMD og `active-recall/`, identifikatorer og fasitmekanisme før redigering. Endre kun målfilens egen quiz og nødvendige tilhørende quizdata innenfor oppgaven; ikke endre delt infrastruktur eller andre kapitler. Hvis formatet ikke kan fastslås, rapporter hindringen uten å konstruere et nytt format.
- Kontroller quizens faglige korrekthet, dekning, antall, skjult fasit og tekniske integrasjon før neste fil. Rapporter status og eventuelle begrensninger. Rapportér gjerne ordantall for faginnhold separat fra quiz, slik at quizutvidelsen ikke skjuler komprimeringen.

## Arbeidsflyt per fil

1. Undersøk Git-status og eksisterende diffs. Les hele målfilen og behold en uendret sammenligningskopi utenfor prosjektet, inkludert eventuelle brukerendringer.
2. Kartlegg nødvendige konsepter, sentrale API-er, programmeringsmønstre, kode, fallgruver og tekniske referanser. Prioriter etter kursgrunnlaget.
3. Refaktorer kodeorientert. Behold YAML, relevante overskrifter, `.semantic-numbered`, nødvendige callouts, anchors, relative stier og Quarto-referanser. Fjern Sources-seksjoner. Ikke endre prosjektkonfigurasjon eller filnavn.
4. Sammenlign ny og gammel fil. Kontroller at de nødvendige konseptene, signaturene, argumentene, returverdiene, feilsituasjonene og programmønstrene fortsatt er dekket. Gjeninnfør nødvendige detaljer kort og presist. Kontroller nye påstander mot kursgrunnlaget.
5. Kompiler endrede komplette C-programmer når mulig. Bruk relevant standard (f.eks. C17), `-Wall -Wextra -Wpedantic`, og nødvendige POSIX-/`-pthread`-flagg. Bruk ikke en flaggkombinasjon ukritisk hvis den ikke passer eksemplet. Skill fragmenter fra komplette programmer. Kjør bare trygge programmer i et isolert midlertidig område med begrenset kjøretid; ikke kjør bevisst unsafe kode, ukontrollerte loops eller destruktive/privilegerte operasjoner. Kontroller output og rapporter warnings og feil. En vellykket kompilering alene beviser ikke faglig korrekthet.
6. Gjennomfør obligatorisk Active Recall etter reglene over.
7. Kontroller QMD-syntaks, interne referanser og prosjektets Quarto-validering når tilgjengelig. Ikke installer avhengigheter eller endre oppsett for å tvinge en test gjennom. Gjennomgå diffen og kontroller at bare avtalte filer er endret. Gjenta per fil før neste fil. Ikke commit eller push automatisk.

For `practical`-filer: behold oppgaver om å skrive, fullføre, analysere og feilsøke kode. Behold nødvendige oppgavedata, eksisterende løsninger og skille mellom oppgave og løsning. Ikke erstatt oppgavene med teori eller legg til fasit uoppfordret.

## Godkjenningskriterier

- 10 faglig korrekte Active Recall-spørsmål med kontrollert fasit og bevart quizintegrasjon, eller eksplisitt rapportert teknisk hindring.

- Kode, syntaks, sentrale API-er og praktisk anvendelse er lett tilgjengelig.
- Nødvendige faglige detaljer og fallgruver er bevart; vesentlige utelatelser er begrunnet.
- Notatene er kortere og mer anvendelige, med naturlig norsk og konsistent terminologi.
- Ingen egen Sources-/References-seksjon; nødvendige tekniske referanser er intakte.
- Kodeeksempler og QMD-integrasjon er kontrollert så langt verktøyene tillater.

Rapporter utenfor QMD: endrede filer, ordantall før/etter med samme metode, faglige utelatelser/korrigeringer, strukturelle endringer, faktisk utførte tester og begrensninger. Ikke påstå at en test er utført eller bestått uten grunnlag.
