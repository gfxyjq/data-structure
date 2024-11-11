all:
	g++ test.cpp -o test -O2

run: all
	./test

report:
	xelatex report.tex

clean:
	rm -f test report.aux report.log report.pdf 

.PHONY: all run report clean
