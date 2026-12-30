compiler = gcc

all: send rec

send: send.c sender/sender.h sender/sender.c 
	$(compiler) send.c sender/sender.c -o send

rec: rec.c receiver/receiver.h receiver/receiver.c ../network/ip-assign/assign.c ../network/ip-assign/assign.h
	$(compiler) rec.c receiver/receiver.c ../network/ip-assign/assign.c -o rec

clean:
	rm -f send rec