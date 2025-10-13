PROJECT := modocker
SRCDIR := src
INCDIR := include
BUILDDIR := build

CC := gcc
CFLAGS := -Wall -Wextra -O2 -std=c11 -pedantic -g

SOURCES = $(wildcard $(SRCDIR)/*.c)
OBJECTS = $(SOURCES:$(SRCDIR)/%.c=$(BUILDDIR)/%.o)
TARGET := $(BUILDDIR)/$(PROJECT)

.PHONY: all clean debug 

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $@

$(BUILDDIR)/%.o: $(SRCDIR)/%.c | $(BUILDDIR)
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)

clean:
	@rm -rf $(BUILDDIR)
