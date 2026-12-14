CXX = c++
CXXFLAGS = -O2 -std=c++17 -Wall -Wextra

all: bin/solver bin/local_scorer
bin/solver: solver.cpp
	mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@
bin/solver-check: solver.cpp
	mkdir -p bin
	$(CXX) -std=c++17 -O1 -g -DLOCAL_CHECK -fsanitize=address,undefined $< -o $@
bin/local_scorer: files/local_scorer.cpp
	$(CXX) $(CXXFLAGS) $< -o $@
bin/score_bound: score_bound.cpp
	$(CXX) $(CXXFLAGS) $< -o $@
check-bound: bin/score_bound
	python3 verify_bound.py
check: bin/solver bin/solver-check bin/local_scorer
	python3 verify.py
	python3 official_check.py
bench: bin/solver bin/local_scorer
	python3 benchmark.py --generate --tag latest
.PHONY: all check bench check-bound
