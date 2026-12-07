# =============================================================================================
#  Pacman - construire manuală (Linux sau terminal MSYS2).  Ajutor:  make help
# =============================================================================================
#
#  Ținte:
#    make              construiește bibliotecile statice și jocul (build/pacman)
#    make libs         doar bibliotecile statice (build/lib/*.a)
#    make run          construiește și pornește jocul
#    make test         construiește și rulează toate unitățile de test
#    make docs         generează documentația Doxygen (build/docs/html/index.html)
#    make clean        șterge folderul build
#    make help         afișează acest mesaj
#
#  Variabile (se dau în linia de comandă, de exemplu:  make test DEBUG=1):
#    DEBUG=1           fără optimizări, cu informații de depanare (-g -O0)
#    SANITIZE=1        compilează cu AddressSanitizer și UndefinedBehaviorSanitizer
#    TEST_UNITS="..."  doar unitățile date, de exemplu:  make test TEST_UNITS="position board"
#    TEST_ARGS="..."   argumente pentru executabilele de test (--quiet, --list, un filtru, ex. Position.Order)
#    CXX, AR, DOXYGEN  alt compilator / arhivator / Doxygen
#    SQLITE_CFLAGS, SQLITE_LIBS   unde se află SQLite3 dacă este într-un loc neobișnuit
#
#  Bibliotecă externă necesară: SQLite3
#    MSYS2 (terminal UCRT64):  pacman -S mingw-w64-ucrt-x86_64-sqlite3
#    Debian / Ubuntu:          sudo apt install libsqlite3-dev
# =============================================================================================

CXX      ?= g++
AR       ?= ar
DOXYGEN  ?= doxygen
DEBUG    ?= 0
SANITIZE ?= 0

CXXFLAGS ?= -std=c++17 -Wall -Wextra -Wpedantic
ifeq ($(DEBUG),1)
CXXFLAGS += -g -O0
else
CXXFLAGS += -O2
endif
ifeq ($(SANITIZE),1)
CXXFLAGS += -g -fsanitize=address,undefined -fno-omit-frame-pointer
LDFLAGS  += -fsanitize=address,undefined
endif

SQLITE_CFLAGS ?=
SQLITE_LIBS   ?= -lsqlite3
CPPFLAGS := -Iinclude $(SQLITE_CFLAGS) -MMD -MP

ifeq ($(OS),Windows_NT)
EXE := .exe
endif

BUILD   := build
OBJDIR  := $(BUILD)/obj
LIBDIR  := $(BUILD)/lib
TESTDIR := $(BUILD)/tests
TARGET  := $(BUILD)/pacman$(EXE)

# ---- Bibliotecile statice: câte una pentru fiecare clasă de date ----
#   nume bibliotecă -> fișierele sursă din care se construiește (fără extensie)
LIBS := enums position pacman ghost board score config highscores sqlite

SRC_enums      := Enums
SRC_position   := Position
SRC_pacman     := Pacman
SRC_ghost      := Ghost
SRC_board      := Board
SRC_score      := Score
SRC_config     := GameConfig
SRC_highscores := HighScores ScoreStorage
SRC_sqlite     := SqliteScoreStorage          # folosește biblioteca externă SQLite3

LIB_FILES := $(foreach l,$(LIBS),$(LIBDIR)/libpacman_$(l).a)
LIB_OBJS  := $(foreach l,$(LIBS),$(addprefix $(OBJDIR)/,$(addsuffix .o,$(SRC_$(l)))))

# ---- Aplicația (nu face parte din biblioteci) ----
APP_SRC  := GameEngine Renderer Listener Game Demo
APP_OBJS := $(addprefix $(OBJDIR)/,$(addsuffix .o,$(APP_SRC)))
MAIN_OBJ := $(OBJDIR)/main.o

# Bibliotecile se leagă într-un grup, ca ordinea lor să nu conteze; SQLite3 la sfârșit.
LINK_LIBS := -L$(LIBDIR) -Wl,--start-group $(addprefix -lpacman_,$(LIBS)) -Wl,--end-group $(SQLITE_LIBS)

