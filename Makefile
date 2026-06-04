fibonacci: fibonacci.c
	gcc -o fibonacci fibonacci.c -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

clean:
	rm fibonacci