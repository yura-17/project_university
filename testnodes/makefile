
cc = clang
cflags = -Wall -Wextra -Werror \
				 -ferror-limit=5 \
				 -I. -I$PREFIX/include -fsanitize=address -fsanitize=undefined
ldflags = -L$PREFIX/lib -lpq

sha256 = lib/cypher/sha256.c

obj = obj/sha256.o

testCode = test.c

systemAccounts = src/system/accounts.c

test: systemAccounts sha256
	$(cc) $(cflags) -c $(testCode) -o obj/test.o
	$(cc) $(cflags) $(obj) obj/test.o obj/accounts.o $(ldflags) -o bin/test

systemAccounts: 
	$(cc) $(cflags) -c $(systemAccounts) -o obj/accounts.o
	
sha256:
	$(cc) $(cflags) -c $(sha256) -o obj/sha256.o
