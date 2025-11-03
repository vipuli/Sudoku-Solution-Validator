CC = gcc

EXEC = mssv


ifdef PULL
CFLAGS += -DPULL
endif

OBJ = puzzle.o sudoku.o result.o 

$(EXEC) : $(OBJ)
	$(CC) $(OBJ) -o $(EXEC)


puzzle.o : puzzle.c sudoku.h result.h 
	$(CC) -c puzzle.c $(CFLAGS)


sudoku.o : sudoku.c sudoku.h 
	$(CC) -c sudoku.c $(CFLAGS)
	

result.o : result.c result.h 
	$(CC) -c result.c $(CFLAGS)



clean:
	rm -f $(EXEC) $(OBJ)
