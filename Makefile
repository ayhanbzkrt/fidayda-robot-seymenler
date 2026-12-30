.DEFAULT_GOAL := help
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O3 -ffast-math
OPENMP ?= $(if $(findstring clang,$(shell $(CXX) --version)),,-fopenmp)
ASSETS ?= assets

.PHONY: help test smoke quick film audio check
help:
	@echo 'make test   | verify assets, compile, and render a 2-second chorus'
	@echo 'make quick  | render the complete film at 960 x 540'
	@echo 'make film   | render the complete film at 1920 x 1080'
	@echo 'make audio  | synthesize a fresh mix and lip cues into build/audio'
	@echo 'make film ASSETS=build/audio | render with the new soundtrack'

build/film: src/film.cpp $(wildcard src/*.hpp)
	mkdir -p build
	$(CXX) $(CXXFLAGS) $(OPENMP) $< -o $@

audio:
	bash scripts/audio.sh

check:
	python3 tests/check.py "$(ASSETS)"

test: check smoke
	python3 -m unittest discover -s tests -v

film quick smoke: build/film
	bash scripts/render.sh "$@" "$(ASSETS)"
