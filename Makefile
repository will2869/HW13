CFLAGS = -std=c99 -g -Wall -Wshadow -pedantic -Werror
CC = gcc $(CFLAGS) -DTEST_BUILDTREE -DTEST_PRINTPATH

SRCS = main.c tree.c
OBJS = $(SRCS:.c=.o)
EXEC = hw13

$(EXEC): $(OBJS)
	$(CC) $(OBJS) -o $(EXEC)

%.o: %.c tree.h
	$(CC) -c $< -o $@

testall: $(EXEC)
	./$(EXEC) testcases/test1in testcases/test1post > outputs/output1
	diff outputs/output1 expected/expected1
	./$(EXEC) testcases/test2in testcases/test2post > outputs/output2
	diff outputs/output2 expected/expected2
	./$(EXEC) testcases/test3in testcases/test3post > outputs/output3
	diff outputs/output3 expected/expected3
	./$(EXEC) testcases/test4in testcases/test4post > outputs/output4
	diff outputs/output4 expected/expected4
	./$(EXEC) testcases/test5in testcases/test5post > outputs/output5
	diff outputs/output5 expected/expected5
	./$(EXEC) testcases/test6in testcases/test6post > outputs/output6
	diff outputs/output6 expected/expected6

clean:
	rm -f $(OBJS) $(EXEC) outputs/output*
