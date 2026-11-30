CC     = cc
CFLAGS = -I. -Wall -Wextra -g

BUILDDIR = build
HDRS     = ds_vector.h

TESTSSRC = $(wildcard tests/*.c)
TESTS    = $(patsubst tests/%.c,$(BUILDDIR)/%,$(TESTSSRC)) 

.PHONY: all test

all:
	@echo Makefile need only for tests. Use \"make test\" command.

test: $(TESTS)
	@./$<

$(BUILDDIR)/%: tests/%.c $(HDRS) | $(BUILDDIR)
	@$(CC) $(CFLAGS) $< -o $@

$(BUILDDIR):
	@mkdir -p $(BUILDDIR)

