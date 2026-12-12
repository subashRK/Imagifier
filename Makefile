CC = g++

OBJS := algo.o queue.o main.o utils.o
HEADERS := stb_image_write.h stb_image.h queue.h algo.h utils.h

imagifier: $(OBJS)
	g++ $(OBJS) -o imagifier

$(OBJS): $(HEADERS)

clean:
	rm $(OBJS) imagifier
