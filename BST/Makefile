all:
	g++ -o main main.cpp

run: all
	./main

report:
	xelatex report.tex

clean:
	rm -f main report.aux report.log report.pdf 

.PHONY: all run report clean