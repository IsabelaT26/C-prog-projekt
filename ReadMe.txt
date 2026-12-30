Instruktion för att bygga och testa

Förutsättningar

>För att bygga och köra projektet krävs följande:

- En C++-kompilator med stöd för C++23.
- GNU Make.
- SDL3.
- SDL3_image.
- SDL3_ttf.

Vid användning av pkg-config-baserad konfiguration krävs även pkg-config.

>Konfiguration av utvecklingsmiljön

Projektet utgår från kursens Makefile, som har kompletterats med stöd för en lokal konfigurationsfil, `config.local.mk`.

Eftersom gruppmedlemmarnas datorer har olika utvecklingskonfigurationer används denna fil för att ange kompilator, inkluderingssökvägar och länkning av bibliotek. På så sätt kan samma Makefile användas utan att behöva modifieras för varje utvecklingsmiljö.

Skapa en fil med namnet `config.local.mk` i projektets rotkatalog, bredvid Makefile, och använd den konfiguration som passar den aktuella utvecklingsmiljön.


macOS – SDL installerat via Homebrew

Denna konfiguration används när SDL-biblioteken är installerade via Homebrew under `/opt/homebrew`:

```
CC = g++
INCLUDE_PATHS = -Iinclude -I/opt/homebrew/include
LIBRARY_PATHS = -L/opt/homebrew/lib
LINKER_FLAGS = -lSDL3 -lSDL3_image -lSDL3_ttf
```

Sökvägarna kan behöva anpassas beroende på var Homebrew och biblioteken är installerade.


Linux

Om SDL-biblioteken är installerade och tillgängliga via pkg-config kan följande konfiguration användas:

```
CC = g++
INCLUDE_PATHS = -Iinclude $(shell pkg-config --cflags sdl3 sdl3-image sdl3-ttf)
LIBRARY_PATHS =
LINKER_FLAGS = $(shell pkg-config --libs sdl3 sdl3-image sdl3-ttf)
```


Windows

På Windows kan projektet byggas med MSYS2 och utvecklingsmiljön UCRT64, med GCC, GNU Make, pkg-config och tillhörande SDL3-bibliotek installerade.

```
CC = g++
OBJ_NAME = play.exe
INCLUDE_PATHS = -Iinclude $(shell pkg-config --cflags sdl3 sdl3-image sdl3-ttf)
LIBRARY_PATHS =
LINKER_FLAGS = $(shell pkg-config --libs sdl3 sdl3-image sdl3-ttf)
```

Kompilering och körning sker från UCRT64-terminalen.

>Kompilering

1. Packa upp projektets ZIP-arkiv.
2. Öppna projektets rotkatalog i Visual Studio Code eller i en terminal.
3. Säkerställ att nödvändiga bibliotek är installerade.
4. Skapa och anpassa `config.local.mk` enligt instruktionerna ovan.
5. Kompilera projektet genom att köra:


make


Makefile kompilerar och länkar samtliga `.cpp`-filer i katalogen `src/`. Det körbara programmet placeras i katalogen `build/debug/`.


>Starta spelet

På macOS och Linux:


./build/debug/play


På Windows:


./build/debug/play.exe


Programmet måste startas från projektets rotkatalog eftersom relativa sökvägar används för att hitta resursfilerna.

>Resursfiler

Projektets resursfiler finns i katalogen `resources/`.

- `resources/images/` – spelets bildfiler.
- `resources/font/` – spelets typsnitt.

Samtliga resurssökvägar är samlade i `include/Constants.h` och utgår från den globala konstanten `gResPath`, som har värdet `./resources/`.

> Spelinstruktioner

Spelet går ut på att styra ett rymdskepp och eliminera samtliga 32 utomjordingar genom att avfyra laserskott.

Kontroller:

- Vänster piltangent – flytta rymdskeppet åt vänster.
- Höger piltangent – flytta rymdskeppet åt höger.
- Mellanslag – avfyra ett laserskott.

Utomjordingarna rör sig gemensamt över spelplanen och förflyttas nedåt när gruppen byter riktning vid spelplanens kanter.

Varje eliminerad utomjording ger spelaren en poäng. Poängen visas i fönstrets övre vänstra hörn.

Spelaren vinner när samtliga utomjordingar har eliminerats. Spelaren förlorar om en utomjording kolliderar med rymdskeppet eller når spelplanens nedre kant.

Vid vinst eller förlust pausas spelet och ett meddelande visas. För att spela igen stängs fönstret och programmet startas på nytt.

Manuell testning

- Tryck på vänster och höger piltangent så att rymdskeppet förflyttas horisontellt. 
- Förflytta rymdskeppet mot spelplanens kanter, rymdskeppet kan inte lämna spelplanen. 
- Tryck på mellanslag så att ett laserskott skapas och rör sig uppåt.
- Träffa en utomjording med ett laserskott, då båda objekten försvinner och poängen ökar med ett. 
- Sjukt ett laserskott som missar, laserskottet försvinner när det lämnar spelplanen. 
- Observera utomjordingarnas rörelser, de rör sig som en grupp och byter riktning vid spelplanens kanter. 
- Döda alla utomjordingar, spelet pausas och meddelandet ”You won!” visas. 
- Låt en utomjording kollidera med spelaren, spelet pausas och meddelandet ”You lost” visas. 
- Låt utomjordingarna nå spelplanens nedre kant, spelet pausas och meddelandet ”You lost” visas. 

> Automatiserad testning och plattformsoberoende

Projektet har utvecklats på två macOS-datorer med olika lokala utvecklingskonfigurationer.

För att verifiera projektets plattformsoberoende har ett automatiserat arbetsflöde implementerats med GitHub Actions. Projektet har framgångsrikt kompilerats och genomgått ett grundläggande automatiserat körtest på macOS, Linux och Windows.

Körtestet kan även utföras manuellt genom att starta programmet med argumentet `--smoke-test`:


./build/debug/play --smoke-test


På Windows används:


./build/debug/play.exe --smoke-test


Programmet kör då 120 bildrutor och avslutas automatiskt. Syftet är att kontrollera att programmet kan startas, genomföra spelloopen och avslutas utan att krascha.

Det automatiserade körtestet kompletterar den manuella testningen men verifierar inte samtliga spelmekanismer.