CXXFLAGS = -std=c++17 -O2 -g -Wall -Wextra -Wshadow \
  -D_GLIBCXX_DEBUG -fsanitize=address,undefined
%: %.cpp
	g++ $(CXXFLAGS) -o $@_t/$@ $<
	@ulimit -s unlimited; for f in $@_t/*.in; do \
	  timeout 2 setarch -R ./$@_t/$@ < $$f | \
	  diff -bB - $${f%.in}.ans && echo "AC $$f" \
	  || echo "XX $$f"; done
