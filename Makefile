CC=g++
CFLAGS=-Iinclude -std=c++11 -g
# LIBS=-lglut -lGLEW -lGL -lGLU
LIBS=-lfreeglut -lglew32 -lopengl32 -lglu32
# Default target executed when no arguments are given to make.
default_target: minecraft
.PHONY : default_target

minecraft: minecraft.o character.o camera.o world.o building.o InitShader.o
	$(CC) $(CFLAGS) -o $@ $^ $(LIBS)

minecraft.o: minecraft.cc 
	$(CC) $(CFLAGS) -c minecraft.cc

character.o: character.cc 
	$(CC) $(CFLAGS) -c character.cc

camera.o: camera.cc 
	$(CC) $(CFLAGS) -c camera.cc

world.o: world.cc
	$(CC) $(CFLAGS) -c world.cc

building.o: building.cc
	$(CC) $(CFLAGS) -c building.cc

minecraft.o: character.h camera.h world.h building.h
character.o: character.h
camera.o: camera.h
world.o: world.h
building.o: building.h

InitShader.o: common/InitShader.cc
	$(CC) $(CFLAGS) -c $^

clean:
	rm -f minecraft *~ *.o