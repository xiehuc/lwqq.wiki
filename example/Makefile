TARGETS=login info eventloop dbtest

all:${TARGETS}

login:login.c
	gcc -g -o $@ $< -llwqq

info:info.c login.c
	gcc -g -o $@ $< -llwqq

eventloop:eventloop.c info.c login.c
	gcc -g -o $@ $< -llwqq -lev

dbtest:dbtest.c eventloop.c info.c login.c
	gcc -g -o $@ $< -llwqq -lev

clean:
	rm ${TARGETS}