# ---- Unitățile de test (tests/test_<nume>.cpp -> build/tests/test_<nume>) ----
#   DATA_UNITS: testează o clasă de date și se leagă doar cu bibliotecile
#   APP_UNITS : testează aplicația (motor, joc, stocare) și se leagă și cu obiectele aplicației
DATA_UNITS := enums position pacman ghost board score gameconfig highscores
APP_UNITS  := storage engine game
TEST_UNITS ?= $(DATA_UNITS) $(APP_UNITS)
TEST_ARGS  ?=

test_bin   = $(TESTDIR)/test_$(1)$(EXE)
DATA_BINS := $(foreach u,$(DATA_UNITS),$(call test_bin,$(u)))
APP_BINS  := $(foreach u,$(APP_UNITS),$(call test_bin,$(u)))
TEST_BINS := $(foreach u,$(TEST_UNITS),$(call test_bin,$(u)))

.DEFAULT_GOAL := all
.PHONY: all libs run test docs clean help

all: $(TARGET)

libs: $(LIB_FILES)

$(TARGET): $(APP_OBJS) $(MAIN_OBJ) $(LIB_FILES)
	$(CXX) $(APP_OBJS) $(MAIN_OBJ) $(LINK_LIBS) $(LDFLAGS) -o $@

# Regula de arhivare: libpacman_<nume>.a se construiește din obiectele SRC_<nume>
define make_lib
$(LIBDIR)/libpacman_$(1).a: $$(addprefix $(OBJDIR)/,$$(addsuffix .o,$$(SRC_$(1)))) | $(LIBDIR)
	$$(AR) rcs $$@ $$^
endef
$(foreach l,$(LIBS),$(eval $(call make_lib,$(l))))

$(OBJDIR)/%.o: src/%.cpp | $(OBJDIR)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -c $< -o $@

$(OBJDIR)/tests/%.o: tests/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(CPPFLAGS) -Itests -c $< -o $@

$(DATA_BINS): $(TESTDIR)/%$(EXE): $(OBJDIR)/tests/%.o $(OBJDIR)/tests/test_main.o $(LIB_FILES)
	@mkdir -p $(dir $@)
	$(CXX) $(filter %.o,$^) $(LINK_LIBS) $(LDFLAGS) -o $@

$(APP_BINS): $(TESTDIR)/%$(EXE): $(OBJDIR)/tests/%.o $(OBJDIR)/tests/test_main.o $(APP_OBJS) $(LIB_FILES)
	@mkdir -p $(dir $@)
	$(CXX) $(filter %.o,$^) $(LINK_LIBS) $(LDFLAGS) -o $@

$(OBJDIR) $(LIBDIR):
	mkdir -p $@

run: $(TARGET)
	./$(TARGET)

# Rulează fiecare unitate de test; sfârșește cu eroare dacă măcar una a eșuat.
test: $(TEST_BINS)
	@failed=0; \
	for t in $(TEST_BINS); do \
	  echo ""; echo "===== $$t"; \
	  ./$$t $(TEST_ARGS) || failed=1; \
	done; \
	echo ""; \
	if [ $$failed -ne 0 ]; then echo "UNELE UNITATI DE TEST AU ESUAT"; exit 1; fi; \
	echo "Toate unitatile de test au trecut."

docs:
	@command -v $(DOXYGEN) >/dev/null 2>&1 || { \
	  echo "Doxygen nu este instalat. MSYS2: pacman -S mingw-w64-ucrt-x86_64-doxygen   Linux: sudo apt install doxygen"; \
	  exit 1; }
	$(DOXYGEN) Doxyfile
	@echo "Documentatia a fost generata: $(BUILD)/docs/html/index.html"

clean:
	rm -rf $(BUILD)

help:
	@sed -n '2,24p' Makefile | sed 's/^# \{0,1\}//'

-include $(wildcard $(OBJDIR)/*.d $(OBJDIR)/tests/*.d)
