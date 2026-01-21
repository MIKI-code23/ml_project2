# Projekt 2 i maskininlärning
Neuralt nätverk implementerat i C++, applicerat på RPI.

## Kompilering samt körning av programmet
För att kunna kompilera koden, se till att du har `build-essential` samt `libgpiod` installerat:

```bash
sudo apt -y update
sudo apt -y install build-essential libgpiod-dev
```

Tack vara den bifogade makefilen kan du sedan när som helst kompilera och köra programmet via följande kommando (i denna katalog):

```bash
make
```

Du kan också enbart bygga programmet utan att köra det efteråt via följande kommando:

```bash
make build
```

Du kan köra programmet utan att kompilera innan via följande kommando:

```bash
make run
```

Du kan också ta bort kompilerade filer via följande kommando:

```bash
make clean
```

Om du kör på en Raspberry Pi, lägg till flaggan `-DRPI` under `COMPILER_FLAGS` i makefilen, såsom visas nedan:

```bash
COMPILER_FLAGS := -Wall -Werror -std=c++17 -I$(INC_DIR) $(LINK_LIBS) -DRPI
```

