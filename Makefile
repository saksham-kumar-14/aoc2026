DAY ?= 01

CXX      = clang++
CXXFLAGS = -std=c++20 -O2 -Wall -Wextra -Iinclude
GHCFLAGS = -O2 -Wall

INPUT   = inputs/$(DAY).txt
EXAMPLE = inputs/$(DAY).ex.txt
CPP_BIN = build/cpp/day$(DAY)
HS_BIN  = build/hs/day$(DAY)

.PHONY: new fetch cpp hs run-cpp run-hs run ex-cpp ex-hs fmt clean

new:
	scripts/new.sh $(DAY)

fetch:
	scripts/fetch.sh $(DAY)

cpp: $(CPP_BIN)
hs: $(HS_BIN)

$(CPP_BIN): cpp/day$(DAY).cpp
	mkdir -p build/cpp
	$(CXX) $(CXXFLAGS) $< -o $@

$(HS_BIN): haskell/Day$(DAY).hs
	mkdir -p build/hs/obj-$(DAY)
	ghc $(GHCFLAGS) -outputdir build/hs/obj-$(DAY) $< -o $@

run-cpp: $(CPP_BIN)
	$(CPP_BIN) < $(INPUT)

run-hs: $(HS_BIN)
	$(HS_BIN) < $(INPUT)

run: run-cpp run-hs

ex-cpp: $(CPP_BIN)
	$(CPP_BIN) < $(EXAMPLE)

ex-hs: $(HS_BIN)
	$(HS_BIN) < $(EXAMPLE)

clean:
	rm -rf build
