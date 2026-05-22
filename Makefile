
# CXX = C++-Compiler
CXX      = g++

CXXFLAGS  = -std=c++17 -Wall -O2 -DNDEBUG -MMD -MP
#CXXFLAGS= -Wall -g
LIBRARY = libkarambola.a

VERSION_NUMBER = 2.0

# GSL: try pkg-config first, fall back to Homebrew on macOS, then default
GSL_CFLAGS  := $(shell pkg-config --cflags gsl 2>/dev/null)
GSL_LDFLAGS := $(shell pkg-config --libs   gsl 2>/dev/null)
ifeq ($(GSL_CFLAGS),)
  GSL_CFLAGS  := $(shell test -d /opt/homebrew && echo "-I/opt/homebrew/include" || echo "")
  GSL_LDFLAGS := $(shell test -d /opt/homebrew && echo "-L/opt/homebrew/lib" || echo "") -lgsl -lgslcblas
endif

ASSIMP_CFLAGS  := $(shell pkg-config --cflags assimp 2>/dev/null || echo "")
ASSIMP_LDFLAGS := $(shell pkg-config --libs   assimp 2>/dev/null || echo "-lassimp")

CXXFLAGS += $(GSL_CFLAGS) $(ASSIMP_CFLAGS) -DVERSION_NUMBER=$(VERSION_NUMBER)
LDFLAGS  = $(GSL_LDFLAGS) $(ASSIMP_LDFLAGS)

LIBOBJ = \
	lib/Triangulation.o \
	lib/readassimp.o \
	minkowski_functions/calculate_wx00.o \
	minkowski_functions/calculate_w010.o \
	minkowski_functions/calculate_w110.o \
	minkowski_functions/calculate_w210.o \
	minkowski_functions/calculate_w310.o \
	minkowski_functions/calculate_w020.o \
	minkowski_functions/calculate_w120.o \
	minkowski_functions/calculate_w220.o \
	minkowski_functions/calculate_w320.o \
	minkowski_functions/calculate_w102.o \
	minkowski_functions/calculate_w103.o \
	minkowski_functions/calculate_w104.o \
	minkowski_functions/calculate_w202.o \
	minkowski_functions/calculate_sphmink.o \
	minkowski_functions/calculate_wxxx.o \
	lib/check_surface.o \
	print_functions/print_explanations.o \
	print_functions/print_CompWiseScalarMinkValResultType.o \
	print_functions/print_CompWiseVectorMinkValResultType.o \
	print_functions/print_CompWiseMatrixMinkValResultType.o \
	print_functions/write_surface_props_to_file.o \
	print_functions/write_CompWiseTensor3MinkValResultType_to_file.o \
	print_functions/write_CompWiseTensor4MinkValResultType_to_file.o \
	print_functions/write_CompWiseMatrixMinkValResultType_to_file.o \
	print_functions/write_CompWiseVectorMinkValResultType_to_file.o \
	print_functions/write_CompWiseScalarMinkValResultType_to_file.o \
	print_functions/write_CompWiseEigenSystemMinkValResultType_to_file.o \
	print_functions/write_CompWiseSphMinkMinkValResultType_to_file.o \
	lib/MinkValResultType.o \
	lib/calculate_eigensystem.o \
	lib/readpoly.o \
	lib/tensor.o \
	lib/gsleig.o \

KARAMBOLA_OBJECTS = \
    karambola.o \
    lib/help.o \
    lib/check_command_line.o \

BENCH_SOURCES = bench/bench_minkowski.cpp
BENCH_OBJECTS = $(BENCH_SOURCES:%.cpp=%.o)

TEST_SOURCES = \
    test_suite/runtests.cpp \
    test_suite/test_box.cpp \
    test_suite/test_kugel.cpp \
    test_suite/test_polyreader.cpp \
    test_suite/test_offreader.cpp \

TEST_OBJECTS = $(TEST_SOURCES:%.cpp=%.o)

HDR = *.h lib/*.h minkowski_functions/*.h print_functions/*.h Makefile

default: karambola
lib: $(LIBRARY)

all: karambola test

$(LIBRARY): $(HDR) $(LIBOBJ)
	ar cr $(LIBRARY) $(LIBOBJ)

karambola: $(HDR) $(KARAMBOLA_OBJECTS) $(LIBRARY)
	$(CXX) -o karambola $(KARAMBOLA_OBJECTS) $(LIBRARY) $(LDFLAGS)

bench: bench/bench_minkowski

bench/bench_minkowski: bench/bench_minkowski.o $(LIBRARY)
	$(CXX) -o bench/bench_minkowski bench/bench_minkowski.o $(LIBRARY) $(LDFLAGS)

runtests: $(TEST_OBJECTS) $(LIBRARY)
	$(CXX) -o test_suite/runtests $(TEST_OBJECTS) $(LIBRARY) $(LDFLAGS)

%.o: %.cpp $(HDR) $(DEPDIR)/%.d | $(DEPDIR)
	$(CXX) $(CXXFLAGS) -o $*.o -c $<

DEPDIR = .deps
$(DEPDIR):
	mkdir -p $(patsubst %, $(DEPDIR)/%, $(sort $(dir $(LIBOBJ) $(KARAMBOLA_OBJECTS) $(TEST_OBJECTS))))

DEPFILES = $(addprefix $(DEPDIR)/, $(LIBOBJ:.o=.d) $(KARAMBOLA_OBJECTS:.o=.d) $(TEST_OBJECTS:.o=.d))

$(DEPDIR)/%.d: ;

-include $(DEPFILES)

test: runtests
	(cd test_suite && ./runtests)

clean:
	find . -name \*.o -delete
	rm -f karambola test_suite/runtests $(LIBRARY)

tar:
	git archive --format=tar --prefix=karambola-$(VERSION_NUMBER)/ master | bzip2 >../karambola-$(VERSION_NUMBER).tar.bz2
	bzcat ../karambola-$(VERSION_NUMBER).tar.bz2 | tar --delete karambola-$(VERSION_NUMBER)/demo | bzip2 >../karambola-$(VERSION_NUMBER)-nodemos.tar.bz2

.PHONY: all clean default lib tar test
