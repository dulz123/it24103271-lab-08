CXX=mpicxx
CXXFLAGS=-O2 -std=c++17 -Wall -Wextra
SOURCES=sum pi message1 message2 message_mismatch message2_bsend pi_any_source pi_bsend
all: $(addprefix build/,$(SOURCES))
build:
	mkdir -p build
build/%: src/%.cc | build
	$(CXX) $(CXXFLAGS) $< -o $@
clean:
	rm -rf build
.PHONY: all clean
