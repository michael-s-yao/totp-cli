CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -I.
LDLIBS = -lcrypto -lssl
PREFIX ?= /usr/local

UNAME_S := $(shell uname -s)
ifeq ($(UNAME_S),Darwin)
	OPENSSL_PREFIX := $(shell brew --prefix openssl)
	CXXFLAGS += -I$(OPENSSL_PREFIX)/include -L$(OPENSSL_PREFIX)/lib
endif

bin/totp: src/*.cc src/*.h
	mkdir -p bin
	$(CXX) $(CXXFLAGS) src/*.cc -o bin/totp $(LDLIBS)

tests/test: tests/test.cc src/base32.cc src/store.cc src/totp.cc src/*.h
	$(CXX) $(CXXFLAGS) tests/test.cc src/base32.cc src/store.cc src/totp.cc -o tests/test $(LDLIBS)

test: tests/test
	./tests/test

install: bin/totp
	install -m 755 bin/totp $(PREFIX)/bin/totp

uninstall:
	rm -f $(PREFIX)/bin/totp

clean:
	rm -rf bin/ tests/test
