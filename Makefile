CC = clang
CFLAGS = -Wall -Wextra -g
BISON = bison
FLEX = flex

SRCDIR = src
OUTDIR = output

TARGET = compiler

OBJS = $(SRCDIR)/parser.tab.o $(SRCDIR)/lex.yy.o $(SRCDIR)/ast.o $(SRCDIR)/semantic.o $(SRCDIR)/codegen.o $(SRCDIR)/main.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

$(SRCDIR)/parser.tab.c $(SRCDIR)/parser.tab.h: $(SRCDIR)/parser.y
	$(BISON) -d -o $(SRCDIR)/parser.tab.c $<

$(SRCDIR)/lex.yy.c: $(SRCDIR)/lexer.l $(SRCDIR)/parser.tab.h
	$(FLEX) -o $@ $<

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(SRCDIR)/*.o $(SRCDIR)/parser.tab.* $(SRCDIR)/lex.yy.* $(TARGET) $(OUTDIR)/*

test: $(TARGET)
	./$(TARGET) test/sample.dsl
	$(CC) $(OUTDIR)/out.ll -o $(OUTDIR)/out
	./$(OUTDIR)/out

.PHONY: all clean test
