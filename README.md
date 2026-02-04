# Utvärdering

## 1. Vad lärde jag mig av projektet?
Jag fick repetera och fräscha upp mycket av det vi gjort tidigare, särskilt C++-struktur, hur man bygger upp ett projekt med flera filer och hur man testar funktionalitet på ett rimligt sätt. Jag lärde mig också mer om hur ett enkelt neuralt nätverk kan tränas och användas för prediktion, samt hur viktigt det är att ha bra testmöjligheter när hårdvara strular.

## 2. Vad var lätt/svårt?
Det som kändes lättast var att förstå idén med träningsdata och att få själva träningsloopen/prediktionen att fungera.  
Det svåraste var att komma igång med kodandet eftersom jag hade glömt en del från innan LIA:n, och jag fastnade också på kopplingen till Raspberry Pi GPIO (knappar/LED). Det blev mycket felsökning kring hårdvara och miljö, vilket tog tid.

## 3. Vad hade jag velat ha lärt mig mer innan projektet?
Jag hade velat ha bättre koll på Raspberry Pi/GPIO redan från början, t.ex. hur man sätter upp och felsöker knappar/LED i C++ och vad som brukar krångla med drivrutiner och rättigheter. Jag hade också velat repetera lite mer kring projektstruktur/byggsystem (Makefile) så att jag snabbare kunde testa och iterera.

## 4. Övriga kommentarer
Jag vill tacka Erik för hjälpen under projektet — utan den hjälpen hade jag nog inte kommit vidare. Jag fick även stöd av Olle. Även om jag inte fick GPIO-delen att fungera helt som jag tänkt, lyckades jag lägga till en simulering i projektet så att jag åtminstone kunde testa prediktionen utan hårdvaran.

Kommentar från läraren: Tack för feedbacken och utmärkt jobbat! :)

Koden ser bra och väl uttänkt ut, exempelvis i form av återträning ifall träningen gick dåligt. 
Kul att se användning av lambdas samt parsning av input från terminalen.