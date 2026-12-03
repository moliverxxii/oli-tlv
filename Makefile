PROJECT = oli-tlv

all: ${PROJECT}

${PROJECT}: main.c
	gcc -g -o ${PROJECT} $^
