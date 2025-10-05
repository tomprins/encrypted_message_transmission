build-client:
	gcc client.c lib.c -lgmp -o client

build-server:
	gcc server.c lib.c -lgmp -o server

run-client: build-client
	./client

run-server: build-server
	./server