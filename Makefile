CC = gcc
CFLAGS = -Wall -g
LIBS = -lGL -lGLU -lm -lglut

TARGET = sexyhouse
OBJS = main.o axis.o drawhouse.o

#Default Rule
all:$(TARGET)

#link object files to main
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LIBS)

#Compile main.c
main.o: main.c axis.h
	$(CC) $(CFLAGS) -c main.c

#Compile axix.o
axis.o: axis.c axis.h
	$(CC) $(CFLAGS) -c axis.c

#Compile drawhouse.o
drawhouse.o: drawhouse.c drawhouse.h
	$(CC) $(CFLAGS) -c drawhouse.c

#clean up
clean:
	rm -f $(OBJS) $(TARGET) sexyhouse

.PHONY: all clean

