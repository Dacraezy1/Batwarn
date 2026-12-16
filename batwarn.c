#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef struct {
	int pct;
	const char *cmd;
} Level;

#include "config.h"

#define LEN(a) (sizeof(a) / sizeof((a)[0]))

static volatile sig_atomic_t running = 1;

static void
stop(int sig)
{
	(void)sig;
	running = 0;
}

static void
die(const char *msg)
{
	fprintf(stderr, "batwarn: %s\n", msg);
	exit(1);
}

static int
readattr(const char *attr, char *buf, size_t n)
{
	char path[256];
	FILE *f;

	snprintf(path, sizeof(path), SYSFS "/%s/%s", BATTERY, attr);
	if (!(f = fopen(path, "r")))
		return -1;
	if (!fgets(buf, (int)n, f)) {
		fclose(f);
		return -1;
	}
	fclose(f);
	buf[strcspn(buf, "\n")] = '\0';
	return 0;
}

static void
run(const char *cmd)
{
	pid_t pid = fork();

	if (pid == 0) {
		setsid();
		execl("/bin/sh", "sh", "-c", cmd, (char *)NULL);
		_exit(127);
	}
	if (pid < 0)
		perror("batwarn: fork");
}

int
main(void)
{
	struct sigaction sa = { .sa_handler = stop };
	struct timespec ts = { POLL_SECS, 0 };
	char buf[64];
	int fired[LEN(levels)] = { 0 };
	int cap, i, j;

	sigemptyset(&sa.sa_mask);
	sigaction(SIGINT, &sa, NULL);
	sigaction(SIGTERM, &sa, NULL);
	signal(SIGCHLD, SIG_IGN);

	if (readattr("capacity", buf, sizeof(buf)) < 0)
		die("cannot read " SYSFS "/" BATTERY "/capacity");

	while (running) {
		if (readattr("capacity", buf, sizeof(buf)) == 0) {
			cap = atoi(buf);

			for (i = 0; i < (int)LEN(levels); i++)
				if (cap > levels[i].pct + HYSTERESIS)
					fired[i] = 0;

			if (readattr("status", buf, sizeof(buf)) == 0) {
				if (strcmp(buf, "Discharging") != 0) {
					memset(fired, 0, sizeof(fired));
				} else {
					for (i = (int)LEN(levels) - 1; i >= 0; i--) {
						if (cap > levels[i].pct)
							continue;
						if (!fired[i]) {
							run(levels[i].cmd);
							for (j = i; j >= 0; j--)
								fired[j] = 1;
						}
						break;
					}
				}
			}
		}
		nanosleep(&ts, NULL);
	}
	return 0;
}
