cc     = clang

cflags = -I. -I$PREFIX/include -fsanitize=address -fsanitize=undefined
ldflags = -L$PREFIX/lib -lpq

mongoose = lib/mongoose/mongoose.c
cjson    = lib/cjson/cJSON.c

obj = obj/lib/mongoose.o obj/lib/cjson.o

authServer     = src/server/auth.c
systemServer   = src/server/system.c

auth: mongoose cjson
	$(cc) $(cflags) -c $(authServer) -o obj/auth.o
	$(cc) $(cflags) $(obj) obj/auth.o $(ldflags) -o bin/auth

system: mongoose cjson
	$(cc) $(cflags) -c $(systemServer) -o obj/system.o
	$(cc) $(cflags) $(obj) obj/system.o $(ldflags) -o bin/system

mongoose:
	$(cc) -c $(mongoose) -o obj/lib/mongoose.o
	
cjson:
	$(cc) -c $(cjson) -o obj/lib/cjson.o
