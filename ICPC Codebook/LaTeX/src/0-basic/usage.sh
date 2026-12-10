// Layout : pA.cpp, pA_t/1.in, pA_t/1.ans, ...
make -s pA // Compile + test all
make -s -f min.mk pA // Min version ( min.mk )
make -B pA // Force rebuild
