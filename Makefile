CXX = g++
CXXFLAGS = -fsanitize=address -Wshadow -Winit-self -Wredundant-decls -Wcast-align -Wundef -Wfloat-equal -Winline -Wunreachable-code -Wmissing-declarations -Wmissing-include-dirs -Wswitch-enum -Wswitch-default -Weffc++ -Wmain -Wextra -Wall -g -pipe -fexceptions -Wcast-qual -Wconversion -Wctor-dtor-privacy -Wempty-body -Wformat-security -Wformat=2 -Wignored-qualifiers -Wlogical-op -Wno-missing-field-initializers -Wnon-virtual-dtor -Woverloaded-virtual -Wpointer-arith -Wsign-promo -Wstack-usage=8192 -Wstrict-aliasing -Wstrict-null-sentinel -Wtype-limits -Wwrite-strings -Werror=vla -D_EJUDGE_CLIENT_SIDE -DDEBUG -Iinclude

all: diff

diff: obj/dump.o obj/main.o obj/parser.o obj/tree.o obj/diff.o obj/fold_constants.o obj/tex.o obj/taylor.o
	$(CXX) $(CXXFLAGS) $^ -o diff

obj/%.o: src/%.cpp
	mkdir -p obj
	$(CXX) $(CXXFLAGS) -c $< -o $@

obj/dump.o: include/dump.h include/tree.h
obj/parser.o: include/parser.h include/tree.h
obj/tree.o: include/tree.h
obj/diff.o: include/diff.h include/tree.h
obj/fold_constants.o: include/fold_constants.h include/tree.h
obj/tex.o: include/tex.h include/tree.h
obj/taylor.o: include/taylor.h include/tex.h include/tree.h include/fold_constants.h include/diff.h
obj/main.o:	include/dump.h include/tree.h include/parser.h include/diff.h include/fold_constants.h  include/taylor.h

clear:
	rm -f diff
	rm -rf obj
