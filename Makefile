LIBFLAGS=-lcpprest -lboost_system -lssl -lcrypto -lpthread

.PHONY: clean all

all: email_finder_hunterio email_finder_prospeo script_generator

email_finder_hunterio: email_finder_hunterio.cpp
	clang++ -std=c++17 -o $@ email_finder_hunterio.cpp ${LIBFLAGS}

email_finder_prospeo: email_finder_prospeo.cpp
	clang++ -std=c++17 -o $@ email_finder_prospeo.cpp ${LIBFLAGS}

script_generator: script_generator.cpp
	clang++ -std=c++17 -o $@ script_generator.cpp

clean:
	@rm -f email_finder_hunterio email_finder_prospeo script_generator *.core *.c~ *.obj
