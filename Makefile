# ========================================================================
# Makefile
#
# Authors: Markus Saers <masaers@gmail.com>
# ========================================================================
#
# Settings
#

CXXFLAGS+=-Wall -pedantic -std=c++20 -g -O3 -mavx
LDFLAGS=

PROG_NAMES=
TEST_NAMES=solve pseudoku

#
# Derived settings
#

# List of binaries that needs to be built
BIN_NAMES=$(PROG_NAMES) $(TEST_NAMES)
# Object files are c++ sources that do not result in stand alone binaries
OBJECTS=$(patsubst %.cpp,build/obj/%.o,$(filter-out $(BIN_NAMES:%=%.cpp),$(wildcard *.cpp)))


#
# Targets
#

# Clear default suffix rules
.SUFFIXES :
# Keep STAMPs and dependencies between calls
.PRECIOUS : build/dep/%.d build/obj/%.o

all : binaries

binaries : $(BIN_NAMES:%=build/bin/%)

test : $(TEST_NAMES:%=build/test/%.out)
	@if [ -s build/test/.ERROR ]; then \
	     ( cat build/test/.ERROR; rm build/test/.ERROR ) \
	else echo "\n[ALL TESTS PASSED]\n"; \
	fi

build/bin/% : build/obj/%.o $(OBJECTS)
	@mkdir -pv $(@D)
	$(CXX) $(LDFLAGS) $(OBJECTS) $< -o $@

build/obj/%.o : %.cpp
	@mkdir -pv $(@D)
	@mkdir -pv $(@D:%/obj=%/dep)
	$(CXX) $(CXXFLAGS) -MM -MT '$@' $< > $(@:build/obj/%.o=build/dep/%.d)
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/test/%.out : build/bin/%
	@mkdir -pv $(@D)
	@if [ -e $@ ]; then \
	( cp $@ $@.old; \
          $< &> $@; \
	  diff $@ $@.old >> build/test/.ERROR \
	  || echo "REGRESSION TEST FAILED: $<" >> build/test/.ERROR \
	  ; \
	  rm $@.old ) \
	else \
	( $< &> $@; \
          echo "WARNING: No regression test: $<" >> build/test/.ERROR ) \
	fi

clean :
	@rm -rfv build/dep build/obj build/bin
	@rm -fv *~

cleaner : clean
	@rm -rfv build

-include $(wildcard build/dep/*.d)

echo-%: ; @echo $*=${$*}
