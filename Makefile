CFLAGS=-std=c11 -Wall -Wextra -Werror -Icore
test: tests/test.c core/budlock.c
	$(CC) $(CFLAGS) $^ -o run_test && ./run_test
sim: sim/sim.c core/budlock.c
	$(CC) $(CFLAGS) $^ -o budlock_sim
