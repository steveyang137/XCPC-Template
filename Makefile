PYTHON ?= python3

.PHONY: all pdf generate clean watch
all: pdf

pdf:
	$(PYTHON) generate.py --build

generate:
	$(PYTHON) generate.py

clean:
	$(PYTHON) generate.py --clean

watch:
	$(PYTHON) generate.py --watch
