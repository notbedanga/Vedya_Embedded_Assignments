#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

int pipefd[4][2];
pthread_t threads[4];

void *thread_func(void *arg) {
	int id = *(int*)arg;
	char ch;
	while (1) {
        if (id == 0){
			printf("Enter a character: ");
		    if (scanf(" %c", &ch) != 1){
                continue;
		    }
			write(pipefd[0][1], &ch, 1);
		    read(pipefd[3][0], &ch, 1);
		    if (ch == 'q'){
                break;
            }
	    }
        else {
		    read(pipefd[id-1][0], &ch, 1);
			printf("Thread %d received: %c\n", id+1, ch);
		    write(pipefd[id][1], &ch, 1);
		    if (ch == 'q') {
                break;
            }
        }
	}
	return NULL;
}

int main() {

	int ids[4];

    signal(SIGINT, SIG_IGN);

	for (int i = 0; i < 4; i++) {
		pipe(pipefd[i]);
    }

	for (int i = 0; i < 4; i++) {
		ids[i] = i;
		pthread_create(&threads[i], NULL, thread_func, &ids[i]);
	}

	for (int i = 0; i < 4; i++) {
		pthread_join(threads[i], NULL);
	}

	return 0;
}