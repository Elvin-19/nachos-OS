LATEX=pdflatex

REPORT_NAME=rapport_nachos_pourceau_maubert.pdf
REPORT_FILE=main.tex

TEX_FILES=$(wildcard *.tex sections/*.tex)

all: $(TEX_FILES)
	@echo "\nBuilding report file ..."
	@$(LATEX) $(REPORT_FILE)
	@$(LATEX) $(REPORT_FILE)
	@mv main.pdf $(REPORT_NAME)
	@echo "\nReport file built successfully."
	@make clean

clean:
	@rm -f *.aux *.log *.out *.toc *.fls *.fdb_latexmk *.synctex.gz