#
# This Makefile assumes you are using GNU Make.
#
# It is assumed that the following macros are assigned on the command line:
#
# project	The name of the Aegis project.
# change	The number of the Aegis change.
# version	The version of this change
#

default_target: all
.PHONY: default_target

#
# The include directory defines the interface between the lib/ contents
# and the prog/ contents.
#
CPPFLAGS = -Iinclude

LIBS += -lm

# --------------------------------------------------------------------------
# Section: Compile Flags
#
# If you ned to add specific options for a particular .c file,
# use the full name of the file, with a _CFLAGS suffix.
# (See the C rule, below, for how this is referenced.)
#
lib/name1/version.c_CFLAGS = -DVERSION=\"$(version)\"

#
# If you need to add specific options for a particular .c file,
# use the full name of the file, with a _CFLAGS suffix.
# (See the C rule, below, for how this is referenced.)
#
lib/name2_CFLAGS = -DEXTRA_STUFF

# --------------------------------------------------------------------------
# Section: Primary Source Files
#
# Ask Aegis for the manifest of primary source files.
# It is almost *never* a good idea to alter this section in any way.
# If you are not an experiences Aegis user, do not edit this section.
#
# The colon assignments are *essential* in this section, if you don't
# want abysmal performance!
#
project_files := $(shell aegis -l pf -p=$(project) -c=$(change) -terse)
change_files := $(shell aegis -l cf -p=$(project) -c=$(change) -terse)
source_files := $(project_files) $(change_files)

# --------------------------------------------------------------------------
# Section: Libraries
# 
# For each library, construct the object list for that library.
# Because Make only had macros, not a full 3GL, you have to enumerate
# each one explicitly.
#
# The relevant portion of the directory structure looks like this
#
#	lib/
#		libname1.a
#		name1/
#			source.file.c ...
#		libname2.a
#		name2/
#			source.file.c ...
#

lib/libname1.a: \
	$(patsubst %.c,%.o,$(filter lib/name1/%.c,$(source_files))) \
	$(patsubst %.y,%.yacc.o,$(filter lib/name1/%.y,$(source_files))) \
	$(patsubst %.l,%.lex.o,$(filter lib/name1/%.l,$(source_files)))
lib/libname2.a: \
	$(patsubst %.c,%.o,$(filter lib/name2/%.c,$(source_files))) \
	$(patsubst %.y,%.yacc.o,$(filter lib/name2/%.y,$(source_files))) \
	$(patsubst %.l,%.lex.o,$(filter lib/name2/%.l,$(source_files)))

#
# We explicitly state the dependencies of the libraries, but we can use
# a single pattern rule to make all of the libraries.
#

lib/lib%.a:
	rm -f $@
	ar cq $@ $^

# --------------------------------------------------------------------------
# Section: Programs
# 
# For each program, construct the object list for that program.
# Because Make only had macros, not a full 3GL, you have to enumerate
# each one explicitly.
#
# The relevant portion of the directory structure looks like this
#
#	prog/
#		progA/
#			source.file.c ...
#		progB/
#			source.file.c ...
#	bin/
#		progA
#		progB
#
#
programs := progA progB calc

bin/progA: $(patsubst %.c,%.o,$(filter prog/progA/%.c,$(source_files)))
bin/progB: $(patsubst %.c,%.o,$(filter prog/progB/%.c,$(source_files)))

bin/calc: \
	$(patsubst %.c,%.o,$(filter prog/calc/%.c,$(source_files))) \
	$(patsubst %.y,%.yacc.o,$(filter prog/calc/%.y,$(source_files))) \
	$(patsubst %.l,%.lex.o,$(filter prog/calc/%.l,$(source_files)))

# This example assumes that all programs make use of all libraries.

bin/progA: lib/libname1.a lib/libname2.a
bin/progB: lib/libname1.a lib/libname2.a
bin/calc: lib/libname1.a lib/libname2.a

#
# We explicitly state the dependencies of the programs, but we can use
# a single pattern rule to make all of the programs.
#

bin/%:
	rm -f $@
	@test -d bin || mkdir bin
	$(CC) -o $@ $(LDFLAGS) $^ $(LIBS)

# --------------------------------------------------------------------------
# Section: What to make
#
# The ``all'' targets are each of the commands.
#

all: $(addprefix bin/,$(programs)) $(project).ae

.PHONY: all

# --------------------------------------------------------------------------
# Section: Compiling C Source Files
#
# How to manage C source files.  This rather assumes you are using gcc,
# because many older compilers don't let you mix -c and -o in this way.
#

%.o: %.c
	rm -f $@
	$(CC) $(CFLAGS) $($(*).c_CFLAGS) $($(*D)_CFLAGS) $(CPPFLAGS) -c $*.c -o $@

# --------------------------------------------------------------------------
# Section: Maintaining C Include Dependencies
#
# How to manage C include dependencies, straight out of the GNU Make manual.
#	*Note Automatic Dependencies::
#
%.d: %.c
	rm -f $@
	$(SHELL) -ec '$(CC) -MM $($(*).c_CFLAGS) $($(*D)_CFLAGS) $(CPPFLAGS) $< | sed "s|.*\.o: |$*.d $*.o: |g" > $@'

include $(patsubst %.c,%.d,$(filter %.c,$(source_files)))

# --------------------------------------------------------------------------
# Section: Using Yacc Source Files
#
# How to have yacc read .y files and generate .yacc.c and .yacc.h files.
# This section allows you to have more than one yacc file in a program
# (or library) by editing the generated ``yy'' identifiers into something
# more unique.
#

# yacc = yacc
yacc = bison -y
yacc_flags =

# LIBS += -ly

%.yacc.c %.yacc.h: %.y
	rm -f %.c %.h
	$(yacc) -d $(yacc_flags) $*.y
	sed -e 's|[yY][yY]|$(*F)_|g' y.tab.c > $*.yacc.c
	sed -e 's|[yY][yY]|$(*F)_|g' y.tab.h > $*.yacc.h
	rm y.tab.c y.tab.h

include $(patsubst %.y,%.yacc.d,$(filter %.y,$(source_files)))

# --------------------------------------------------------------------------
# Section: Using Lex Source Files
#
# How to have lex read .l files and generate a .lex.c file.
# This section allows you to have more than one lex file in a program
# (or library) by editing the generated ``yy'' identifiers into something
# more unique.
#

# lex = lex
lex = flex
lex_flags =

# LIBS += -ll
LIBS += -lfl

%.lex.c: %.l
	rm -f $@
	$(lex) $(lex_flags) $*.l
	sed -e 's|[yY][yY]|$(*F)_|g' lex.yy.c > $*.lex.c
	rm lex.yy.c

include $(patsubst %.l,%.lex.d,$(filter %.l,$(source_files)))

# --------------------------------------------------------------------------
# Section: Change Set

$(project).ae: $(source_files)
	rm -f $@
	aedist --send --entire-source -p $(project) -c $(change) -ndh -naa -o $@
