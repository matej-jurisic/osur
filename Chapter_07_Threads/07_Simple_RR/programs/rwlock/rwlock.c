/*! Read-write lock example (threads) */

#include <stdio.h>
#include <pthread.h>
#include <time.h>
#include <errno.h>

#define READERS		3
#define WRITE_ITERS	3
#define READ_ITERS	3

static timespec_t read_time, write_interval, think_time;

static pthread_rwlock_t rw;
static int shared_value;

static void *reader(void *param)
{
	int id, i, val;

	id = (int) param;

	for (i = 0; i < READ_ITERS; i++)
	{
		pthread_rwlock_rdlock(&rw);

		val = shared_value;
		printf("Reader %d: value = %d\n", id, val);
		nanosleep(&read_time, NULL);

		pthread_rwlock_unlock(&rw);

		nanosleep(&think_time, NULL);
	}

	return NULL;
}

static void *writer(void *param)
{
	int i;

	for (i = 0; i < WRITE_ITERS; i++)
	{
		nanosleep(&write_interval, NULL);

		pthread_rwlock_wrlock(&rw);

		shared_value++;
		printf("Writer: value -> %d (exclusive access)\n", shared_value);

		pthread_rwlock_unlock(&rw);
	}

	return NULL;
}

int rwlock(char *args[])
{
	pthread_t rthr[READERS], wthr;
	int i;

	read_time.tv_sec = 1;
	read_time.tv_nsec = 0;
	write_interval.tv_sec = 2;
	write_interval.tv_nsec = 0;
	think_time.tv_sec = 1;
	think_time.tv_nsec = 0;

	shared_value = 0;
	pthread_rwlock_init(&rw, NULL);

	for (i = 0; i < READERS; i++)
		pthread_create(&rthr[i], NULL, reader, (void *) i);

	pthread_create(&wthr, NULL, writer, NULL);

	for (i = 0; i < READERS; i++)
		pthread_join(rthr[i], NULL);

	pthread_join(wthr, NULL);

	pthread_rwlock_destroy(&rw);

	return 0;
}
