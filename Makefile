PYTHON ?= python3

.PHONY: all pdf main.pdf generate clean watch
all: pdf

pdf:
	$(PYTHON) generate.py --build

main.pdf: pdf
	$(PYTHON) -B -c "from generate import ROOT, write_if_changed; write_if_changed(ROOT / 'main.pdf', (ROOT / 'build/ICPC-Notebook.pdf').read_bytes())"

generate:
	$(PYTHON) generate.py

clean:
	$(PYTHON) generate.py --clean

watch:
	$(PYTHON) generate.py --watch
