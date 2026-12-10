%: %.cpp
	g++ -Wall $< -o $@_t/$@
	$@_t/$@ < $@_t/1.in > $@_t/1.out
	diff -b $@_t/1.out $@_t/1.ans
